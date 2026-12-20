# HLSmith-Alpha

HLSmith-Alpha is the alpha release of HLSmith, an agentic framework for optimizing Vitis HLS designs. 
- It takes plain, synthesizable C/C++ code as input and generates optimized HLS designs that achieve performance comparable to that of reference designs produced by expert-developed tools such as AutoSA and SODA. 
- It builds on the HLSmith skill pack introduced in our paper, which contains 137 optimization recipes, and works with Claude Code, the Codex CLI, or other models accessible via an API key. 
- It iteratively refines designs through a feedback loop in which each candidate design is verified, synthesized, and simulated, with the resulting measurements guiding the next iteration. 
- We further integrate Verilator and LightningSim into HLSmith-Alpha to reduce RTL simulation time and accelerate the iterative optimization process.

## HLSmith-Alpha Flow

![HLSmith-Alpha architecture: the Agent CLI, its inputs and outputs, the HLSmith boundary with the skills and the bin/hls tool, its four functions with their reports, and the report analysis that feeds findings back to the agent](docs/images/flow_reports.svg)

## The problem we address: co-simulation is too slow

An agent that tunes a design from measurements needs a cycle count and a correctness verdict after every edit. Vitis C/RTL co-simulation gives both, but on a large design it takes days, and a few designs cannot be co-simulated within a reasonable time. HLSmith-Alpha replaces co-simulation by two cheaper tools and keeps co-simulation as the reference:

- **LightningSim** gives the cycle count. It replays the C simulation's trace on a model of the generated schedule, including the AXI memory latency (we ship patches for Vitis 2023.2 and a stall report).
- **Verilator** runs the generated RTL against the testbench and compares the final memory with the C result. It checks function only; it gives no cycles.

Measured on a matrix multiply (U280, Vitis 2023.2, clock 3.33 ns), time on one machine:

![Time to check a matrix multiply: real co-simulation 5 days 19 hours, Verilator RTL check 4 min 18 s, LightningSim 66 s, on a log scale](docs/images/cosim_time.svg)

Real co-simulation covers two designs (AutoSA, 1.12 million cycles; an agent kernel, 0.80 million cycles). LightningSim and Verilator ran on an agent kernel of 849,467 cycles.

How accurate LightningSim is: on the optimized designs we compared it ends 50 to 120 cycles below real co-simulation: under 0.02% for the matrix multiplies, about 0.2% for the stencils and 2 to 6% for the small LU designs of 1,500 to 3,000 cycles. 

## An extra: FIFO depths while the code is generated

LightningSim replays the same trace with every FIFO unbounded and reports, for each stream, its depth, the highest occupancy seen and the depth that would remove the stalls, together with the cycles the finite depths cost. It takes seconds, so a code generator can size its FIFOs from a measured run instead of a fixed default or a trial and error.

- **Defaults are guesses.** AutoSA gives every stream depth 2 and SODA gives its streams 3, 5 or 7. Raising the SODA streams to at least 32 and tuning the write port takes blur from 44,028 to 33,129 real co-simulation cycles (`benches/soda_blur`).
- **Depth often does not matter.** On the AutoSA matrix multiply the unbounded run shows the finite depths cost under 0.05% of the cycles, so the small default is right and nothing is gained by deeper FIFOs.
- **Where to read it.** `bin/hls explain NAME` lists the streams with their depth and the depth they need (`docs/EXPLAIN.md`); the numbers are in `cycles_summary.json` under `stalls`.

This repository only measures; feeding the depths back into AutoSA or SODA is future work.

## What is measured, and how

