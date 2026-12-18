import json
import re
import shutil
from pathlib import Path

import pytest

from hlsmith.agent.workspace import build
from hlsmith.config import Settings

BENCHES = sorted(p for p in (Path(__file__).resolve().parent.parent / "benches").iterdir() if p.is_dir())


def _task_dir(bench, tmp_path):
    """A bench keeps task.json next to baseline/; the builder accepts that layout directly (see the last test)."""
    d = tmp_path / "task"
    shutil.copytree(bench / "baseline", d)
    shutil.copy(bench / "task.json", d / "task.json")
    return d


def _settings(tmp_path, monkeypatch, **env):
    for k, v in env.items():
        monkeypatch.setenv(k, v)
    return Settings.load(tmp_path / "no.env")


@pytest.mark.parametrize("bench", BENCHES, ids=lambda p: p.name)
def test_workspace_for_every_bench(bench, tmp_path, monkeypatch):
    s = _settings(tmp_path, monkeypatch)
    ws = build(_task_dir(bench, tmp_path), tmp_path / "ws", s)
    task = json.loads((ws / "task.json").read_text())
    seed = bench / "baseline" / (task.get("seed") or task["reference"])
    assert (ws / "kernel.cpp").read_bytes() == seed.read_bytes()
    for name in ("CLAUDE.md", "AGENTS.md"):
        text = (ws / name).read_text()
        assert text.strip()
        assert not re.findall(r"\{\{\w+\}\}", text), name
    assert (ws / "CLAUDE.md").read_text() == (ws / "AGENTS.md").read_text()
    assert (ws / "bin" / "hls").is_file()
    assert (ws / "knowledge" / "skills.json").is_file()


def test_skill_pack_none(tmp_path, monkeypatch):
    s = _settings(tmp_path, monkeypatch, HLSMITH_SKILL_PACK="none")
    ws = build(_task_dir(BENCHES[0], tmp_path), tmp_path / "ws", s)
    assert not (ws / "knowledge").exists()
    assert "No skill pack" in (ws / "CLAUDE.md").read_text()


def test_custom_skill_pack(tmp_path, monkeypatch):
    pack = tmp_path / "mine.json"
    pack.write_text(json.dumps({"schema": "1.1", "skills": [{"id": "x", "pattern": "p", "strategy": "s"}]}))
    s = _settings(tmp_path, monkeypatch, HLSMITH_SKILL_PACK=str(pack))
    ws = build(_task_dir(BENCHES[0], tmp_path), tmp_path / "ws", s)
    got = json.loads((ws / "knowledge" / "skills.json").read_text())
    assert [k["id"] for k in got["skills"]] == ["x"]


def test_build_accepts_bench_folder_layout(tmp_path):
    """benches/<name>/ keeps task.json next to baseline/; the builder must take that folder as it is."""
    import os
    from pathlib import Path
    from hlsmith.agent import workspace
    from hlsmith.config import REPO, Settings
    bench = REPO / "benches" / "soda_blur"
    os.environ["HLSMITH_SKILL_PACK"] = "none"
    try:
        ws = workspace.build(bench, tmp_path / "ws", Settings.load())
    finally:
        os.environ.pop("HLSMITH_SKILL_PACK", None)
    assert (ws / "kernel.cpp").read_text() == (bench / "baseline" / "plain.cpp").read_text()
    assert (ws / "task.json").is_file() and (ws / "CLAUDE.md").is_file()


def test_workspace_bin_has_everything_bin_hls_imports(tmp_path):
    """`bin/hls diag` imports dfdiag from its own folder, so the builder must copy it next to `hls`."""
    import os
    from hlsmith.agent import workspace
    from hlsmith.config import REPO, Settings
    os.environ["HLSMITH_SKILL_PACK"] = "none"
    try:
        ws = workspace.build(REPO / "benches" / "soda_blur", tmp_path / "ws", Settings.load())
    finally:
        os.environ.pop("HLSMITH_SKILL_PACK", None)
    assert (ws / "bin" / "hls").is_file() and (ws / "bin" / "dfdiag.py").is_file()


def test_brief_asks_the_agent_to_account_for_the_gap_to_the_roofline(tmp_path, monkeypatch):
    import os
    from hlsmith.agent import workspace
    from hlsmith.config import REPO, Settings
    monkeypatch.setenv("HLSMITH_SKILL_PACK", "none")
    ws = workspace.build(REPO / "benches" / "soda_blur", tmp_path / "ws", Settings.load(tmp_path / "none.env"))
    brief = (ws / "CLAUDE.md").read_text()
    assert "find out where the" in brief and "remaining cycles go" in brief and "not at the roofline" in brief
