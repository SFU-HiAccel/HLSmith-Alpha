"""Rooflines derived from a header and a reference, the init-task helper, and the below-roofline check."""
import json
import shutil

import pytest

from hlsmith import taskinit
from hlsmith.config import REPO
from hlsmith.roofline import check_cycles, memory_roofline

B = REPO / "benches"


def _roofline(bench, header, top):
    return memory_roofline((B / bench / "baseline" / header).read_text(), top, (B / bench / "baseline" / "plain.cpp").read_text())


def test_stencil_roofline_is_one_pass_per_array():
    m = _roofline("soda_blur", "blur.h", "workload")
    assert (m["read_beats"], m["write_beats"]) == (32768, 32768)
    assert (m["memory_cycles_overlapped"], m["memory_cycles_shared_port"]) == (32768, 65536) and not m["partial"]


def test_matmul_accumulator_is_not_counted_as_read():
    m = _roofline("autosa_mm", "kernel.h", "autosa_mm")      # C is accumulated in the reference but pre-filled with garbage
    assert m["memory_cycles_overlapped"] == 131072 and m["memory_cycles_shared_port"] == 196608
    assert any("reads back C" in a for a in m["assumptions"])


def test_unsized_pointer_arguments_make_the_roofline_partial():
    m = memory_roofline("void top(const float *a, float b[4]);", "top")
    assert m["partial"] and m["read_bytes"] == 0 and "no static size" in m["derivation"]


def test_check_cycles_flags_a_measurement_below_the_memory_roofline():
    task = {"roofline": {"memory_cycles_overlapped": 32768, "derivation": "d"}}
    assert not check_cycles(task, 40000)
    assert "below the memory roofline" in check_cycles(task, 30000)[0]


def test_check_cycles_flags_a_measurement_below_the_compute_roofline():
    task = {"total_macs": 1000, "dsp_per_mac": 5}        # 1000 multiply-adds on 50 DSP: 1000 / (50 / 5) = 100 cycles
    assert not check_cycles(task, 100, dsp=50)
    assert "below the compute roofline" in check_cycles(task, 50, dsp=50)[0]
    assert not check_cycles(task, 50)                    # no DSP count known: no compute check


def _task_copy(tmp_path, bench="soda_blur"):
    d = tmp_path / bench
    shutil.copytree(B / bench, d)
    return d


def test_init_task_writes_roofline_and_keeps_a_hand_written_note(tmp_path):
    d = _task_copy(tmp_path)
    t = json.loads((d / "task.json").read_text())
    t["roofline_note"] = "written by the task author"
    t.pop("roofline_source", None)
    (d / "task.json").write_text(json.dumps(t))
    taskinit.main([str(d), "--write"])
    t = json.loads((d / "task.json").read_text())
    assert t["roofline_note"] == "written by the task author"          # not overwritten ...
    assert t["roofline"]["memory_cycles_overlapped"] == 32768           # ... but the derived numbers are stored
    taskinit.main([str(d), "--write", "--force"])
    t = json.loads((d / "task.json").read_text())
    assert t["roofline_note"].startswith("memory roofline: 32,768 cycles") and t["roofline_source"] == "init-task"


def test_workspace_brief_has_no_roofline_claim_when_none_is_stated(tmp_path, monkeypatch):
    from hlsmith.agent import workspace
    from hlsmith.config import Settings
    d = _task_copy(tmp_path)
    t = json.loads((d / "task.json").read_text())
    for k in ("roofline", "roofline_note", "roofline_source", "total_macs"):
        t.pop(k, None)
    (d / "task.json").write_text(json.dumps(t))
    monkeypatch.setenv("HLSMITH_SKILL_PACK", "none")
    ws = workspace.build(d, tmp_path / "ws", Settings.load(tmp_path / "none.env"))
    assert "no roofline is stated for this task" in (ws / "CLAUDE.md").read_text()


@pytest.mark.parametrize("bench", ["soda_blur", "soda_sobel2d", "soda_erosion", "autosa_mm", "autosa_lud"])
def test_shipped_tasks_carry_their_derived_roofline(bench):
    t = json.loads((B / bench / "task.json").read_text())
    assert t["roofline"]["memory_cycles_overlapped"] > 0 and t["roofline_note"].startswith("memory roofline:")


def test_check_cycles_flags_a_measurement_below_the_dependency_roofline():
    task = {"roofline_dependency": {"cycles": 592, "parts": {"load": 66, "chain": 460, "store": 66}, "derivation": "d"}}
    assert not check_cycles(task, 1656)
    w = check_cycles(task, 300)
    assert len(w) == 1 and "dependency roofline of 592" in w[0] and "load 66 + chain 460 + store 66" in w[0]


def test_lud_dependency_roofline_adds_up_and_bin_hls_roofline_prints_it(tmp_path, monkeypatch):
    import json, os, subprocess, sys
    from hlsmith.agent.workspace import build
    from hlsmith.config import Settings
    bench = B / "autosa_lud"
    dep = json.loads((bench / "task.json").read_text())["roofline_dependency"]
    assert dep["cycles"] == sum(dep["parts"].values()) == 592
    ws = build(bench, tmp_path / "w", Settings.load(tmp_path / "no.env"))
    r = subprocess.run([sys.executable, str(ws / "bin" / "hls"), "roofline"], cwd=ws, capture_output=True, text=True, env=dict(os.environ))
    assert "dependency roofline: 592 cycles (load 66 + chain 460 + store 66)" in r.stdout and "memory roofline: 72 cycles" in r.stdout
    assert "Dependency roofline: 592 cycles" in (ws / "CLAUDE.md").read_text()


