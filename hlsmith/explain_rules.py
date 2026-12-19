"""Rules that turn the numbers of `explain` into hypotheses. Each rule is a small function over the facts dict and returns a list of
findings `{title, evidence, try, cycles_at_stake}` (cycles_at_stake may be None). To add a rule, write a function and append it to RULES.
Nothing here names a kernel, a bench or a module: only the shapes (a stage slower than its loop, a port whose burst failed, ...)."""
from __future__ import annotations

SLOW = 1.05          # a stage is "slower than its loop" above this ratio of active cycles to trip x II
LATE = 0.02          # a start or end spread above this share of the cycles is reported
CRIT = 0.9           # a stage is on the critical path when its csynth latency is at least this share of the largest one in the design: in a
                     # dataflow pipeline every stage stays active about as long as the slowest one, so only the stages with the most work can set
                     # the pace; a stage with much less work (a drain, a sink, a small loader) mostly waits, and its ratio says nothing about it


def _main(f):
    top = max((r["ideal"] for r in f["rates"]), default=0)
    return [r for r in f["rates"] if r["ratio"] and top and r["ideal"] >= CRIT * top]


def _f(n):
    return f"{n:,}"


def pace_groups(f):
    """Stages of a dataflow pipeline share one pace: when several run at the same ratio above SLOW and end together, the slowest of them
    sets it, and all of them look 'slow'. They are reported as one group, with the members that touch global memory or have II > 1
    (the only members that can be slow on their own; the others can only wait for a neighbour)."""
    slow = [r for r in _main(f) if r["ratio"] > SLOW]
    if len(slow) < 2:
        return [], set()
    slow.sort(key=lambda r: r["ratio"])
    best: list = []
    for i, a in enumerate(slow):
        grp = [b for b in slow[i:] if b["ratio"] <= a["ratio"] * 1.03 and abs(b["end"] - a["end"]) <= 0.01 * (f["cycles"] or b["end"])]
        if len(grp) > len(best):
            best = grp
    if len(best) < 2:
        return [], set()
    mem = {s_["family"] for p in f["ports"] for s_ in p["stages"]}
    names = {r["family"] for r in best}
    lead = [r for r in best if r["family"] in mem or (r["ii"] and r["ii"] > 1)]
    pace = max(r["ratio"] for r in best)
    lost = max(r["active"] - r["ideal"] for r in best)
    cand = ", ".join(f"`{r['family']}`" for r in lead) or "none of them"
    return [{"title": f"{len(best)} stages run together at {pace:.2f}x their csynth latency",
             "evidence": f"{', '.join('`' + r['family'] + '`' for r in best)} end within {max(r['end'] for r in best) - min(r['end'] for r in best):,} cycles of each other; "
                         f"together they set the pace. Members that touch global memory or have II > 1 (the ones that can be slow on their own): {cand}.",
             "try": "the limiter is one of those members, or a stream that is too shallow between two of them; change one candidate (burst pattern, outstanding requests, "
                    "stream depth, II) and see whether the whole group speeds up. A member that only reads and writes streams cannot be slow alone.",
             "cycles_at_stake": lost}], names


def stage_waits(f):
    _, in_group = pace_groups(f)
    out = []
    for r in _main(f):
        if r["ratio"] > SLOW and r["family"] not in in_group:
            lost = r["active"] - r["ideal"]
            users = [p for p in f["ports"] if any(s["family"] == r["family"] for s in p["stages"])]
            where = f" It reads or writes {', '.join(p['port'] for p in users)}." if users else ""
            out.append({"title": f"stage `{r['family']}` is active longer than its csynth latency",
                        "evidence": f"active {_f(r['active'])} cycles against {_f(r['ideal'])} (ratio {r['ratio']:.2f}).{where}",
                        "try": "it waits for data or is held back by a full stream; a stage that ends with the kernel (a store or drain) mostly waits for its producers, "
                               "so look at what feeds it first",
                        "cycles_at_stake": lost})
    return out


