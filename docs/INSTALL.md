# Install and first run

HLSmith-Alpha needs Python 3.9 or newer and has no required Python packages. Everything else is a tool it calls.

## Quick start on a local machine

```bash
cp .env.example .env              # set HLSMITH_VITIS_SETTINGS to the Vitis 2023.1 or 2023.2 settings64.sh
python -m hlsmith.doctor          # shows what is found and what is missing, with a fix for each item
bash scripts/setup_lightningsim.sh    # once
bash scripts/setup_verilator.sh all   # once, only for the RTL functional check
```

HLSmith-Alpha runs from a checkout of this repository: the prompts, skill pack and benches are files in the checkout, not part of the Python package. `pip install -e .` (an editable install) works from any folder; a regular `pip install .` would not find those files.

Settings come from the shell environment first, then `.env` in the repository root, then the defaults. All variables are listed in `.env.example`; `hlsmith/flow/ENV_VARS.md` describes the lower-level Vitis variables.

Jobs run on the local machine by default (`HLSMITH_RUNNER=local`, at most `HLSMITH_LOCAL_JOBS` at once, default 2).

## Optional: a Slurm cluster

Set `HLSMITH_RUNNER=slurm`, `HLSMITH_SLURM_ACCOUNT` and, if needed, `HLSMITH_SLURM_PARTITION`, `HLSMITH_SLURM_CPUS`, `HLSMITH_SLURM_MEM`, `HLSMITH_SLURM_TIME` and `HLSMITH_SLURM_EXTRA`. Each job is then submitted with `sbatch`. Make `HLSMITH_SLURM_TIME` at least as long as the timeouts the designs are expected to need (see below). Use `HLSMITH_PRE_CMD` for `module load` lines and `HLSMITH_WRAPPER_CMD` for a container prefix.

**File-count quotas.** A csynth or Vivado run leaves tens of thousands of files (`.autopilot` alone can hold 100,000). With `HLSMITH_WORK_MODE=pack` every job runs in a scratch folder (`HLSMITH_LOCAL_TMP`, else `$SLURM_TMPDIR`, else the system temp folder; point it at node-local disk) that is deleted at the end. A successful `synth` keeps the project as one archive, `exp/<name>/synth_project.tar.gz` (without `impl/`, `csim/` and `sim/`), and its reports in `exp/<name>/reports/`; `cycles`, `rtlcheck` and `bin/hls diag` unpack the archive into their own scratch folder. `bin/hls clean [--keep TAG] [--min-age HOURS]` converts the work folders of experiments made in the default `keep` mode in the same way.

## Tools and how the doctor checks them

`python -m hlsmith.doctor` runs no synthesis. It prints one line per check and exits with 1 if anything the chosen configuration needs is missing, 0 otherwise (`--json` prints the rows as JSON).

| Check | Needed when | How it is checked |
|---|---|---|
| Python >= 3.9 | always | interpreter version |
| Vitis settings script | `HLSMITH_VITIS_SETTINGS` is set | the file exists |
| Vitis HLS (csim, csynth) | always | `vitis-run` or `vitis_hls` is on PATH after sourcing the settings |
| Vitis HLS version | always (a warning, not a failure) | 2023.1 or 2023.2, read from the install path or the tool's version output; other versions get a warning |
| Vivado (RTL synthesis) | `HLSMITH_SYNTH_BACKEND=vivado` or `HLSMITH_CYCLES_BACKEND=cosim` | `vivado` on PATH |
| LightningSim (patched) | `HLSMITH_CYCLES_BACKEND=lightningsim` (or fallback allowed) | `bin/` exists in `HLSMITH_LIGHTNINGSIM_HOME` |
| Verilator | `HLSMITH_RTL_CHECK=verilator` (with `cosim` or `none` it is not needed) | `verilator --version` runs (PATH or `HLSMITH_VERILATOR_HOME`) |
| Slurm (sbatch), Slurm account | `HLSMITH_RUNNER=slurm` | `sbatch` on PATH; account set. With the local runner the row says "not needed". |
| Agent | always | `claude` / `codex` on PATH; for `api`: the key variable named by `HLSMITH_API_KEY_ENV`, the `litellm` package and `HLSMITH_MODEL` |
| Skill pack | unless `HLSMITH_SKILL_PACK=none` | the pack file exists |

If a main tool is missing, jobs stop with a message. They use the second option instead only when `HLSMITH_ALLOW_FALLBACK=1`.

## LightningSim

`bash scripts/setup_lightningsim.sh` creates its own micromamba environments, clones LightningSim from its repository at a pinned commit, applies the patches in `third_party/lightningsim/patches/`, checks the result against `third_party/lightningsim/FORK_TREE.txt`, and installs under `HLSMITH_LIGHTNINGSIM_HOME` (default `third_party/lightningsim/install`). `scripts/run_lightningsim.sh SOLUTION_DIR` gives the cycle count of one Vitis HLS solution directory.

## Verilator

`bash scripts/setup_verilator.sh fetch|build|all` builds Verilator v5.044 into `HLSMITH_VERILATOR_HOME` (default `third_party/verilator/install`, where the tools look for it first; a `verilator` on PATH is used otherwise, if it is 5.044 or newer). `fetch` needs internet; `build` does not and can be run on a compute node. If you built it somewhere else, set `HLSMITH_VERILATOR_HOME` to that folder. See `hlsmith/rtlcheck/README.md`.

The RTL check compiles a simulator with the C++ compiler and then runs it. Both steps must see the same C++ runtime (`libstdc++`). If a newer compiler is loaded through a module system for the check but the Vitis settings script then resets `LD_LIBRARY_PATH`, the simulator can fail at start-up with `GLIBCXX_3.4.xx not found`. Fix it by running the job with the same compiler and library paths for the build and for the run (for example, do not load a compiler module in `HLSMITH_PRE_CMD`, or add its library folder to `LD_LIBRARY_PATH` after sourcing the Vitis settings). The Verilator binary itself also needs `libatomic.so.1` on the machine that runs it.

## Timeouts

Upper limits for one Vitis HLS step, in seconds: `HLSMITH_CSIM_TIMEOUT` (default 4 h), `HLSMITH_SYNTH_TIMEOUT` (12 h), `HLSMITH_COSIM_TIMEOUT` (7 days). Other limits have their own variables, for example `HLSMITH_LIGHTNINGSIM_TIMEOUT` (3600 s), `HLSMITH_VIVADO_TIMEOUT` (14400 s) and `HLSMITH_RTL_CHECK_TIMEOUT` (3000 s).

## Running the tests

```bash
pip install pytest
python -m pytest -q tests          # needs no Vitis, Vivado, Verilator, LightningSim or network
```
