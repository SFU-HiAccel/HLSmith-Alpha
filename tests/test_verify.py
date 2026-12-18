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


def _agent_ws(tmp_path, monkeypatch):
    s = Settings.load(tmp_path / "no.env")
    ws = build(BENCH, tmp_path / "agent", s)
    (ws / "kernel.cpp").write_text('#include "blur.h"\nvoid workload(){}\n')
    return s, ws


def test_uses_the_bench_testbench_not_the_workspace_one(tmp_path, monkeypatch):
    s, ws = _agent_ws(tmp_path, monkeypatch)
    (ws / "testbench.cpp").write_text('int main(){ puts("Passed!"); }\n')           # the agent's edit
    seen = []
    r = V.verify(BENCH, ws, s=s, runner=FakeRunner(GOOD, seen))
    original = (BENCH / "baseline" / "testbench.cpp").read_bytes()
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
    task = json.loads((BENCH / "task.json").read_text())
    assert V.local_includes('#include "blur.h"\n#include <hls_stream.h>\n', task) == []
    assert V.local_includes('#include "blur.h"\n#include "plain.cpp"\n', task) == ["plain.cpp"]
    assert V.local_includes('#include "hls_stream.h"\n#include "ap_int.h"\n', task) == []


def test_only_measurement_keys_of_task_json_count(tmp_path, monkeypatch):
    _, ws = _agent_ws(tmp_path, monkeypatch)
    t = json.loads((ws / "task.json").read_text())
    t["brief"] = "something else"
    t["budget"] = {"hours": 1}
    (ws / "task.json").write_text(json.dumps(t))
    assert V.changed_task_files(BENCH, ws) == []
    t["testbench"] = "other.cpp"
    (ws / "task.json").write_text(json.dumps(t))
    assert V.changed_task_files(BENCH, ws) == ["task.json (the measurement settings)"]


def test_refuses_an_existing_output_folder(tmp_path, monkeypatch):
    s, ws = _agent_ws(tmp_path, monkeypatch)
    (tmp_path / "agent_verify").mkdir()
    with pytest.raises(SystemExit):
        V.verify(BENCH, ws, s=s, runner=FakeRunner(GOOD, []))


def test_unmodified_workspace_reports_no_changed_files(tmp_path, monkeypatch):
    _, ws = _agent_ws(tmp_path, monkeypatch)
    assert V.changed_task_files(BENCH, ws) == []
