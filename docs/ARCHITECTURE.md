# Architecture

```
benches/<name>/{task.json,baseline/}  --hlsmith.agent.workspace-->  workspace/  <--- agent edits kernel.cpp
                                                                      bin/hls  --> runner --> job (hlsmith.jobs)
```

## Workspace

`python -m hlsmith.agent.workspace <task dir> <workspace dir>` makes a folder for one task. The task dir holds `task.json` together with the files it names (reference, header, testbench, seed); for a bench that is `task.json` plus the contents of `baseline/`. The workspace gets:

- `kernel.cpp`, a copy of the starting kernel (the reference `plain.cpp` unless the task names a `seed`), which the agent rewrites;
- the task files, and `bin/hls` (a copy of `hlsmith/tools/hls`), the agent's only way to run tools;
- `knowledge/skills.json`, the skill pack, unless `HLSMITH_SKILL_PACK=none`;
- `CLAUDE.md` and `AGENTS.md`, the same brief rendered from `prompts/agent_brief.md` (Claude Code reads the first, the Codex CLI and other agents the second). Its wording about what measures resources and cycles follows `HLSMITH_SYNTH_BACKEND` and `HLSMITH_CYCLES_BACKEND`;
- `env.json`, which records the repository path so `bin/hls` can import `hlsmith`.

## bin/hls, runner, jobs

`bin/hls submit csim|synth|cycles|rtlcheck --tag NAME` snapshots `kernel.cpp` into `exp/NAME/` and asks the runner to start a job; `wait`, `result`, `list`, `roofline` and `diag` read what jobs wrote. A task can set a budget of submissions.

`bin/hls explain NAME` combines the LightningSim timeline, the csynth report and the task into a ranked list of likely limits (see `docs/EXPLAIN.md`).

The runner (`hlsmith/runner.py`) is `LocalRunner` (a background process on this machine) or `SlurmRunner` (`sbatch`), chosen by `HLSMITH_RUNNER`. Both run `python -m hlsmith.jobs <exp_dir> <mode>` and expose submit, state and wait. Jobs write `<mode>_summary.json` and `.txt` in the experiment folder.

Job modes (`hlsmith/jobs.py`):

| Mode | Main way | Second option |
|---|---|---|
| `csim` | Vitis HLS C simulation; correct only if the testbench prints its pass line and no failure line | none |
| `synth` | Vitis HLS csynth, then Vivado RTL synthesis (`export_design -flow syn`) for LUT, FF, DSP, BRAM, URAM | the csynth estimate (`HLSMITH_SYNTH_BACKEND=csynth`, or fallback) |
| `cycles` | LightningSim on the synthesized project | Vitis C/RTL cosim (`HLSMITH_CYCLES_BACKEND=cosim`, or fallback) |
| `rtlcheck` | Verilator functional check of the generated RTL (`hlsmith/rtlcheck/`); gives no cycle counts | Vitis C/RTL co-simulation (`HLSMITH_RTL_CHECK=cosim`): the testbench verdict on the RTL output, plus the cycles. `none` disables the check. |

`cycles` and `rtlcheck` need a finished `synth` of the same experiment. If a main tool is missing the job fails with a message; it uses the second option only with `HLSMITH_ALLOW_FALLBACK=1` and then says so in the summary. Low-level Vitis calls (project scripts, timeouts, report parsing) are in `hlsmith/flow/`.

## Agents

`python -m hlsmith.agent.run <workspace>` runs the agent chosen by `HLSMITH_AGENT`:

- `claude-cli`: Claude Code, headless, allowed Read, Write, Edit, Glob, Grep and `bin/hls` commands only;
- `codex-cli`: the OpenAI Codex CLI, headless;
- `api`: a small tool loop (`hlsmith/agent/api_agent.py`) for any model reachable through LiteLLM, with the tools read_file, write_file, edit_file, list_files and run_hls (only `bin/hls`); the conversation is written to `transcript.jsonl`.

All three read the same brief. With `claude-cli` the shell allows `bin/hls`, and the recorded runs show that read-only commands such as `cat` and `ls` also run; writes go through the Write and Edit tools, and the brief asks the agent not to change files from the shell. The Claude Code and API agents can change only `kernel.cpp`, backups named `kernel_*.cpp`, `REPORT.md` and files under `notes/` (`hlsmith/agent/access.py`); the testbench, header, `task.json` and `bin/hls` are read-only to them. `python -m hlsmith run` then calls `verify` (`hlsmith/verify.py`): when the agent has finished with a report, the final design is measured again from the original task files, in a new workspace next to the agent's, so the reported numbers do not depend on the agent's workspace. `--no-verify` skips this; `python -m hlsmith verify BENCH WORKDIR` does it by hand. The bench a workspace came from is recorded in `<workspace>.bench`, beside the workspace. (Starting the agent with `python -m hlsmith.agent.run` does not verify.) With `api` the only command is `bin/hls` (the `run_hls` tool). The Codex CLI is started with its workspace-write sandbox, which limits where it can write but does not limit which commands it can run, so `codex-cli` is held to `bin/hls` by the brief only.

## Skills

The skill pack is a JSON file (`skills/hlsmith_skills.json`, or the file named by `HLSMITH_SKILL_PACK`). The workspace builder copies it to `knowledge/skills.json`; the brief tells the agent it may use what helps. The pack is not injected into the prompt. See `docs/SKILLS.md`.

## Changing settings during a run

Each job is a new process that reads the settings when it starts. A file `<workspace>/settings.override` with `KEY=VALUE` lines beats the shell environment, `.env` and the defaults for that workspace, and is read again by every job, so a running agent session can be changed without a restart: for example `HLSMITH_SYNTH_BACKEND=csynth` makes the following synthesis jobs skip Vivado. Jobs already running keep the settings they started with.
