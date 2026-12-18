import pytest

from hlsmith.config import DEFAULTS, Settings


def test_default_used_when_nothing_is_set(tmp_path):
    s = Settings.load(tmp_path / "missing.env")
    assert s.get("HLSMITH_RUNNER") == DEFAULTS["HLSMITH_RUNNER"] == "local"
    assert s.get("HLSMITH_CLOCK_NS") == "3.33"


def test_dotenv_overrides_default(tmp_path):
    env = tmp_path / ".env"
    env.write_text("# comment\nHLSMITH_CLOCK_NS=4.0\nHLSMITH_PART='xcu250'\n")
    s = Settings.load(env)
    assert s.get("HLSMITH_CLOCK_NS") == "4.0"
    assert s.get("HLSMITH_PART") == "xcu250"


def test_environment_overrides_dotenv(tmp_path, monkeypatch):
    env = tmp_path / ".env"
    env.write_text("HLSMITH_CLOCK_NS=4.0\n")
    monkeypatch.setenv("HLSMITH_CLOCK_NS", "5.0")
    assert Settings.load(env).get("HLSMITH_CLOCK_NS") == "5.0"


def test_empty_values_do_not_override(tmp_path, monkeypatch):
    env = tmp_path / ".env"
    env.write_text("HLSMITH_CLOCK_NS=\n")
    monkeypatch.setenv("HLSMITH_PART", "")
    s = Settings.load(env)
    assert s.get("HLSMITH_CLOCK_NS") == "3.33"
    assert s.get("HLSMITH_PART") == DEFAULTS["HLSMITH_PART"]


@pytest.mark.parametrize("key,bad", [("HLSMITH_RUNNER", "pbs"), ("HLSMITH_SYNTH_BACKEND", "vitis"),
                                     ("HLSMITH_CYCLES_BACKEND", "rtl"), ("HLSMITH_AGENT", "gpt")])
def test_invalid_choice_raises(tmp_path, monkeypatch, key, bad):
    monkeypatch.setenv(key, bad)
    with pytest.raises(ValueError, match=key):
        Settings.load(tmp_path / "missing.env")


def test_invalid_choice_in_dotenv_raises(tmp_path):
    env = tmp_path / ".env"
    env.write_text("HLSMITH_RTL_CHECK=magic\n")
    with pytest.raises(ValueError):
        Settings.load(env)


def test_flag_and_path(tmp_path, monkeypatch):
    monkeypatch.setenv("HLSMITH_ALLOW_FALLBACK", "yes")
    s = Settings.load(tmp_path / "missing.env")
    assert s.flag("HLSMITH_ALLOW_FALLBACK")
    assert not s.flag("HLSMITH_NOT_SET")
    assert s.path("HLSMITH_NOT_SET") is None
    assert s.path("HLSMITH_WORK_DIR").is_absolute()


def test_rtl_check_accepts_cosim_as_second_option(monkeypatch, tmp_path):
    from hlsmith.config import Settings
    monkeypatch.setenv("HLSMITH_RTL_CHECK", "cosim")
    assert Settings.load(tmp_path / "none.env").get("HLSMITH_RTL_CHECK") == "cosim"
