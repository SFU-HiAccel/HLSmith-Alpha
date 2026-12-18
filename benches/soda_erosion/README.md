# SODA erosion (`soda_erosion`)

Erosion (19×19-window minimum, computed as a vertical then a horizontal 19-wide minimum) stencil on a 1024×1024 int16 image (SODA's `erosion.soda`), one iteration. Part `xcu280-fsvh2892-2L-e`, clock 3.33 ns. The top function of the baseline is `workload`; the SODA-generated design's is `erosion_kernel`.

## Results

| Design | Cosim cycles | LightningSim cycles | csynth latency | DSP | LUT | FF | BRAM_18K |
|---|---:|---:|---:|---:|---:|---:|---:|
| Baseline (naive) | 94,347,107 | 91,900,467 | 20,621,532 | 142 | 14,437 | 11,028 | 1,030 |
| ChatHLS | not feasible | not feasible | 10,825,747 | 0 | 10,949 | 3,561 | 1,024 |
| SODA, as generated (`--cluster none`) | 100,314 | 100,253 | not reported † | 0 | 132,990 | 67,490 | 310 |
| **SODA, `--cluster full`** | 37,764 | 37,703 | not reported † | 0 | 35,201 | 41,375 | 328 |
| **HLSmith-Alpha agent** | 34,075 | 34,035 | 32,932 | 0 | 41,407 ¹ | 38,935 ¹ | 45 ¹ |

¹ Vivado RTL synthesis

† csynth gives no latency for these designs: the top level is a dataflow region whose loops end on an end-of-stream flag, so the report shows "-" for cycles, interval and trip count. The cycle counts come from real cosim and LightningSim.

Memory roofline: **32,768 cycles** when reads and writes overlap on separate m_axi ports (65,536 on one shared port).

## Hardware results (U280)

| Design | Achieved frequency (MHz) | Mean time | All correct |
|---|---:|---:|:---:|
| HLSmith-Alpha agent | 300 | 160.455 ± 0.064 µs | yes |
| SODA `--cluster full` | 300 | 164.935 ± 0.085 µs | yes |

Each time is the mean of 100 hardware runs.

## What is in the folder

| Path | Contents |
|---|---|
| `baseline/` | `plain.cpp`, the plain C implementation of the SODA program (the baseline and the agent's starting kernel), `erosion.h` and `testbench.cpp` |
| `SODA/cluster_full/` | The SODA design of the table: `sodac --cluster full` output: `kernel.cpp`, `host.cpp`, `frt.h`, `config.json` and the command (`sodac_command.txt`) |
| `SODA/as_generated/` | The unmodified `sodac --cluster none` output |
| `SODA/erosion.soda` | The SODA input program |
| `HLSmith-Alpha/` | What the agent wrote on this bench, unedited: its best kernel (`kernel.cpp`) and its report (`REPORT.md`), next to the unchanged header and testbench so that the kernel can be simulated as it is. A new run writes into its own workspace (`python -m hlsmith new-task`), never into this folder |
| `task.json` | The task definition an agent receives (see `docs/TASKS.md`) |
| `results.json` | Every number above with its method and source |

## Upstream and licence

SODA compiler by Blaok (2019), MIT licence. The `.soda` programs are from its `tests/src`. See `THIRD_PARTY_NOTICES.md`.
