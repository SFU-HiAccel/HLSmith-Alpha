"""Run the agent on a prepared workspace: `python -m hlsmith.agent.run <workspace> [--hours 10]`.

The agent is chosen with HLSMITH_AGENT:
  claude-cli  Claude Code, headless (`claude -p`), with Read/Write/Edit/Glob/Grep and `bin/hls` only.
  codex-cli   OpenAI Codex CLI, headless (`codex exec`), sandboxed to the workspace.
  api         any model reachable with an API key, through LiteLLM, using the same small tool set.
All three read the same brief (CLAUDE.md / AGENTS.md). `bin/hls` is the only command meant to start anything (the api agent can run nothing else); read-only shell commands such as cat and ls also run with claude-cli.
"""
from __future__ import annotations

import os
import shlex
import subprocess
import sys
import time
import uuid
from pathlib import Path

from ..config import Settings
from . import access

PROMPT = ("Do the task described in CLAUDE.md. Work autonomously until you are done. Edit kernel.cpp with the Write or Edit tool "
          "and measure it with `bin/hls` (run `bin/hls submit csim --tag a1` first). Do not stop before you have run csim, synth and cycles "
          "on your best kernel, accounted for any gap between its cycle count and the roofline, and written REPORT.md. "
          "No person is available to answer questions: never ask for direction, decide yourself. A synthesis of a large design can take hours; "
          "keep calling `bin/hls wait` on it (and, if you want, try a lighter variant under another tag in the meantime).")

NUDGE = ("REPORT.md does not exist yet, so the task is not finished, and nobody is available to answer questions. "
         "Decide yourself and continue: run `bin/hls list` to see the state of your experiments, keep waiting on running jobs with `bin/hls wait`, "
         "start the next experiment if the current one is too slow, then finish with the measurements and REPORT.md as described in CLAUDE.md.")
MAX_NUDGES = 30


def _env(s: Settings) -> dict:
    env = dict(os.environ)
    if s.get("HLSMITH_AGENT_ENDPOINT_CMD"):             # optional user-provided proxy/shim; the command prints its URL
        url = subprocess.run(s.get("HLSMITH_AGENT_ENDPOINT_CMD"), shell=True, capture_output=True, text=True).stdout.strip()
        if url:
            env["ANTHROPIC_BASE_URL" if s.get("HLSMITH_AGENT") == "claude-cli" else "OPENAI_BASE_URL"] = url
    return env


SESSION_ID = str(uuid.uuid4())


def claude_cli(ws: Path, hours: float, s: Settings) -> list[str]:
    allow = ",".join(["Read", "Glob", "Grep", "Bash(bin/hls:*)", "Bash(./bin/hls:*)"] + access.claude_rules())   # writes: only access.WRITABLE
    cmd = ["claude", "-p", PROMPT, "--output-format", "stream-json", "--verbose", "--session-id", SESSION_ID,
           "--tools", "Read,Write,Edit,Glob,Grep,Bash", "--allowedTools", allow, "--permission-mode", "dontAsk"]
    if s.get("HLSMITH_MODEL"):
        cmd += ["--model", s.get("HLSMITH_MODEL")]
    return cmd


def codex_cli(ws: Path, hours: float, s: Settings) -> list[str]:
    cmd = ["codex", "exec", "--json", "--sandbox", "workspace-write", "--skip-git-repo-check", PROMPT]
    if s.get("HLSMITH_MODEL"):
        cmd[2:2] = ["--model", s.get("HLSMITH_MODEL")]
    return cmd


def _run(ws: Path, hours: float) -> int:
    s = Settings.load()
    agent = s.get("HLSMITH_AGENT")
    if agent == "api":
        from .api_agent import run_api_agent
        return run_api_agent(ws, hours, s)
    cmd = {"claude-cli": claude_cli, "codex-cli": codex_cli}[agent](ws, hours, s)
    t_end = time.time() + hours * 3600
    rc = 0
    with open(ws / "transcript.jsonl", "a") as out:
        for turn in range(MAX_NUDGES + 1):
            left = t_end - time.time()
            if left <= 0:
                return 2
            r = subprocess.run(["timeout", f"{max(1, round(left))}s"] + cmd, cwd=ws, env=_env(s), stdout=out, stderr=subprocess.STDOUT)
            rc = r.returncode
            if rc != 0 or (ws / "REPORT.md").exists():      # failed, timed out, or finished with a report
                return rc
            cmd = _continue_cmd(agent, s)                    # the agent stopped without a report: tell it to go on
    return 2


def run(ws: Path, hours: float = 10.0, quiet: bool = False) -> int:
    """Run the configured agent on a workspace. Unless `quiet`, print what it is doing (see progress.py)."""
    from .progress import Progress
    pr = None if quiet else Progress(ws).start()
    if pr:
        pr.line("start", f"{Settings.load().get('HLSMITH_AGENT')}, up to {hours:g} h; kernel.cpp is the design, REPORT.md ends the run")
    rc = 2
    try:
        rc = _run(ws, hours)
    finally:
        if pr:
            pr.stop()
    if pr:
        done = (ws / "REPORT.md").exists()
        pr.line("done", "the agent finished and wrote REPORT.md" if rc == 0 and done else
                f"the agent stopped without a report (exit code {rc}{', time limit' if rc in (2, 124) else ''})")
    return rc


def _continue_cmd(agent: str, s: Settings) -> list[str]:
    if agent == "claude-cli":
        cmd = claude_cli(Path("."), 0, s)
        cmd[2] = NUDGE
        i = cmd.index("--session-id")
        cmd[i:i + 2] = ["--resume", SESSION_ID]
        return cmd
    cmd = codex_cli(Path("."), 0, s)
    cmd[-1] = NUDGE + " Your earlier work is in this directory (kernel.cpp, exp/)."
    return cmd


if __name__ == "__main__":
    args = sys.argv[1:]
    hours = float(args[args.index("--hours") + 1]) if "--hours" in args else 10.0
    sys.exit(run(Path(args[0]).resolve(), hours, quiet="--quiet" in args))
