# SODA blur (`soda_blur`)

This bench is a blur stencil on a 1024×1024 uint16 image (SODA's `blur.soda`), one iteration.

- The top function of the baseline is `workload`, and that of the SODA-generated design is `blur_kernel`.
- We compare the HLSmith-Alpha design against the baseline, ChatHLS, and SODA.

## Experimental setup

- Board and part: AMD Alveo U280 (`xcu280-fsvh2892-2L-e`), with a target clock period of 3.33 ns.
- Tools: Vitis HLS and Vivado 2023.2.
- LightningSim and real co-simulation measure the cycles.
- Resources are from the Vitis HLS synthesis report (an estimate), except where marked as Vivado RTL synthesis.

## Results

| Design | Cosim cycles | LightningSim cycles | csynth latency | DSP | LUT | FF | BRAM_18K |
|---|---:|---:|---:|---:|---:|---:|---:|
| Baseline (naive) | 4,330,395 | 4,330,355 | 4,188,384 | 8 | 13,304 | 53,977 | 1,086 |
| ChatHLS | 2,137,526 | 775,643 | 2,144,799 | 2,276 | 261,433 | 120,823 | 1,056 |
| SODA, as generated (`--cluster none`) | 131,580 | 131,528 | not reported † | 64 | 49,645 | 33,977 | 182 |
| SODA, `--cluster full` | 37,179 | 37,127 | not reported † | 64 | 7,414 ¹ | 10,076 ¹ | 95 ¹ |
| HLSmith-Alpha agent | 33,115 | 33,075 | 32,983 | 64 | 11,492 ¹ | 8,818 ¹ | 61 ¹ |

¹ Vivado RTL synthesis

- † The synthesis report gives no latency for these designs, and shows "-" for cycles, interval and trip count.
  - Their top level is a dataflow region whose loops end on an end-of-stream flag.
  - Their cycle counts come from real co-simulation and LightningSim.
- The memory roofline is 32,768 cycles when reads and writes overlap on separate m_axi ports, and 65,536 cycles on one shared port.

## Hardware results (U280)

| Design | Achieved frequency (MHz) | Mean time | All correct |
|---|---:|---:|:---:|
| HLSmith-Alpha agent | 300 | 160.436 ± 0.056 µs | yes |
| SODA `--cluster full` | 300 | 162.110 ± 0.059 µs | yes |

Each time is the mean of 100 hardware runs.

## Why the SODA output is slow, and what SODA can do

We ran blur at the same size and settings with `sodac`, changing one option at a time and editing nothing.

| Variant | Cycles |
|---|---:|
| `sodac` output as generated (`--cluster none`) | 131,528 |
| the output with `--cluster fine` or `--cluster coarse` | 131,519 |
| the output with `--cluster full` | 37,127 |

- The cycles are from LightningSim, and every loop reports II = 1 in the synthesis report.
- The module loops of the plain output end on data.
  - Each reports II = 1, but an iteration latency of 4 and no trip count.
  - The run takes 4.01 cycles per element.
- `--cluster full` removes this problem.
  - It fuses the modules, so only three loops are left.
  - The design takes 37,127 cycles, 13% above the memory roofline.

## What is in the folder

- `baseline/` has `plain.cpp`, the plain C implementation of the SODA program, with `blur.h` and `testbench.cpp`.
  - `plain.cpp` is the baseline and the agent's starting kernel.
- `SODA/cluster_full/` is the SODA design of the table (`sodac --cluster full`): `kernel.cpp`, `host.cpp`, `frt.h`, `config.json` and the command (`sodac_command.txt`).
- `SODA/as_generated/` is the unmodified `sodac --cluster none` output.
- `SODA/blur.soda` is the SODA input program.
- `HLSmith-Alpha/` has what the agent wrote on this bench, unedited: its best kernel (`kernel.cpp`) and its report (`REPORT.md`).
  - The unchanged header and testbench are next to them, so the kernel can be simulated as it is.
  - A new run writes into its own workspace (`python -m hlsmith new-task`), never into this folder.
- `task.json` is the task definition an agent receives (see `docs/TASKS.md`).
- `results.json` has every number above with its method and source.

## Upstream and licence

- We use the SODA compiler by Blaok (2019), under the MIT licence.
- The `.soda` programs are from its `tests/src`.
- See `THIRD_PARTY_NOTICES.md`.