def test_resource_warnings_flag_overflow_and_csynth_vivado_disagreement():
    from hlsmith.roofline import resource_warnings
    task = {"device": {"dsp": 9024, "lut": 1303680, "ff": 2607360, "bram_18k": 4032, "uram": 960}}
    syn = {"resources_source": "vivado", "resources": {"lut": 1842900, "ff": 1566601, "dsp": 6402, "bram": 5120, "uram": 0},
           "csynth": {"lut": 1191201, "ff": 1411432, "dsp": 6400, "bram": 1114, "uram": 0},
           "vivado": {"lut": 1842900, "ff": 1566601, "dsp": 6402, "bram": 5120, "uram": 0}}
    w = resource_warnings(task, syn)
    assert any("LUT 1,842,900" in x and "does not fit" in x for x in w)
    assert any("BRAM 5,120" in x and "does not fit" in x for x in w)
    assert any("5,120 BRAM but csynth estimated 1,114" in x and "bind_storage" in x for x in w)
    assert not any("DSP" in x for x in w)                                    # 6,402 against 6,400 is no disagreement
    ok = {"resources_source": "csynth", "resources": {"lut": 100, "bram": 10}, "csynth": {"lut": 100, "bram": 10}}
    assert resource_warnings(task, ok) == [] and resource_warnings(task, None) == []


def test_bandwidth_warnings_flag_a_port_that_needs_more_than_one_bank():
    from hlsmith.roofline import bandwidth_warnings
    task = {"clock_ns": 3.33, "roofline": {"bus_bits": 512}}
    stream = {"cycles": 1_000_000, "stalls": {"axi": {"gmem_A": {"read_beats": 990_000}, "gmem_B": {"read_beats": 990_000},
                                                      "gmem_C": {"write_beats": 65_536, "write_beats_per_cycle": 0.84}}}}
    w = bandwidth_warnings(task, stream)          # 0.99 x 64 B / 3.33 ns = 19 GB/s per input port; C writes 0.07 beats per cycle on average
    assert len(w) == 2 and "gmem_A reads 0.99 beats per cycle = 19.0 GB/s at 300 MHz" in w[0] and "65%" in w[0]
    ok = {"cycles": 1_000_000, "stalls": {"axi": {"gmem_A": {"read_beats": 495_400}}}}   # an AutoSA mm design: 9.5 GB/s
    assert bandwidth_warnings(task, ok) == []
    assert bandwidth_warnings(task, {"cycles": 5}) == [] and bandwidth_warnings(task, None) == []
    assert bandwidth_warnings({**task, "bank_gbps": 20.0}, stream) == []


def test_scalar_by_value_arguments_are_not_a_partial_result():
    m = memory_roofline("void top(double alpha, int n, const float a[64], float c[64]);", "top")
    assert not m["partial"] and len(m["arrays"]) == 2 and m["read_bytes"] == 256


def test_pointer_without_size_is_still_partial():
    assert memory_roofline("void top(const float *a, float c[64]);", "top")["partial"]


def test_prototype_is_taken_from_the_reference_when_the_header_has_none():
    ref = "#define N 32\nvoid helper(){ top(a, b); }\nvoid top(const float a[N], float b[N]) {\n  for (int i = 0; i < N; i++) b[i] = a[i];\n}\n"
    m = memory_roofline("// no prototype here\n", "top", ref)
    assert not m["partial"] and m["read_bytes"] == 128 and m["write_bytes"] == 128


def test_type_macros_and_macros_of_macros_are_resolved():
    h = "#define TYPE double\n#define R 8\n#define C 4\n#define N R*C\nvoid top(TYPE a[N], TYPE b[N]);\n"
    m = memory_roofline(h, "top", "void top(TYPE a[N], TYPE b[N]) { b[0] = a[0]; }")
    assert not m["partial"] and m["read_bytes"] == 32 * 8


def test_a_call_is_not_mistaken_for_the_prototype():
    import pytest
    with pytest.raises(ValueError):
        memory_roofline("void x(){ top(1, 2); }", "top")


def test_struct_arguments_are_sized_with_c_alignment():
    h = ("#define TYPE double\ntypedef struct { TYPE x, y, z; } vec_t;\ntypedef struct { int a; double b; } mix_t;\n"
         "void top(const vec_t p[10], mix_t q[4]);\n")
    m = memory_roofline(h, "top")
    sizes = {a["name"]: a["elem_bytes"] for a in m["arrays"]}
    assert not m["partial"] and sizes == {"p": 24, "q": 16}


def test_struct_with_a_pointer_member_stays_partial():
    assert memory_roofline("typedef struct { float *p; int n; } s_t;\nvoid top(s_t a[4]);", "top")["partial"]
