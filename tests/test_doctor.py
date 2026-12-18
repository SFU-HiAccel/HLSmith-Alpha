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


def _vitis_rows(tmp_path, monkeypatch, exe, version_output=""):
    for k, v in {"HLSMITH_RUNNER": "local"}.items():
        monkeypatch.setenv(k, v)
    monkeypatch.setattr(doctor, "_shell", lambda settings, snippet: exe if "command -v" in snippet and "vitis-run" in snippet else
                        (version_output if "version" in snippet else ""))
    return {r["check"]: r for r in doctor.run_checks(Settings.load(tmp_path / "no.env"))}


def test_vitis_version_from_the_install_path(tmp_path, monkeypatch):
    for ver in ("2023.1", "2023.2"):
        rows = _vitis_rows(tmp_path, monkeypatch, f"/tools/Xilinx/Vitis/{ver}/bin/vitis-run")
        assert rows["Vitis HLS version"]["status"] == doctor.OK and ver in rows["Vitis HLS version"]["detail"]


def test_other_vitis_versions_only_warn(tmp_path, monkeypatch):
    rows = _vitis_rows(tmp_path, monkeypatch, "/opt/Xilinx/Vitis/2022.2/bin/vitis-run")
    assert rows["Vitis HLS version"]["status"] == doctor.WARN and "2022.2" in rows["Vitis HLS version"]["detail"]
    assert rows["Vitis HLS version"]["fix"]
    assert doctor.WARN not in (doctor.MISSING, doctor.OK)             # a warning does not count as missing


def test_version_asked_from_the_tool_when_the_path_has_none(tmp_path, monkeypatch):
    rows = _vitis_rows(tmp_path, monkeypatch, "/usr/local/bin/vitis-run", "Vitis HLS v2023.2 (64-bit)")
    assert rows["Vitis HLS version"]["status"] == doctor.OK
    rows = _vitis_rows(tmp_path, monkeypatch, "/usr/local/bin/vitis-run", "something else")
    assert rows["Vitis HLS version"]["status"] == doctor.WARN and rows["Vitis HLS version"]["detail"] == "not detected"


def test_no_version_row_without_vitis(tmp_path, monkeypatch):
    _, rows = _rows(tmp_path, monkeypatch, HLSMITH_RUNNER="local")
    assert "Vitis HLS version" not in rows


def test_a_warning_does_not_make_doctor_fail(tmp_path, monkeypatch):
    rows = _vitis_rows(tmp_path, monkeypatch, "/opt/Xilinx/Vitis/2022.2/bin/vitis-run")
    bad = [r for r in rows.values() if r["status"] == doctor.MISSING]
    assert "Vitis HLS version" not in [r["check"] for r in bad]
