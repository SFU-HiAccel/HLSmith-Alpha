"""`python -m hlsmith.rtlcheck <exp_dir>`: check with Verilator that the RTL of a synthesized kernel is functionally right.

<exp_dir> = <workspace>/exp/<name>/ (as for hlsmith.jobs); the task is `<workspace>/task.json`; the synthesized project is
`<exp_dir>/synth_work/hls_proj` (or the work directory recorded in `<exp_dir>/synth_summary.json`).

Steps
 1. `cosim_design -setup` in that project: Vitis runs the C testbench once and writes the test vectors (the memory image of
    every m_axi bundle before the call, and after the C kernel ran) and the simulation layout. No RTL simulation is run.
 2. Copy the generated RTL; replace AMD floating_point IP by behavioural models (rtl_prep.py, fp_dpi.c).
 3. Generate the C++ testbench (tb_gen.py), build with Verilator, run: load images, start the kernel over AXI-Lite,
    wait for done, compare the final memory of every written bundle with the C reference.
    The RTL's final memory images are written in Vitis' file format.
 4. Run Vitis' post-check program (`cosim.pc.exe`, built by -setup): it runs the C testbench with the RTL memory images in
    place of the C kernel outputs, so the testbench's own golden comparison gives the verdict (as cosim_design does).
Writes `<exp_dir>/rtlcheck_summary.json` and `.txt`: correct, compared_words, mismatches, first_mismatch, method, and more.
Cycle counts are not a result of this check (the AXI memory has no latency); LightningSim gives cycles.
Exit code: 0 = correct, 1 = RTL differs from the C result, 2 = the check could not run (the summary says why).
"""
from __future__ import annotations

import contextlib
import json
import os
import re
import shutil
import subprocess
import sys
import time
from pathlib import Path

from .. import workdirs
from ..config import Settings
from ..flow.project import has_testbench_source
from . import rtl_prep, tb_gen, tv

HERE = Path(__file__).resolve().parent
WARN = ["-Wno-fatal", "-Wno-PINMISSING", "-Wno-WIDTH", "-Wno-UNUSEDSIGNAL", "-Wno-UNDRIVEN", "-Wno-UNOPTFLAT",
        "-Wno-STMTDLY", "-Wno-CASEINCOMPLETE", "-Wno-SYMRSVDWORD", "-Wno-COMBDLY", "-Wno-TIMESCALEMOD",
        "-Wno-MULTIDRIVEN", "-Wno-lint", "-Wno-style"]
PORT_RE = re.compile(r"^\s*(?:input|output|inout)\s+(?:wire\s+|reg\s+)?(?:\[[^\]]*\]\s*)?(\w+)\s*;", re.M)
CTRL_PORT_RE = re.compile(r"^s_axi_control_(AW|W|B|AR|R)[A-Z]+$")


class CheckError(Exception):
    """The check could not run (not a verdict about the RTL)."""


class CTestbenchFailed(Exception):
    """The C testbench fails on the C kernel itself: `cosim_design -setup` stops there, as a full cosim would."""


def _clean_env() -> dict:
    """Environment for the host C++ compiler and Verilator: the Vitis tool directories removed, so that the
    system g++ and libstdc++ are used (Vitis ships an older g++ and libstdc++)."""
    env = dict(os.environ)
    bad = re.compile(r"/(Xilinx|Vitis|Vivado|vitis_vivado_libs)(/|$)", re.I)
    for k in ("PATH", "LD_LIBRARY_PATH", "LIBRARY_PATH", "CPLUS_INCLUDE_PATH", "C_INCLUDE_PATH"):
        if env.get(k):
            env[k] = ":".join(p for p in env[k].split(":") if p and not bad.search(p))
    return env


def _run(cmd, log: Path, cwd=None, timeout=None, env=None) -> tuple[int, float]:
    t = time.time()
    with open(log, "w") as fp:
        try:
            rc = subprocess.run(cmd, stdout=fp, stderr=subprocess.STDOUT, cwd=cwd, timeout=timeout, env=env).returncode
        except subprocess.TimeoutExpired:
            fp.write(f"\nTIMEOUT after {timeout} s\n")
            rc = 124
    return rc, round(time.time() - t, 1)


