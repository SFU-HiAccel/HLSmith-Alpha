# SODA sobel2d (`soda_sobel2d`)

Sobel edge filter on a 1024×1024 int16 image (SODA's `sobel2d.soda`), one iteration. Part `xcu280-fsvh2892-2L-e`, clock 3.33 ns. The top function of the baseline is `workload`; the SODA-generated design's is `sobel2d_kernel`.

## Results

| Design | Cosim cycles | LightningSim cycles | csynth latency | DSP | LUT | FF | BRAM_18K |
|---|---:|---:|---:|---:|---:|---:|---:|
| Baseline (naive) | 19,612,035 | 19,089,523 | 8,388,755 | 2 | 6,079 | 6,693 | 32 |
| ChatHLS | FAIL | FAIL | 1,581,057 | 2,044 | 176,147 | 93,891 | 0 |
| SODA, as generated (`--cluster none`) | 131,589 | 131,528 | not reported † | 64 | 71,282 | 38,126 | 182 |
| **SODA, `--cluster full`** | 37,179 | 37,127 | not reported † | 64 | 22,019 | 28,326 | 188 |
| **HLSmith-Alpha agent** | 33,083 | 33,043 | 32,951 | 64 | 12,006 ¹ | 6,995 ¹ | 105 ¹ |

¹ Vivado RTL synthesis

† csynth gives no latency for these designs: the top level is a dataflow region whose loops end on an end-of-stream flag, so the report shows "-" for cycles, interval and trip count. The cycle counts come from real cosim and LightningSim.

Memory roofline: **32,768 cycles** when reads and writes overlap on separate m_axi ports (65,536 on one shared port).

## Hardware results (U280)

| Design | Achieved frequency (MHz) | Mean time | All correct |
|---|---:|---:|:---:|
| HLSmith-Alpha agent | 300 | 160.437 ± 0.063 µs | yes |
| SODA `--cluster full` | 300 | 162.076 ± 0.072 µs | yes |

Each time is the mean of 100 hardware runs.

## What is in the folder

| Path | Contents |
|---|---|
| `baseline/` | `plain.cpp`, the plain C implementation of the SODA program (the baseline and the agent's starting kernel), `sobel2d.h` and `testbench.cpp` |
| `SODA/cluster_full/` | The SODA design of the table: `sodac --cluster full` output: `kernel.cpp`, `host.cpp`, `frt.h`, `config.json` and the command (`sodac_command.txt`) |
| `SODA/as_generated/` | The unmodified `sodac --cluster none` output |
| `SODA/sobel2d.soda` | The SODA input program |
| `HLSmith-Alpha/` | What the agent wrote on this bench, unedited: its best kernel (`kernel.cpp`) and its report (`REPORT.md`), next to the unchanged header and testbench so that the kernel can be simulated as it is. A new run writes into its own workspace (`python -m hlsmith new-task`), never into this folder |
| `task.json` | The task definition an agent receives (see `docs/TASKS.md`) |
| `results.json` | Every number above with its method and source |

## Upstream and licence

SODA compiler by Blaok (2019), MIT licence. The `.soda` programs are from its `tests/src`. See `THIRD_PARTY_NOTICES.md`.
