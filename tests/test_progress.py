"""`hlsmith run` prints one tagged line per event: the agent's edits and commands, and the result of every job."""
import io
import json

from hlsmith.agent.progress import Progress, describe


def _ws(tmp_path):
    (tmp_path / "exp" / "a1").mkdir(parents=True)
    return tmp_path


def _tool(name, **inp):
    return json.dumps({"type": "assistant", "message": {"content": [{"type": "tool_use", "name": name, "input": inp}]}}) + "\n"


def test_prints_edits_commands_and_job_results(tmp_path):
    ws, out = _ws(tmp_path), io.StringIO()
    pr = Progress(ws, out)
    with open(ws / "transcript.jsonl", "a") as t:
        t.write(_tool("Write", file_path=str(ws / "kernel.cpp")))
        t.write(_tool("Bash", command="bin/hls submit csim --tag a1"))
        t.write(_tool("Bash", command="bin/hls diag a1"))
        t.write(_tool("Bash", command="ls"))                                   # not shown
        t.write(json.dumps({"type": "assistant", "message": {"content": [{"type": "text", "text": "csim passes.\nmore"}]}}) + "\n")
    (ws / "exp" / "a1" / "csim.job").write_text("1")
    (ws / "exp" / "a1" / "csim_summary.json").write_text(json.dumps({"correct": True, "bench_line": "Passed!"}))
    (ws / "exp" / "a1" / "synth_summary.json").write_text(json.dumps(
        {"success": True, "resources": {"dsp": 64, "lut": 1000, "ff": 2000, "bram": 3, "uram": 0}, "resources_source": "vivado",
         "csynth": {"latency_cycles": 33000}}))
    (ws / "exp" / "a1" / "cycles_summary.json").write_text(json.dumps({"success": True, "cycles": 33043, "method": "lightningsim"}))
    (ws / "exp" / "a1" / "rtlcheck_summary.json").write_text(json.dumps({"correct": False, "mismatches": 5, "first_mismatch": "word 3"}))
    pr.poll()
    text = out.getvalue()
    for want in ("[agent] writing kernel.cpp", "[csim a1] starting C-Simulation", "[diagnosis] diagnosis",
                 "[csim a1] running C-Simulation (Vitis HLS)", "[csim a1] PASS (Passed!)", "DSP 64", "33,043 cycles (lightningsim)",
                 "[rtlcheck a1] FAIL: 5 mismatches, first: word 3"):
        assert want in text, want
    assert "csim passes" not in text and "more" not in text                    # the agent's own comments are not printed
    assert "ls" not in [l.split("] ", 1)[1] for l in text.splitlines()]
    before = out.getvalue()
    pr.poll()
    assert out.getvalue() == before                                           # nothing is printed twice


def test_earlier_results_in_the_workspace_are_not_repeated(tmp_path):
    ws, out = _ws(tmp_path), io.StringIO()
    (ws / "exp" / "a1" / "csim_summary.json").write_text(json.dumps({"correct": True}))
    pr = Progress(ws, out).start()
    pr.stop()
    assert out.getvalue() == ""


def test_a_half_written_summary_is_tried_again(tmp_path):
    ws, out = _ws(tmp_path), io.StringIO()
    pr = Progress(ws, out)
    f = ws / "exp" / "a1" / "cycles_summary.json"
    f.write_text('{"cycles": 12')
    pr.poll()
    assert out.getvalue() == ""
    f.write_text(json.dumps({"success": True, "cycles": 12, "method": "cosim"}))
    pr.poll()
    assert "12 cycles (cosim)" in out.getvalue()


def test_failed_jobs_say_why():
    assert describe("csim", {"correct": False, "error": "mismatch at 3"}).startswith("FAIL: mismatch at 3")
    assert describe("synth", {"success": False, "error": "no top"}).startswith("FAILED: no top")
    assert describe("cycles", {"failed": "deadlock"}).startswith("FAILED: deadlock")


def test_the_job_line_names_the_tool_the_settings_chose(tmp_path, monkeypatch):
    from hlsmith.agent.progress import what
    assert "LightningSim" in what("cycles", {"cycles": "lightningsim"}) and "Co-Simulation" in what("cycles", {"cycles": "cosim"})
    assert "Verilator" in what("rtlcheck", {"rtlcheck": "verilator"}) and "Co-Simulation" in what("rtlcheck", {"rtlcheck": "cosim"})
    assert "Vivado" in what("synth", {"synth": "vivado"}) and "Vivado" not in what("synth", {"synth": "csynth"})
    monkeypatch.setenv("HLSMITH_CYCLES_BACKEND", "cosim")
    ws, out = _ws(tmp_path), io.StringIO()
    (ws / "exp" / "a1" / "cycles.job").write_text("1")
    Progress(ws, out).poll()
    assert "Co-Simulation (real Vitis C/RTL" in out.getvalue() and "LightningSim" not in out.getvalue()


def test_stop_line_counts_tool_calls_and_says_whether_the_report_exists(tmp_path):
    ws, out = _ws(tmp_path), io.StringIO()
    pr = Progress(ws, out)
    with open(ws / "transcript.jsonl", "a") as t:
        t.write(_tool("Write", file_path=str(ws / "kernel.cpp")))
        t.write(_tool("Bash", command="bin/hls submit csim --tag a1"))
        t.write(json.dumps({"type": "result", "num_turns": 23}) + "\n")
    pr.poll()
    assert "stopped without REPORT.md (2 tool calls" in out.getvalue() and "23 tool" not in out.getvalue()      # the turn count of the CLI is not shown (times may contain "23")
    (ws / "REPORT.md").write_text("x")
    with open(ws / "transcript.jsonl", "a") as t:
        t.write(json.dumps({"type": "result", "num_turns": 30}) + "\n")
    pr.poll()
    assert "stopped with REPORT.md written (2 tool calls" in out.getvalue()


def test_bin_hls_commands_are_said_in_words():
    from hlsmith.agent.progress import command_words as w
    ls, co = {"cycles": "lightningsim"}, {"cycles": "cosim"}
    assert w("bin/hls submit csim --tag a2", ls) == ("csim a2", "starting C-Simulation")
    assert w("bin/hls submit synth --tag a2", ls) == ("synth a2", "starting RTL Synthesis")
    assert w("bin/hls submit rtlcheck --tag a2", ls) == ("rtlcheck a2", "starting RTL Functional Simulation")
    assert w("bin/hls submit cycles --tag a2", ls)[1] == "starting Fast RTL Cycle Simulation"
    assert w("bin/hls submit cycles --tag a2", co)[1] == "starting Co-Simulation"
    assert w("bin/hls wait 7 --max 540", ls) == ("agent", "waiting for the job")
    assert w("bin/hls result a2", ls) == ("agent", "checking the result")
    assert w("bin/hls result a2; bin/hls diag a2", ls) == ("diagnosis", "checking the result and diagnosis")
    assert w("ls exp", ls) is None
