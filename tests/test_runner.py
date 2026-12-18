import os

from hlsmith import runner
from hlsmith.config import Settings


def _runner(tmp_path, monkeypatch, command):
    monkeypatch.setattr(runner, "_job_command", lambda s, exp_dir, mode: command.format(exp=exp_dir, mode=mode))
    return runner.LocalRunner(Settings.load(tmp_path / "no.env"))


def _reap(exp):
    """Collect the finished child process. LocalRunner does not wait() for its children, and a finished but uncollected
    child still counts as alive for os.kill(pid, 0); a real `bin/hls` call exits right after submit, so init collects it."""
    os.waitpid(int((exp / "job.pid").read_text()), 0)


def _exp(tmp_path):
    exp = tmp_path / "exp" / "t1"
    exp.mkdir(parents=True)
    return exp


def test_submit_wait_completed(tmp_path, monkeypatch):
    exp = _exp(tmp_path)
    r = _runner(tmp_path, monkeypatch, "echo '{{\"success\": true}}' > {exp}/{mode}_summary.json")
    jid = r.submit(exp, "csim")
    assert jid.startswith("local-")
    assert (exp / "job.id").read_text() == jid
    _reap(exp)
    assert r.wait(jid, exp, 30) == "COMPLETED"
    assert r.state(jid, exp) == "COMPLETED"
    assert (exp / "csim.sh").is_file()


def test_failed_job_without_summary(tmp_path, monkeypatch):
    exp = _exp(tmp_path)
    r = _runner(tmp_path, monkeypatch, "true")
    jid = r.submit(exp, "synth")
    _reap(exp)
    assert r.wait(jid, exp, 30) == "FAILED"


def test_running_state_and_wait_timeout(tmp_path, monkeypatch):
    exp = _exp(tmp_path)
    r = _runner(tmp_path, monkeypatch, "sleep 3; echo '{{}}' > {exp}/{mode}_summary.json")
    jid = r.submit(exp, "csim")
    assert r.state(jid, exp) == "RUNNING"
    assert r.wait(jid, exp, 0) == "RUNNING"
    _reap(exp)
    assert r.wait(jid, exp, 30) == "COMPLETED"


def test_get_runner_default_is_local(tmp_path):
    assert isinstance(runner.get_runner(Settings.load(tmp_path / "no.env")), runner.LocalRunner)


def test_get_runner_slurm(tmp_path, monkeypatch):
    monkeypatch.setenv("HLSMITH_RUNNER", "slurm")
    assert isinstance(runner.get_runner(Settings.load(tmp_path / "no.env")), runner.SlurmRunner)


def test_job_command_contains_jobs_module(tmp_path):
    s = Settings.load(tmp_path / "no.env")
    cmd = runner._job_command(s, tmp_path, "csim")
    assert "-m hlsmith.jobs" in cmd and "csim" in cmd


def test_local_runner_reaps_finished_children(tmp_path):
    """A finished job must read as COMPLETED/FAILED (not RUNNING forever as an unreaped zombie) in a long-lived process."""
    import subprocess, time
    from hlsmith.runner import LocalRunner
    from hlsmith.config import Settings
    r = LocalRunner(Settings.load())
    proc = subprocess.Popen(["true"])
    r._procs[proc.pid] = proc
    time.sleep(0.5)
    assert r._alive(proc.pid) is False
    assert proc.pid not in r._procs


def test_testbench_detection_ignores_file_names():
    """The csynth project may already hold a testbench under any name (testbench.cpp, kernel_host.cpp, ...): do not add a second one."""
    from hlsmith.flow.project import has_testbench_source
    with_tb = '<files>\n <file name="../../kernel_host.cpp" sc="0" tb="1" cflags="" csimflags="" blackbox="false"/>\n <file name="kernel.cpp" sc="0" tb="false"/>\n</files>'
    only_src = '<files>\n <file name="kernel.cpp" sc="0" tb="false" cflags=""/>\n <file name="../../kernel.h" sc="0" tb="1"/>\n</files>'
    assert has_testbench_source(with_tb)
    assert not has_testbench_source(only_src)      # a header registered as tb is not a testbench source


def test_lightningsim_module_timeline_is_parsed_with_depth():
    from hlsmith.jobs import parse_modules
    txt = "noise line\n[    0-37115] workload\n\t[    0-    0] entry_proc\n\t[    0-32844] load\n\t[    1-37000] compute\n"
    mods = parse_modules(txt)
    assert [(m["name"], m["start"], m["end"], m["depth"]) for m in mods] == [
        ("workload", 0, 37115, 0), ("entry_proc", 0, 0, 1), ("load", 0, 32844, 1), ("compute", 1, 37000, 1)]
