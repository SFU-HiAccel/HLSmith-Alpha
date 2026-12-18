#!/bin/bash
# Fetch LightningSim from its own repository, apply HLSmith's patches, and build it. Run once; needs internet.
#   bash scripts/setup_lightningsim.sh            (installs into $HLSMITH_LIGHTNINGSIM_HOME, default third_party/lightningsim/install)
# Nothing of LightningSim's code is stored in this repository: only third_party/lightningsim/patches/*.patch,
# the pinned upstream commit below, and the expected result (FORK_TREE.txt) that is checked after patching.
set -euo pipefail
REPO=$(cd "$(dirname "$0")/.." && pwd)
UPSTREAM=${LIGHTNINGSIM_UPSTREAM:-https://github.com/sharc-lab/LightningSim.git}
BASE=1abd9a6b679e07fceff79b6617eb993c465be6fd          # upstream commit the patches apply to (LightningSim v0.2.6 line)
T=${HLSMITH_LIGHTNINGSIM_HOME:-$REPO/third_party/lightningsim/install}
case "$T" in /*) ;; *) T=$REPO/${T#./};; esac
P=$REPO/third_party/lightningsim
mkdir -p "$T/bin" "$T/tmp"
export MAMBA_ROOT_PREFIX=$T/mamba CONDA_PKGS_DIRS=$T/mamba/pkgs      # keeps any user conda settings out of it
[ -x "$T/bin/micromamba" ] || curl -Ls https://micro.mamba.pm/api/micromamba/linux-64/latest | tar -xj -C "$T" bin/micromamba
[ -d "$T/env" ]     || "$T/bin/micromamba" create -y -p "$T/env"     --file "$P/env/lsim_env_explicit.txt"
[ -d "$T/rustenv" ] || "$T/bin/micromamba" create -y -p "$T/rustenv" --file "$P/env/rust_env_explicit.txt"
if [ ! -d "$T/src/.git" ]; then
  git clone --filter=blob:none "$UPSTREAM" "$T/src"
  git -C "$T/src" checkout -B hlsmith-patched "$BASE"
  git -C "$T/src" -c user.name=hlsmith -c user.email=hlsmith@localhost am "$P"/patches/*.patch
fi
TREE=$(git -C "$T/src" rev-parse 'HEAD^{tree}')
[ "$TREE" = "$(cat "$P/FORK_TREE.txt")" ] || { echo "patched tree $TREE differs from the expected $(cat "$P/FORK_TREE.txt")"; exit 1; }
echo "patched source matches FORK_TREE.txt (tree $TREE)"
export PATH="$T/rustenv/bin:$T/env/bin:$PATH" CARGO_HOME="$T/cargo" CARGO_TARGET_DIR="$T/cargo-target" TMPDIR="$T/tmp"
unset PYTHONPATH PIP_CONFIG_FILE
cd "$T/src/backend"
ORIG=$(grep -m1 '^CONDA_PREFIX = ' lightningsim/runner.py)
sed -i "s#^CONDA_PREFIX = Path(r\"\"\"[^\"]*\"\"\")#CONDA_PREFIX = Path(r\"\"\"$T/env\"\"\")#" lightningsim/runner.py
"$T/env/bin/python" -m pip install --no-deps --no-build-isolation --ignore-installed . 2>&1 | tail -n 3
git -C "$T/src" checkout -- backend/lightningsim/runner.py                    # leave the patched source tree unmodified
mkdir -p "$T/tmp/templates_build"
make -s -C "$T/src" CXX=x86_64-conda-linux-gnu-g++ AR=x86_64-conda-linux-gnu-ar DESTDIR="$T/tmp/templates_build"
cp "$T/tmp/templates_build"/{liblightningsimrt.a,fifo.ll.jinja,m_axi.ll.jinja} "$T/env/share/lightningsim/templates/"
cd / && "$T/env/bin/python" -c "import lightningsim._core as c, lightningsim.runner as r; print('installed', c.__file__, r.CONDA_PREFIX)"
echo "LightningSim ready in $T. Set HLSMITH_LIGHTNINGSIM_HOME=$T"
