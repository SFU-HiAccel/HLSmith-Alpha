"""Which files of its workspace the agent may change.

The measurements read the testbench, the header, `task.json` and the tools from the workspace, so an agent that could edit
them could change what a measurement says. The agent may change only its design and its notes; everything else in the
workspace is the task's and is read-only to it. The final numbers come from `python -m hlsmith verify` (hlsmith/verify.py),
which measures `kernel.cpp` against the original task files.
"""
from __future__ import annotations

import fnmatch
from pathlib import Path

# Paths relative to the workspace. A `/**` entry covers a folder.
WRITABLE = ("kernel.cpp", "kernel_*.cpp", "REPORT.md", "notes/**")


def relative(ws: Path, path: str | Path) -> str | None:
    """`path` as a workspace-relative string with `..` and links resolved, or None if it lies outside the workspace."""
    ws = Path(ws).resolve()
    p = Path(path)
    q = (p if p.is_absolute() else ws / p).resolve()
    try:
        return q.relative_to(ws).as_posix()
    except ValueError:
        return None


def can_write(ws: Path, path: str | Path) -> bool:
    rel = relative(ws, path)
    if rel is None:
        return False
    for pat in WRITABLE:
        if pat.endswith("/**"):
            if rel.startswith(pat[:-2]) and len(rel) > len(pat) - 2:
                return True
        elif fnmatch.fnmatchcase(rel, pat) and "/" not in rel:
            return True
    return False


def claude_rules() -> list[str]:
    """Permission rules for Claude Code: Write and Edit only on the writable paths."""
    rules = []
    for tool in ("Write", "Edit"):
        rules += [f"{tool}({pat})" for pat in WRITABLE]
    return rules
