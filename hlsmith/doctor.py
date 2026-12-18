"""`python -m hlsmith.doctor`: check that everything the configuration needs is present, and say what to fix.

It runs no synthesis. Exit code 0 means every tool the *chosen* backends need was found; 1 means something is missing. A warning (for example an
untested Vitis version) does not change the exit code.
A missing tool only matters if the configuration uses it (for example Slurm is not needed with HLSMITH_RUNNER=local).
"""
from __future__ import annotations

import json
import os
import re
import shlex
import shutil
import subprocess
import sys

from .config import Settings

OK, MISSING, SKIP, WARN = "ok", "MISSING", "not needed", "warning"
SUPPORTED_VITIS = ("2023.1", "2023.2")      # the report formats, LightningSim's m_axi model and the Verilator check are made for these
MIN_VERILATOR = (5, 44)                      # the Vitis HLS m_axi master needs Verilator >= 5.044
_VERSION = re.compile(r"(?<![\d.])(20\d\d\.\d)(?![\d])")


def vitis_version(s: Settings, exe: str) -> str | None:
    """The Vitis HLS version of `exe`: from its install path (.../2023.2/bin/...), else from the tool's own version output."""
    m = _VERSION.search(exe)
    if m:
        return m.group(1)
    flag = "-version" if exe.endswith("vitis_hls") else "--version"
    m = _VERSION.search(_shell(s, f"{shlex.quote(exe)} {flag} 2>&1 | head -n 5"))
    return m.group(1) if m else None


def _shell(settings: Settings, snippet: str) -> str:
    src = settings.get("HLSMITH_VITIS_SETTINGS")
    pre = f"source {shlex.quote(src)} >/dev/null 2>&1; " if src and os.path.isfile(src) else ""
    viv = settings.get("HLSMITH_VIVADO_SETTINGS")
    pre += f"source {shlex.quote(viv)} >/dev/null 2>&1; " if viv and os.path.isfile(viv) else ""
    r = subprocess.run(["bash", "-c", pre + snippet], capture_output=True, text=True, timeout=60)
    return r.stdout.strip()


