"""The `cosim` cycles backend reads the cycle count that `hls_eval.run_cosim` returns."""
import json

import pytest

from hlsmith import jobs
from hlsmith.flow import hls_eval


def _exp(tmp_path):
    ws = tmp_path / "ws"
    exp = ws / "exp" / "a1"
    exp.mkdir(parents=True)
    (ws / "task.json").write_text(json.dumps({"top": "workload", "part": "p", "clock_ns": 3.33, "header": "kernel.h",
                                              "testbench": "testbench.cpp"}))
    (ws / "settings.override").write_text("HLSMITH_CYCLES_BACKEND=cosim\n")
    for f in (ws / "kernel.h", ws / "testbench.cpp", exp / "kernel.cpp"):
        f.write_text("")
    return exp


def _run(tmp_path, monkeypatch, result):
    monkeypatch.setattr(jobs.hls_eval, "run_cosim", lambda *a, **k: result)
    exp = _exp(tmp_path)
    jobs.main([str(exp), "cycles"])
    return json.loads((exp / "cycles_summary.json").read_text())


def test_one_call_is_reported_not_the_testbench_total(tmp_path, monkeypatch):
    s = _run(tmp_path, monkeypatch, {"success": True, "passed": True, "error": "", "kernel_latency_cycles": 199,
                                     "kernel_runtime_cycles": 400})       # the testbench calls the kernel twice
    assert s["cycles"] == 199


@pytest.mark.parametrize("name", ["lat.rpt", "workload.result.lat.rb"])
def test_latency_report_has_one_call_and_total(tmp_path, name):
    d = tmp_path / "hls_proj" / "sol1" / "sim"
    d.mkdir(parents=True)
    (d / name).write_text('$MAX_LATENCY = "199"\n$MIN_LATENCY = "199"\n$TOTAL_EXECUTE_TIME = "400"\n')
    assert hls_eval._parse_lat_rpt_cycles(str(tmp_path)) == 400
    assert hls_eval._parse_lat_rpt_cycles(str(tmp_path), key="MAX_LATENCY") == 199


def test_cosim_cycles_are_read(tmp_path, monkeypatch):
    s = _run(tmp_path, monkeypatch, {"success": True, "passed": True, "error": "", "kernel_runtime_cycles": 199})
    assert (s["success"], s["cycles"], s["method"]) == (True, 199, "cosim")


@pytest.mark.parametrize("result", [
    {"success": False, "passed": False, "error": "Cosim failed", "kernel_runtime_cycles": 199},   # wrong result: no cycles
    {"success": True, "passed": True, "error": "", "kernel_runtime_cycles": None},
])
def test_cosim_without_a_good_count_fails(tmp_path, monkeypatch, result):
    s = _run(tmp_path, monkeypatch, result)
    assert s["success"] is False and "cycles" not in s and s["error"].startswith("cosim gave no latency")
