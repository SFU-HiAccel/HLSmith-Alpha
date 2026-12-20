# HLSmith-Alpha

HLSmith-Alpha is the alpha release of HLSmith, an agentic framework for optimizing Vitis HLS designs. 

- It takes plain, synthesizable C/C++ code as input and generates optimized HLS designs that achieve performance comparable to that of reference designs produced by expert-developed tools such as AutoSA and SODA. 
- It builds on the HLSmith skill pack introduced in our paper, which contains 137 optimization recipes, and works with Claude Code, the Codex CLI, or other models accessible via an API key. 
- It iteratively refines designs through a feedback loop in which each candidate design is verified, synthesized, and simulated, with the resulting measurements guiding the next iteration. 
- We further integrate Verilator and LightningSim into HLSmith-Alpha to reduce RTL simulation time and accelerate the iterative optimization process.

## HLSmith-Alpha Flow

![HLSmith-Alpha architecture: the Agent CLI, its inputs and outputs, the HLSmith boundary with the skills and the bin/hls tool, its four functions with their reports, and the report analysis that feeds findings back to the agent](docs/images/flow_reports.svg)

## How the agent works

HLSmith-Alpha gives a coding agent a kernel, a tool to measure it, and a set of HLS optimization skills.

- It builds a workspace that holds the baseline kernel, its testbench, a brief with the goal and the lower bounds on cycles, the skill pack, and the `bin/hls` tool.
- It lets the agent decide what to read, what to change, and what to measure next. There is no fixed sequence of transformations.
- It measures each candidate design with C simulation, RTL synthesis, a cycle count and an RTL functional check.
- It reports to the agent where the cycles go: the module timeline, loops that miss II = 1, and FIFO stalls (`docs/EXPLAIN.md`).
- It ends when the agent writes `REPORT.md`, and it then measures the final kernel again from the original task files.

## Skills

The HLSmith skill pack (`skills/hlsmith_skills.json`) captures how HLS experts diagnose and fix designs.

- It contains 137 skills. Each one describes a problem, a strategy to fix it, and when the strategy does not apply.
- It covers, among others, loops that miss II = 1, memory bandwidth, memory port conflicts and dataflow.
- It includes 47 rules on what to avoid.
- It is given to the agent as a file in the workspace; the agent chooses which skills to use.

A custom pack is selected with `HLSMITH_SKILL_PACK=/path/to/pack.json` (same format; see `skills/README.md`). `HLSMITH_SKILL_PACK=none` runs without skills.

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

During a run:

- The agent edits `work/blur/kernel.cpp` and measures it with `bin/hls submit csim|synth|cycles|rtlcheck`.
- It leaves its best kernel in `kernel.cpp`, with a `REPORT.md`.
- The terminal shows one line per event, tagged `[agent]`, `[csim a2]`, `[synth a2]`, `[cycles a2]`, `[rtlcheck a2]`, `[diagnosis]`, `[verify ...]` or `[done]`.

After a run:

- `run` measures the final design again from the original task files, in a new folder (`work/blur_verify`).
- It says whether the design verified, and lists any changed task file and any difference from the agent's numbers.
- Report the numbers of this second measurement.

Options:

- `new-task --checks N --hours H` limits the job submissions and the session time (`docs/TASKS.md`).
- Jobs run on the local machine by default. `HLSMITH_RUNNER=slurm` with `HLSMITH_SLURM_*` submits them to a cluster (`.env.example`).
- See [docs/INSTALL.md](docs/INSTALL.md) for installation and [docs/LIMITS.md](docs/LIMITS.md) for known limits.

## Choosing the agent

| `HLSMITH_AGENT` | Requirements |
|---|---|
| `claude-cli` | Claude Code installed and logged in |
| `codex-cli` | OpenAI Codex CLI installed and logged in |
| `api` | `HLSMITH_MODEL`, and the key in the environment variable named by `HLSMITH_API_KEY_ENV` (any provider supported by LiteLLM; optional `HLSMITH_API_BASE_URL`) |

## Experimental setup

- Board and part: AMD Alveo U280 (`xcu280-fsvh2892-2L-e`), with a target clock period of 3.33 ns.
- Tools: Vitis HLS and Vivado 2023.2, LightningSim 0.2.6 with our patches, and Verilator 5.044.
- Agent: the Sonnet 5.5 model, run with the Claude CLI.
- Budget: the runs on the three stencils had 12 job submissions and 3 hours; the runs on mm and lud had no limit.
- Kernels: a 1024×1024×1024 matrix multiply (mm), a 24×24 LU decomposition (lud), and three stencils on 1024×1024 images (blur, sobel2d, erosion).
- Reference designs: AutoSA for mm and lud, and SODA (`sodac --cluster full`) for the stencils.
- Cycles are from real co-simulation, except when not feasible in given time. All designs are measured with LightningSim.
- Resources are from Vivado RTL synthesis for HLSmith-Alpha and SODA, and from the Vitis HLS synthesis report (an estimate) for AutoSA.

