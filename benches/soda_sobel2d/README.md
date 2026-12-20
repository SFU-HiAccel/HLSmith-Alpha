# SODA sobel2d (`soda_sobel2d`)

This bench is a Sobel edge filter on a 1024×1024 int16 image (SODA's `sobel2d.soda`), one iteration.

- The top function of the baseline is `workload`, and that of the SODA-generated design is `sobel2d_kernel`.
- We compare the HLSmith-Alpha design against the baseline, ChatHLS, and SODA.

## Experimental setup

- Board and part: AMD Alveo U280 (`xcu280-fsvh2892-2L-e`), with a target clock period of 3.33 ns.
- Tools: Vitis HLS and Vivado 2023.2.
- LightningSim and real co-simulation measure the cycles.
- Resources are from the Vitis HLS synthesis report (an estimate), except where marked as Vivado RTL synthesis.

## Results

| Design | Cosim cycles | LightningSim cycles | csynth latency | DSP | LUT | FF | BRAM_18K |
|---|---:|---:|---:|---:|---:|---:|---:|
| Baseline (naive) | 19,612,035 | 19,089,523 | 8,388,755 | 2 | 6,079 | 6,693 | 32 |
| ChatHLS | FAIL | FAIL | 1,581,057 | 2,044 | 176,147 | 93,891 | 0 |
| SODA, as generated (`--cluster none`) | 131,589 | 131,528 | not reported † | 64 | 71,282 | 38,126 | 182 |
| SODA, `--cluster full` | 37,179 | 37,127 | not reported † | 64 | 10,612 ¹ | 12,559 ¹ | 95 ¹ |
| HLSmith-Alpha agent | 33,083 | 33,043 | 32,951 | 64 | 12,006 ¹ | 6,995 ¹ | 105 ¹ |

¹ Vivado RTL synthesis

- † The synthesis report gives no latency for these designs, and shows "-" for cycles, interval and trip count.
  - Their top level is a dataflow region whose loops end on an end-of-stream flag.
  - Their cycle counts come from real co-simulation and LightningSim.
- The memory roofline is 32,768 cycles when reads and writes overlap on separate m_axi ports, and 65,536 cycles on one shared port.

## Hardware results (U280)

| Design | Achieved frequency (MHz) | Mean time | All correct |
|---|---:|---:|:---:|
| HLSmith-Alpha agent | 300 | 160.437 ± 0.063 µs | yes |
| SODA `--cluster full` | 300 | 162.076 ± 0.072 µs | yes |

Each time is the mean of 100 hardware runs.

## What is in the folder

- `baseline/` has `plain.cpp`, the plain C implementation of the SODA program, with `sobel2d.h` and `testbench.cpp`.
  - `plain.cpp` is the baseline and the agent's starting kernel.
- `SODA/cluster_full/` is the SODA design of the table (`sodac --cluster full`): `kernel.cpp`, `host.cpp`, `frt.h`, `config.json` and the command (`sodac_command.txt`).
- `SODA/as_generated/` is the unmodified `sodac --cluster none` output.
- `SODA/sobel2d.soda` is the SODA input program.
- `HLSmith-Alpha/` has what the agent wrote on this bench, unedited: its best kernel (`kernel.cpp`) and its report (`REPORT.md`).
  - The unchanged header and testbench are next to them, so the kernel can be simulated as it is.
  - A new run writes into its own workspace (`python -m hlsmith new-task`), never into this folder.
- `task.json` is the task definition an agent receives (see `docs/TASKS.md`).
- `results.json` has every number above with its method and source.

## Upstream and licence

- We use the SODA compiler by Blaok (2019), under the MIT licence.
- The `.soda` programs are from its `tests/src`.
- See `THIRD_PARTY_NOTICES.md`.
