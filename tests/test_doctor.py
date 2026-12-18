from hlsmith import doctor
from hlsmith.config import Settings


def _rows(tmp_path, monkeypatch, **env):
    for k, v in env.items():
        monkeypatch.setenv(k, v)
    monkeypatch.setattr(doctor, "_shell", lambda settings, snippet: "")     # no Vitis/Vivado on PATH
    s = Settings.load(tmp_path / "no.env")
    return s, {r["check"]: r for r in doctor.run_checks(s)}


def test_missing_vitis_reported(tmp_path, monkeypatch):
    _, rows = _rows(tmp_path, monkeypatch, HLSMITH_RUNNER="local")
    assert rows["Vitis HLS (csim, csynth)"]["status"] == doctor.MISSING
    assert rows["Vitis HLS (csim, csynth)"]["fix"]


def test_exit_code_is_one_when_something_is_missing(tmp_path, monkeypatch, capsys):
    monkeypatch.setattr(doctor, "_shell", lambda settings, snippet: "")
    monkeypatch.chdir(tmp_path)
    monkeypatch.setattr(doctor.Settings, "load", classmethod(lambda cls, dotenv=None: Settings({**__import__("hlsmith.config", fromlist=["DEFAULTS"]).DEFAULTS})))
    assert doctor.main([]) == 1
    assert "MISSING" in capsys.readouterr().out


def test_local_runner_needs_no_slurm(tmp_path, monkeypatch):
    _, rows = _rows(tmp_path, monkeypatch, HLSMITH_RUNNER="local")
    assert rows["Slurm"]["status"] == doctor.SKIP
    assert doctor.SKIP == "not needed"
    assert "Slurm (sbatch)" not in rows


def test_slurm_runner_checks_sbatch_and_account(tmp_path, monkeypatch):
    _, rows = _rows(tmp_path, monkeypatch, HLSMITH_RUNNER="slurm")
    assert "Slurm (sbatch)" in rows
    assert rows["Slurm account"]["status"] == doctor.MISSING


def test_vivado_not_needed_for_csynth_backend(tmp_path, monkeypatch):
    _, rows = _rows(tmp_path, monkeypatch, HLSMITH_SYNTH_BACKEND="csynth", HLSMITH_CYCLES_BACKEND="lightningsim")
    assert rows["Vivado (RTL synthesis)"]["status"] == doctor.SKIP


def test_doctor_does_not_need_verilator_for_cosim_rtl_check(monkeypatch, tmp_path):
    from hlsmith import doctor
    from hlsmith.config import Settings
    monkeypatch.setenv("HLSMITH_RTL_CHECK", "cosim")
    rows = doctor.run_checks(Settings.load(tmp_path / "none.env"))
    assert not [r for r in rows if "Verilator" in r["check"]]
