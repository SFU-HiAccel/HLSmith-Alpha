"""The agent may change its design and notes only; the task's files are read-only to it."""
from pathlib import Path

import pytest

from hlsmith.agent import access
from hlsmith.agent import api_agent


@pytest.mark.parametrize("path", ["kernel.cpp", "kernel_v1_backup.cpp", "REPORT.md", "notes/a.md", "notes/x/y.md"])
def test_writable(tmp_path, path):
    assert access.can_write(tmp_path, path)


@pytest.mark.parametrize("path", ["testbench.cpp", "task.json", "bin/hls", "blur.h", "plain.cpp", "CLAUDE.md", "env.json", "exp/a1/kernel.cpp",
                                  "../kernel.cpp", "notes", "notes/../task.json", "kernel.cpp/../task.json", "sub/kernel.cpp"])
def test_not_writable(tmp_path, path):
    assert not access.can_write(tmp_path, path)


def test_absolute_paths(tmp_path):
    assert access.can_write(tmp_path, tmp_path / "kernel.cpp")
    assert not access.can_write(tmp_path, tmp_path / "bin" / "hls")
    assert not access.can_write(tmp_path, "/etc/passwd")


def test_a_link_cannot_lead_out(tmp_path):
    (tmp_path / "task.json").write_text("{}")
    (tmp_path / "notes").mkdir()
    (tmp_path / "notes" / "t").symlink_to(tmp_path / "task.json")
    assert not access.can_write(tmp_path, "notes/t")


def test_api_agent_refuses_writes_to_task_files(tmp_path):
    (tmp_path / "testbench.cpp").write_text("orig")
    (tmp_path / "kernel.cpp").write_text("old")
    assert api_agent._call(tmp_path, "write_file", {"path": "testbench.cpp", "content": "NEW"}).startswith("error")
    assert api_agent._call(tmp_path, "edit_file", {"path": "testbench.cpp", "old": "orig", "new": "NEW"}).startswith("error")
    assert (tmp_path / "testbench.cpp").read_text() == "orig"
    assert api_agent._call(tmp_path, "write_file", {"path": "kernel.cpp", "content": "NEW"}) == "written"
    assert api_agent._call(tmp_path, "write_file", {"path": "notes/a.md", "content": "n"}) == "written"
    assert (tmp_path / "kernel.cpp").read_text() == "NEW"


def test_claude_rules_cover_both_tools():
    rules = access.claude_rules()
    assert "Write(kernel.cpp)" in rules and "Edit(notes/**)" in rules
    assert not any("testbench" in r or "bin" in r for r in rules)
