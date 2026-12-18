"""One place that reads HLSmith settings.

Precedence: shell environment > `.env` next to the repo root > defaults. Nothing here touches the network or runs a
tool; `hlsmith.doctor` checks that the chosen tools exist.
"""
from __future__ import annotations

import os
import shutil
from dataclasses import dataclass
from pathlib import Path

REPO = Path(__file__).resolve().parent.parent

DEFAULTS = {
    "HLSMITH_PART": "xcu280-fsvh2892-2L-e",
    "HLSMITH_CLOCK_NS": "3.33",
    "HLSMITH_SYNTH_BACKEND": "vivado",
    "HLSMITH_CYCLES_BACKEND": "lightningsim",
    "HLSMITH_RTL_CHECK": "verilator",
    "HLSMITH_ALLOW_FALLBACK": "0",
    "HLSMITH_RUNNER": "local",
    "HLSMITH_LOCAL_JOBS": "2",
    "HLSMITH_WORK_DIR": "./work",
    "HLSMITH_WORK_MODE": "keep",
    "HLSMITH_LOCAL_TMP": "",
    "HLSMITH_SLURM_CPUS": "16",
    "HLSMITH_SLURM_MEM": "64G",
    "HLSMITH_SLURM_TIME": "03:00:00",
    "HLSMITH_AGENT": "claude-cli",
    "HLSMITH_BUDGET_CHECKS": "",
    "HLSMITH_BUDGET_HOURS": "",
    "HLSMITH_API_KEY_ENV": "ANTHROPIC_API_KEY",
    "HLSMITH_LIGHTNINGSIM_HOME": "./third_party/lightningsim/install",
    "HLSMITH_VERILATOR_HOME": "./third_party/verilator/install",
}
CHOICES = {
    "HLSMITH_SYNTH_BACKEND": ("vivado", "csynth"),
    "HLSMITH_CYCLES_BACKEND": ("lightningsim", "cosim"),
    "HLSMITH_RTL_CHECK": ("verilator", "cosim", "none"),
    "HLSMITH_RUNNER": ("local", "slurm"),
    "HLSMITH_WORK_MODE": ("keep", "pack"),
    "HLSMITH_AGENT": ("claude-cli", "codex-cli", "api"),
}


def _read_dotenv(path: Path) -> dict[str, str]:
    out: dict[str, str] = {}
    if not path.is_file():
        return out
    for line in path.read_text().splitlines():
        line = line.strip()
        if not line or line.startswith("#") or "=" not in line:
            continue
        k, v = line.split("=", 1)
        out[k.strip()] = os.path.expandvars(v.strip().strip('"').strip("'"))
    return out


@dataclass
class Settings:
    values: dict[str, str]

    @classmethod
    def load(cls, dotenv: Path | None = None, workspace: Path | None = None) -> "Settings":
        """Defaults < `.env` < shell environment < `<workspace>/settings.override` (KEY=VALUE lines, read every time, so a
        running session can be changed by editing that file: it applies to the jobs submitted afterwards)."""
        v = dict(DEFAULTS)
        v.update({k: x for k, x in _read_dotenv(dotenv or REPO / ".env").items() if x != ""})
        v.update({k: x for k, x in os.environ.items() if k.startswith("HLSMITH_") and x != ""})
        if workspace is not None:
            v.update({k: x for k, x in _read_dotenv(Path(workspace) / "settings.override").items() if x != ""})
        s = cls(v)
        for key, allowed in CHOICES.items():
            if s.get(key) not in allowed:
                raise ValueError(f"{key}={s.get(key)!r}: choose one of {', '.join(allowed)}")
        return s

    def get(self, key: str, default: str = "") -> str:
        return self.values.get(key, default)

    def path(self, key: str) -> Path | None:
        raw = self.get(key)
        if not raw:
            return None
        p = Path(raw).expanduser()
        return p if p.is_absolute() else (REPO / p).resolve()

    def flag(self, key: str) -> bool:
        return self.get(key).lower() in {"1", "true", "yes", "on"}

    def verilator(self) -> str | None:
        """The Verilator to use: the one built by `scripts/setup_verilator.sh` (HLSMITH_VERILATOR_HOME), else the one on PATH."""
        home = self.path("HLSMITH_VERILATOR_HOME")
        if home and (home / "bin" / "verilator").exists():
            return str(home / "bin" / "verilator")
        return shutil.which("verilator")

    def tool(self, name: str) -> str | None:
        """Path of an executable on PATH, or inside the Vitis/Vivado settings' install (found by `hlsmith.doctor`)."""
        return shutil.which(name)
