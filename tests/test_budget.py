"""Limits (submissions, hours): task.json, setting, option; the brief and bin/hls agree."""
import json
from pathlib import Path

import pytest

from hlsmith.agent.workspace import budget_text, build, set_budget
from hlsmith.config import Settings

BENCH = Path(__file__).resolve().parent.parent / "benches" / "soda_blur"   # has a budget of 24 h and no submission limit
NONE = Path(__file__).resolve().parent.parent / "benches" / "autosa_lud"   # has no budget


def _brief(ws):
    return (ws / "CLAUDE.md").read_text()


def _s(tmp_path, monkeypatch, **env):
    for k in ("HLSMITH_BUDGET_CHECKS", "HLSMITH_BUDGET_HOURS"):
        monkeypatch.delenv(k, raising=False)
    for k, v in env.items():
        monkeypatch.setenv(k, v)
    return Settings.load(tmp_path / "no.env")


def test_text():
    assert budget_text({}) == ""
    assert budget_text({"checks": 5}) == "Budget: at most 5 submissions in total (every job you start counts as one)."
    assert budget_text({"hours": 2.5}) == "Budget: 2.5 h of session time."


def test_task_json_default(tmp_path, monkeypatch):
    ws = build(BENCH, tmp_path / "w", _s(tmp_path, monkeypatch))
    assert "Budget: 24 h of session time." in _brief(ws) and "submissions in total" not in _brief(ws)
    assert "one job at a time" not in _brief(ws)


def test_options_override(tmp_path, monkeypatch):
    ws = build(BENCH, tmp_path / "w", _s(tmp_path, monkeypatch), checks="30", hours="6")
    assert "at most 30 submissions" in _brief(ws) and "6 h of session time" in _brief(ws)
    assert json.loads((ws / "task.json").read_text())["budget"] == {"checks": 30, "hours": 6.0}


def test_setting_override_and_none(tmp_path, monkeypatch):
    ws = build(BENCH, tmp_path / "w", _s(tmp_path, monkeypatch, HLSMITH_BUDGET_CHECKS="none", HLSMITH_BUDGET_HOURS="8"))
    t = json.loads((ws / "task.json").read_text())
    assert "checks" not in t["budget"] and t["budget"]["hours"] == 8.0
    assert "submissions in total" not in _brief(ws)


def test_add_limits_to_task_without_budget(tmp_path, monkeypatch):
    ws = build(NONE, tmp_path / "w", _s(tmp_path, monkeypatch))
    assert "Budget" not in _brief(ws)
    set_budget(ws, checks="10")
    assert "Budget: at most 10 submissions" in _brief(ws)
    set_budget(ws, checks="none")
    assert "Budget" not in _brief(ws) and "budget" not in json.loads((ws / "task.json").read_text())


def test_bad_number(tmp_path, monkeypatch):
    ws = build(BENCH, tmp_path / "w", _s(tmp_path, monkeypatch))
    with pytest.raises(SystemExit):
        set_budget(ws, hours="soon")


def test_bin_hls_submit_with_hours_only_budget(tmp_path, monkeypatch):
    """A budget with hours and no `checks` must not stop `bin/hls submit` (it once raised KeyError)."""
    import subprocess, sys
    ws = build(NONE, tmp_path / "w", _s(tmp_path, monkeypatch), hours="24")
    assert json.loads((ws / "task.json").read_text())["budget"] == {"hours": 24.0}
    env = dict(__import__("os").environ, HLSMITH_RUNNER="local", HLSMITH_ALLOW_FALLBACK="1")
    r = subprocess.run([sys.executable, str(ws / "bin" / "hls"), "submit", "synth", "--tag", "x"], cwd=ws, env=env, capture_output=True, text=True)
    assert "KeyError" not in r.stderr and "budget used up" not in (r.stdout + r.stderr)


def test_settings_override_file_in_the_workspace(tmp_path, monkeypatch):
    """`<workspace>/settings.override` beats the environment and is read at every load."""
    monkeypatch.setenv("HLSMITH_SYNTH_BACKEND", "vivado")
    ws = tmp_path / "w"; ws.mkdir()
    assert Settings.load(tmp_path / "no.env", workspace=ws).get("HLSMITH_SYNTH_BACKEND") == "vivado"
    (ws / "settings.override").write_text("# change on the fly\nHLSMITH_SYNTH_BACKEND=csynth\n")
    assert Settings.load(tmp_path / "no.env", workspace=ws).get("HLSMITH_SYNTH_BACKEND") == "csynth"
    assert Settings.load(tmp_path / "no.env").get("HLSMITH_SYNTH_BACKEND") == "vivado"      # other workspaces are not affected
    (ws / "settings.override").write_text("HLSMITH_SYNTH_BACKEND=nonsense\n")
    with pytest.raises(ValueError):
        Settings.load(tmp_path / "no.env", workspace=ws)