| Question                             | Main way                                                                                                | Second option                            |
| ------------------------------------ | ------------------------------------------------------------------------------------------------------- | ---------------------------------------- |
| Resources (LUT, FF, DSP, BRAM, URAM) | Vivado RTL synthesis (`HLSMITH_SYNTH_BACKEND=vivado`)                                                   | Vitis HLS `csynth` estimate (`csynth`)   |
| Cosimulation cycles                  | LightningSim, a fast estimator of the co-simulation cycle count (`HLSMITH_CYCLES_BACKEND=lightningsim`) | Real Vitis C/RTL co-simulation (`cosim`) |
| Is the RTL functionally right?       | Verilator (`HLSMITH_RTL_CHECK=verilator`; `hls submit rtlcheck`, see `hlsmith/rtlcheck/README.md`)      | Real Vitis C/RTL co-simulation (`cosim`) |

Why LightningSim and Verilator is explained above. Co-simulation stays available as the second option for both. If a main tool is missing, HLSmith stops with a message; it switches to the second option only with `HLSMITH_ALLOW_FALLBACK=1`.

## Quick start

```bash
cp .env.example .env                   # set HLSMITH_VITIS_SETTINGS to the Vitis/Vivado settings64.sh
python -m hlsmith doctor               # lists what is found, what is missing, and how to fix each item
bash scripts/setup_lightningsim.sh     # once: fetches LightningSim from its own repository and applies our patches
bash scripts/setup_verilator.sh all    # once, optional: the RTL functional check

python -m hlsmith bench-list                       # the shipped benches (the names new-task takes)
python -m hlsmith new-task soda_blur work/blur     # a workspace: kernel.cpp (the baseline), bin/hls, the brief, the skills
python -m hlsmith run work/blur --hours 3          # run the agent (HLSMITH_AGENT) on it, then measure its design again (--no-verify skips that); --quiet hides the progress lines; `--hours=3` works too
python -m hlsmith init-task my_task --write        # a new kernel: derive its rooflines into task.json (see docs/TASKS.md)
```

While it runs, the terminal shows one line per event with a tag: `[agent]` (the file it writes, the step it starts or waits for, and when it stops; its own comments stay in `transcript.jsonl`), `[csim a2]`, `[synth a2]` (resources, csynth estimate), `[cycles a2]`, `[rtlcheck a2]`, `[diagnosis]`, `[verify ...]` and `[done]`.

The agent edits `work/blur/kernel.cpp` and measures it with `bin/hls submit csim|synth|cycles|rtlcheck`. When it stops it leaves its best kernel in `kernel.cpp` and a `REPORT.md`. When the agent finishes with a report, `run` measures its design again from the original task files (csim, synthesis, cycles and the Verilator check, in a new folder `work/blur_verify` built from the bench) and says whether it verified; it also lists any task file the agent changed and any difference from the agent's own numbers. Report the numbers of that run. The number of job submissions and the session time can be limited per run: `new-task --checks N --hours H` (see `docs/TASKS.md`).

The local machine is the default (`HLSMITH_RUNNER=local`). A cluster is optional: `HLSMITH_RUNNER=slurm` plus `HLSMITH_SLURM_*` (see `.env.example`) submits each job with `sbatch`. No cluster access is needed otherwise. More in [docs/INSTALL.md](docs/INSTALL.md); known limits in [docs/LIMITS.md](docs/LIMITS.md).

## Choosing the agent

| `HLSMITH_AGENT` | Requirements |
|---|---|
| `claude-cli` | Claude Code installed and logged in |
| `codex-cli` | OpenAI Codex CLI installed and logged in |
| `api` | `HLSMITH_MODEL`, and the key in the environment variable named by `HLSMITH_API_KEY_ENV` (any provider supported by LiteLLM; optional `HLSMITH_API_BASE_URL`) |

## Skills

`skills/hlsmith_skills.json` is the skill pack. A custom pack is selected with `HLSMITH_SKILL_PACK=/path/to/pack.json` (same format; see `skills/README.md`), or run without skills using `HLSMITH_SKILL_PACK=none`.

## Results at a glance

