# Tasks: adding a kernel

A task is a folder with a `task.json` and the files it names. `python -m hlsmith new-task <task folder> <workspace>` turns it into an agent workspace (see `docs/ARCHITECTURE.md`). The shipped benches in `benches/` are tasks: `task.json` next to a `baseline/` folder that holds the files.

## Files

| File | Role |
|---|---|
| the header (`task.json: header`) | declares the top function with static array sizes |
| the reference (`reference`, usually `plain.cpp`) | plain C++ implementation of the same top function; the specification |
| the testbench (`testbench`) | runs the kernel on test data and prints a verdict line (see below) |
| the seed (`seed`, optional) | the kernel the agent starts from; defaults to the reference |

## `task.json` fields

Required: `name`, `top` (function name), `header`, `testbench`, `reference`, `part`, `clock_ns`, `brief` (what the kernel computes, in a few sentences) and `device` (`dsp`, `lut`, `ff`, `bram_18k`, `uram` of the part).

Optional:

| Field | Effect |
|---|---|
| `seed` | starting kernel (default: the reference) |
| `dsp_window` and `dsp_window_note` | `[low, high]` DSP count a design must be in; shown as a requirement in the brief |
| `budget` | `{"checks": N, "hours": H}`: at most N submissions in total (each job started counts as one; `bin/hls submit` refuses the next one), and H hours of session time (the agent is told this, and `python -m hlsmith run` stops it after that time). Either key may be left out. Both can be overridden per run, see below |
| `correct_note` | sentence about how correctness is judged. Default: "The testbench compares the outputs with the reference implementation." Add a sentence when the testbench pre-fills outputs with garbage, or checks only part of them. |
| `roofline`, `roofline_note`, `roofline_source` | lower bounds on the cycle count, shown in the brief and by `bin/hls roofline` (see below) |
| `roofline_dependency` | optional bound from the arithmetic's dependency chain plus loading and storing: `{"cycles": N, "parts": {"load": a, "chain": b, "store": c}, "derivation": "...", "assumptions": [...]}`. It is written by hand, not by `init-task`, which only rewrites `roofline`. `bin/hls roofline` prints it and `bin/hls result` warns when a measurement is below it |
| `total_macs`, `dsp_per_mac` | multiply-adds per call and DSP per multiply-add (default 5, fp32); they define the compute roofline |
| `pass_regex`, `fail_regex` | how the testbench's verdict is recognised (defaults below) |

## Limits of a run

A task may carry a `budget` (above). To set the limits of one run without editing the task, use the options of `new-task`, or the settings (option, then setting, then `task.json`):

```bash
python -m hlsmith new-task soda_blur work/blur --checks 30 --hours 6   # or HLSMITH_BUDGET_CHECKS / HLSMITH_BUDGET_HOURS
python -m hlsmith new-task soda_blur work/blur --checks none           # no limit on submissions
python -m hlsmith run work/blur --hours 4                              # change the time of an existing workspace
```

`none` removes a limit. The brief the agent reads always states the limits that are enforced. Without any budget, only `run --hours` (default 10) ends the session. A submission is one job (csim, synth, cycles or rtlcheck), so a design that is measured completely uses three or four of them.

## The testbench's verdict

The `csim` job calls a design correct when the testbench output has a line `Passed!` and no line `Failed with N errors!`. A testbench that prints something else needs `pass_regex` and `fail_regex` in `task.json`, otherwise every run reads as failing. The testbench's return value is not used by the `csim` job.

## Rooflines

A roofline tells the agent how close a design is to what the hardware allows, so it knows when to stop. Up to three are used:
- **Memory roofline:** every input byte is read and every output byte written through the m_axi ports, 512 bits per cycle. With reads and writes on separate ports they overlap (the larger of the two counts); on one shared port they add up.
- **Compute roofline:** `total_macs / (DSP / dsp_per_mac)`, for kernels that state `total_macs`.
- **Dependency roofline:** for kernels whose iterations depend on each other (a factorization, a recurrence), the longest chain of dependent operations times their latencies, plus the time to load the first data and to finish the last store. It needs the operator latencies of the flow, so it is stated by the task author with its derivation in `roofline_dependency`.

- **Bandwidth check (per port):** after a `cycles` job, `bin/hls result` compares the beats per cycle LightningSim reports for each m_axi port with what one memory bank gives (`bank_gbps` in `task.json`, 12.4 GB/s by default: one HBM bank of an Alveo U280, measured). A port that asks for more gets a warning with the share of the simulated speed it would allow on the board, which LightningSim does not model. It assumes one bank per port, `bus_bits` bytes per beat and the task's `clock_ns`.

`python -m hlsmith init-task <task folder>` derives the memory roofline from the header (array sizes and element types; the reference is searched if the header does not declare the top function; `#define` sizes and type macros are resolved; scalars passed by value are ignored; `struct` element types are sized with C alignment; pointers without a static size make the result partial) and the reference (which arrays it writes), prints the working, and with `--write` stores it in `task.json`. Options: `--macs N` for the compute roofline, `--bus-bits B` (default 512), `--force` to replace a `roofline_note` that was written by hand. A value written by hand is kept otherwise: the task's author has precedence over the derived value.

What the derivation assumes (all of it is printed in `roofline.derivation`):
- one pass over the data per call (iterations that are not fused on chip multiply it);
- a perfectly used bus;
- an array the reference writes counts as an output only. Reads of an output, such as an accumulator, are not counted, so the roofline is a lower bound and can be loose for in-place updates;
- arguments without a static size in the prototype (plain pointers) are not counted, and the roofline is marked `partial`.

`bin/hls result NAME` warns when a measured cycle count is below a stated roofline. That means the roofline, or the measurement, is wrong for this kernel: a roofline is a bound, so no correct design can go under it.

## When no roofline is given

The brief then says "no roofline is stated for this task". The agent can still measure the baseline with `bin/hls`, but it has no stated target to push toward, so results can be weaker than with a good roofline.

## What the agent sees

The workspace does not name the benchmark or the tool that generated its reference designs. `new-task` renames the task's header to `kernel.h`, calls a top function that carries a generator name `workload`, titles the brief "Latency optimization task", and removes every comment from the source files and generator names from the rest. After the workspace is built, every file in it (the task files, `CLAUDE.md`, `AGENTS.md`, `task.json`, the tools in `bin/`) is searched for generator names (SODA, AutoSA) and, for a shipped bench, for the benchmark's own name and what its generator is known for. If anything is found the workspace is removed and the build stops with the file and the word. The skill pack is generic knowledge for every task and is searched for generator names only. The bench folder is not changed. `verify` accepts kernels written with the old header and function names.
