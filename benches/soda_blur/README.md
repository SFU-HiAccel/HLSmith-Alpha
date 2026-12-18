# SODA blur (`soda_blur`)

Blur stencil on a 1024×1024 uint16 image (SODA's `blur.soda`), one iteration. Part `xcu280-fsvh2892-2L-e`, clock 3.33 ns. The top function of the baseline is `workload`; the SODA-generated design's is `blur_kernel`.

## Results

| Design | Cosim cycles | LightningSim cycles | csynth latency | DSP | LUT | FF | BRAM_18K |
|---|---:|---:|---:|---:|---:|---:|---:|
| Baseline (naive) | 4,330,395 | 4,330,355 | 4,188,384 | 8 | 13,304 | 53,977 | 1,086 |
| ChatHLS | 2,137,526 | 775,643 | 2,144,799 | 2,276 | 261,433 | 120,823 | 1,056 |
| SODA, as generated (`--cluster none`) | 131,580 | 131,528 | not reported † | 64 | 49,645 | 33,977 | 182 |
| **SODA, `--cluster full`** | 37,179 | 37,127 | not reported † | 64 | 19,137 | 26,929 | 184 |
| **HLSmith-Alpha agent** | 33,115 | 33,075 | 32,983 | 64 | 11,492 ¹ | 8,818 ¹ | 61 ¹ |

¹ Vivado RTL synthesis

† csynth gives no latency for these designs: the top level is a dataflow region whose loops end on an end-of-stream flag, so the report shows "-" for cycles, interval and trip count. The cycle counts come from real cosim and LightningSim.

Memory roofline: **32,768 cycles** when reads and writes overlap on separate m_axi ports (65,536 on one shared port).

## Hardware results (U280)

| Design | Achieved frequency (MHz) | Mean time | All correct |
|---|---:|---:|:---:|
| HLSmith-Alpha agent | 300 | 160.436 ± 0.056 µs | yes |
| SODA `--cluster full` | 300 | 162.110 ± 0.059 µs | yes |

Each time is the mean of 100 hardware runs.

## Why the SODA output is slow, and what SODA can do

Blur at the same size and settings, LightningSim cycles, every loop reporting II = 1 in csynth. Each row is `sodac` output with one option changed, and nothing edited:

| Variant | Cycles |
|---|---:|
| `sodac` output as generated (`--cluster none`) | 131,528 |
| the output with `--cluster fine` or `--cluster coarse` | 131,519 |
| **the output with `--cluster full`** | **37,127** |

- **The module loops end on data.** Every module loop of the plain output reports II = 1 but an iteration latency of 4 and no trip count, and the run takes 4.01 cycles per element.
- **`--cluster full` removes the problem.** It fuses the modules, so only three loops are left, and the design takes 37,127 cycles, 13% above the memory roofline.

## What is in the folder

| Path | Contents |
|---|---|
| `baseline/` | `plain.cpp`, the plain C implementation of the SODA program (the baseline and the agent's starting kernel), `blur.h` and `testbench.cpp` |
| `SODA/cluster_full/` | The SODA design of the table: `sodac --cluster full` output: `kernel.cpp`, `host.cpp`, `frt.h`, `config.json` and the command (`sodac_command.txt`) |
| `SODA/as_generated/` | The unmodified `sodac --cluster none` output |
| `SODA/blur.soda` | The SODA input program |
| `HLSmith-Alpha/` | What the agent wrote on this bench, unedited: its best kernel (`kernel.cpp`) and its report (`REPORT.md`), next to the unchanged header and testbench so that the kernel can be simulated as it is. A new run writes into its own workspace (`python -m hlsmith new-task`), never into this folder |
| `task.json` | The task definition an agent receives (see `docs/TASKS.md`) |
| `results.json` | Every number above with its method and source |

## Upstream and licence

SODA compiler by Blaok (2019), MIT licence. The `.soda` programs are from its `tests/src`. See `THIRD_PARTY_NOTICES.md`.
