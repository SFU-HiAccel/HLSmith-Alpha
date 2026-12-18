import json
import tarfile
from pathlib import Path

from hlsmith import workdirs
from hlsmith.config import Settings


def _settings(tmp_path, mode):
    (tmp_path / "settings.override").write_text(f"HLSMITH_WORK_MODE={mode}\nHLSMITH_LOCAL_TMP={tmp_path / 'local'}\n")
    return Settings.load(workspace=tmp_path)


def _fake_work(w: Path):
    sol = w / "hls_proj" / "sol1"
    (sol / "syn" / "report").mkdir(parents=True)
    (sol / "syn" / "verilog").mkdir(parents=True)
    (sol / ".autopilot" / "db").mkdir(parents=True)
    (sol / "impl" / "ip").mkdir(parents=True)
    (sol / "csim" / "build").mkdir(parents=True)
    (sol / "syn" / "report" / "csynth.rpt").write_text("rpt")
    (sol / "syn" / "verilog" / "top.v").write_text("module top; endmodule")
    (sol / ".autopilot" / "db" / "a.adb").write_text("db")
    (sol / "impl" / "ip" / "big.v").write_text("x")
    (sol / "csim" / "build" / "o.o").write_text("x")
    (w / "kernel.cpp").write_text("int main(){}")


def test_pack_keeps_what_later_jobs_need(tmp_path):
    w, d = tmp_path / "w", tmp_path / "exp"
    d.mkdir()
    _fake_work(w)
    workdirs.pack_project(w, d)
    names = tarfile.open(d / workdirs.ARCHIVE).getnames()
    assert "hls_proj/sol1/syn/verilog/top.v" in names and "hls_proj/sol1/.autopilot/db/a.adb" in names
    assert not any("/impl" in n or "/csim" in n for n in names)
    assert (d / "reports" / "csynth.rpt").read_text() == "rpt"


def test_unpack_and_scratch_removed(tmp_path):
    s = _settings(tmp_path, "pack")
    w, d = tmp_path / "w", tmp_path / "exp"
    d.mkdir()
    _fake_work(w)
    workdirs.pack_project(w, d)
    (w / "hls_proj" / "hls.app").write_text(f"src={w}/kernel.cpp")
    workdirs.pack_project(w, d)
    with workdirs.synth_project(d, {"project_archive": workdirs.ARCHIVE}, s) as p:
        assert (p / "hls_proj" / "sol1" / "syn" / "verilog" / "top.v").exists()
        assert (p / "hls_proj" / "hls.app").read_text() == f"src={p}/kernel.cpp"
        seen = p
    assert not seen.exists()


def test_work_for_modes(tmp_path):
    d = tmp_path / "exp" / "a"
    d.mkdir(parents=True)
    with workdirs.work_for(d, "csim", _settings(tmp_path, "keep")) as p:
        assert p == d / "csim_work"
    with workdirs.work_for(d, "csim", _settings(tmp_path, "pack")) as p:
        assert p.is_dir() and d not in p.parents
        seen = p
    assert not seen.exists()


def test_clean_experiment_packs_then_removes(tmp_path):
    d = tmp_path / "exp" / "a"
    _fake_work(d / "synth_work")
    (d / "synth_summary.json").write_text(json.dumps({"success": True, "work_dir": str(d / "synth_work")}))
    (d / "rtlcheck_work").mkdir()
    (d / "rtlcheck_work" / "simulate.log").write_text("log")
    (d / "rtlcheck_work" / "big.bin").write_text("x")
    assert workdirs.clean_experiment(d, min_age_s=3600) == {"packed": False, "removed": []}    # too recent
    r = workdirs.clean_experiment(d, min_age_s=-1)
    assert r["packed"] and "synth_work" in r["removed"]
    assert not (d / "synth_work").exists() and (d / workdirs.ARCHIVE).exists()
    assert json.loads((d / "synth_summary.json").read_text())["project_archive"] == workdirs.ARCHIVE
    assert (d / "rtlcheck_work" / "simulate.log").exists() and not (d / "rtlcheck_work" / "big.bin").exists()
