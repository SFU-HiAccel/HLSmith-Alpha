"""One measurement job: `python -m hlsmith.jobs <exp_dir> <mode>`, run by a runner (local or Slurm).

<exp_dir> = <workspace>/exp/<name>/ with the snapshot `kernel.cpp`; the task is `<workspace>/task.json`.
Modes
  csim    C simulation; correct = the testbench's verdict.
  synth   Vitis HLS csynth, then (HLSMITH_SYNTH_BACKEND=vivado, the main way) Vivado RTL synthesis for the resources.
  cycles  cycle count of the synthesized design: LightningSim (main) or real C/RTL co-simulation (HLSMITH_CYCLES_BACKEND=cosim).
  rtlcheck  is the generated RTL functionally right? Verilator runs the RTL on the data Vitis took from the C testbench and
          compares the output memory with the C result (HLSMITH_RTL_CHECK=verilator). HLSMITH_RTL_CHECK=cosim runs the real C/RTL
          co-simulation instead and takes the testbench's verdict and the cycles from it; `none` makes the job stop with a message.
          Needs a finished synth. It gives no cycle counts; see hlsmith/rtlcheck/README.md.
Each mode writes `<mode>_summary.json` and `<mode>_summary.txt` next to the snapshot.
If the chosen backend's tool is missing the job fails with a message; it uses the second option only when
HLSMITH_ALLOW_FALLBACK=1 (and then says so in the summary).
"""
from __future__ import annotations

import atexit
import contextlib
import json
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

from . import workdirs
from .config import REPO, Settings
from .flow import hls_eval
from .flow.project import has_testbench_source

LSIM_LINE = re.compile(r"^\[\s*(\d+)-\s*(\d+)\]\s+(\S+)", re.M)
_LSIM_MODULE = re.compile(r"^(\t*)\[\s*(\d+)-\s*(\d+)\]\s+(\S+)")


def parse_modules(text: str) -> list[dict]:
    """LightningSim's timeline: the top function and every module below it with the cycle it starts and ends at."""
    mods = []
    for line in text.splitlines():
        m = _LSIM_MODULE.match(line)
        if m:
            mods.append({"name": m.group(4), "start": int(m.group(2)), "end": int(m.group(3)), "depth": len(m.group(1))})
    return mods


def _vivado_resources(work: Path, top: str, timeout: float) -> dict:
    """Vivado synthesis of the csynth solution (`export_design -flow syn`); returns lut/ff/dsp/bram/uram or {"failed": why}."""
    sol = work / "hls_proj" / "sol1"
    if not sol.is_dir():
        return {"failed": "no csynth solution"}
    tcl = work / "rtl_export.tcl"
    tcl.write_text('open_project hls_proj\nopen_solution "sol1"\nexport_design -flow syn -rtl verilog -format ip_catalog\nexit\n')
    tool = "vitis-run --tcl --input_file" if shutil.which("vitis-run") else "vitis_hls -f"
    t0 = time.time()
    try:
        subprocess.run(f"cd {work} && {tool} {tcl} > rtl_export.log 2>&1", shell=True, timeout=timeout)
    except subprocess.TimeoutExpired:
        return {"failed": "timeout", "seconds": round(time.time() - t0)}
    out: dict = {}
    d = sol / "impl" / "report" / "verilog"
    xml = d / "export_syn.xml"
    if xml.exists():
        t = xml.read_text(errors="replace")
        blk = re.search(r"<AreaReport>\s*<Resources>(.*?)</Resources>", t, re.S)
        for k in ("LUT", "FF", "DSP", "BRAM", "URAM", "SRL"):
            m = blk and re.search(rf"<{k}>\s*(\d+)\s*</{k}>", blk.group(1))
            if m:
                out[k.lower()] = int(m.group(1))
        m = re.search(r"<AchievedClockPeriod>\s*([\d.]+)", t)
        if m:
            out["period_ns"] = float(m.group(1))
    rpt = d / f"{top}_export.rpt"
    if not out.get("lut") and rpt.exists():
        t = rpt.read_text(errors="replace")
        for k in ("LUT", "FF", "DSP", "BRAM", "URAM", "SRL"):
            m = re.search(rf"^\s*{k}\s*:\s*(\d+)", t, re.M)
            if m:
                out[k.lower()] = int(m.group(1))
    if not out.get("lut"):
        return {"failed": "no utilization in the export reports", "seconds": round(time.time() - t0)}
    out["seconds"] = round(time.time() - t0)
    return out


