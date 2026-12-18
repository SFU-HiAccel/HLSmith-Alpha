"""`python -m hlsmith init-task TASK_DIR [--macs N] [--bus-bits 512] [--write] [--force]`

Derives the rooflines of a task from its header and reference implementation (see hlsmith/roofline.py) and shows them, with the
working. With --write the result goes into the task's `task.json` as `roofline` (numbers and derivation) and `roofline_note` (the
sentence the agent's brief shows). A `roofline_note` written by hand is never overwritten without --force: a value stated by the
task's author takes precedence over the derived one.
TASK_DIR holds `task.json`; the header and the reference are looked up next to it or in its `baseline/` folder.
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

from .roofline import memory_roofline


def _find(task_dir: Path, name: str) -> Path | None:
    for p in (task_dir / name, task_dir / "baseline" / name):
        if p.is_file():
            return p
    return None


def build(task_dir: Path, macs: int | None = None, bus_bits: int = 512) -> tuple[dict, str]:
    task = json.loads((task_dir / "task.json").read_text())
    header = _find(task_dir, task["header"])
    if header is None:
        raise SystemExit(f"header {task['header']} not found in {task_dir} or {task_dir / 'baseline'}")
    ref = _find(task_dir, task.get("reference", ""))
    m = memory_roofline(header.read_text(), task["top"], ref.read_text() if ref else None, bus_bits)
    macs = task.get("total_macs") if macs is None else macs
    ov, sh = m["memory_cycles_overlapped"], m["memory_cycles_shared_port"]
    note = (f"memory roofline: {ov:,} cycles when reads and writes overlap on separate m_axi ports ({sh:,} if they share one port); "
            f"the kernel reads {m['read_bytes']:,} B and writes {m['write_bytes']:,} B per call at {bus_bits} bits per cycle"
            + (" (partial: some arguments could not be sized, so this is only a lower bound)" if m["partial"] else ""))
    if macs:
        note += f". Compute roofline: total multiply-adds ({macs:,}) / (DSP / {task.get('dsp_per_mac', 5)})"
    elif macs == 0:
        note += ". This kernel has no multiply-add compute roofline"
    roofline = {k: m[k] for k in ("bus_bits", "memory_cycles_overlapped", "memory_cycles_shared_port", "partial", "derivation", "assumptions")}
    return {"roofline": roofline, "roofline_note": note, "roofline_source": "init-task", **({"total_macs": macs} if macs is not None else {})}, m["derivation"]


def main(argv: list[str]) -> int:
    if not argv or argv[0] in ("-h", "--help"):
        print(__doc__)
        return 0
    task_dir = Path(argv[0]).resolve()
    opt = lambda f, d=None: argv[argv.index(f) + 1] if f in argv else d
    macs = int(opt("--macs")) if opt("--macs") else None
    update, derivation = build(task_dir, macs, int(opt("--bus-bits", 512)))
    print(derivation)
    print("\nroofline_note:", update["roofline_note"])
    if "--write" not in argv:
        print("\n(dry run: add --write to store this in task.json)")
        return 0
    p = task_dir / "task.json"
    task = json.loads(p.read_text())
    if task.get("roofline_note") and task.get("roofline_source") != "init-task" and "--force" not in argv:
        print("\ntask.json already has a roofline_note written by hand; it was kept. Use --force to replace it.")
        task["roofline"] = update["roofline"]
        p.write_text(json.dumps(task, indent=1) + "\n")
        return 0
    task.update(update)
    p.write_text(json.dumps(task, indent=1) + "\n")
    print("\nwritten to", p)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
