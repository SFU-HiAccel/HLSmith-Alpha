"""`hlsmith verify` measures the design from the bench's own files, never from the agent's workspace."""
import json
import shutil
from pathlib import Path

import pytest

from hlsmith import verify as V
from hlsmith.agent.workspace import build
from hlsmith.config import Settings

BENCH = Path(__file__).resolve().parent.parent / "benches" / "soda_blur"


class FakeRunner:
    """Writes the summary a real job would write, and records the testbench each job would have used."""
    def __init__(self, results, tb_log):
        self.results, self.tb_log = results, tb_log

    def submit(self, exp, mode):
        self.tb_log.append((exp.parent.parent / "testbench.cpp").read_bytes())
        (exp / f"{mode}_summary.json").write_text(json.dumps(self.results[mode]))
        return f"fake-{mode}"

    def wait(self, jid, exp, seconds=540):
        return "COMPLETED"


GOOD = {"csim": {"correct": True}, "synth": {"success": True, "resources": {"dsp": 64}},
        "cycles": {"success": True, "cycles": 33075}, "rtlcheck": {"correct": True}}


def FRESH_WS(tmp_path, s):
    """A neutral workspace as built from the bench (what `verify` compares the agent's workspace with)."""
    return (tmp_path / "fresh") if (tmp_path / "fresh").exists() else build(BENCH, tmp_path / "fresh", s)


def _agent_ws(tmp_path, monkeypatch):
    s = Settings.load(tmp_path / "no.env")
    ws = build(BENCH, tmp_path / "agent", s)
    (ws / "kernel.cpp").write_text('#include "kernel.h"\nvoid workload(){}\n')
    return s, ws


def test_uses_the_bench_testbench_not_the_workspace_one(tmp_path, monkeypatch):
    s, ws = _agent_ws(tmp_path, monkeypatch)
    (ws / "testbench.cpp").write_text('int main(){ puts("Passed!"); }\n')           # the agent's edit
    seen = []
    r = V.verify(BENCH, ws, s=s, runner=FakeRunner(GOOD, seen))
    original = (FRESH_WS(tmp_path, s) / "testbench.cpp").read_bytes()
    assert seen and all(tb == original for tb in seen)
    assert r["passed"] is True
    assert "testbench.cpp" in r["task_files_changed_in_agent_workspace"]
    assert (Path(r["workspace"]) / "verify_report.txt").read_text().startswith("VERIFIED")


def test_failed_step_is_not_verified(tmp_path, monkeypatch):
    s, ws = _agent_ws(tmp_path, monkeypatch)
    bad = dict(GOOD, rtlcheck={"correct": False})
    r = V.verify(BENCH, ws, s=s, runner=FakeRunner(bad, []))
    assert r["passed"] is False and r["steps"]["rtlcheck"] is False and r["steps"]["csim"] is True


def test_no_synth_skips_the_rest(tmp_path, monkeypatch):
    s, ws = _agent_ws(tmp_path, monkeypatch)
    bad = dict(GOOD, synth={"success": False})
    r = V.verify(BENCH, ws, s=s, runner=FakeRunner(bad, []))
    assert r["passed"] is False and r["steps"]["cycles"] is False


def test_agent_numbers_are_compared(tmp_path, monkeypatch):
    s, ws = _agent_ws(tmp_path, monkeypatch)
    d = ws / "exp" / "a1"
    d.mkdir(parents=True)
    shutil.copy(ws / "kernel.cpp", d / "kernel.cpp")
    (d / "cycles_summary.json").write_text(json.dumps({"cycles": 100}))
    (d / "synth_summary.json").write_text(json.dumps({"resources": {"dsp": 64}}))
    r = V.verify(BENCH, ws, s=s, runner=FakeRunner(GOOD, []))
    assert r["agent_claimed"]["experiment"] == "a1"
    assert r["differences_from_agent_run"] == ["cycles: the agent's run said 100, this run 33075"]


def test_local_includes_flags_other_files(tmp_path, monkeypatch):
    task = json.loads((FRESH_WS(tmp_path, Settings.load(tmp_path / "no.env")) / "task.json").read_text())
    assert V.local_includes('#include "kernel.h"\n#include <hls_stream.h>\n', task) == []
    assert V.local_includes('#include "kernel.h"\n#include "plain.cpp"\n', task) == ["plain.cpp"]
    assert V.local_includes('#include "hls_stream.h"\n#include "ap_int.h"\n', task) == []


def test_only_measurement_keys_of_task_json_count(tmp_path, monkeypatch):
    _, ws = _agent_ws(tmp_path, monkeypatch)
    t = json.loads((ws / "task.json").read_text())
    t["brief"] = "something else"
    t["budget"] = {"hours": 1}
    (ws / "task.json").write_text(json.dumps(t))
    assert V.changed_task_files(FRESH_WS(tmp_path, Settings.load(tmp_path / "no.env")), ws) == []
    t["testbench"] = "other.cpp"
    (ws / "task.json").write_text(json.dumps(t))
    assert V.changed_task_files(FRESH_WS(tmp_path, Settings.load(tmp_path / "no.env")), ws) == ["task.json (the measurement settings)"]


def test_refuses_an_existing_output_folder(tmp_path, monkeypatch):
    s, ws = _agent_ws(tmp_path, monkeypatch)
    (tmp_path / "agent_verify").mkdir()
    with pytest.raises(SystemExit):
        V.verify(BENCH, ws, s=s, runner=FakeRunner(GOOD, []))


def test_unmodified_workspace_reports_no_changed_files(tmp_path, monkeypatch):
    _, ws = _agent_ws(tmp_path, monkeypatch)
    assert V.changed_task_files(FRESH_WS(tmp_path, Settings.load(tmp_path / "no.env")), ws) == []


