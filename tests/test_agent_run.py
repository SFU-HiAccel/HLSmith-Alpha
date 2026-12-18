"""The agent runner must not return when the agent stops without REPORT.md."""
from pathlib import Path

from hlsmith.agent import run as R


def test_nudges_until_report(tmp_path, monkeypatch):
    calls = []

    def fake_run(cmd, cwd, env, stdout, stderr):
        calls.append(cmd)
        if len(calls) == 3:
            (Path(cwd) / "REPORT.md").write_text("done")
        class P: returncode = 0
        return P()

    monkeypatch.setattr(R.subprocess, "run", fake_run)
    monkeypatch.setenv("HLSMITH_AGENT", "claude-cli")
    assert R.run(tmp_path, hours=1.0) == 0
    assert len(calls) == 3
    assert "--resume" in calls[1] and R.NUDGE in calls[1] and "--session-id" in calls[0]


def test_gives_up_after_limit(tmp_path, monkeypatch):
    class P: returncode = 0
    monkeypatch.setattr(R.subprocess, "run", lambda *a, **k: P())
    monkeypatch.setenv("HLSMITH_AGENT", "claude-cli")
    monkeypatch.setattr(R, "MAX_NUDGES", 2)
    assert R.run(tmp_path, hours=1.0) == 2