|                                                                                             |                                                                                                        |
| ------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------------ |
| ![Cycles of ChatHLS, AutoSA and HLSmith-Alpha on mm and lud](docs/images/cycles_autosa.png) | ![Cycles of ChatHLS, SODA and HLSmith-Alpha on blur, sobel2d and erosion](docs/images/cycles_soda.png) |

| Kernel  | Generated design                              | Its cycles | HLSmith-Alpha (cycles) | Speedup |
| ------- | --------------------------------------------- | ---------: | ---------------------: | ------: |
| mm      | AutoSA (`st3`, 64 PEs × SIMD 16), 5,120 DSP   | 1,063,613  | 1,054,487              | 1.01×   |
| mm      | AutoSA (`st3`, 160 PEs × SIMD 8), 6,400 DSP ¹ | 938,387    | 849,467                | 1.10×   |
| mm      | AutoSA (`st3`, 176 PEs × SIMD 8), 7,802 DSP ¹ | 813,620    | 801,254                | 1.02×   |
| lud     | AutoSA (N=24), as shipped                     | 2,952      | 1,656                  | 1.78×   |
| blur    | SODA, `--cluster full`                        | 37,179     | 33,115                 | 1.12×   |
| sobel2d | SODA, `--cluster full`                        | 37,179     | 33,083                 | 1.12×   |
| erosion | SODA, `--cluster full`                        | 37,764     | 34,075                 | 1.11×   |

Speedup is the generated design's cycles divided by HLSmith-Alpha's. Cycles are real cosim cycles, except for mm, where both figures are LightningSim. The SODA design is `sodac --cluster full`. Every other number and variant is in each bench's README.

¹ AutoSA's output for these two shapes (the last tile is partial) needed one edit of ours: the same guard AutoSA puts on the PEs, added to the two I/O functions that read from or write to an inactive PE (`C_drain_IO_L1_out_intra_trans`, `A_IO_L2_in_intra_trans`). Nothing else was changed. Without it the design stalls on an empty stream.

## Benchmarks

`benches/` has five example kernels, each with a baseline design, the best design generated by AutoSA or SODA and the measured results of both, so that the output of agent can be compared without re-running the generated designs: `autosa_mm`, `autosa_lud`, `soda_blur`, `soda_sobel2d`, `soda_erosion`. The HLSmith-Alpha agent results listed in the bench READMEs are from the Sonnet 5.5 model, run with the Claude CLI.

## Credits

- LightningSim — Sharc Lab ([sharc-lab/LightningSim](https://github.com/sharc-lab/LightningSim)); we ship only our patches and fetch the source from its own repository.
- AutoSA, SODA — the generated designs in `benches/` come from their generators; see each bench's README for licence notes.

## Licence

The code, documentation, skill pack and benchmark descriptions of this repository are licensed under the [Apache License 2.0](LICENSE). The patches to LightningSim in `third_party/lightningsim/` are licensed under the [GNU AGPL-3.0](third_party/lightningsim/LICENSE), the licence of LightningSim itself. The generated designs in `benches/` and other third-party components keep their own licences; see [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

## Citation

HLSmith is described in *[HLSmith: An Expert-Guided Agentic Framework for C/C++-to-HLS Translation](https://arxiv.org/abs/2608.06791)* (Yuebo Luo, Ahmad Sedigh Baroughi, Philip Stachura, Le Chen, Venkatram Vishwanath, Zhenman Fang, Caiwen Ding; arXiv:2608.06791, August 2026). Please cite this paper when using this repository:

```bibtex
@misc{luo2026hlsmith,
  title         = {HLSmith: An Expert-Guided Agentic Framework for C/C++-to-HLS Translation},
  author        = {Luo, Yuebo and Baroughi, Ahmad Sedigh and Stachura, Philip and Chen, Le and Vishwanath, Venkatram and Fang, Zhenman and Ding, Caiwen},
  year          = {2026},
  eprint        = {2608.06791},
  archivePrefix = {arXiv},
  url           = {https://arxiv.org/abs/2608.06791}
}
```
