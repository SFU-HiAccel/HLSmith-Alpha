"""`python -m hlsmith verify BENCH WORKDIR [--tag NAME] [--out DIR] [--modes csim,synth,cycles,rtlcheck]`

Measures an agent's design again, from the original task files. The agent's own results (`exp/*/..._summary.json`) were made in
its workspace, from the testbench, header and `task.json` that were there; they are what the agent saw, not a proof. `verify`
takes only the design (`WORKDIR/kernel.cpp`, or `WORKDIR/exp/NAME/kernel.cpp` with --tag), builds a new workspace from the
bench folder BENCH (the testbench, header and task as shipped), and runs csim, synth, cycles and rtlcheck there. The numbers
of this run are the ones to report.

It also says which of the task's files differ in the agent's workspace, and compares the agent's own numbers with the new ones.
Output: `<OUT>/verify_report.json` and `.txt` (default OUT: `WORKDIR_verify`, next to the workspace). Exit code 0 only if every
step passed. With `HLSMITH_RTL_CHECK=none` the rtlcheck step is not run and the report says it is switched off.
"""
from __future__ import annotations

import json
import re
import shutil
import sys
from pathlib import Path

from .agent.workspace import build, neutral_names, neutral_text, rename_text, resolve_bench
from .config import REPO, Settings
from .runner import get_runner

MODES = ("csim", "synth", "cycles", "rtlcheck")
# The keys of task.json that decide what a measurement says. The brief, the notes and the like do not.
MEASURED_KEYS = ("top", "part", "clock_ns", "header", "testbench", "reference", "pass_regex", "fail_regex", "device", "dsp_window",
                 "total_macs", "dsp_per_mac")


def _task_files(bench: Path) -> Path:
    return bench / "baseline" if (bench / "baseline").is_dir() else bench


def changed_task_files(fresh: Path, ws: Path, names: dict | None = None) -> list[str]:
    """Task files of a fresh workspace (testbench, header, reference, `task.json`) and `bin/hls` that differ in the agent's workspace.
    `fresh` is a workspace just built from the bench; `names` (workspace.neutral_names of the bench) lets a workspace made before the
    files were made neutral be compared too. Of `task.json` only the keys in MEASURED_KEYS are compared (the brief,
    the notes and the budget do not change a measurement)."""
    src = fresh
    skip = {"kernel.cpp", "CLAUDE.md", "AGENTS.md", "task.json", "env.json"}
    out = []
    for f in sorted(src.iterdir()):
        if not f.is_file() or f.name in skip:
            continue
        old_name = next((o for o, n in (names or {}).items() if n == f.name), f.name)
        g = ws / f.name if (ws / f.name).exists() else ws / old_name
        if not g.exists():
            out.append(f"{f.name} (missing)")
        elif g.read_bytes() != f.read_bytes() and not (
                names and f.suffix in (".cpp", ".h") and neutral_text(g.read_text(errors="replace"), names) == f.read_text(errors="replace")):
            out.append(f.name)

    def _task(p: Path) -> dict:
        try:
            t = json.loads(p.read_text())
        except (OSError, ValueError):
            return {"unreadable": True}
        return {k: (names or {}).get(v, v) if isinstance(v, str) else v for k in MEASURED_KEYS for v in [t.get(k)]}

    if _task(fresh / "task.json") != _task(ws / "task.json"):
        out.append("task.json (the measurement settings)")
    tool = REPO / "hlsmith" / "tools" / "hls"
    if (ws / "bin" / "hls").exists() and tool.exists() and (ws / "bin" / "hls").read_bytes() != tool.read_bytes():
        out.append("bin/hls (differs from this repository's version; an older run may have used an older one)")
    return out


def local_includes(kernel: str, task: dict) -> list[str]:
    """Quoted includes of the kernel other than the task's header: a design that includes the reference or the testbench could
    take its answer from them. They are not forbidden by the tools, so they are reported."""
    ok = {Path(task["header"]).name}
    vendor = re.compile(r"^(hls_|ap_|ac_)")                  # Vitis HLS's own headers, sometimes included with quotes
    return sorted({m.group(1) for m in re.finditer(r'^\s*#\s*include\s*"([^"]+)"', kernel, re.M)
                   if Path(m.group(1)).name not in ok and not vendor.match(Path(m.group(1)).name)})