def burst_fail(f):
    out = []
    slow = {r["family"] for r in _main(f) if r["ratio"] > SLOW}
    for p in f["ports"]:
        for x in p["failed"]:
            hit = [s["family"] for s in p["stages"] if s["family"] in slow]
            inferred = "/".join(str(v) for v in p["inferred"])
            out.append({"title": f"Vitis reports a failed burst analysis for {p['port']} ({p['variable']}, {p['direction']})",
                        "evidence": f"failed at {x['at']}: {x['code']} {x['problem']}; the same table also lists an inferred burst length of {inferred or 'none'} for the port, "
                                    f"so it is not clear which one the RTL uses" + (f"; stage {', '.join(hit)} is on the critical path and active longer than its csynth latency" if hit
                                    else ("; its stage has slack (far less work than the critical stages), so this port does not set the pace" if p["stages"] else "")),
                        "try": "make the access contiguous along the innermost loop or take it out of the conditional, or raise num_read_outstanding / max_read_burst_length, "
                               "and compare the cycles. Unproven until one of these changes them.",
                        "cycles_at_stake": max((r["active"] - r["ideal"] for r in _main(f) if r["family"] in hit), default=None)})
    return out


def initiation_interval(f):
    out = []
    for r in f["rates"]:
        if r["ii"] and r["ii"] > 1 and r["trip"]:
            out.append({"title": f"stage `{r['family']}` has II {r['ii']}", "evidence": f"loop {r['loop']}: {_f(r['trip'])} iterations x II {r['ii']} = {_f(r['trip'] * r['ii'])} cycles",
                        "try": "find the dependence or the memory port that forces II above 1 (the csynth schedule viewer or the loop's II violation message)",
                        "cycles_at_stake": r["trip"] * (r["ii"] - 1)})
    return out


def staggered_start(f):
    out = []
    total = f["cycles"] or 0
    for r in f["rows"]:
        spread = r["start_max"] - r["start_min"]
        if r["count"] >= 4 and total and spread > LATE * total and not r.get("serial"):
            out.append({"title": f"the {r['count']} instances of `{r['family']}` start one after another",
                        "evidence": f"starts range from cycle {_f(r['start_min'])} to {_f(r['start_max'])}",
                        "try": "this is the fill of a chain or array: the last instance idles for that long; shorten the chain, start the instances earlier, "
                               "or overlap the fill with the previous tile",
                        "cycles_at_stake": spread})
    return out


def fifo_cost(f):
    st = f.get("stalls")
    total = f["cycles"] or 0
    if not st or st["fifo_cost"] is None or not total or st["fifo_cost"] < LATE / 2 * total:
        return []
    need = [g for g in st["fifos"] if g["needed"] > (g["depth"] or 0)][:4]
    return [{"title": "finite FIFO depths cost cycles", "evidence": f"with unbounded FIFOs the kernel takes {st['end_optimal']:,} cycles instead of {st['end']:,}; streams whose peak with unlimited depth is above their depth: "
                                                                    + ", ".join(f"`{g['family']}` (depth {g['depth']}, peak {g['needed']} with unlimited depth)" for g in need),
             "try": "deepen those streams (#pragma HLS STREAM variable=... depth=...) and compare the cycles; the unlimited-depth peak is an upper bound (a faster producer builds a backlog that no depth removes), so try smaller depths too", "cycles_at_stake": st["fifo_cost"]}]