def _verilator(s: Settings) -> str:
    home = s.path("HLSMITH_VERILATOR_HOME")
    if home and (home / "bin" / "verilator").exists():
        return str(home / "bin" / "verilator")
    exe = shutil.which("verilator")
    if exe:
        return exe
    raise CheckError("Verilator not found: set HLSMITH_VERILATOR_HOME (scripts/setup_verilator.sh builds it) "
                     "or set HLSMITH_RTL_CHECK=none")


def _tv_image_bytes(path: Path, wbytes: int) -> int:
    """Largest memory image in a bundle's test vector file, in bytes."""
    biggest = 0
    with open(path, "rb") as f:
        while True:
            h = f.read(8)
            if len(h) < 8:
                break
            depth = int.from_bytes(h, "big")
            if depth == 0x5A5AA5A50F0FF0F0:
                break
            biggest = max(biggest, depth * wbytes)
            f.seek(depth * wbytes, 1)
    return biggest


def generate_test_vectors(work: Path, proj: Path, task: dict, ws: Path, log: Path) -> Path:
    """Run `cosim_design -setup` in the synthesized project. Returns the solution directory."""
    from ..flow import hls_eval
    sol = proj / "sol1"
    sw = proj.parent                 # the folder that holds hls_proj and the sources
    if not (sol / "syn" / "verilog").is_dir():
        raise CheckError("no csynth solution (hls_proj/sol1/syn/verilog); run the synth job first")
    app = (proj / "hls.app").read_text(errors="replace")
    pre = ""
    tbname = Path(task["testbench"]).name
    if not has_testbench_source(app):  # register the C testbench in the csynth project (no re-synthesis)
        shutil.copy(ws / task["testbench"], sw / tbname)
        pre = f"add_files -tb {tbname}\nadd_files -tb {task['header']}\n"
    (sw / "rtlcheck_setup.tcl").write_text(
        f'open_project hls_proj\n{pre}open_solution "sol1"\n{hls_eval._cosim_tcl_library_path_setup()}'
        "cosim_design -setup -trace_level none -rtl verilog\nexit\n")
    tool = "vitis-run --tcl --input_file" if shutil.which("vitis-run") else "vitis_hls -f"
    shutil.rmtree(sol / "sim", ignore_errors=True)
    out, timed_out = hls_eval._run_vitis_cmd(f"cd {sw} && {tool} rtlcheck_setup.tcl", hls_eval.COSIM_TIMEOUT)
    log.write_text(out)
    if timed_out:
        raise CheckError("cosim_design -setup timed out (the C testbench is too slow); see " + log.name)
    if "C TB simulation failed" in out or "COSIM 212-320" in out:
        raise CTestbenchFailed(out)
    if not (sol / "sim" / "tv" / "cdatafile").is_dir():
        err = [l for l in out.splitlines() if "ERROR" in l]
        raise CheckError("cosim_design -setup wrote no test vectors: " + (" | ".join(err[-3:]) or out.strip().splitlines()[-1][:200]))
    return sol


def _cosim_check(d: Path, s: Settings, summary: dict) -> None:
    """Second option (HLSMITH_RTL_CHECK=cosim): real Vitis C/RTL co-simulation. The testbench's own verdict on the RTL output
    decides, and the co-simulation cycle count is recorded too."""
    from ..flow import hls_eval
    ws = d.parent.parent
    task = json.loads((ws / "task.json").read_text())
    r = hls_eval.run_cosim((d / "kernel.cpp").read_text(), (ws / task["testbench"]).read_text(), (ws / task["header"]).read_text(),
                           header_name=task["header"], top_function=task["top"], part=task["part"], clock_ns=task["clock_ns"],
                           work_dir=str(d / "cosim_work"))
    log = str(r.get("log") or "")
    (d / "cosim_log.txt").write_text(log[-300000:])
    post = log[log.find("Starting C post checking"):] if "Starting C post checking" in log else log
    failed = re.search(task.get("fail_regex", r"Failed with ([1-9]\d*) errors!"), post)
    passed = re.search(task.get("pass_regex", r"^Passed!$"), post, re.M) is not None
    cycles = None
    for f in sorted((d / "cosim_work").rglob("*.result.lat.rb")):
        m = re.search(r'\$MAX_LATENCY = "(\d+)"', f.read_text(errors="replace"))
        if m:
            cycles = int(m.group(1))
            break
    ran = bool(r.get("success")) or cycles is not None or failed is not None or passed
    summary.update(method="Vitis C/RTL co-simulation: the testbench's own verdict on the RTL output", success=bool(ran),
                   correct=(passed and failed is None) if ran else None, cosim_cycles=cycles,
                   testbench_verdict="failed" if failed else ("passed" if passed else "no verdict line"),
                   testbench_line=failed.group(0) if failed else ("Passed!" if passed else ""),
                   error="" if ran else str(r.get("error") or "co-simulation did not run")[:400])


