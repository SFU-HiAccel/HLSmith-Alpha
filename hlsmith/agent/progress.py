"""What the agent is doing, one line per event, in the terminal of `hlsmith run`.

A plain thread (no model involved) reads two things in the workspace and prints what is new:
  * `transcript.jsonl`, the agent's own log: which file it writes, which `bin/hls` command it runs, what it says;
  * `exp/<tag>/`, where every job leaves `<mode>.job` when it starts and `<mode>_summary.json` when it ends.
Every line has a time and a tag: `[agent]`, `[csim a2]`, `[synth a2]`, `[cycles a2]`, `[rtlcheck a2]`, `[diagnosis]`, `[done]`.
Nothing here changes the run: it only reads files, and a file it cannot parse yet is tried again on the next poll.
"""
from __future__ import annotations

import json
import re
import sys
import threading
import time
from pathlib import Path

MODES = ("csim", "synth", "cycles", "rtlcheck")
NAME = {"csim": "csim", "synth": "synth", "cycles": "cycles", "rtlcheck": "rtlcheck"}
def what(mode: str, backends: dict) -> str:
    """What a job does, with the tool the settings chose for it."""
    if mode == "csim":
        return "C-Simulation (Vitis HLS)"
    if mode == "synth":
        return ("RTL Synthesis (Vitis HLS csynth, then Vivado)" if backends.get("synth") == "vivado"
                else "RTL Synthesis (Vitis HLS csynth; resources are its estimate)")
    if mode == "cycles":
        return ("Fast RTL Cycle Simulation (LightningSim)" if backends.get("cycles") == "lightningsim"
                else "Co-Simulation (real Vitis C/RTL; can take hours)")
    return {"verilator": "RTL Functional Simulation (Verilator)",
            "cosim": "RTL Functional Simulation (real Vitis C/RTL Co-Simulation)",
            "none": "RTL Functional Simulation (switched off)"}.get(backends.get("rtlcheck"), "RTL Functional Simulation")
DIAGNOSIS = ("diag", "explain", "roofline")


def command_words(cmd: str, backends: dict) -> tuple[str, str] | None:
    """A shell command of the agent that runs `bin/hls`, said in words: (tag, sentence). None if it does not run `bin/hls`.
    Several `bin/hls` calls in one command become one sentence (`result` then `diag` = checking the result and diagnosis)."""
    parts, tag = [], "agent"
    for seg in re.split(r"[;&|\n]+", cmd):
        w = seg.split()
        while w and "=" in w[0] and not w[0].startswith(("bin/", "./")):     # VAR=value prefix
            w = w[1:]
        if not w or w[0] not in ("bin/hls", "./bin/hls"):
            continue
        sub_ = w[1] if len(w) > 1 else ""
        if sub_ == "submit" and len(w) > 2:
            mode = w[2]
            parts.append("starting " + {"csim": "C-Simulation", "synth": "RTL Synthesis", "rtlcheck": "RTL Functional Simulation",
                                        "cycles": ("Fast RTL Cycle Simulation" if backends.get("cycles") == "lightningsim"
                                                   else "Co-Simulation")}.get(mode, mode))
            if "--tag" in w[3:] and w.index("--tag") + 1 < len(w):
                tag = f"{NAME.get(mode, mode)} {w[w.index('--tag') + 1]}"
        elif sub_ == "wait":
            parts.append("waiting for the job")
        elif sub_ == "result":
            parts.append("checking the result")
        elif sub_ in ("diag", "explain"):
            parts.append("diagnosis" if sub_ == "diag" else "explaining where the cycles went")
            tag = "diagnosis"
        elif sub_ == "roofline":
            parts.append("computing the lower bounds on the cycle count")
            tag = "diagnosis"
        elif sub_ == "list":
            parts.append("listing the experiments")
        elif sub_ == "clean":
            parts.append("packing finished experiments to save files")
        else:
            parts.append(seg.strip()[:100])
    if not parts:
        return None
    return tag, " and ".join(parts)


def _n(x) -> str:
    return f"{x:,}" if isinstance(x, (int, float)) else str(x)


def describe(mode: str, s: dict) -> str:
    """The one-line result of a finished job, from its summary."""
    if mode == "csim":
        if s.get("correct"):
            return f"PASS ({s.get('bench_line') or 'testbench passed'})"
        return "FAIL: " + (s.get("error") or s.get("bench_line") or s.get("failed") or "the testbench did not pass")[:140]
    if mode == "synth":
        if not s.get("success"):
            return "FAILED: " + (s.get("error") or s.get("failed") or "no result")[:140]
        r = s.get("resources") or {}
        text = (f"DSP {_n(r.get('dsp'))}  LUT {_n(r.get('lut'))}  FF {_n(r.get('ff'))}  BRAM {_n(r.get('bram'))}  URAM {_n(r.get('uram'))}"
                f"  ({s.get('resources_source') or 'resources'})")
        c = s.get("csynth") or {}
        if c.get("latency_cycles") is not None:
            text += f"  | csynth estimate {_n(c['latency_cycles'])} cycles"
        return text
    if mode == "cycles":
        if s.get("success") is False or s.get("failed") or s.get("cycles") is None:
            return "FAILED: " + (s.get("failed") or s.get("error") or "no cycle count")[:140]
        return f"{_n(s['cycles'])} cycles ({s.get('method') or 'cycle simulation'})"
    if mode == "rtlcheck":
        if s.get("failed") or s.get("skipped"):
            return "SKIPPED/FAILED: " + (s.get("failed") or s.get("skipped") or s.get("error") or "")[:140]
        if s.get("correct"):
            return f"PASS ({_n(s.get('compared_words', '?'))} words compared, {_n(s.get('mismatches', 0))} mismatches)"
        return f"FAIL: {_n(s.get('mismatches', '?'))} mismatches" + (f", first: {s['first_mismatch'][:80]}" if s.get("first_mismatch") else "")
    return str(s)[:140]


