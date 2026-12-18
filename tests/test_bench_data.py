import json
import re
from pathlib import Path

import pytest

BENCHES = sorted(p for p in (Path(__file__).resolve().parent.parent / "benches").iterdir() if p.is_dir())
CLUSTER_PATH = re.compile("/scr" + "atch/|/p" + "c2/|/ho" + "me/[a-z]|/opt/soft" + "ware")


def test_benches_present():
    names = {b.name for b in BENCHES}
    assert {"autosa_lud", "autosa_mm", "soda_blur", "soda_erosion", "soda_sobel2d"} <= names


@pytest.mark.parametrize("bench", BENCHES, ids=lambda p: p.name)
def test_bench_layout(bench):
    assert (bench / "baseline").is_dir()
    assert (bench / "AutoSA").is_dir() or (bench / "SODA").is_dir()
    assert (bench / "README.md").read_text().strip()
    task = json.loads((bench / "task.json").read_text())
    for key in ("name", "top", "brief", "part", "clock_ns", "device", "reference"):
        assert key in task, key
    assert (bench / "baseline" / task["reference"]).is_file()
    assert (bench / "baseline" / (task.get("seed") or task["reference"])).is_file()
    results = json.loads((bench / "results.json").read_text())
    assert "baseline" in results and ("AutoSA" in results or "SODA" in results)


@pytest.mark.parametrize("bench", BENCHES, ids=lambda p: p.name)
def test_no_cluster_paths(bench):
    for f in (bench / "results.json", bench / "task.json", bench / "README.md"):
        assert not CLUSTER_PATH.search(f.read_text()), f