def run_checks(s: Settings) -> list[dict]:
    rows: list[dict] = []

    def add(name, status, detail, fix=""):
        rows.append({"check": name, "status": status, "detail": detail, "fix": fix})

    add("python >= 3.9", OK if sys.version_info >= (3, 9) else MISSING, sys.version.split()[0], "use Python 3.9 or newer")

    settings_file = s.get("HLSMITH_VITIS_SETTINGS")
    if settings_file and not os.path.isfile(settings_file):
        add("Vitis settings script", MISSING, settings_file, "fix HLSMITH_VITIS_SETTINGS (path to settings64.sh)")
    tools = {t: _shell(s, f"command -v {t} || true") for t in ("vitis-run", "vitis_hls", "vivado")}
    need_hls = True   # csim always needs Vitis HLS
    need_viv = s.get("HLSMITH_SYNTH_BACKEND") == "vivado" or s.get("HLSMITH_CYCLES_BACKEND") == "cosim"
    hls_found = tools["vitis-run"] or tools["vitis_hls"]
    add("Vitis HLS (csim, csynth)", OK if hls_found else MISSING, hls_found or "not on PATH",
        "set HLSMITH_VITIS_SETTINGS to the Vitis 2023.1 or 2023.2 settings64.sh" if need_hls else "")
    if hls_found:
        ver = vitis_version(s, hls_found)
        if ver in SUPPORTED_VITIS:
            add("Vitis HLS version", OK, ver + ("" if ver == "2023.2" else " (our measurements were made with 2023.2)"))
        else:
            add("Vitis HLS version", WARN, ver or "not detected",
                "HLSmith is made for Vitis HLS " + " or ".join(SUPPORTED_VITIS) + "; with another version the numbers can be wrong or "
                "a step can fail. Compare a result with HLSMITH_CYCLES_BACKEND=cosim before trusting it")
    add("Vivado (RTL synthesis)", OK if tools["vivado"] else (MISSING if need_viv else SKIP),
        tools["vivado"] or "not on PATH",
        "set HLSMITH_VITIS_SETTINGS / HLSMITH_VIVADO_SETTINGS, or choose HLSMITH_SYNTH_BACKEND=csynth")

    if s.get("HLSMITH_CYCLES_BACKEND") == "lightningsim" or s.get("HLSMITH_ALLOW_FALLBACK") == "1":
        home = s.path("HLSMITH_LIGHTNINGSIM_HOME")
        found = bool(home and (home / "env" / "bin" / "lightningsim").exists())
        add("LightningSim (patched)", OK if found else MISSING, str(home),
            "run scripts/setup_lightningsim.sh, or choose HLSMITH_CYCLES_BACKEND=cosim")
    if s.get("HLSMITH_RTL_CHECK") == "verilator":
        exe = s.verilator() or ""
        detail, ok = "not found", False
        if exe:
            r = subprocess.run([exe, "--version"], capture_output=True, text=True)
            ok = r.returncode == 0
            detail = r.stdout.strip() if ok else f"{exe} does not run: {(r.stderr.strip().splitlines() or ['?'])[0][:140]}"
            m = re.search(r"Verilator (\d+)\.(\d+)", detail) if ok else None
            if ok and not (m and (int(m.group(1)), int(m.group(2))) >= MIN_VERILATOR):
                ok, detail = False, f"{detail} ({exe}) is older than {MIN_VERILATOR[0]}.{MIN_VERILATOR[1]:03d}, which the check needs"
        add("Verilator (RTL functional check)", OK if ok else MISSING, detail,
            "run scripts/setup_verilator.sh, set HLSMITH_VERILATOR_HOME, or set HLSMITH_RTL_CHECK=none")

    if s.get("HLSMITH_RUNNER") == "slurm":
        add("Slurm (sbatch)", OK if shutil.which("sbatch") else MISSING, shutil.which("sbatch") or "not found",
            "run on a Slurm login node, or set HLSMITH_RUNNER=local")
        add("Slurm account", OK if s.get("HLSMITH_SLURM_ACCOUNT") else MISSING, s.get("HLSMITH_SLURM_ACCOUNT") or "empty",
            "set HLSMITH_SLURM_ACCOUNT")
    else:
        add("Slurm", SKIP, "HLSMITH_RUNNER=local")

    agent = s.get("HLSMITH_AGENT")
    if agent == "claude-cli":
        add("Claude Code CLI", OK if shutil.which("claude") else MISSING, shutil.which("claude") or "not found",
            "install Claude Code and log in, or choose HLSMITH_AGENT=codex-cli|api")
    elif agent == "codex-cli":
        add("Codex CLI", OK if shutil.which("codex") else MISSING, shutil.which("codex") or "not found",
            "install the Codex CLI and log in, or choose HLSMITH_AGENT=claude-cli|api")
    else:
        key_env = s.get("HLSMITH_API_KEY_ENV")
        add("API key variable", OK if os.environ.get(key_env) else MISSING, f"{key_env} " + ("is set" if os.environ.get(key_env) else "is empty"),
            f"export {key_env}=... (the key is read from the environment and never written to disk by HLSmith)")
        try:
            import litellm  # noqa: F401
            add("litellm package", OK, "installed")
        except ImportError:
            add("litellm package", MISSING, "not installed", "pip install litellm")
        if not s.get("HLSMITH_MODEL"):
            add("HLSMITH_MODEL", MISSING, "empty", "set HLSMITH_MODEL to a model name the provider accepts")

    pack = s.get("HLSMITH_SKILL_PACK")
    if pack.lower() == "none":
        add("Skill pack", SKIP, "running without skills")
    else:
        p = s.path("HLSMITH_SKILL_PACK") if pack else None
        from .config import REPO
        p = p or REPO / "skills" / "hlsmith_skills.json"
        add("Skill pack", OK if p.is_file() else MISSING, str(p), "set HLSMITH_SKILL_PACK to a .json skill pack")
    return rows


def main(argv: list[str] | None = None) -> int:
    argv = sys.argv[1:] if argv is None else argv
    s = Settings.load()
    rows = run_checks(s)
    if "--json" in argv:
        print(json.dumps(rows, indent=1))
    else:
        w = max(len(r["check"]) for r in rows)
        for r in rows:
            print(f"[{r['status']:^10}] {r['check']:<{w}}  {r['detail']}")
            if r["status"] in (MISSING, WARN) and r["fix"]:
                print(f"{'':14}-> {r['fix']}")
        print(f"\nsynthesis: {s.get('HLSMITH_SYNTH_BACKEND')}   cycles: {s.get('HLSMITH_CYCLES_BACKEND')}   "
              f"runner: {s.get('HLSMITH_RUNNER')}   agent: {s.get('HLSMITH_AGENT')}")
    bad = [r for r in rows if r["status"] == MISSING]
    if bad and not "--json" in argv:
        print(f"\n{len(bad)} thing(s) to fix before running.")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