def _lightningsim(work: Path, task: dict, ws: Path, s: Settings) -> dict:
    """End cycle of the synthesized design, simulated with the patched LightningSim."""
    proj = work / "hls_proj"
    if not (proj / "sol1" / "syn" / "verilog").is_dir():
        return {"failed": "no csynth solution; run synth first"}
    app = (proj / "hls.app").read_text(errors="replace")
    tbname = Path(task["testbench"]).name
    if not has_testbench_source(app):                # register the testbench in the csynth project (no re-synthesis)
        shutil.copy(ws / task["testbench"], work / tbname)
        (work / "lsim_add_tb.tcl").write_text(f"open_project hls_proj\nadd_files -tb {tbname}\nadd_files -tb {task['header']}\nexit\n")
        tool = "vitis-run --tcl --input_file" if shutil.which("vitis-run") else "vitis_hls -f"
        subprocess.run(f"cd {work} && {tool} lsim_add_tb.tcl > lsim_add_tb.log 2>&1", shell=True, timeout=900)
    log = work / "lsim.log"
    t0 = time.time()
    try:
        with open(log, "w") as fp:
            subprocess.run(["bash", str(REPO / "scripts" / "run_lightningsim.sh"), str(proj / "sol1")], stdout=fp,
                           stderr=subprocess.STDOUT, timeout=float(s.get("HLSMITH_LIGHTNINGSIM_TIMEOUT", "3600")),
                           env={**os.environ, "LSIM_STALLS_OUT": str(work / "lsim_stalls.json")})
    except subprocess.TimeoutExpired:
        return {"failed": "timeout", "seconds": round(time.time() - t0)}
    txt = log.read_text(errors="replace")
    if "Deadlock detected" in txt:
        return {"failed": "deadlock (the design's streams block each other)", "seconds": round(time.time() - t0)}
    m = LSIM_LINE.search(txt)
    if not m:
        return {"failed": "no result line: " + (txt.strip().splitlines() or ["empty"])[-1][:160], "seconds": round(time.time() - t0)}
    res = {"cycles": int(m.group(2)), "method": "lightningsim", "modules": parse_modules(txt), "seconds": round(time.time() - t0)}
    sj = work / "lsim_stalls.json"
    if sj.exists():                                     # the stall analysis: kept small, next to the summary
        try:
            res["stalls"] = json.loads(sj.read_text())
        except ValueError:
            pass
    return res


