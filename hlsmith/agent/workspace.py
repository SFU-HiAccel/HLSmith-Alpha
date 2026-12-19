"""Create an agent workspace for one task: `python -m hlsmith.agent.workspace <task dir> <workspace dir>`.

The task dir holds `task.json` plus the reference, header, testbench and starting kernel it names (see benches/*/baseline).
The workspace gets: `kernel.cpp` (the starting point), the task files, `bin/hls` (the agent's only way to run tools),
the skill pack under `knowledge/`, and `CLAUDE.md` / `AGENTS.md` (the task brief rendered from prompts/agent_brief.md).
"""
from __future__ import annotations

import json
import re
import shutil
import sys
from pathlib import Path

from ..config import REPO, Settings

TEMPLATE = REPO / "prompts" / "agent_brief.md"
SYNTH_TEXT = {
    "vivado": "Vivado RTL synthesis of the design (the measured post-synthesis LUT, FF, DSP, BRAM and URAM)",
    "csynth": "the Vitis HLS `csynth` estimate (it can differ a lot from real RTL, in both directions)",
}
CYCLES_TEXT = {
    "lightningsim": "LightningSim, a cycle-accurate estimator calibrated against Vitis C/RTL co-simulation (within about 1.3% in our checks); "
                    "the `csynth` latency is only an estimate and is not used",
    "cosim": "real Vitis C/RTL co-simulation (accurate, but each measurement can take hours)",
}


def _cap(t: str) -> str:
    return t[:1].upper() + t[1:]


def budget_text(bud: dict) -> str:
    """The brief's sentence about the limits; empty when there are none."""
    parts = []
    if bud.get("checks"):
        parts.append(f"at most {bud['checks']} submissions in total (every job you start counts as one)")
    if bud.get("hours"):
        parts.append(f"{bud['hours']:g} h of session time")
    return ("Budget: " + " and ".join(parts) + ".") if parts else ""


def _number(text: str, name: str, kind=float):
    if text.strip().lower() in ("none", "0", "off", "unlimited"):
        return None
    try:
        v = kind(text)
    except ValueError:
        raise SystemExit(f"{name}={text!r}: give a number, or 'none' for no limit")
    return v if v > 0 else None


def set_budget(ws: Path, checks: str | None = None, hours: str | None = None) -> dict:
    """Set the limits of a workspace (`None` leaves a value as it is; 'none' removes it). Updates task.json and the brief."""
    task = json.loads((ws / "task.json").read_text())
    bud = dict(task.get("budget") or {})
    for key, raw, kind in (("checks", checks, int), ("hours", hours, float)):
        if raw is not None:
            v = _number(raw, "budget " + key, kind)
            bud.pop(key, None) if v is None else bud.__setitem__(key, v)
    task["budget"] = bud
    if not bud:
        task.pop("budget")
    (ws / "task.json").write_text(json.dumps(task, indent=1) + "\n")
    for name in ("CLAUDE.md", "AGENTS.md"):
        f = ws / name
        if f.exists():
            f.write_text(re.sub(r"^(You can run several jobs at once\.).*$", lambda m: (m.group(1) + " " + budget_text(bud)).rstrip(),
                                f.read_text(), flags=re.M))
    return bud


def render(task: dict, s: Settings, skills_note: str) -> str:
    dev = task["device"]
    lo_hi = task.get("dsp_window")
    window = (f" The DSP count must be between {lo_hi[0]:,} and {lo_hi[1]:,} ({task.get('dsp_window_note', '70-80% of the device')}); "
              "a design outside this window does not count, however fast it is.") if lo_hi else ""
    budget = budget_text(task.get("budget") or {})
    fields = {
        "name": task["name"], "brief": task["brief"], "part": task["part"], "clock_ns": task["clock_ns"],
        "dsp": f"{dev['dsp']:,}", "lut": f"{dev['lut']:,}", "ff": f"{dev['ff']:,}", "bram_18k": f"{dev['bram_18k']:,}", "uram": f"{dev['uram']:,}",
        "reference": task["reference"], "window_goal": window, "budget_text": budget,
        "correct_note": _cap(task.get("correct_note", "The testbench compares the outputs with the reference implementation.")),
        "roofline_note": task.get("roofline_note") or ("compute roofline: total multiply-adds / (DSP / %s)." % task.get("dsp_per_mac", 5) if task.get("total_macs") else "no roofline is stated for this task."),
        "synth_text": SYNTH_TEXT[s.get("HLSMITH_SYNTH_BACKEND")], "cycles_text": CYCLES_TEXT[s.get("HLSMITH_CYCLES_BACKEND")],
        "skills_text": skills_note,
    }
    text = TEMPLATE.read_text()
    for k, v in fields.items():
        text = text.replace("{{" + k + "}}", str(v))
    return text


