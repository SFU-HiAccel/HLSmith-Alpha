#!/bin/bash
# Build Verilator v5.044 (the version TAPA's Verilator flow pins; the Vitis HLS m_axi master needs >= 5.044).
#   bash scripts/setup_verilator.sh fetch    needs internet: shallow clone, and autoconf if the system lacks it (via micromamba)
#   bash scripts/setup_verilator.sh build    compiles and installs; no internet needed (it can run on a compute node)
#   bash scripts/setup_verilator.sh all      both
# Installs into $HLSMITH_VERILATOR_HOME (default third_party/verilator/install). The tools look there by default; set HLSMITH_VERILATOR_HOME only if you chose another folder.
set -euo pipefail
REPO=$(cd "$(dirname "$0")/.." && pwd)
VER=${VERILATOR_VERSION:-v5.044}
PREFIX=${HLSMITH_VERILATOR_HOME:-$REPO/third_party/verilator/install}; case "$PREFIX" in /*) ;; *) PREFIX=$REPO/${PREFIX#./};; esac
SRC=$PREFIX/../src-$VER; TOOLS=$PREFIX/../buildtools
phase=${1:-all}
fetch() {
  mkdir -p "$TOOLS" "$(dirname "$SRC")"
  [ -d "$SRC/.git" ] || git clone -q --depth 1 --branch "$VER" https://github.com/verilator/verilator.git "$SRC"
  if [ ! -x "$TOOLS/env/bin/help2man" ] && { ! command -v autoconf >/dev/null 2>&1 || ! command -v help2man >/dev/null 2>&1; }; then
    export MAMBA_ROOT_PREFIX=$TOOLS/mamba
    [ -x "$TOOLS/micromamba" ] || curl -Ls https://micro.mamba.pm/api/micromamba/linux-64/latest | tar -xj -C "$TOOLS" --strip-components=1 bin/micromamba
    "$TOOLS/micromamba" create -y -q -p "$TOOLS/env" -c conda-forge autoconf automake libtool m4 make help2man
  fi
}
build() {
  [ -d "$SRC/.git" ] || { echo "run '$0 fetch' first"; exit 1; }
  [ -d "$TOOLS/env/bin" ] && export PATH="$TOOLS/env/bin:$PATH"
  cd "$SRC"; unset VERILATOR_ROOT
  autoconf
  ./configure --prefix="$PREFIX"
  make -j"${SLURM_CPUS_PER_TASK:-$(nproc)}"
  make install
  "$PREFIX/bin/verilator" --version
  echo "installed: $PREFIX   (found by default if it is third_party/verilator/install; otherwise set HLSMITH_VERILATOR_HOME=$PREFIX)"
}
case "$phase" in fetch) fetch;; build) build;; all) fetch; build;; *) echo "usage: $0 fetch|build|all"; exit 2;; esac