class Progress:
    def __init__(self, ws: Path, out=None, interval: float = 2.0):
        from ..config import Settings
        self.ws, self.out, self.interval = Path(ws), out or sys.stdout, interval
        s = Settings.load(workspace=self.ws)
        self.backends = {"synth": s.get("HLSMITH_SYNTH_BACKEND"), "cycles": s.get("HLSMITH_CYCLES_BACKEND"), "rtlcheck": s.get("HLSMITH_RTL_CHECK")}
        self.t0, self.tools = time.time(), 0
        self.offset = 0
        self.started: set = set()
        self.done: set = set()
        self._stop = threading.Event()
        self._thread: threading.Thread | None = None

    # --- printing -----------------------------------------------------------------------------------------------------
    def line(self, tag: str, msg: str) -> None:
        print(f"{time.strftime('%H:%M:%S')} [{tag}] {msg}", file=self.out, flush=True)

    # --- the agent's transcript ---------------------------------------------------------------------------------------
    def _rel(self, path: str) -> str:
        try:
            return str(Path(path).resolve().relative_to(self.ws.resolve()))
        except (ValueError, OSError):
            return path

    def _event(self, e: dict) -> None:
        kind = e.get("type")
        if kind == "assistant":
            for c in (e.get("message") or {}).get("content") or []:
                if c.get("type") == "text" and c.get("text", "").strip():
                    self.line("agent", c["text"].strip().splitlines()[0][:150])
                elif c.get("type") == "tool_use":
                    self.tools += 1
                    name, inp = c.get("name"), c.get("input") or {}
                    if name in ("Write", "Edit"):
                        self.line("agent", f"{'writing' if name == 'Write' else 'editing'} {self._rel(inp.get('file_path', '?'))}")
                    elif name == "Bash":
                        cmd = (inp.get("command") or "").strip()
                        said = command_words(cmd, self.backends)
                        if said:
                            self.line(*said)
        elif kind == "result":
            minutes = (time.time() - self.t0) / 60
            if (self.ws / "REPORT.md").exists():
                self.line("agent", f"stopped with REPORT.md written ({self.tools} tool calls, {minutes:.0f} min so far)")
            else:
                self.line("agent", f"stopped without REPORT.md ({self.tools} tool calls, {minutes:.0f} min so far)"
                          + (", with an error" if e.get("is_error") else "") + "; hlsmith asks it to continue unless time is up")

    def _transcript(self) -> None:
        f = self.ws / "transcript.jsonl"
        if not f.exists():
            return
        with open(f, "rb") as fh:
            fh.seek(self.offset)
            data = fh.read()
        end = data.rfind(b"\n")
        if end < 0:
            return
        self.offset += end + 1
        for raw in data[:end].splitlines():
            try:
                self._event(json.loads(raw))
            except (ValueError, AttributeError):
                continue

    # --- the jobs -----------------------------------------------------------------------------------------------------
    def _jobs(self) -> None:
        exp = self.ws / "exp"
        if not exp.is_dir():
            return
        for d in sorted(exp.iterdir()):
            if not d.is_dir():
                continue
            for mode in MODES:
                key = (d.name, mode)
                if (d / f"{mode}.job").exists() and key not in self.started:
                    self.started.add(key)
                    self.line(f"{NAME[mode]} {d.name}", f"running {what(mode, self.backends)}")
                sf = d / f"{mode}_summary.json"
                if sf.exists() and key not in self.done:
                    try:
                        s = json.loads(sf.read_text())
                    except (OSError, ValueError):
                        continue                                  # still being written: next poll
                    self.done.add(key)
                    self.started.add(key)
                    self.line(f"{NAME[mode]} {d.name}", describe(mode, s))

    def poll(self) -> None:
        self._transcript()
        self._jobs()

    # --- the thread ---------------------------------------------------------------------------------------------------
    def start(self) -> "Progress":
        """Print only what happens from now on: results of earlier runs in this workspace are marked as seen."""
        exp = self.ws / "exp"
        if exp.is_dir():
            for d in exp.iterdir():
                for mode in MODES:
                    if d.is_dir() and (d / f"{mode}_summary.json").exists():
                        self.done.add((d.name, mode))
                        self.started.add((d.name, mode))
        t = self.ws / "transcript.jsonl"
        self.offset = t.stat().st_size if t.exists() else 0
        self._thread = threading.Thread(target=self._loop, daemon=True)
        self._thread.start()
        return self

    def _loop(self) -> None:
        while not self._stop.wait(self.interval):
            try:
                self.poll()
            except Exception as e:                                # noqa: BLE001  the display must never stop a run
                self.line("progress", f"cannot read the workspace: {e}")

    def stop(self) -> None:
        self._stop.set()
        if self._thread:
            self._thread.join(5)
        try:
            self.poll()
        except Exception:                                         # noqa: BLE001
            pass