# --- A neutral workspace -------------------------------------------------------------------------------------------------
# The task files of a bench keep the names of the benchmark and of the tool that generated its reference designs (a header called
# `sobel2d.h`, comments about SODA or AutoSA). Those names say which known design to recall, so the workspace the agent sees does
# not carry them: the header is `kernel.h`, a top function that names its generator becomes `workload`, and the generator names
# are removed from the comments. The bench folder itself is not changed, so every measured result stays as it was.
NEUTRAL_HEADER = "kernel.h"
NEUTRAL_TOP = "workload"
_GENERATOR = re.compile(r"soda|autosa", re.I)       # generator names; a user's own kernel may be called anything else
_SCRUB = [
    (re.compile(r"/\* SODA benchmark .*?\*/", re.S), "/* Arrays are plain C arrays, row-major. */"),       # the header's note on SODA's index order
    (re.compile(r"^[ \t]*\* Layout: SODA name[^\n]*\n", re.M), ""),                                   # the same note in the reference
    (re.compile(r"[ \t]*\((?:[\w.-]+/)*[\w-]+\.soda\)"), ""),                              # (tests/src/sobel2d.soda)
    (re.compile(r"\(AutoSA autosa_tests/\w+, ([^)]*)\)"), r"(\1)"),                          # (AutoSA autosa_tests/lu, uniform ...)
    (re.compile(r"\b(?:SODA|AutoSA) (?:kernel|benchmark) '\w+'"), "the kernel"),
    (re.compile(r" \(SODA defined\)"), ""),
    (re.compile(r"\bOutside it SODA output is garbage"), "Outside it the output is garbage"),
    (re.compile(r"\bundefined in SODA\b"), "undefined"),
    (re.compile(r",? as SODA does"), ""),
    (re.compile(r"\bSODA local\b"), "local"),
    (re.compile(r"/\* SODA: "), "/* "),
    (re.compile(r"\bsobel ([xy])\b"), r"\1 filter"),                                       # "(sobel x)" names the benchmark
    (re.compile(r"\bstencil kernel\b"), "kernel"),
    (re.compile(r"\bSODA\b"), "the reference"),
    (re.compile(r"\bAutoSA's\b"), "the original's"),
    (re.compile(r"\bAutoSA\b"), "the original"),
]


def neutral_names(task: dict) -> dict[str, str]:
    """What to rename in a bench's task files: the header file, and the top function when its name names the generator."""
    names = {}
    if task["header"] != NEUTRAL_HEADER:
        names[task["header"]] = NEUTRAL_HEADER
    if _GENERATOR.search(task["top"]):
        names[task["top"]] = NEUTRAL_TOP
    return names


def rename_text(text: str, names: dict[str, str]) -> str:
    """Apply `neutral_names` to source text: the file name in includes, the header's guard macro, the top function name."""
    for old, new in names.items():
        if old.endswith((".h", ".hpp")):
            stem = re.sub(r"\W", "_", Path(old).name.upper())
            text = text.replace(old, new).replace(stem, re.sub(r"\W", "_", new.upper()))
            bench = re.escape(Path(old).stem)                  # identifiers named after the benchmark: blur_y -> out_y
            text = re.sub(rf"\b{bench}(?=_|\b)", "out", text)
        else:
            text = re.sub(rf"\b{re.escape(old)}\b", new, text)
    return text