## Results

|   |   |
|---|---|
| ![Cycles of ChatHLS, AutoSA and HLSmith-Alpha on mm and lud](docs/images/cycles_autosa.png) | ![Cycles of ChatHLS, SODA and HLSmith-Alpha on blur, sobel2d and erosion](docs/images/cycles_soda.png) |

| Kernel | Design | Cycles | DSP | LUT | FF | BRAM_18K | URAM | Speedup |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| mm | AutoSA (`st3`, 64 PEs × SIMD 16) | 1,063,613 | 5,120 | 506,056 | 803,561 | 922 | 0 | |
| mm | HLSmith-Alpha | 1,054,487 | 5,120 | 311,705 | 437,987 | 588 | 0 | 1.01× |
| mm | AutoSA (`st3`, 160 PEs × SIMD 8) ¹ | 938,387 | 6,400 | 850,721 | 1,100,949 | 1,786 | 0 | |
| mm | HLSmith-Alpha | 849,467 | 6,399 | 607,452 | 885,752 | 976 | 0 | 1.10× |
| mm | AutoSA (`st3`, 176 PEs × SIMD 8) ¹ | 813,620 | 7,802 | 909,389 | 1,211,587 | 1,932 | 0 | |
| mm | HLSmith-Alpha | 801,254 | 7,040 | 754,092 | 1,079,954 | 76 | 688 | 1.02× |
| lud | AutoSA (N=24) | 2,952 | 1,587 | 918,962 | 695,279 | 24 | 0 | |
| lud | HLSmith-Alpha | 1,656 | 115 | 39,431 | 78,385 | 47 | 0 | 1.78× |
| blur | SODA | 37,179 | 64 | 7,414 | 10,076 | 95 | 0 | |
| blur | HLSmith-Alpha | 33,115 | 64 | 11,492 | 8,818 | 61 | 0 | 1.12× |
| sobel2d | SODA | 37,179 | 64 | 10,612 | 12,559 | 95 | 0 | |
| sobel2d | HLSmith-Alpha | 33,083 | 64 | 12,006 | 6,995 | 105 | 0 | 1.12× |
| erosion | SODA | 37,764 | 0 | 13,249 | 19,780 | 223 | 0 | |
| erosion | HLSmith-Alpha | 34,075 | 0 | 41,407 | 38,935 | 45 | 0 | 1.11× |

Speedup is the reference design's cycles divided by HLSmith-Alpha's. Hardware results on the U280 and every other variant are in each bench's README.

¹ AutoSA's output for these two shapes (the last tile is partial) needed one edit of ours: the same guard AutoSA puts on the PEs, added to the two I/O functions that read from or write to an inactive PE (`C_drain_IO_L1_out_intra_trans`, `A_IO_L2_in_intra_trans`). Nothing else was changed. Without it the design stalls on an empty stream.

## Faster evaluation

Vitis C/RTL co-simulation takes days on a large design, which is too slow for an iterative flow. HLSmith-Alpha therefore splits its job between two faster tools.

- LightningSim estimates the cycle count from the C simulation trace and the synthesized schedule.
- Verilator checks that the generated RTL produces the same memory contents as the C code. It gives no cycle count.

The table below compares them on two matrix multiply designs, each measured with all three tools.

| Design                       | Co-simulation cycles | LightningSim cycles | Co-simulation time | LightningSim time | Verilator time |
| ---------------------------- | -------------------: | ------------------: | -----------------: | ----------------: | -------------: |
| AutoSA (`st0_c6`, 5,120 DSP) | 1,118,511            | 1,118,441           | 5 days 19 hours    | 419 s             | 68 min         |
| HLSmith-Alpha (7,040 DSP)    | 801,369              | 801,254             | 5 days 19 hours    | 42 s              | 4 min          |

On the optimized designs we compared, LightningSim ends 50 to 120 cycles below co-simulation: under 0.02% for the matrix multiplies, about 0.2% for the stencils, and 2 to 6% for the small LU designs. Co-simulation remains available as an option (`HLSMITH_CYCLES_BACKEND=cosim`, `HLSMITH_RTL_CHECK=cosim`).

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