def _read(p: Path) -> dict:
    try:
        return json.loads(p.read_text())
    except (OSError, ValueError):
        return {}


def _claimed(ws: Path, kernel: bytes, tag: str | None) -> dict:
    """What the agent's own experiment said about this design: cycles and DSP of the experiment with the same kernel."""
    exp = ws / "exp"
    if not exp.is_dir():
        return {}
    cands = [exp / tag] if tag else sorted(exp.glob("*/"), key=lambda p: p.stat().st_mtime, reverse=True)
    for d in cands:
        k = d / "kernel.cpp"
        if k.is_file() and k.read_bytes() == kernel and (d / "cycles_summary.json").exists():
            syn = _read(d / "synth_summary.json")
            return {"experiment": d.name, "cycles": _read(d / "cycles_summary.json").get("cycles"),
                    "dsp": (syn.get("resources") or {}).get("dsp"), "csim_correct": _read(d / "csim_summary.json").get("correct"),
                    "rtlcheck_correct": _read(d / "rtlcheck_summary.json").get("correct")}
    return {}


def _passed(mode: str, summ: dict) -> bool:
    if mode in ("csim", "rtlcheck"):
        return summ.get("correct") is True
    if mode == "cycles":
        return summ.get("success") is True and isinstance(summ.get("cycles"), int)
    return summ.get("success") is True


def verify(bench: Path, ws: Path, tag: str | None = None, out: Path | None = None, modes=MODES,
           s: Settings | None = None, runner=None, echo=None) -> dict:
    s = s or Settings.load()
    bench, ws = Path(bench).resolve(), Path(ws).resolve()
    kernel_path = ws / "exp" / tag / "kernel.cpp" if tag else ws / "kernel.cpp"
    if not kernel_path.is_file():
        raise SystemExit(f"{kernel_path} not found")
    out = Path(out).resolve() if out else ws.parent / (ws.name + "_verify")
    if out.exists():
        raise SystemExit(f"{out} exists; give another --out, or remove it")
    names = neutral_names(json.loads((bench / "task.json").read_text()))
    kernel = rename_text(kernel_path.read_text(errors="surrogateescape"), names).encode(errors="surrogateescape")   # a kernel written with the old file names
    build(bench, out, s, checks="none", hours="none")           # the task files come from the bench, not from the agent's workspace
    task = json.loads((out / "task.json").read_text())
    exp = out / "exp" / "verify"
    exp.mkdir(parents=True)
    (exp / "kernel.cpp").write_bytes(kernel)
    runner = runner or get_runner(s)
    results: dict = {}
    off = [m for m in modes if m == "rtlcheck" and s.get("HLSMITH_RTL_CHECK") == "none"]
    modes = tuple(m for m in modes if m not in off)
    for mode in modes:
        if mode in ("cycles", "rtlcheck") and not _passed("synth", results.get("synth", {})):
            results[mode] = {"skipped": "synthesis did not succeed"}
            if echo:
                echo(f"verify {mode}", "skipped: synthesis did not succeed")
            continue
        if echo:
            from .agent.progress import what
            echo(f"verify {mode}", "running " + what(mode, {"synth": s.get("HLSMITH_SYNTH_BACKEND"), "cycles": s.get("HLSMITH_CYCLES_BACKEND"),
                                                          "rtlcheck": s.get("HLSMITH_RTL_CHECK")}))
        jid = runner.submit(exp, mode)
        st = "RUNNING"
        while st in ("RUNNING", "PENDING"):
            st = runner.wait(jid, exp, 540)
        results[mode] = _read(exp / f"{mode}_summary.json") or {"failed": f"no result (job {st})"}
        if echo:
            from .agent.progress import describe
            echo(f"verify {mode}", describe(mode, results[mode]))
    steps = {m: _passed(m, results.get(m, {})) for m in modes}
    verified = {"cycles": results.get("cycles", {}).get("cycles"), "dsp": (results.get("synth", {}).get("resources") or {}).get("dsp")}
    claimed = _claimed(ws, kernel, tag)
    differences = [f"{k}: the agent's run said {claimed[k]}, this run {verified[k]}" for k in ("cycles", "dsp")
                   if claimed.get(k) is not None and verified[k] is not None and claimed[k] != verified[k]]
    report = {"passed": all(steps.values()), "steps": steps, "kernel": str(kernel_path), "workspace": str(out),
              "switched_off": off, "verified": verified, "agent_claimed": claimed, "differences_from_agent_run": differences,
              "task_files_changed_in_agent_workspace": changed_task_files(out, ws, names),
              "local_includes": local_includes(kernel.decode(errors="replace"), task)}
    (out / "verify_report.json").write_text(json.dumps(report, indent=1) + "\n")
    (out / "verify_report.txt").write_text(_text(report))
    return report