def strip_comments(text: str) -> str:
    """Remove every `//` and `/* */` comment from C++ source, leaving strings and character literals alone. A line that held only a
    comment disappears, and runs of blank lines shrink to one."""
    out, i, n = [], 0, len(text)
    while i < n:
        c = text[i]
        if c in "\"'":                                           # a string or character literal: copy it whole
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == "\\" else 1
            out.append(text[i:j + 1])
            i = j + 1
        elif text.startswith("//", i):
            i = text.find("\n", i)
            i = n if i < 0 else i
        elif text.startswith("/*", i):
            j = text.find("*/", i + 2)
            i = n if j < 0 else j + 2
            out.append(" ")
        else:
            out.append(c)
            i += 1
    lines = [l.rstrip() for l in "".join(out).split("\n")]
    src = [l for l in text.split("\n")]
    keep = []
    for k, l in enumerate(lines):
        if not l.strip() and k < len(src) and src[k].strip():       # the line held only a comment
            continue
        keep.append(l)
    return re.sub(r"\n{3,}", "\n\n", "\n".join(keep)).lstrip("\n")


def neutral_text(text: str, names: dict[str, str]) -> str:
    """What a task source file becomes in the agent's workspace: renamed, generator names scrubbed, no comments."""
    return strip_comments(scrub(rename_text(text, names)))


def scrub(text: str) -> str:
    for rx, rep in _SCRUB:
        text = rx.sub(rep, text)
    return text


def _scrub_value(v, names):
    if isinstance(v, str):
        return scrub(rename_text(v, names))
    if isinstance(v, list):
        return [_scrub_value(x, names) for x in v]
    if isinstance(v, dict):
        return {k: _scrub_value(x, names) for k, x in v.items()}
    return v


def neutralize(ws: Path) -> dict:
    """Make the task files in `ws` neutral (see above); returns the neutral task. Fails if a generator name is left."""
    task = json.loads((ws / "task.json").read_text())
    names = neutral_names(task)
    for f in sorted(ws.iterdir()):
        if f.is_file() and f.suffix in (".cpp", ".h", ".hpp", ".c"):
            f.write_text(neutral_text(f.read_text(), names))
    header = ws / task["header"]
    if task["header"] in names and header.exists():
        header.rename(ws / names[task["header"]])
    task = _scrub_value(task, names)
    task["name"] = "latency task"
    task.pop("provenance", None)                       # where the task came from (bench folder, generator script)
    (ws / "task.json").write_text(json.dumps(task, indent=1) + "\n")
    return task


def benchmark_words(bench: str) -> re.Pattern | None:
    """Words that identify a shipped bench, from its folder name (`soda_blur`, `autosa_mm`): the benchmark itself and what its
    generator is known for. None for a task folder with another name: only the generator names are checked then."""
    gen, _, rest = bench.partition("_")
    if gen not in ("soda", "autosa") or not rest:
        return None
    words = [re.sub(r"\d+$", "", rest)] + (["stencil"] if gen == "soda" else ["systolic"])
    return re.compile("|".join(rf"\b{re.escape(w)}\b" if len(w) <= 3 else re.escape(w) for w in words), re.I)


def audit(ws: Path, bench: str = "") -> list[str]:
    """Every file the agent will see, searched for names that give the benchmark or its generator away (file names too). The skill pack
    and the tools in bin/ serve every task, so they are searched for generator names only. Returns what was found."""
    words = benchmark_words(bench)
    found = []
    for f in sorted(ws.rglob("*")):
        if not f.is_file():
            continue
        text = f.name + "\n" + f.read_text(errors="ignore")
        generic = "knowledge" in f.parts or "bin" in f.relative_to(ws).parts[:1]          # the skill pack and the tools serve every task
        for rx in (_GENERATOR, *([words] if words and not generic else [])):
            m = rx.search(text)
            if m:
                found.append(f"{f.relative_to(ws)}: {m.group(0)!r}")
    return found