def decide(testbench_passed: bool, rtl_equals_c: bool, hard_failure: bool, words: int, differing_words: int) -> tuple[bool, str]:
    """The check's verdict. The task's own testbench, run on the RTL's output, decides correctness: it is the definition of correct for
    this kernel. RTL output that differs from the C kernel's is reported next to it, not as a failure: it can only differ in words the
    testbench does not check (for example a border the task calls undefined) or accepts within its tolerance. A different amount of
    output, or access outside the buffers, is a failure."""
    ok = testbench_passed and words > 0 and not hard_failure
    if rtl_equals_c:
        return ok, "C testbench verdict on the RTL outputs; the RTL output also equals the C kernel's"
    return ok, (f"C testbench verdict on the RTL outputs. The RTL output differs from the C kernel's in {differing_words:,} of {words:,} words, "
                "which the testbench does not check or accepts within its tolerance (for example an output the task calls undefined)")


def run_check(d: Path, s: Settings | None = None) -> dict:
    """Run the whole check for one experiment directory; returns the summary dict (and never raises for check problems)."""
    s = s or Settings.load()
    with contextlib.ExitStack() as stack:           # scratch folders of HLSMITH_WORK_MODE=pack go away here
        return _run_check(d, s, stack)


def _run_check(d: Path, s: Settings, stack: contextlib.ExitStack) -> dict:
    summary: dict = {"mode": "rtlcheck", "correct": None, "compared_words": 0, "mismatches": None, "first_mismatch": "",
                     "method": "bit-exact", "success": False, "error": ""}
    t_all = time.time()
    try:
        if s.get("HLSMITH_RTL_CHECK") == "none":
            raise CheckError("RTL check is disabled (HLSMITH_RTL_CHECK=none); set HLSMITH_RTL_CHECK=verilator or cosim to run it")
        if s.get("HLSMITH_RTL_CHECK") == "cosim":
            _cosim_check(d, s, summary)
            summary["wall_s_total"] = round(time.time() - t_all, 1)
            return summary
        ws = d.parent.parent
        task = json.loads((ws / "task.json").read_text())
        top = task["top"]
        summary["top"] = top
        prev = json.loads((d / "synth_summary.json").read_text()) if (d / "synth_summary.json").exists() else {}
        sw = stack.enter_context(workdirs.synth_project(d, prev, s))
        proj = sw / "hls_proj"
        if not proj.is_dir():
            raise CheckError(f"no synthesized project at {proj}; run the synth job first")
        work = d / "rtlcheck_work"
        shutil.rmtree(work, ignore_errors=True)
        work.mkdir(parents=True)
        if workdirs.pack_mode(s):               # the heavy files go to scratch; only logs and results stay in <exp>/rtlcheck_work
            keep_dir, _scratch_work = work, stack.enter_context(workdirs.scratch(s, f"{d.name}_rtl"))
            stack.callback(lambda: [shutil.copy(f, keep_dir / f.name) for pat in workdirs.LOG_PATTERNS for f in _scratch_work.glob(pat)])
            work = _scratch_work
        verilator = _verilator(s)
        wall: dict = summary.setdefault("wall_s", {})

        # 1. test vectors from Vitis
        t = time.time()
        sol = generate_test_vectors(work, proj, task, ws, work / "setup.log")
        wall["cosim_setup"] = round(time.time() - t, 1)
        try:
            lay = tv.parse_layout(sol, top)
        except tv.Unsupported as e:
            raise CheckError(f"unsupported design: {e}")
        summary["transactions"] = lay.transactions
        summary["bundles"] = {b.name: {"data_bits": b.wbytes * 8, "args": b.args, "written": b.has_write} for b in lay.bundles}

        # 2. RTL
        vdir = sol / "syn" / "verilog"
        top_v = vdir / f"{top}.v"
        if not top_v.is_file():
            raise CheckError(f"{top_v.name} not found in syn/verilog")
        ports = PORT_RE.findall(top_v.read_text(errors="replace"))
        names = {b.name for b in lay.bundles}
        extra = [p for p in ports if p not in ("ap_clk", "ap_rst_n", "interrupt") and not CTRL_PORT_RE.match(p)
                 and not any(p.startswith(f"m_axi_{n}_") for n in names)]
        if extra:
            raise CheckError("unsupported design: top-level ports other than clock, reset, interrupt, s_axi_control and "
                             f"m_axi: {', '.join(extra[:8])}{' ...' if len(extra) > 8 else ''}")
        rtl = work / "rtl"
        rtl.mkdir()
        for f in vdir.iterdir():
            if f.suffix in (".v", ".sv", ".vh", ".dat", ".tcl"):
                shutil.copy(f, rtl / f.name)
        ips = rtl_prep.generate_fp_ip_models(rtl)
        summary["fp_ip"] = {k: (v if isinstance(v, str) else f"{v[0]} latency {v[1]}") for k, v in ips.items()}
        summary["nba_files_fixed"] = rtl_prep.fix_combinational_nba(rtl)
        bad = [k for k, v in ips.items() if v == "unsupported"]
        if bad:
            raise CheckError(f"unsupported design: IP without a behavioural model (only fp32/fp64 add, sub, mul, div are covered): {bad}")

        # 3. testbench inputs: memory layout and the registers of every transaction
        base, bund = 0x10000, []
        for b in lay.bundles:
            size = _tv_image_bytes(lay.tv_in(b.name), b.wbytes)
            tvo = lay.tv_out(b.name) if b.has_write else None
            if tvo and not tvo.is_file():
                raise CheckError(f"the kernel writes bundle {b.name} but Vitis wrote no reference output for it")
            bund.append({"name": b.name, "wbytes": b.wbytes, "base": base, "tv_in": str(lay.tv_in(b.name)),
                         "tv_out": str(tvo) if tvo else None})
            base += (size + 0xFFFF + 0x10000) & ~0xFFFF
        base_of = {b["name"]: b["base"] for b in bund}
        regdir = work / "regs"
        regdir.mkdir()
        vals = {r.arg: tv.read_arg_values(lay, r.arg) for r in lay.regs}
        for t_i in range(lay.transactions):
            lines = []
            for r in lay.regs:
                v = vals[r.arg][t_i] + (base_of[r.bundle] if r.bundle else 0)
                lines += [f"{r.addr + 4 * k:x} {(v >> (32 * k)) & 0xFFFFFFFF:x}" for k in range(r.words)]
            (regdir / f"regs_t{t_i}.txt").write_text("\n".join(lines) + "\n")

        fp = [v for v in ips.values() if not isinstance(v, str)]
        fp_bits = 0
        if os.getenv("HLSMITH_RTL_CHECK_FLOAT", "auto").lower() in ("float32", "32"):
            fp_bits = 32
        elif os.getenv("HLSMITH_RTL_CHECK_FLOAT", "auto").lower() in ("float64", "64"):
            fp_bits = 64
        elif os.getenv("HLSMITH_RTL_CHECK_FLOAT", "auto").lower() == "auto" and fp:
            fp_bits = 64 if all("64" in v[0] for v in fp) else 32
        (work / "tb.cpp").write_text(tb_gen.generate_tb(top, bund, lay.transactions, fp_bits))

        # 4. build
        env = _clean_env()
        dpi_o = work / "fp_dpi.o"
        rc, _ = _run(["gcc", "-O2", "-ffp-contract=off", "-fno-fast-math", "-c", str(HERE / "fp_dpi.c"), "-o", str(dpi_o)],
                     work / "dpi_build.log", env=env)
        if rc:
            raise CheckError("cannot compile fp_dpi.c with gcc; see rtlcheck_work/dpi_build.log")
        vfiles = sorted(str(f) for f in rtl.iterdir() if f.suffix in (".v", ".sv"))
        jobs = os.getenv("SLURM_CPUS_PER_TASK") or str(os.cpu_count() or 4)
        cmd = [verilator, "--cc", "--exe", "--build", "-j", jobs, "--top-module", top, "--no-timing", "-O3",
               "--x-assign", "fast", "--Mdir", str(work / "obj_dir"), "-y", str(rtl), "-LDFLAGS", str(dpi_o),
               "-MAKEFLAGS", "OPT_FAST=-O2", *WARN, "-f", str(work / "verilator_files.f")]
        # a big design has thousands of RTL files: pass them in an argument file, not on the command line (ARG_MAX)
        (work / "verilator_files.f").write_text("\n".join([str(work / "tb.cpp"), *vfiles]) + "\n")
        rc, wall["verilator_build"] = _run(cmd, work / "verilator_build.log", env=env,
                                           timeout=int(os.getenv("HLSMITH_RTL_CHECK_BUILD_TIMEOUT", "3000")))
        exe = work / "obj_dir" / f"V{top}"
        if rc or not exe.exists():
            tail = (work / "verilator_build.log").read_text(errors="replace").strip().splitlines()[-3:]
            raise CheckError("Verilator build failed (rtlcheck_work/verilator_build.log): " + " | ".join(tail)[:400])

        # 5. run
        lat = (prev.get("csynth") or {}).get("latency_cycles_worst") or (prev.get("csynth") or {}).get("latency_cycles")
        max_cycles = int(os.getenv("HLSMITH_RTL_CHECK_MAX_CYCLES", "0")) or (10 * int(lat) + 1_000_000 if lat else 2_000_000_000)
        summary["max_cycles_per_transaction"] = max_cycles
        rc, wall["simulate"] = _run(
            [str(exe), str(regdir), str(work), str(max_cycles), os.getenv("HLSMITH_RTL_CHECK_HEARTBEAT", "1000000"),
             os.getenv("HLSMITH_RTL_CHECK_RTOL", "1e-4"), os.getenv("HLSMITH_RTL_CHECK_ATOL", "1e-6"),
             str(sol / "sim" / "tv" / "rtldatafile")],
            work / "simulate.log", cwd=rtl, env=env, timeout=int(os.getenv("HLSMITH_RTL_CHECK_TIMEOUT", "3000")))
        res_f = work / "result.txt"
        if not res_f.exists():
            tail = (work / "simulate.log").read_text(errors="replace").strip().splitlines()[-3:]
            raise CheckError(f"the Verilator testbench produced no result (rc={rc}): " + " | ".join(tail)[:400])
        res = dict(l.split("=", 1) for l in res_f.read_text().splitlines() if "=" in l)
        if res["status"] != "done":
            raise CheckError(f"the RTL did not finish ({res['status']} after {max_cycles} cycles in one transaction); "
                             "the design hangs, or HLSMITH_RTL_CHECK_MAX_CYCLES is too small")
        words, bad = int(res["compared_words"]), int(res["mismatches"])
        rel_bad = int(res["rel_mismatches"])
        cyc = [int(v) for k, v in res.items() if re.fullmatch(r"cycles_t\d+", k)]
        summary.update(success=True, compared_words=words, mismatches=bad, first_mismatch=res["first_mismatch"],
                       bit_exact_correct=(bad == 0 and words > 0 and res["length_differences"] == "0"),
                       rtl_cycles=sum(cyc), rtl_cycles_per_transaction=cyc,
                       cycles_note="cycle count of this testbench's latency-free AXI memory; use LightningSim for cycles",
                       out_of_range_axi_bytes=int(res["out_of_range_axi_bytes"]))
        if fp_bits:
            summary.update(relative_error={"element_bits": fp_bits, "rtol": float(os.getenv("HLSMITH_RTL_CHECK_RTOL", "1e-4")),
                                           "atol": float(os.getenv("HLSMITH_RTL_CHECK_ATOL", "1e-6")),
                                           "mismatching_words": rel_bad, "max_rel_error": float(res["max_rel_error"])})
        same = summary["bit_exact_correct"]
        summary["rtl_vs_c"] = "bit-exact"
        if not same and fp_bits and rel_bad == 0 and words > 0 and res["length_differences"] == "0":
            same = True
            summary["rtl_vs_c"] = f"relative-error (float{fp_bits}; bit-exact comparison failed in {bad} words)"
        summary["rtl_vs_c_correct"] = same

        # 6. the C testbench's own verdict on the RTL outputs: Vitis' post-check program (built by cosim_design -setup)
        #    runs the testbench with the RTL's memory images in place of the C kernel's outputs
        pc = sol / "sim" / "wrapc_pc"
        if not (pc / "cosim.pc.exe").is_file():
            raise CheckError("cosim_design -setup built no post-check program (sim/wrapc_pc/cosim.pc.exe)")
        from ..flow import hls_eval
        t = time.time()
        out, timed_out = hls_eval._run_vitis_cmd(f"cd {pc} && ./cosim.pc.exe; echo RTLCHECK_PC_RC=$?",
                                                 hls_eval.COSIM_TIMEOUT)
        wall["testbench_on_rtl_output"] = round(time.time() - t, 1)
        (work / "testbench_on_rtl_output.log").write_text(out)
        if timed_out:
            raise CheckError("the C testbench on the RTL outputs timed out; see rtlcheck_work/testbench_on_rtl_output.log")
        m = re.search(r"RTLCHECK_PC_RC=(\d+)", out)
        pc_rc = int(m.group(1)) if m else -1
        failed = re.search(task.get("fail_regex", r"Failed with ([1-9]\d*) errors!"), out)
        passed = re.search(task.get("pass_regex", r"^Passed!$"), out, re.M) is not None and failed is None and pc_rc == 0
        summary["testbench_verdict"] = "passed" if passed else "failed"
        summary["testbench_line"] = "Passed!" if passed else (failed.group(0) if failed else f"no pass line (exit code {pc_rc})")
        hard = res["length_differences"] != "0" or int(res["out_of_range_axi_bytes"]) > 0
        ok, how = decide(bool(passed), same, hard, words, bad)
        if words == 0:
            summary["error"] = "no written memory bundle was compared"
        if hard:
            summary["error"] = "the RTL wrote a different number of words than the C kernel, or accessed memory outside the buffers"
        summary["rtl_equals_c"] = same
        summary["method"] = how
        summary["correct"] = ok
        if os.getenv("HLSMITH_RTL_CHECK_KEEP", "0") not in ("1", "true"):
            shutil.rmtree(work / "obj_dir", ignore_errors=True)
    except CTestbenchFailed as e:
        log = str(e)
        failed = re.search(task.get("fail_regex", r"Failed with ([1-9]\d*) errors!"), log)
        summary.update(success=True, correct=False, testbench_verdict="failed",
                       testbench_line=failed.group(0) if failed else "C testbench returned a nonzero value",
                       method="the C testbench already fails on the C kernel (csim); Vitis stops cosim_design there, so the RTL was not simulated",
                       error="")
    except CheckError as e:
        summary["error"] = str(e)
    except Exception as e:  # noqa: BLE001
        summary["error"] = f"{type(e).__name__}: {e}"
    summary["wall_s_total"] = round(time.time() - t_all, 1)
    return summary


def write_summary(d: Path, summary: dict) -> str:
    (d / "rtlcheck_summary.json").write_text(json.dumps(summary, indent=1, default=str))
    flat = "\n".join(f"{k}={v}" for k, v in summary.items())
    (d / "rtlcheck_summary.txt").write_text(flat + "\n")
    return flat


def main(argv: list[str]) -> int:
    if not argv or argv[0] in ("-h", "--help"):
        print(__doc__)
        return 2
    d = Path(argv[0]).resolve()
    summary = run_check(d)
    print(write_summary(d, summary))
    if not summary["success"]:
        return 2
    return 0 if summary["correct"] else 1
