"""Where a job's big work folders live, and what is kept of them.

A csynth, Vivado, csim, cosim or Verilator run leaves a project of tens of thousands of files (`.autopilot` alone can hold
100,000). On a cluster file system with a file-count quota that adds up. With `HLSMITH_WORK_MODE=pack`:

* each job runs in a scratch folder (`HLSMITH_LOCAL_TMP`, else `$SLURM_TMPDIR`, else the system temp folder) that is deleted at the end;
* a successful `synth` keeps the project as one archive, `<exp>/synth_project.tar.gz` (without `impl/`, `csim/` and `sim/`), and the reports
  in `<exp>/reports/`; `cycles` and `rtlcheck` unpack it into their own scratch folder;
* `rtlcheck` and the cosim fallback keep only their logs and result files.

`HLSMITH_WORK_MODE=keep` (the default) leaves every work folder in `<exp>/` as before. `clean_experiment` turns a kept folder into the packed form.
"""
from __future__ import annotations

import contextlib
import os
import shutil
import tarfile
import tempfile
import time
from pathlib import Path

ARCHIVE = "synth_project.tar.gz"
_SKIP = ("/impl/", "/csim/", "/sim/")
_REPORT_FILES = ("csynth.rpt", "csynth.xml", "export_syn.xml")
LOG_PATTERNS = ("*.log", "result.txt", "*.rpt")


def pack_mode(s) -> bool:
    return s.get("HLSMITH_WORK_MODE") == "pack"


def local_root(s) -> Path:
    raw = s.get("HLSMITH_LOCAL_TMP") or os.environ.get("SLURM_TMPDIR") or str(Path(tempfile.gettempdir()) / "hlsmith")
    p = Path(raw).expanduser()
    p.mkdir(parents=True, exist_ok=True)
    return p


@contextlib.contextmanager
def scratch(s, prefix: str):
    """A scratch folder, removed at the end."""
    p = Path(tempfile.mkdtemp(prefix=prefix + "_", dir=local_root(s)))
    try:
        yield p
    finally:
        shutil.rmtree(p, ignore_errors=True)


@contextlib.contextmanager
def work_for(d: Path, mode: str, s):
    """The work folder of a job: `<exp>/<mode>_work` in keep mode, a scratch folder (deleted afterwards) in pack mode."""
    if pack_mode(s):
        with scratch(s, f"{d.name}_{mode}") as p:
            yield p
    else:
        p = d / f"{mode}_work"
        p.mkdir(parents=True, exist_ok=True)
        yield p


def pack_project(work: Path, d: Path) -> dict:
    """Archive the csynth project of `work` into `<d>/synth_project.tar.gz` and copy its reports to `<d>/reports/`."""
    rep = d / "reports"
    rep.mkdir(exist_ok=True)
    for name in _REPORT_FILES:
        for f in work.rglob(name):
            if "/csim/" not in str(f):
                shutil.copy(f, rep / name)
    for f in list(work.glob("*.log")) + list(work.glob("hls_proj/*.log")):
        shutil.copy(f, rep / f.name)
    for f in work.rglob("*_export.rpt"):
        shutil.copy(f, rep / f.name)

    def keep(ti: tarfile.TarInfo):
        return None if any(x in "/" + ti.name + "/" for x in _SKIP) else ti

    (work / "ORIGIN").write_text(str(work))          # the project files name this folder; unpack_into rewrites it
    out = d / ARCHIVE
    tmp = d / (ARCHIVE + ".part")
    with tarfile.open(tmp, "w:gz", compresslevel=3) as tf:
        for item in sorted(work.iterdir()):
            tf.add(item, arcname=item.name, filter=keep)
    tmp.replace(out)
    return {"archive": str(out), "bytes": out.stat().st_size}


def unpack_into(arc: Path, dest: Path) -> None:
    """Unpack an archive of `pack_project` into `dest` and rewrite the folder it was made in (ORIGIN) to `dest` in its text files:
    Vitis stores absolute paths (the kernel source, the testbench) in hls.app, the solution data and the database."""
    with tarfile.open(arc) as tf:
        tf.extractall(dest, filter="data") if hasattr(tarfile, "data_filter") else tf.extractall(dest)
    f = dest / "ORIGIN"
    if not f.exists():
        return
    old, new = f.read_text().strip().encode(), str(dest).encode()
    for root, _dirs, files in os.walk(dest):
        for n in files:
            p = os.path.join(root, n)
            try:
                b = Path(p).read_bytes()
            except OSError:
                continue
            if old in b:
                Path(p).write_bytes(b.replace(old, new))


@contextlib.contextmanager
def synth_project(d: Path, prev: dict, s):
    """A folder that contains `hls_proj/` of the synthesized experiment: unpacked into scratch, or the kept work folder."""
    arc = d / ARCHIVE
    if prev.get("project_archive") and arc.exists():
        with scratch(s, f"{d.name}_proj") as p:
            unpack_into(arc, p)
            yield p
    else:
        yield Path(prev.get("work_dir") or (d / "synth_work"))


def slim(work: Path, patterns=LOG_PATTERNS) -> None:
    """Delete everything in `work` except the files that match `patterns`."""
    keep = {f for pat in patterns for f in work.glob(pat)}
    for item in work.iterdir():
        if item in keep:
            continue
        shutil.rmtree(item, ignore_errors=True) if item.is_dir() and not item.is_symlink() else item.unlink(missing_ok=True)


def _newest(path: Path) -> float:
    t = path.stat().st_mtime
    for root, dirs, files in os.walk(path):
        for n in files:
            try:
                t = max(t, os.lstat(os.path.join(root, n)).st_mtime)
            except OSError:
                pass
    return t


def clean_experiment(d: Path, min_age_s: float = 3600, dry_run: bool = False) -> dict:
    """Turn the work folders of one experiment into the packed form: synth_work -> archive + reports, the others -> logs only.

    A folder changed in the last `min_age_s` seconds is left alone (a job may still use it). Returns what was done."""
    import json
    done: dict = {"packed": False, "removed": []}
    now = time.time()
    sw = d / "synth_work"
    ss = d / "synth_summary.json"
    if sw.is_dir() and now - _newest(sw) > min_age_s:
        if ss.exists():
            summ = json.loads(ss.read_text())
            if summ.get("success") and not summ.get("project_archive") and (sw / "hls_proj" / "sol1").is_dir():
                if not dry_run:
                    pack_project(sw, d)
                    summ["project_archive"] = ARCHIVE
                    summ["work_dir"] = ""
                    ss.write_text(json.dumps(summ, indent=1, default=str))
                done["packed"] = True
            if summ.get("success") is False or summ.get("project_archive") or done["packed"]:
                if not dry_run:
                    shutil.rmtree(sw, ignore_errors=True)
                done["removed"].append("synth_work")
    for name in ("csim_work", "cosim_work", "rtlcheck_work"):
        w = d / name
        if w.is_dir() and now - _newest(w) > min_age_s:
            if not dry_run:
                if name == "csim_work":
                    shutil.rmtree(w, ignore_errors=True)
                else:
                    slim(w)
            done["removed"].append(name)
    return done
