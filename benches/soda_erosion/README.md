# SODA erosion (`soda_erosion`)

This bench is an erosion stencil on a 1024×1024 int16 image (SODA's `erosion.soda`), one iteration.

- It takes the minimum over a 19×19 window, computed as a vertical and then a horizontal 19-wide minimum.
- The top function of the baseline is `workload`, and that of the SODA-generated design is `erosion_kernel`.
- We compare the HLSmith-Alpha design against the baseline, ChatHLS, and SODA.

## Experimental setup

- Board and part: AMD Alveo U280 (`xcu280-fsvh2892-2L-e`), with a target clock period of 3.33 ns.
- Tools: Vitis HLS and Vivado 2023.2.
- LightningSim and real co-simulation measure the cycles.
- Resources are from the Vitis HLS synthesis report (an estimate), except where marked as Vivado RTL synthesis.

## Results

| Design | Cosim cycles | LightningSim cycles | csynth latency | DSP | LUT | FF | BRAM_18K |
|---|---:|---:|---:|---:|---:|---:|---:|
| Baseline (naive) | 94,347,107 | 91,900,467 | 20,621,532 | 142 | 14,437 | 11,028 | 1,030 |
| ChatHLS | not feasible | not feasible | 10,825,747 | 0 | 10,949 | 3,561 | 1,024 |
| SODA, as generated (`--cluster none`) | 100,314 | 100,253 | not reported † | 0 | 132,990 | 67,490 | 310 |
| SODA, `--cluster full` | 37,764 | 37,703 | not reported † | 0 | 13,249 ¹ | 19,780 ¹ | 223 ¹ |
| HLSmith-Alpha agent | 34,075 | 34,035 | 32,932 | 0 | 41,407 ¹ | 38,935 ¹ | 45 ¹ |

¹ Vivado RTL synthesis

- † The synthesis report gives no latency for these designs, and shows "-" for cycles, interval and trip count.
  - Their top level is a dataflow region whose loops end on an end-of-stream flag.
  - Their cycle counts come from real co-simulation and LightningSim.
- The memory roofline is 32,768 cycles when reads and writes overlap on separate m_axi ports, and 65,536 cycles on one shared port.

## Hardware results (U280)

| Design | Achieved frequency (MHz) | Mean time | All correct |
|---|---:|---:|:---:|
| HLSmith-Alpha agent | 300 | 160.455 ± 0.064 µs | yes |
| SODA `--cluster full` | 300 | 164.935 ± 0.085 µs | yes |

Each time is the mean of 100 hardware runs.

## What is in the folder

- `baseline/` has `plain.cpp`, the plain C implementation of the SODA program, with `erosion.h` and `testbench.cpp`.
  - `plain.cpp` is the baseline and the agent's starting kernel.
- `SODA/cluster_full/` is the SODA design of the table (`sodac --cluster full`): `kernel.cpp`, `host.cpp`, `frt.h`, `config.json` and the command (`sodac_command.txt`).
- `SODA/as_generated/` is the unmodified `sodac --cluster none` output.
- `SODA/erosion.soda` is the SODA input program.
- `HLSmith-Alpha/` has what the agent wrote on this bench, unedited: its best kernel (`kernel.cpp`) and its report (`REPORT.md`).
  - The unchanged header and testbench are next to them, so the kernel can be simulated as it is.
  - A new run writes into its own workspace (`python -m hlsmith new-task`), never into this folder.
- `task.json` is the task definition an agent receives (see `docs/TASKS.md`).
- `results.json` has every number above with its method and source.

## Upstream and licence

- We use the SODA compiler by Blaok (2019), under the MIT licence.
- The `.soda` programs are from its `tests/src`.
- See `THIRD_PARTY_NOTICES.md`.
