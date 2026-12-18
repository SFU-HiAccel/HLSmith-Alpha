"""HLSMITH_RTL_CHECK=cosim: the verdict logic of the real-cosimulation second option, with the Vitis call stubbed out."""
import json

from hlsmith.config import Settings
from hlsmith.flow import hls_eval
from hlsmith.rtlcheck import run as rtl


def _exp(tmp_path):
    ws = tmp_path / "ws"; d = ws / "exp" / "a1"; d.mkdir(parents=True)
    (ws / "task.json").write_text(json.dumps({"top": "k", "header": "k.h", "testbench": "tb.cpp", "part": "p", "clock_ns": 3.33}))
    for f in ("tb.cpp", "k.h"):
        (ws / f).write_text("x")
    (d / "kernel.cpp").write_text("y")
    return d


def _run(tmp_path, monkeypatch, log):
    monkeypatch.setenv("HLSMITH_RTL_CHECK", "cosim")
    monkeypatch.setattr(hls_eval, "run_cosim", lambda *a, **k: {"success": True, "log": log})
    return rtl.run_check(_exp(tmp_path), Settings.load(tmp_path / "none.env"))


def test_cosim_check_passes_on_post_check_pass(tmp_path, monkeypatch):
    s = _run(tmp_path, monkeypatch, "INFO: [COSIM 212-316] Starting C post checking ...\nPassed!\n")
    assert s["success"] and s["correct"] is True and s["testbench_verdict"] == "passed"


def test_cosim_check_fails_on_post_check_failure_even_if_vitis_says_pass(tmp_path, monkeypatch):
    s = _run(tmp_path, monkeypatch, "Passed!\nINFO: [COSIM 212-316] Starting C post checking ...\nFailed with 3 errors!\n")
    assert s["success"] and s["correct"] is False and "Failed with 3" in s["testbench_line"]


def test_verdict_follows_the_testbench_and_reports_rtl_c_differences_separately():
    ok, how = rtl.decide(True, True, False, 32768, 0)
    assert ok and "also equals the C kernel's" in how
    ok, how = rtl.decide(True, False, False, 32768, 22)       # differs only where the testbench does not look
    assert ok and "22 of 32,768 words" in how
    assert not rtl.decide(False, True, False, 32768, 0)[0]    # the testbench fails on the RTL output
    assert not rtl.decide(True, True, True, 32768, 0)[0]      # different amount of output, or access outside the buffers
    assert not rtl.decide(True, True, False, 0, 0)[0]         # nothing was compared
