from hlsmith import explain, explain_rules

CSYNTH = """\
    +--+
    |+ top*                                          |  Timing|  -0.69|   1000|  1.0e+06|         -|    990|       -|  dataflow|  90 (2%)|  100 (1%)|  10 (1%)|  10 (1%)|  -|
    | + src                                          |  Timing|  -0.00|    990|  1.0e+06|         -|    990|       -|        no|        -|        -|  10 (1%)|  10 (1%)|  -|
    |  o LOOP_A                                      |       -|   2.43|    989|  1.0e+06|        75|      1|     990|       yes|        -|        -|        -|        -|  -|
    | + work_1                                       |  Timing|  -0.00|    990|  1.0e+06|         -|    990|       -|        no|        -|        -|  10 (1%)|  10 (1%)|  -|
    |  o LOOP_W                                      |       -|   2.43|    989|  1.0e+06|        75|      1|     990|       yes|        -|        -|        -|        -|  -|
    | + work                                         |  Timing|  -0.00|    990|  1.0e+06|         -|    990|       -|        no|        -|        -|  10 (1%)|  10 (1%)|  -|
    | + sink                                         |  Timing|  -0.00|     50|  1.0e+06|         -|     50|       -|        no|        -|        -|  10 (1%)|  10 (1%)|  -|
    |  o LOOP_S                                      |       -|   2.43|     49|  1.0e+06|        75|      1|      50|       yes|        -|        -|        -|        -|  -|
    +--+

================================================================
== HW Interfaces
================================================================
* M_AXI
+--+
| Interface | Data Width | Address Width | Latency | Offset | Register | Max Widen | Max Read | Max Write | Num Read | Num Write | Resource Estimate |
+--+
| m_axi_gmem | 32 -> 512  | 64  | 64  | slave  | 0  | 512  | 16  | 16  | 64  | 16  | BRAM=30  |
+--+

== M_AXI Burst Information
================================================================
+--+
| HW Interface | Variable | Access Location | Direction | Burst Status | Length | Loop | Loop Location | Resolution | Problem |
+--+
| m_axi_gmem | A  | k.cpp:47:11  | read  | Widened  | 1  |  |  |  |  |
| m_axi_gmem | A  | k.cpp:47:11  | read  | Fail  |  | LOOP_A  | k.cpp:40:20  | 214-229  | Could not analyze pattern  |
+--+
"""


def tl(*rows):
    return [{"name": n, "start": s, "end": e, "depth": d} for n, s, e, d in rows]


def test_family_map_strips_templates_and_clones_but_keeps_distinct_stages():
    fm = explain.family_map(["PE<3, 2>", "PE<0, 1>", "feed.12", "feed", "feed_7", "stage_1", "stage_2"])
    assert fm["PE<3, 2>"] == fm["PE<0, 1>"] == "PE"
    assert fm["feed.12"] == fm["feed"] == fm["feed_7"] == "feed"
    assert fm["stage_1"] == "stage_1" and fm["stage_2"] == "stage_2"


def test_group_timeline_collapses_instances():
    mods = tl(("top", 0, 100, 0), ("pe", 2, 90, 1), ("pe.1", 3, 95, 1), ("pe.2", 4, 99, 1), ("load", 0, 80, 1), ("pe_loop", 5, 6, 2))
    rows = explain.group_timeline(mods)
    pe = next(r for r in rows if r["family"] == "pe")
    assert pe["count"] == 3 and pe["start_min"] == 2 and pe["end_max"] == 99 and pe["active"] == 97
    assert all(r["family"] != "pe_loop" for r in rows)            # only the children of the top function
    assert "ends 90..99" in explain.timeline_text(rows, 100)


def test_parse_csynth_modules_loops_and_burst_table():
    cs = explain.parse_csynth(CSYNTH)
    assert [m["name"] for m in cs["modules"] if m["depth"] == 1] == ["src", "work_1", "work", "sink"]
    loop = next(x for x in cs["loops"] if x["name"] == "LOOP_A")
    assert loop["trip"] == 990 and loop["interval"] == 1 and loop["top"] == "src"
    assert cs["axi_if"]["m_axi_gmem"]["read_outstanding"] == 64 and cs["axi_if"]["m_axi_gmem"]["bus_bits"] == 512
    fail = next(a for a in cs["axi"] if a["status"] == "Fail")
    assert fail["problem"] == "Could not analyze pattern" and fail["loop"] == "LOOP_A" and fail["loop_at"] == "k.cpp:40:20"


