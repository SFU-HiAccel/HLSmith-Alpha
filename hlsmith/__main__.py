"""`python -m hlsmith <command>`: the front door.

  doctor                       check that the tools the settings need are present
  new-task BENCH WORKDIR [--checks N] [--hours H]
                               create an agent workspace from a bench folder (or any task folder); N = most job submissions,
                               H = session hours ('none' = no limit; default: the task's budget, if it has one)
  run WORKDIR [--hours H] [--no-verify] [--quiet]
                               run the configured agent (HLSMITH_AGENT) on a workspace; stops it after H hours
                               (default: the workspace's budget hours, else 10). When the agent finishes with a report, its design
                               is measured again from the original task files (`verify`), unless --no-verify is given
  verify BENCH WORKDIR [--tag NAME] [--out DIR] [--modes csim,synth,cycles,rtlcheck]
                               measure an agent's design again from the original task files (the numbers to report)
  bench-list                   list the shipped benches
  init-task TASK_DIR [--write] derive the rooflines (memory, compute) of a task and store them in its task.json
"""
from __future__ import annotations

import sys
from pathlib import Path


def _options(rest: list[str], valued: tuple[str, ...], flags: tuple[str, ...] = ()) -> tuple[list[str], dict[str, str]] | None:
    """Split `rest` into positional arguments and options. `--hours 23` and `--hours=23` are the same; an option that is not
    known is an error (printed here, None returned), so a typo can never be ignored silently."""
    pos, opts, i = [], {}, 0
    while i < len(rest):
        a = rest[i]
        name, eq, val = a.partition("=")
        if name in valued:
            if not eq:
                i += 1
                val = rest[i] if i < len(rest) else ""
            if val == "":
                print(f"option {name} needs a value, e.g. {name} 10", file=sys.stderr)
                return None
            opts[name[2:]] = val
        elif a in flags:
            opts[a[2:]] = "1"
        elif a.startswith("--"):
            print(f"unknown option {a}. Known options: {', '.join(valued + flags)}", file=sys.stderr)
            return None
        else:
            pos.append(a)
        i += 1
    return pos, opts


def main(argv: list[str]) -> int:
    if not argv or argv[0] in ("-h", "--help"):
        print(__doc__)
        return 0
    cmd, rest = argv[0], argv[1:]
    if cmd == "doctor":
        from .doctor import main as doctor
        return doctor(rest)
    if cmd == "new-task":
        parsed = _options(rest, ("--checks", "--hours"))
        if parsed is None:
            return 2
        rest, opts = parsed
        if len(rest) != 2:
            print("usage: python -m hlsmith new-task BENCH WORKDIR [--checks N] [--hours H]   (BENCH: a name from bench-list or a folder)")
            return 2
        from .agent.workspace import build, resolve_bench
        print(build(resolve_bench(rest[0]), Path(rest[1]).resolve(), **opts))
        return 0
    if cmd == "run":
        from .agent.run import run
        import json
        from .agent.workspace import set_budget
        parsed = _options(rest, ("--hours",), ("--no-verify", "--quiet"))
        if parsed is None:
            return 2
        rest, opts = parsed
        no_verify, quiet = "no-verify" in opts, "quiet" in opts
        if len(rest) != 1:
            print("usage: python -m hlsmith run WORKDIR [--hours H] [--no-verify] [--quiet]", file=sys.stderr)
            return 2
        ws = Path(rest[0]).resolve()
        if not (ws / "task.json").is_file():
            print(f"no workspace at {ws}: it has no task.json. Make one first with `python -m hlsmith new-task BENCH {rest[0]}` "
                  "(`python -m hlsmith bench-list` lists the benches).", file=sys.stderr)
            return 2
        if "hours" in opts:
            set_budget(ws, hours=opts["hours"])      # the brief tells the agent the limit that is enforced
        hours = (json.loads((ws / "task.json").read_text()).get("budget") or {}).get("hours") or 10.0
        from .verify import after_run
        return after_run(ws, run(ws, float(hours), quiet), no_verify, echo=not quiet)
    if cmd == "verify":
        from .verify import main as verify
        return verify(rest)
    if cmd == "init-task":
        from .taskinit import main as init_task
        return init_task(rest)
    if cmd == "bench-list":
        from .config import REPO
        for p in sorted((REPO / "benches").iterdir()):
            if (p / "task.json").exists():
                print(p.name)
        return 0
    print(f"unknown command {cmd!r}\n{__doc__}")
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