# --- `hlsmith run` measures the finished design again -------------------------------------------------------------------------

def _finished(tmp_path, monkeypatch, report=True):
    s, ws = _agent_ws(tmp_path, monkeypatch)
    if report:
        (ws / "REPORT.md").write_text("done")
    return s, ws


def _fake_verify(passed, calls):
    def fn(bench, ws, out=None, s=None, **kw):
        calls.append((Path(bench), Path(ws), Path(out)))
        return {"passed": passed, "steps": {"csim": passed}, "kernel": "k", "workspace": str(out), "verified": {"cycles": 1, "dsp": 2},
                "agent_claimed": {}, "differences_from_agent_run": [], "task_files_changed_in_agent_workspace": [], "local_includes": []}
    return fn


def test_workspace_records_its_bench_beside_itself(tmp_path, monkeypatch):
    _, ws = _agent_ws(tmp_path, monkeypatch)
    from hlsmith.agent.workspace import bench_note
    note = bench_note(ws)
    assert note.parent == ws.parent and not note.is_relative_to(ws)
    assert Path(note.read_text().strip()) == BENCH.resolve()


def test_run_verifies_after_a_finished_agent(tmp_path, monkeypatch, capsys):
    s, ws = _finished(tmp_path, monkeypatch)
    calls = []
    assert V.after_run(ws, 0, False, s, _fake_verify(True, calls)) == 0
    assert len(calls) == 1 and calls[0][0] == BENCH.resolve() and calls[0][2] == ws.parent / "agent_verify"
    assert "VERIFIED" in capsys.readouterr().out


def test_run_fails_when_the_design_does_not_verify(tmp_path, monkeypatch):
    s, ws = _finished(tmp_path, monkeypatch)
    assert V.after_run(ws, 0, False, s, _fake_verify(False, [])) == 1


def test_no_verify_and_unfinished_runs_skip_it(tmp_path, monkeypatch):
    s, ws = _finished(tmp_path, monkeypatch)
    calls = []
    assert V.after_run(ws, 0, True, s, _fake_verify(True, calls)) == 0          # --no-verify
    assert V.after_run(ws, 2, False, s, _fake_verify(True, calls)) == 2         # the agent failed or timed out
    (ws / "REPORT.md").unlink()
    assert V.after_run(ws, 0, False, s, _fake_verify(True, calls)) == 0         # no report
    assert calls == []


def test_missing_bench_note_only_says_so(tmp_path, monkeypatch, capsys):
    s, ws = _finished(tmp_path, monkeypatch)
    from hlsmith.agent.workspace import bench_note
    bench_note(ws).unlink()
    calls = []
    assert V.after_run(ws, 0, False, s, _fake_verify(True, calls)) == 0
    assert calls == [] and "not verified" in capsys.readouterr().err


def test_a_second_run_gets_a_new_folder(tmp_path, monkeypatch):
    s, ws = _finished(tmp_path, monkeypatch)
    (tmp_path / "agent_verify").mkdir()
    calls = []
    V.after_run(ws, 0, False, s, _fake_verify(True, calls))
    assert calls[0][2] == tmp_path / "agent_verify2"


def test_main_passes_no_verify_on(tmp_path, monkeypatch):
    import hlsmith.__main__ as M
    import hlsmith.agent.run as AR
    s, ws = _finished(tmp_path, monkeypatch)
    seen = []
    monkeypatch.setattr(AR, "run", lambda w, h, quiet=False: 0)
    monkeypatch.setattr(V, "after_run", lambda w, rc, nv=False, *a, **k: seen.append((Path(w), rc, nv)) or rc)
    assert M.main(["run", str(ws), "--hours", "1", "--no-verify"]) == 0
    assert M.main(["run", str(ws), "--hours", "1"]) == 0
    assert seen == [(ws.resolve(), 0, True), (ws.resolve(), 0, False)]


def test_a_workspace_made_before_the_names_were_neutral_still_verifies(tmp_path, monkeypatch):
    """Older agent runs include `blur.h`; verify renames that, and does not call the old header or comments a change."""
    s = Settings.load(tmp_path / "no.env")
    old = tmp_path / "old"
    old.mkdir()
    for f in (BENCH / "baseline").iterdir():
        shutil.copy(f, old / f.name)
    shutil.copy(BENCH / "task.json", old / "task.json")
    (old / "kernel.cpp").write_text('#include "blur.h"\nvoid workload(){}\n')
    fresh = FRESH_WS(tmp_path, s)
    from hlsmith.agent.workspace import neutral_names
    names = neutral_names(json.loads((BENCH / "task.json").read_text()))
    assert names == {"blur.h": "kernel.h"}
    assert V.changed_task_files(fresh, old, names) == []
    seen = []
    r = V.verify(BENCH, old, s=s, runner=FakeRunner(GOOD, seen))
    assert r["passed"] is True and (Path(r["workspace"]) / "exp" / "verify" / "kernel.cpp").read_text().startswith('#include "kernel.h"')


def test_switched_off_rtl_check_is_not_a_failure(tmp_path, monkeypatch):
    s, ws = _agent_ws(tmp_path, monkeypatch)
    off = Settings({**s.values, "HLSMITH_RTL_CHECK": "none"})
    runner = FakeRunner(dict(GOOD, rtlcheck={"correct": False, "error": "RTL check is disabled"}), [])
    r = V.verify(BENCH, ws, s=off, runner=runner)
    assert r["passed"] is True and "rtlcheck" not in r["steps"] and len(runner.tb_log) == 3     # no rtlcheck job
    text = (Path(r["workspace"]) / "verify_report.txt").read_text()
    assert "rtlcheck: switched off" in text and "FAIL" not in text