def _text(r: dict) -> str:
    lines = ["VERIFIED" if r["passed"] else "NOT VERIFIED", f"kernel: {r['kernel']}", f"measured in: {r['workspace']}"]
    lines += [f"  {m}: {'pass' if ok else 'FAIL'}" for m, ok in r["steps"].items()]
    lines += [f"  {m}: switched off" for m in r.get("switched_off", [])]
    lines.append(f"cycles {r['verified']['cycles']}, DSP {r['verified']['dsp']}")
    for key, title in (("differences_from_agent_run", "The agent's own numbers differ"),
                       ("task_files_changed_in_agent_workspace", "Task files that differ in the agent's workspace"),
                       ("local_includes", "Local includes in the kernel")):
        if r[key]:
            lines.append(title + ":")
            lines += [f"  - {x}" for x in r[key]]
    return "\n".join(lines) + "\n"


def free_out(ws: Path) -> Path:
    """`WORKDIR_verify`, or `WORKDIR_verify2`, ... the first that does not exist yet (a workspace can be run again)."""
    ws = Path(ws).resolve()
    out = ws.parent / (ws.name + "_verify")
    n = 2
    while out.exists():
        out = ws.parent / f"{ws.name}_verify{n}"
        n += 1
    return out


def after_run(ws: Path, rc: int, no_verify: bool = False, s: Settings | None = None, verify_fn=None, echo: bool = False) -> int:
    """What `hlsmith run` does when the agent has stopped: if it finished with a report, measure its design again from the
    bench's own files. Returns the exit code of the run: that of the agent, or 1 if the design did not verify."""
    ws = Path(ws).resolve()
    if no_verify or rc != 0 or not (ws / "REPORT.md").exists():
        return rc
    from .agent.workspace import bench_note
    note = bench_note(ws)
    if not note.is_file():
        print(f"not verified: {note.name} (the bench this workspace was made from) is missing; "
              f"run `python -m hlsmith verify BENCH {ws}` yourself", file=sys.stderr)
        return rc
    out = free_out(ws)
    print(f"verifying {ws / 'kernel.cpp'} against the original task files, in {out} ...", flush=True)
    from .agent.progress import Progress
    say = Progress(ws).line if echo else None
    report = (verify_fn or (lambda b, w, **kw: verify(b, w, echo=say, **kw)))(Path(note.read_text().strip()), ws, out=out, s=s)
    print(_text(report), end="")
    return 0 if report["passed"] else 1


def main(argv: list[str]) -> int:
    if len(argv) < 2 or argv[0] in ("-h", "--help"):
        print(__doc__)
        return 0 if argv and argv[0] in ("-h", "--help") else 2
    opt = lambda f, d=None: argv[argv.index(f) + 1] if f in argv and argv.index(f) + 1 < len(argv) else d
    bench = resolve_bench(argv[0])
    modes = tuple(m for m in (opt("--modes", ",".join(MODES))).split(",") if m)
    bad = [m for m in modes if m not in MODES]
    if bad:
        print(f"unknown mode {bad[0]}; choose from {', '.join(MODES)}")
        return 2
    report = verify(bench, Path(argv[1]), opt("--tag"), opt("--out"), modes)
    print(_text(report), end="")
    return 0 if report["passed"] else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
