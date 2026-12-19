# Latency optimization task

{{brief}}

**Target:** AMD Alveo `{{part}}`, clock {{clock_ns}} ns, Vitis HLS 2023.2. **Device resources:** DSP {{dsp}}, LUT {{lut}}, FF {{ff}}, BRAM_18K {{bram_18k}}, URAM {{uram}}.

## Goal

Write `kernel.cpp` (in this directory) with the lowest cycle count that:

1. **Is correct.** `bin/hls submit csim` must end with `correct=True`. {{correct_note}}
2. **Fits the device.** Every resource must stay strictly below 100% of the device.{{window_goal}}
3. **Keeps the interface.** The top function and its argument types stay exactly as in `{{reference}}`, the reference implementation.

You choose the architecture, the process and when to stop. There is no fixed recipe or order of steps.

## How results are measured

- **Resources** come from {{synth_text}}.
- **Cycles** come from {{cycles_text}}.
- Cycle counts of two designs are comparable only if they come from the same method.

## Tools

Run every measurement through `bin/hls` (one command per Bash call, starting with `bin/hls`; do not run Vitis or `g++` yourself). Change files with the Write and Edit tools, never with shell redirection or heredocs: Bash is for `bin/hls` and read-only commands. You may change only `kernel.cpp`, backups named `kernel_*.cpp`, `REPORT.md` and files under `notes/`; every other file is the task's and is read-only to you. If a Bash command is refused, it is not `bin/hls`: use Write or Edit instead and carry on. `bin/hls` itself is always allowed.

| Command | What it does |
|---|---|
| `bin/hls submit csim --tag NAME` | Copies `kernel.cpp` into `exp/NAME/` and runs C simulation. |
| `bin/hls submit synth --tag NAME` | Synthesizes that copy (resources and timing as described above). |
| `bin/hls submit cycles --tag NAME` | Measures cycles of a synthesized design. |
| `bin/hls wait JOB` | Waits up to 9 minutes for a job; call it again while the job is still running. While it runs, the answer says how long ago it was submitted and when its work folder last changed. |
| `bin/hls result NAME` | Shows the csim verdict, or the synthesis and cycle numbers, of an experiment. The cycle numbers include the simulated start and end cycle of every module, which shows where the cycles go. |
| `bin/hls diag NAME` | Tells whether load, compute and store really overlap (from the synthesis module reports, not from the `DATAFLOW` label). |
| `bin/hls explain NAME` | After `cycles`: where the cycles go. The module timeline with the instances of one module grouped, each stage's active cycles against its synthesis latency, what Vitis says about the m_axi bursts of each port, how busy the arithmetic units are, and a ranked list of likely limits, each with the experiment that would decide it. The list is hypotheses, not proofs: test one before you rely on it. |
| `bin/hls roofline [DSP]` | Lower bounds on the cycle count for this task: {{roofline_note}} |
| `bin/hls list` | All experiments, the jobs that finished, and the jobs still running with their age. |

You can run several jobs at once. {{budget_text}}

**Memory types.** Vitis HLS and Vivado may place the same array in different memories (LUT memory, block RAM, UltraRAM), so their counts of BRAM and LUT can differ by large factors, and a design that looks small in csynth can overflow the device in Vivado. A partitioned array with many tiny partitions can use a whole block RAM for each of them. Choose the memory yourself with `#pragma HLS bind_storage variable=NAME type=ram_2p impl=bram` (or `lutram`, `uram`) on the large buffers. `bin/hls result` warns when csynth and Vivado disagree, when a design does not fit the device and when a memory port asks for more bandwidth than one memory bank gives (the simulation does not model that limit).

No person is available to answer questions during the run, so decide yourself and never stop to ask for direction. A synthesis of a large design can take hours: keep calling `bin/hls wait` on it, and if it looks too slow, try a lighter variant under another tag while it runs.

## Skills

{{skills_text}}

## Finish

Before you stop, compare the cycle count of your best design with the rooflines above. If it is not at the roofline, find out where the remaining cycles go (for example with `bin/hls diag NAME` and the cycle counts of each stage), and then either remove the cause or state in `REPORT.md` what the cause is and why it cannot be removed. Do not attribute the gap to something you have not checked. Do not stop on an explanation alone: if your own analysis names a change that would help, try it as another experiment before you finish, unless you can show it cannot work. Keep your best correct design that fits the device in `kernel.cpp`, so a failed attempt costs nothing.

When you stop, leave the best correct design in `kernel.cpp` and write `REPORT.md` with: the final numbers (cycles, DSP/LUT/FF/BRAM/URAM, csim verdict, experiment name), the architecture, what you tried (each experiment: the idea and the result), and what limits the design now.