def latency_bound_ports(f):
    """A port that issues one request per data beat can only have `outstanding` requests in flight: with a first-request latency L the
    rate cannot exceed outstanding / L beats per cycle (Little's law). Reported when the measured rate sits close to that bound."""
    st = f.get("stalls")
    out = []
    if not st:
        return out
    for a in st["axi"]:
        beats, reqs, lat = a.get("read_beats") or 0, a.get("read_requests") or 0, a.get("first_latency") or 0
        rate = a.get("read_beats_per_cycle") or 0
        if beats < 1000 or reqs < 0.9 * beats or not lat or rate >= 0.98:
            continue
        cap = a.get("read_outstanding") or a.get("peak_requests_minus_beats") or 0
        peak = a.get("peak_requests_minus_beats") or 0
        bound = max(cap, 0) / lat
        if bound and 0.7 * min(bound, peak / lat) <= rate <= 1.15 * max(bound, peak / lat):
            span = a["read_last"] - a["read_first"]
            out.append({"title": f"port {a['name']} reads one beat per request and is limited by its read latency",
                        "evidence": f"{reqs:,} requests for {beats:,} beats; first-request latency {lat} cycles; peak in flight {peak}"
                                    + (f" with num_read_outstanding {cap}" if cap else "") + f"; bound {max(cap, peak) / lat:.2f} beats/cycle, measured {rate:.3f}",
                        "try": f"raise num_read_outstanding to at least {lat} (the latency) so that one beat per cycle can be in flight, or make the accesses burst-able "
                               "(contiguous along the innermost loop); compare the cycles. If neither raises the peak in flight, the port is at its in-flight cap "
                               "(about latency x rate beats): then cut the traffic through it, for example by keeping the operand tile on chip and reusing it. "
                               "Same trace, so only the m_axi model's effect shows.",
                        "cycles_at_stake": max(0, span - beats)})
    return out


def serial_calls(f):
    out = []
    total = f["cycles"] or 0
    rate = {r["family"]: r for r in f["rates"]}
    for r in f["rows"]:
        if r.get("serial") and r["count"] >= 3 and total and r["busy"] > LATE * total:
            per = r["busy"] // r["count"]
            q = rate.get(r["family"])
            ref = f" (csynth: {q['ideal_per_call']:,} per call)" if q else ""
            out.append({"title": f"`{r['family']}` is called {r['count']} times, one call after the other",
                        "evidence": f"{r['busy']:,} of {total:,} cycles are spent in these calls, {per:,} cycles per call on average{ref}",
                        "try": "the calls are steps that wait for each other: cut the latency of one call (fewer dependent operations in a row, a shorter pipeline) "
                               "or start the next call before the previous one has finished, if the dependence between them allows it",
                        "cycles_at_stake": r["busy"]})
    return out


def compute_tail(f):
    """Cycles after every module without global memory access has ended. Modules with m_axi ports are left out because the simulator
    shows them ending with the kernel."""
    total = f["cycles"] or 0
    mem = {s["family"] for p in f["ports"] for s in p["stages"]}
    others = [r for r in f["rows"] if r["family"] not in mem]
    if not total or not others or not f["ports"]:
        return []
    end = max(r["end_max"] for r in others)
    tail = total - end
    if tail > LATE * total:
        return [{"title": "a tail after the last compute-like module", "evidence": f"the last module without a global-memory port ends at cycle {_f(end)}; the kernel ends at {_f(total)}",
                 "try": "the drain and store of the last tile: write results as they are produced, narrow what has to be written last, or hold less in the final tile",
                 "cycles_at_stake": tail}]
    return []


def compute_below_capacity(f):
    e = f["efficiency"]
    if not e or e["efficiency"] >= 0.9:
        return []
    return [{"title": "the arithmetic units are idle part of the time", "evidence": f"{e['efficiency'] * 100:.0f}% of {e['capacity_per_cycle']:,.0f} multiply-adds per cycle; "
                                                                                    f"the compute roofline is {_f(e['roofline_cycles'])} cycles against {_f(e['cycles'])}",
             "try": "see the stages and ports above; if none is slow, look for padding (tile sizes that do not divide the problem) and for the start-up before the first result",
             "cycles_at_stake": e["cycles"] - e["roofline_cycles"]}]


RULES = [lambda f: pace_groups(f)[0], latency_bound_ports, fifo_cost, stage_waits, burst_fail, initiation_interval, staggered_start, serial_calls, compute_tail, compute_below_capacity]


def run(facts: dict) -> list[dict]:
    out = []
    for rule in RULES:
        out += rule(facts)
    return sorted(out, key=lambda x: -(x.get("cycles_at_stake") or 0))
