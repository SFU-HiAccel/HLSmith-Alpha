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
    assert (ws / "kernel.cpp").read_bytes() == (ws / (task.get("seed") or task["reference"])).read_bytes()
    assert task["header"] == "kernel.h" and (ws / "kernel.h").is_file()
    assert not (ws / "task.json").read_text().count("provenance")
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
    assert (ws / "kernel.cpp").read_text() == (ws / "plain.cpp").read_text()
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


NAMES = re.compile(r"soda|autosa|sobel2d|erosion|\bblur\.h|blur_x|\.soda", re.I)


@pytest.mark.parametrize("bench", BENCHES, ids=lambda p: p.name)
def test_workspace_does_not_name_the_benchmark_or_its_generator(bench, tmp_path, monkeypatch):
    """The agent must not be told which known design to recall: no generator name, no benchmark name in a file name or a comment."""
    ws = build(_task_dir(bench, tmp_path), tmp_path / "ws", _settings(tmp_path, monkeypatch))
    stem = bench.name.split("_", 1)[1]
    for f in ws.rglob("*"):
        if f.is_file() and "knowledge" not in f.parts:
            assert not re.search(r"soda|autosa|sobel|blur|erosion|stencil", f.name + f.read_text(errors="ignore"), re.I), f.name
        if f.is_file():
            assert stem not in f.name or stem == "mm" or stem == "lud", f.name
    task = json.loads((ws / "task.json").read_text())
    assert task["header"] == "kernel.h" and not re.search(r"soda|autosa", task["top"], re.I)


def test_the_bench_folder_itself_is_not_changed(tmp_path, monkeypatch):
    bench = BENCHES[-1]
    before = {f.name: f.read_bytes() for f in (bench / "baseline").iterdir()}
    build(_task_dir(bench, tmp_path), tmp_path / "ws", _settings(tmp_path, monkeypatch))
    assert before == {f.name: f.read_bytes() for f in (bench / "baseline").iterdir()}


def test_an_unknown_generator_name_stops_the_build(tmp_path, monkeypatch):
    d = _task_dir(BENCHES[0], tmp_path)
    (d / "testbench.cpp").write_text((d / "testbench.cpp").read_text() + "\nstatic const char *from_tool = \"Soda\";\n")       # code, not a comment: comments are removed
    with pytest.raises(SystemExit):
        build(d, tmp_path / "ws", _settings(tmp_path, monkeypatch))


def test_an_existing_workspace_folder_is_refused_with_a_message(tmp_path, monkeypatch):
    """No traceback: say that the folder exists, and leave it as it is."""
    d = _task_dir(BENCHES[0], tmp_path)
    ws = tmp_path / "ws"
    ws.mkdir()
    (ws / "mine.txt").write_text("keep")
    with pytest.raises(SystemExit) as e:
        build(d, ws, _settings(tmp_path, monkeypatch))
    assert "already exists" in str(e.value)
    assert [f.name for f in ws.iterdir()] == ["mine.txt"]


@pytest.mark.parametrize("bench", BENCHES, ids=lambda p: p.name)
def test_audit_passes_on_every_shipped_bench_built_from_its_own_folder(bench, tmp_path, monkeypatch):
    """Built from benches/<name> itself, so the audit knows the benchmark words (blur, stencil, systolic, ...)."""
    ws = build(bench, tmp_path / "ws", _settings(tmp_path, monkeypatch))
    from hlsmith.agent.workspace import audit
    assert audit(ws, bench.name) == []


def test_audit_finds_a_giveaway_in_any_file_and_the_workspace_is_not_made(tmp_path, monkeypatch):
    d = tmp_path / "soda_blur"
    shutil.copytree(next(b for b in BENCHES if b.name == "soda_blur") / "baseline", d)
    shutil.copy(next(b for b in BENCHES if b.name == "soda_blur") / "task.json", d / "task.json")
    t = json.loads((d / "task.json").read_text())
    t["correct_note"] = "the testbench compares the stencil result"          # a giveaway in task.json, which also reaches CLAUDE.md
    (d / "task.json").write_text(json.dumps(t))
    with pytest.raises(SystemExit) as e:
        build(d, tmp_path / "ws", _settings(tmp_path, monkeypatch))
    assert "give the benchmark or its generator away" in str(e.value) and "CLAUDE.md" in str(e.value)
    assert not (tmp_path / "ws").exists()


def test_strip_comments_keeps_strings_and_code():
    from hlsmith.agent.workspace import strip_comments
    src = '/* head */\n#include <stdio.h>\n// note\nint main() { printf("a//b /* x */"); /* c */ return 0; // d\n}\n'
    out = strip_comments(src)
    assert '"a//b /* x */"' in out and "return 0;" in out and "note" not in out and "head" not in out and " d" not in out


@pytest.mark.parametrize("bench", BENCHES, ids=lambda p: p.name)
def test_source_files_in_the_workspace_have_no_comments(bench, tmp_path, monkeypatch):
    """plain.cpp, kernel.cpp, the header and the testbench carry no comment at all: they say nothing but the code."""
    from hlsmith.agent.workspace import strip_comments
    ws = build(bench, tmp_path / "ws", _settings(tmp_path, monkeypatch))
    for name in ("plain.cpp", "kernel.cpp", "kernel.h", "testbench.cpp"):
        text = (ws / name).read_text()
        assert strip_comments(text) == text.lstrip("\n"), name
    assert (ws / "kernel.cpp").read_text() == (ws / "plain.cpp").read_text()


def test_unknown_bench_names_the_shipped_ones(tmp_path):
    from hlsmith.agent.workspace import resolve_bench
    with pytest.raises(SystemExit) as e:
        resolve_bench("autosa_mm/mm")
    msg = str(e.value)
    assert "no such bench: 'autosa_mm/mm'" in msg and "soda_blur" in msg and "Did you mean 'autosa_mm'?" in msg
    with pytest.raises(SystemExit) as e:
        resolve_bench("zzz_nothing")
    assert "Did you mean" not in str(e.value)
    (tmp_path / "empty").mkdir()
    with pytest.raises(SystemExit) as e:
        resolve_bench(str(tmp_path / "empty"))
    assert "no task.json" in str(e.value)
    assert resolve_bench("soda_blur").name == "soda_blur"


def test_options_accept_equals_and_reject_unknown(capsys):
    from hlsmith.__main__ import _options
    assert _options(["w", "--hours=23"], ("--hours",)) == (["w"], {"hours": "23"})
    assert _options(["--hours", "23", "w", "--quiet"], ("--hours",), ("--quiet",)) == (["w"], {"hours": "23", "quiet": "1"})
    assert _options(["w", "--hour", "23"], ("--hours",)) is None
    assert "unknown option --hour" in capsys.readouterr().err
    assert _options(["w", "--hours"], ("--hours",)) is None
