#!/bin/bash
# Cycle count of one Vitis HLS solution directory with the patched LightningSim.
#   scripts/run_lightningsim.sh SOLUTION_DIR [extra lightningsim args]
# Needs: HLSMITH_LIGHTNINGSIM_HOME (scripts/setup_lightningsim.sh), and the Vitis settings script sourced (XILINX_HLS set).
set -euo pipefail
REPO=$(cd "$(dirname "$0")/.." && pwd)
SOL=$(realpath "${1:?solution dir}"); shift
T=${HLSMITH_LIGHTNINGSIM_HOME:-$REPO/third_party/lightningsim/install}; case "$T" in /*) ;; *) T=$REPO/${T#./};; esac
ENV=$T/env
: "${XILINX_HLS:?source the Vitis settings64.sh first (HLSMITH_VITIS_SETTINGS)}"
export LSIM_AXI_MODEL="${LSIM_AXI_MODEL:-v2023}"          # the Vitis HLS 2023.2 m_axi model (our patches)
export TMPDIR="${HLSMITH_TMP_ROOT:-${TMPDIR:-/tmp}}"; mkdir -p "$TMPDIR"
CFG="$TMPDIR/axi_cfg.$$.json"
python3 "$REPO/hlsmith/cycles/axi_cfg.py" "$SOL" "$CFG" >&2
export LSIM_AXI_IFCFG="$CFG" LSIM_IO_OUT="${LSIM_IO_OUT:-}" LSIM_STALLS_OUT="${LSIM_STALLS_OUT:-}"
export PATH="$ENV/bin:$PATH"
# LightningSim drops LD_LIBRARY_PATH, but the testbench it links needs the env's libstdc++: give it as an rpath.
unset LD_LIBRARY_PATH PYTHONPATH; export LDFLAGS="-Wl,-rpath,$ENV/lib${LDFLAGS:+ $LDFLAGS}"
trap 'rm -f "$CFG"' EXIT
if [ -n "$LSIM_IO_OUT" ]; then cd / && python "$REPO/hlsmith/cycles/lsim_io.py" "$SOL" "$LSIM_IO_OUT"; exit $?; fi
if [ -n "$LSIM_STALLS_OUT" ]; then cd / && python "$REPO/hlsmith/cycles/lsim_stalls.py" "$SOL" "$LSIM_STALLS_OUT"; exit $?; fi
lightningsim --cli "$SOL" "$@"