def resolve_bench(arg: str) -> Path:
    """The folder a BENCH argument names: a shipped bench (`soda_blur`) or a task folder given by its path. Exits with a clear
    message when there is no such bench, listing the shipped ones."""
    import difflib
    shipped = sorted(p.name for p in (REPO / "benches").iterdir() if p.is_dir())
    p = Path(arg)
    if p.is_dir():
        d = p
    elif (REPO / "benches" / arg).is_dir():
        d = REPO / "benches" / arg
    else:
        near = difflib.get_close_matches(arg.strip("/").split("/")[0], shipped, n=1, cutoff=0.5)
        raise SystemExit(f"no such bench: '{arg}'. The shipped benches are: {', '.join(shipped)}."
                         + (f" Did you mean '{near[0]}'?" if near else "")
                         + " To use your own task, give the path of its folder (it needs a task.json).")
    if not (d / "task.json").is_file():
        raise SystemExit(f"'{arg}' is a folder, but it has no task.json, so it is not a bench or a task. The shipped benches are: {', '.join(shipped)}.")
    return d.resolve()


def bench_note(ws: Path) -> Path:
    """The file, beside the workspace folder, that names the bench the workspace was made from (`verify` reads it)."""
    return ws.parent / (ws.name + ".bench")


def build(task_dir: Path, ws: Path, s: Settings | None = None, checks: str | None = None, hours: str | None = None) -> Path:
    s = s or Settings.load()
    if ws.exists():
        raise SystemExit(f"{ws} already exists. Exiting: nothing was changed. Use another folder name, or remove it first "
                         f"(`rm -rf {ws} {bench_note(ws)}`).")
    ws.mkdir(parents=True)
    # A bench folder keeps task.json next to baseline/ (and AutoSA/ or SODA/); a plain task folder has everything in one place.
    src_dir = task_dir / "baseline" if (task_dir / "baseline").is_dir() else task_dir
    for f in src_dir.iterdir():
        if f.is_file():
            shutil.copy(f, ws / f.name)
    if src_dir != task_dir:
        shutil.copy(task_dir / "task.json", ws / "task.json")
    task = json.loads((ws / "task.json").read_text())
    shutil.copy(ws / (task.get("seed") or task["reference"]), ws / "kernel.cpp")
    task = neutralize(ws)                                  # no benchmark or generator names in what the agent sees
    (ws / "bin").mkdir()
    for name in ("hls", "dfdiag.py"):                      # copies, not symlinks: agent CLIs may block paths outside the workspace
        src = REPO / "hlsmith" / "tools" / name
        if src.exists():
            shutil.copy(src, ws / "bin" / name)
    pack = s.get("HLSMITH_SKILL_PACK")
    if pack.lower() == "none":
        note = "No skill pack is provided for this run."
    else:
        src = s.path("HLSMITH_SKILL_PACK") if pack else REPO / "skills" / "hlsmith_skills.json"
        (ws / "knowledge").mkdir()
        shutil.copy(src, ws / "knowledge" / "skills.json")
        note = ("`knowledge/skills.json` is a pack of HLS optimization skills. Each one says when it applies, what to do, "
                "what not to do and which checks to make. Use what helps; none is required.")
    brief = render(task, s, note)
    (ws / "CLAUDE.md").write_text(brief)       # read by Claude Code
    (ws / "AGENTS.md").write_text(brief)       # read by the Codex CLI and other agents
    (ws / "env.json").write_text(json.dumps({"hlsmith_repo": str(REPO)}))
    left = audit(ws, task_dir.name)
    if left:                                    # a leak must not reach the agent: remove what was made, and say where it is
        shutil.rmtree(ws)
        raise SystemExit("the workspace would give the benchmark or its generator away, so it was not made: " + "; ".join(left))
    bench_note(ws).write_text(str(task_dir.resolve()) + "\n")       # next to the workspace, not in it: the agent cannot change it
    # limits: the option, else the HLSMITH_BUDGET_* setting, else what task.json says
    checks = checks if checks is not None else (s.get("HLSMITH_BUDGET_CHECKS") or None)
    hours = hours if hours is not None else (s.get("HLSMITH_BUDGET_HOURS") or None)
    if checks is not None or hours is not None:
        set_budget(ws, checks, hours)
    return ws


if __name__ == "__main__":
    print(build(Path(sys.argv[1]).resolve(), Path(sys.argv[2]).resolve()))
