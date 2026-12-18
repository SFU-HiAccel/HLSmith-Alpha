"""A small tool-using agent loop for any model reachable with an API key (through LiteLLM).

Tools: read_file, write_file, edit_file (exact string replace), list_files, and run_hls (only `bin/hls ...`).
Every path stays inside the workspace, and only the files of `access.WRITABLE` can be written. The conversation is written to `transcript.jsonl`.
"""
from __future__ import annotations

import json
import os
import shlex
import subprocess
import time
from pathlib import Path

from ..config import Settings
from . import access

TOOLS = [
    {"type": "function", "function": {"name": "read_file", "description": "Read a text file in the workspace.",
     "parameters": {"type": "object", "properties": {"path": {"type": "string"}}, "required": ["path"]}}},
    {"type": "function", "function": {"name": "write_file", "description": "Create or overwrite a file in the workspace.",
     "parameters": {"type": "object", "properties": {"path": {"type": "string"}, "content": {"type": "string"}}, "required": ["path", "content"]}}},
    {"type": "function", "function": {"name": "edit_file", "description": "Replace one exact occurrence of old with new in a file.",
     "parameters": {"type": "object", "properties": {"path": {"type": "string"}, "old": {"type": "string"}, "new": {"type": "string"}}, "required": ["path", "old", "new"]}}},
    {"type": "function", "function": {"name": "list_files", "description": "List files under a workspace directory.",
     "parameters": {"type": "object", "properties": {"path": {"type": "string"}}, "required": []}}},
    {"type": "function", "function": {"name": "run_hls", "description": "Run `bin/hls` with the given arguments, e.g. 'submit csim --tag t1'.",
     "parameters": {"type": "object", "properties": {"args": {"type": "string"}}, "required": ["args"]}}},
]


def _inside(ws: Path, p: str) -> Path:
    q = (ws / p).resolve()
    if ws not in q.parents and q != ws:
        raise ValueError("path outside the workspace")
    return q


def _call(ws: Path, name: str, a: dict) -> str:
    try:
        if name == "read_file":
            return _inside(ws, a["path"]).read_text(errors="replace")[:200000]
        if name in ("write_file", "edit_file") and not access.can_write(ws, a["path"]):
            return "error: you may change only " + ", ".join(access.WRITABLE)
        if name == "write_file":
            q = _inside(ws, a["path"]); q.parent.mkdir(parents=True, exist_ok=True); q.write_text(a["content"]); return "written"
        if name == "edit_file":
            q = _inside(ws, a["path"]); t = q.read_text()
            if t.count(a["old"]) != 1:
                return f"error: old text occurs {t.count(a['old'])} times, need exactly 1"
            q.write_text(t.replace(a["old"], a["new"])); return "edited"
        if name == "list_files":
            base = _inside(ws, a.get("path") or ".")
            return "\n".join(sorted(str(p.relative_to(ws)) for p in base.rglob("*") if p.is_file() and "_work" not in str(p.relative_to(ws))))[:20000]
        if name == "run_hls":
            r = subprocess.run(["python3", "bin/hls"] + shlex.split(a["args"]), cwd=ws, capture_output=True, text=True, timeout=700)
            return (r.stdout + r.stderr)[-20000:]
    except Exception as e:      # tool errors go back to the model
        return f"error: {e}"
    return "error: unknown tool"


from .run import NUDGE


def run_api_agent(ws: Path, hours: float, s: Settings) -> int:
    try:
        import litellm
    except ImportError:
        raise SystemExit("HLSMITH_AGENT=api needs LiteLLM: pip install litellm")
    model = s.get("HLSMITH_MODEL") or raise_("set HLSMITH_MODEL")
    key_env = s.get("HLSMITH_API_KEY_ENV")
    kw = {"api_key": os.environ[key_env]} if os.environ.get(key_env) else {}
    if s.get("HLSMITH_API_BASE_URL"):
        kw["api_base"] = s.get("HLSMITH_API_BASE_URL")
    msgs = [{"role": "system", "content": (ws / "AGENTS.md").read_text()},
            {"role": "user", "content": "Do the task described above. Work autonomously until you are done, then write REPORT.md. No person is available to answer questions: decide yourself."}]
    t_end = time.time() + hours * 3600
    nudges = 0
    with open(ws / "transcript.jsonl", "a") as tr:
        while time.time() < t_end:
            resp = litellm.completion(model=model, messages=msgs, tools=TOOLS, **kw)
            m = resp.choices[0].message
            msgs.append(m.model_dump(exclude_none=True))
            tr.write(json.dumps(msgs[-1]) + "\n"); tr.flush()
            if not m.tool_calls:
                if (ws / "REPORT.md").exists():
                    return 0
                nudges += 1                                 # stopped without a report: tell it to go on
                if nudges > 30:
                    return 2
                msgs.append({"role": "user", "content": NUDGE})
                tr.write(json.dumps(msgs[-1]) + "\n"); tr.flush()
                continue
            for c in m.tool_calls:
                try:
                    args = json.loads(c.function.arguments or "{}")
                    if not isinstance(args, dict):
                        raise ValueError("arguments must be a JSON object")
                    out = _call(ws, c.function.name, args)
                except ValueError as e:                     # bad arguments go back to the model, like any tool error
                    out = f"error: invalid arguments: {e}"
                msgs.append({"role": "tool", "tool_call_id": c.id, "content": out})
                tr.write(json.dumps(msgs[-1]) + "\n"); tr.flush()
    return 2


def raise_(msg):
    raise SystemExit(msg)
