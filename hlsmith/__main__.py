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
import sys
from pathlib import Path


def main(argv: list[str]) -> int:
    if not argv or argv[0] in ("-h", "--help"):
        print(__doc__)
        return 0
    cmd, rest = argv[0], argv[1:]
    if cmd == "doctor":
        from .doctor import main as doctor
        return doctor(rest)
    if cmd == "new-task":
        opts = {}
        for flag in ("--checks", "--hours"):
            if flag in rest:
                i = rest.index(flag)
                opts[flag[2:]] = rest[i + 1] if i + 1 < len(rest) else ""
                del rest[i:i + 2]
        if len(rest) != 2:
            print("usage: python -m hlsmith new-task BENCH WORKDIR [--checks N] [--hours H]   (BENCH: a name from bench-list or a folder)")
            return 2
        from .agent.workspace import build
        from .config import REPO
        bench = Path(rest[0])
        if not bench.is_dir() and (REPO / "benches" / rest[0]).is_dir():
            bench = REPO / "benches" / rest[0]
        print(build(bench.resolve(), Path(rest[1]).resolve(), **opts))
        return 0
    if cmd == "run":
        from .agent.run import run
        import json
        from .agent.workspace import set_budget
        no_verify, quiet = "--no-verify" in rest, "--quiet" in rest
        rest = [a for a in rest if a not in ("--no-verify", "--quiet")]
        ws = Path(rest[0]).resolve()
        if "--hours" in rest:
            set_budget(ws, hours=rest[rest.index("--hours") + 1])      # the brief tells the agent the limit that is enforced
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
