"""Where jobs run. `LocalRunner` (default) runs them on this machine; `SlurmRunner` submits them with sbatch.

Both expose the same three calls, so the agent's `bin/hls submit|wait|result` commands do not care:
    submit(exp_dir, mode) -> job id      wait(job_id, seconds) -> state      state(job_id) -> state
States: PENDING, RUNNING, COMPLETED, FAILED, TIMEOUT.
Each job runs `python -m hlsmith.jobs <exp_dir> <mode>` and writes `<exp_dir>/<mode>_summary.json`.
"""
from __future__ import annotations

import os
import shlex
import subprocess
import sys
import time
from pathlib import Path

from .config import REPO, Settings


def _job_command(s: Settings, exp_dir: Path, mode: str) -> str:
    """The shell line a job runs: pre-command, tool settings, optional wrapper, then the job module."""
    parts = []
    if s.get("HLSMITH_PRE_CMD"):
        parts.append(s.get("HLSMITH_PRE_CMD"))
    for key in ("HLSMITH_VITIS_SETTINGS", "HLSMITH_VIVADO_SETTINGS"):
        if s.get(key):
            parts.append(f"source {shlex.quote(s.get(key))} >/dev/null")
    run = f"{shlex.quote(sys.executable)} -m hlsmith.jobs {shlex.quote(str(exp_dir))} {mode}"
    if s.get("HLSMITH_WRAPPER_CMD"):
        run = f"{s.get('HLSMITH_WRAPPER_CMD')} bash -c {shlex.quote(run)}"
    parts.append(f"cd {shlex.quote(str(REPO))} && PYTHONPATH={shlex.quote(str(REPO))} {run}")
    return "\n".join(parts)


class LocalRunner:
    def __init__(self, s: Settings):
        self.s = s
        self.max_jobs = max(1, int(s.get("HLSMITH_LOCAL_JOBS", "2")))
        self._procs: dict[int, subprocess.Popen] = {}     # children started by this process; polled so they get reaped

    def _alive(self, pid: int) -> bool:
        proc = self._procs.get(pid)
        if proc is not None:
            if proc.poll() is not None:                   # finished: reaped now, so it is not left as a zombie
                self._procs.pop(pid, None)
                return False
            return True
        try:
            os.kill(pid, 0)                                # started by another process (e.g. an earlier `bin/hls` call)
            return True
        except OSError:
            return False

    def _running(self, exp_dir: Path) -> int:
        n = 0
        for p in exp_dir.parent.glob("*/job.pid"):
            try:
                n += self._alive(int(p.read_text()))
            except ValueError:
                pass
        return n

    def submit(self, exp_dir: Path, mode: str) -> str:
        while self._running(exp_dir) >= self.max_jobs:      # at most HLSMITH_LOCAL_JOBS at once; the rest wait here
            time.sleep(5)
        script = exp_dir / f"{mode}.sh"
        script.write_text("#!/bin/bash\nset -o pipefail\n" + _job_command(self.s, exp_dir, mode) + "\n")
        out = open(exp_dir / f"{mode}.out", "w")
        proc = subprocess.Popen(["bash", str(script)], stdout=out, stderr=subprocess.STDOUT, start_new_session=True)
        self._procs[proc.pid] = proc
        (exp_dir / "job.pid").write_text(str(proc.pid))
        (exp_dir / "job.id").write_text(f"local-{proc.pid}")
        return f"local-{proc.pid}"

    def state(self, job_id: str, exp_dir: Path) -> str:
        if self._alive(int(job_id.split("-")[1])):
            return "RUNNING"
        return "COMPLETED" if any(exp_dir.glob("*_summary.json")) else "FAILED"

    def wait(self, job_id: str, exp_dir: Path, seconds: int = 540) -> str:
        t0 = time.time()
        while time.time() - t0 < seconds:
            st = self.state(job_id, exp_dir)
            if st != "RUNNING":
                return st
            time.sleep(5)
        return "RUNNING"


class SlurmRunner:
    def __init__(self, s: Settings):
        self.s = s

    def submit(self, exp_dir: Path, mode: str) -> str:
        s = self.s
        lines = ["#!/bin/bash", f"#SBATCH --job-name=hlsmith_{exp_dir.name}_{mode}", f"#SBATCH --account={s.get('HLSMITH_SLURM_ACCOUNT')}",
                 f"#SBATCH --cpus-per-task={s.get('HLSMITH_SLURM_CPUS')}", f"#SBATCH --mem={s.get('HLSMITH_SLURM_MEM')}",
                 f"#SBATCH --time={s.get('HLSMITH_SLURM_TIME')}", f"#SBATCH --output={exp_dir}/{mode}.out"]
        if s.get("HLSMITH_SLURM_PARTITION"):
            lines.append(f"#SBATCH --partition={s.get('HLSMITH_SLURM_PARTITION')}")
        script = exp_dir / f"{mode}.sbatch"
        script.write_text("\n".join(lines) + "\nset -o pipefail\n" + _job_command(s, exp_dir, mode) + "\n")
        cmd = ["sbatch", "--parsable"] + shlex.split(s.get("HLSMITH_SLURM_EXTRA")) + [str(script)]
        r = subprocess.run(cmd, capture_output=True, text=True)
        if r.returncode:
            raise RuntimeError("sbatch failed: " + r.stderr.strip())
        jid = r.stdout.strip().split(";")[0]
        (exp_dir / "job.id").write_text(f"slurm-{jid}")
        return f"slurm-{jid}"

    def state(self, job_id: str, exp_dir: Path | None = None) -> str:
        jid = job_id.split("-", 1)[1]
        out = subprocess.run(["sacct", "-X", "-n", "-P", "-j", jid, "-o", "State"], capture_output=True, text=True).stdout.split()
        st = (out[0] if out else "PENDING").split("+")[0]
        return {"COMPLETED": "COMPLETED", "RUNNING": "RUNNING", "PENDING": "PENDING", "TIMEOUT": "TIMEOUT"}.get(st, "FAILED" if st not in ("", "COMPLETING") else "RUNNING")

    def wait(self, job_id: str, exp_dir: Path | None = None, seconds: int = 540) -> str:
        t0 = time.time()
        while time.time() - t0 < seconds:
            st = self.state(job_id, exp_dir)
            if st not in ("PENDING", "RUNNING"):
                return st
            time.sleep(15)
        return self.state(job_id, exp_dir)


def get_runner(s: Settings | None = None):
    s = s or Settings.load()
    return SlurmRunner(s) if s.get("HLSMITH_RUNNER") == "slurm" else LocalRunner(s)