def main(argv: list[str]) -> int:
    d, mode = Path(argv[0]).resolve(), argv[1]
    ws = d.parent.parent
    task = json.loads((ws / "task.json").read_text())
    s = Settings.load(workspace=ws)
    src = (d / "kernel.cpp").read_text()
    hdr = (ws / task["header"]).read_text()
    stack = contextlib.ExitStack()          # scratch folders (HLSMITH_WORK_MODE=pack) are removed when the job ends
    atexit.register(stack.close)
    work = stack.enter_context(workdirs.work_for(d, mode, s)) if mode in ("csim", "synth") else d / f"{mode}_work"
    summary: dict = {"mode": mode}
    common = dict(top_function=task["top"], part=task["part"], clock_ns=task["clock_ns"])
    if mode == "csim":
        r = hls_eval.run_csim(src, (ws / task["testbench"]).read_text(), hdr, header_name=task["header"], work_dir=str(work), **common)
        log = str(r.get("log") or "")
        failed = re.search(task.get("fail_regex", r"Failed with ([1-9]\d*) errors!"), log)
        ok = re.search(task.get("pass_regex", r"^Passed!$"), log, re.M) is not None and failed is None
        summary.update(correct=ok, bench_line="Passed!" if ok else (failed.group(0) if failed else ""),
                       success=bool(r.get("success")), error=(r.get("error") or "")[:2000])
        (d / "csim_log.txt").write_text(log[-200000:])
    elif mode == "synth":
        r = hls_eval.run_hls_synthesis(src, hdr, header_name=task["header"], work_dir=str(work), allow_compile_jobs=False, **common)
        rep = {k: v for k, v in (r.get("report") or {}).items() if k != "feedback"}
        summary.update(success=bool(r.get("success")), error=(r.get("error") or "")[:4000], csynth=rep)
        s = Settings.load(workspace=ws)          # read again: the override file may have changed during csynth
        backend = s.get("HLSMITH_SYNTH_BACKEND")
        summary["resources_source"] = "csynth"
        summary["resources"] = {k: rep.get(k) for k in ("lut", "ff", "dsp", "bram", "uram")}
        if summary["success"] and backend == "vivado":
            if shutil.which("vivado") or shutil.which("vitis-run") or shutil.which("vitis_hls"):
                v = _vivado_resources(Path(r.get("work_dir") or work), task["top"], float(s.get("HLSMITH_VIVADO_TIMEOUT", "14400")))
                summary["vivado"] = v
                if not v.get("failed"):
                    summary["resources"] = {k: v.get(k) for k in ("lut", "ff", "dsp", "bram", "uram")}
                    summary["resources_source"] = "vivado"
                elif not s.flag("HLSMITH_ALLOW_FALLBACK"):
                    summary["success"], summary["error"] = False, f"Vivado synthesis failed ({v['failed']}); set HLSMITH_ALLOW_FALLBACK=1 to use the csynth estimate"
                else:
                    summary["note"] = f"Vivado failed ({v['failed']}); csynth estimate used (HLSMITH_ALLOW_FALLBACK=1)"
            elif not s.flag("HLSMITH_ALLOW_FALLBACK"):
                summary["success"], summary["error"] = False, "HLSMITH_SYNTH_BACKEND=vivado but Vivado was not found; fix HLSMITH_VITIS_SETTINGS or set HLSMITH_ALLOW_FALLBACK=1"
        summary["work_dir"] = str(r.get("work_dir") or work)
        if workdirs.pack_mode(s):
            summary["work_dir"] = ""
            if summary["success"] or (work / "hls_proj" / "sol1").is_dir():
                summary["project_archive"] = workdirs.ARCHIVE
                workdirs.pack_project(work, d)
    elif mode == "cycles":
        prev = json.loads((d / "synth_summary.json").read_text()) if (d / "synth_summary.json").exists() else {}
        sw = stack.enter_context(workdirs.synth_project(d, prev, s))
        backend = s.get("HLSMITH_CYCLES_BACKEND")
        res = _lightningsim(sw, task, ws, s) if backend == "lightningsim" else None
        if (sw / "lsim.log").exists():                 # small, and the scratch folder of HLSMITH_WORK_MODE=pack is deleted
            shutil.copy(sw / "lsim.log", d / "lsim.log")
        if res is None or (res.get("failed") and s.flag("HLSMITH_ALLOW_FALLBACK") and "deadlock" not in res["failed"]):
            if res:
                summary["lightningsim"] = res
            r = hls_eval.run_cosim(src, (ws / task["testbench"]).read_text(), hdr, header_name=task["header"], work_dir=str(stack.enter_context(workdirs.work_for(d, "cosim", s))), **common)
            summary["cosim"] = {k: v for k, v in r.items() if k in ("success", "passed", "kernel_latency_cycles", "kernel_runtime_cycles", "error")}
            # one call of the kernel (the longest, if they differ); the testbench total only if the report has no per-call figure
            lat = (r.get("kernel_latency_cycles") or r.get("kernel_runtime_cycles")) if r.get("success") else None
            res = {"cycles": lat, "method": "cosim"} if lat else {"failed": "cosim gave no latency: " + str(r.get("error") or "")[:300]}
        summary.update(res)
        summary["success"] = "cycles" in res
        summary["error"] = res.get("failed", "")
    elif mode == "rtlcheck":
        from .rtlcheck.run import run_check
        summary = run_check(d, s)
    else:
        raise SystemExit(f"unknown mode {mode}")
    (d / f"{mode}_summary.json").write_text(json.dumps(summary, indent=1, default=str))
    flat = "\n".join(f"{k}={v}" for k, v in summary.items() if k not in ("csynth", "modules", "stalls"))
    if summary.get("modules"):
        from . import explain
        flat += ("\nmodule timeline (LightningSim; the instances of one module are one row, the full list is in cycles_summary.json; "
                 "`bin/hls explain` says where the cycles go):\n" + explain.timeline_text(explain.group_timeline(summary["modules"]), summary.get("cycles")))
    (d / f"{mode}_summary.txt").write_text(flat + "\n")
    print(flat)
    return 0 if summary.get("success", True) else 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