def test_analyse_finds_pace_group_and_burst_failure_without_naming_a_kernel():
    # src, work and a second pass of work all run ~11% over their csynth latency and end together; sink has slack
    mods = tl(("top", 0, 1100, 0), ("src", 0, 1100, 1), ("work", 1, 1101, 1), ("work.1", 1, 1100, 1), ("work.2", 2, 1099, 1), ("sink", 3, 1100, 1))
    task = {"total_macs": 1_000_000, "dsp_per_mac": 5}
    f = explain.analyse(mods, 1100, CSYNTH, task, 5000)
    titles = [x["title"] for x in f["findings"]]
    assert any("run together" in t for t in titles)
    assert any("failed burst analysis" in t for t in titles)
    rates = {r["family"]: r for r in f["rates"]}
    assert rates["src"]["ratio"] == round(1100 / 990, 3)
    port = f["ports"][0]
    assert port["failed"][0]["code"] == "214-229" and port["stages"][0]["family"] == "src"
    e = f["efficiency"]
    assert e["capacity_per_cycle"] == 1000.0 and e["roofline_cycles"] == 1000
    txt = explain.text(f)
    assert "Likely limits" in txt and "Unproven" in txt


def test_no_csynth_and_no_macs_still_works():
    f = explain.analyse(tl(("top", 0, 10, 0), ("a", 0, 10, 1)), 10, None, {"total_macs": 0}, None)
    assert f["efficiency"] is None and f["rates"] == [] and "No csynth report" in explain.text(f)


def test_compute_tail_and_staggered_start_rules():
    mods = tl(("top", 0, 1000, 0), *[(f"pe.{i}", 10 * i, 800 + 10 * i, 1) for i in range(8)], ("store", 0, 1000, 1))
    cs = CSYNTH.replace("LOOP_A", "LOOP_X")
    f = explain.analyse(mods, 1000, cs, {}, None)
    found = [x["title"] for x in explain_rules.run(f)]
    assert any("start one after another" in t for t in found)


def test_serial_calls_are_not_reported_as_an_array_fill():
    # 6 calls of `step`, each 100 cycles, one after the other: a chain of dependent steps, not a parallel array
    mods = tl(("top", 0, 700, 0), *[("step" if i == 0 else f"step.{i}", 50 + 100 * i, 150 + 100 * i, 1) for i in range(6)])
    cs = CSYNTH.replace("work_1", "step_1").replace("| + work ", "| + step ")
    f = explain.analyse(mods, 700, cs, {}, None)
    row = next(r for r in f["rows"] if r["family"] == "step")
    assert row["serial"] and row["count"] == 6 and row["busy"] == 600
    titles = [x["title"] for x in f["findings"]]
    assert any("called 6 times" in t for t in titles)
    assert not any("start one after another" in t for t in titles)
    assert "6 calls one after another, 100 cycles each" in explain.text(f)


STALLS = {"end": 1100, "end_optimal": 1000,
          "fifos": [{"name": "q_0", "depth": 2, "observed": 2, "needed": 40}, {"name": "q_1", "depth": 2, "observed": 2, "needed": 38},
                    {"name": "r", "depth": 8, "observed": 1, "needed": 1}],
          "modules": [{"name": "top", "depth": 0, "start": 0, "end": 1100, "start_optimal": 0, "end_optimal": 1000},
                      {"name": "src", "depth": 1, "start": 0, "end": 1099, "start_optimal": 0, "end_optimal": 990},
                      {"name": "work", "depth": 1, "start": 1, "end": 1100, "start_optimal": 1, "end_optimal": 1000}],
          "axi": {"gmem": {"read_requests": 5000, "read_beats": 5000, "write_requests": 0, "write_beats": 0, "write_responses": 0, "read_first": 77,
                           "read_last": 5600, "read_beats_per_cycle": 0.905, "first_latency": 75, "peak_requests_minus_beats": 71}}}


def test_stalls_fifo_cost_and_latency_bound_port():
    mods = tl(("top", 0, 1100, 0), ("src", 0, 1100, 1), ("work", 1, 1101, 1), ("work.1", 1, 1100, 1))
    f = explain.analyse(mods, 1100, CSYNTH, {}, None, STALLS)
    st = f["stalls"]
    assert st["fifo_cost"] == 100 and st["fifos"][0]["family"] == "q" and st["fifos"][0]["count"] == 2 and st["fifos"][0]["needed"] == 40
    titles = [x["title"] for x in f["findings"]]
    assert any("finite FIFO depths cost cycles" in t for t in titles)
    port = next(x for x in f["findings"] if "limited by its read latency" in x["title"])
    assert "bound 0.95" in port["evidence"] and "75" in port["try"]
    txt = explain.text(f)
    assert "Stalls (LightningSim" in txt and "5,000 requests for 5,000 beats" in txt


def test_port_far_below_its_latency_bound_is_not_blamed():
    st = {**STALLS, "axi": {"gmem": {**STALLS["axi"]["gmem"], "read_beats_per_cycle": 0.2}}}
    f = explain.analyse(tl(("top", 0, 1100, 0), ("src", 0, 1100, 1)), 1100, CSYNTH, {}, None, st)
    assert not any("limited by its read latency" in x["title"] for x in f["findings"])
