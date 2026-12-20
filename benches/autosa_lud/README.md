# AutoSA LU decomposition (`autosa_lud`)

This bench is an LU decomposition without pivoting of a 24×24 fp32 matrix.

- It outputs U[k][i] (i ≥ k) and the multipliers L[k][j] (j > k), stored as in `plain.cpp`.
- The top function of the baseline is `lu_kernel`, and that of the AutoSA-generated design is `kernel0`.
- We compare the HLSmith-Alpha design against the baseline, ChatHLS, and AutoSA.

## Experimental setup

- Board and part: AMD Alveo U280 (`xcu280-fsvh2892-2L-e`), with a target clock period of 3.33 ns.
- Tools: Vitis HLS and Vivado 2023.2.
- Cycles are from real co-simulation and from LightningSim.
- Resources are from the Vitis HLS synthesis report (an estimate), except where marked as Vivado RTL synthesis.

## Results

| Design                  | Cosim cycles | LightningSim cycles | csynth latency | DSP   | LUT      | FF       | BRAM_18K |
| ----------------------- | -----------: | ------------------: | -------------: | ----: | -------: | -------: | -------: |
| Baseline (naive)        | 164,745      | 163,397             | 445,465        | 5     | 3,013    | 2,956    | 10       |
| ChatHLS                 | 106,385      | 164,360             | 457,393        | 5     | 899      | 893      | 8        |
| AutoSA (N=24)       | 2,952        | 2,891               | 2,492 – 3,044  | 1,587 | 918,962  | 695,279  | 24       |
| HLSmith-Alpha agent | 1,656        | 1,559               | 2,171          | 115   | 39,431 ¹ | 78,385 ¹ | 47 ¹     |

¹ Vivado RTL synthesis

- LightningSim is 1,348 cycles below real co-simulation for the baseline, and 61 cycles below it for AutoSA.

## Hardware results (U280)

| Design | Achieved frequency (MHz) | Mean time | All correct |
|---|---:|---:|:---:|
| HLSmith-Alpha agent | 300 | 8.30 ± 0.73 µs | yes |
| HLSmith-Alpha agent | 200 | 11.44 µs | yes |
| HLSmith-Alpha agent | 141 | 15.20 µs | yes |
| AutoSA (N=24) | 200 | 28.40 µs ² | yes |
| AutoSA (N=24) | 141 | 28.41 µs ² | yes |

- Each time is the mean of 100 hardware runs at 300 MHz, and of 20 hardware runs at 200 and 141 MHz.
- ² The AutoSA design writes its result through many small one-float AXI writes, and each waits for an HBM response.
  - The likely reason for the unchanged time is that this wait is a fixed time in nanoseconds.
  - It does not shrink when the kernel clock rises, so a faster clock only speeds up the compute part, which the memory wait hides.
  - We did not measure this on the hardware.

## Why the agent's kernel beats the AutoSA design

- The PE loops of the AutoSA-generated kernel cannot be pipelined at II = 1.
  - Vitis HLS reports an II violation (HLS 200-880), a carried dependence through the local buffer of the PE.
  - It ends at II = 4 in 276 PEs and II = 18 in 253 PEs, where the requested II was 1.
- The agent's divide and update loops run at II = 1.

## What is in the folder

- `baseline/` has `plain.cpp`, `kernel.h` and `testbench.cpp`.
  - `plain.cpp` is the baseline and the agent's starting kernel.
- `AutoSA/` has the AutoSA output: `kernel_kernel.cpp`, `kernel_kernel.h`, `kernel.h`, AutoSA's testbench `kernel_host.cpp`, its input `kernel.c` and the generation command `cmd`.
- `HLSmith-Alpha/` has what the agent wrote on this bench, unedited: its best kernel (`kernel.cpp`) and its report (`REPORT.md`).
  - The unchanged header and testbench are next to them, so the kernel can be simulated as it is.
  - A new run writes into its own workspace (`python -m hlsmith new-task`), never into this folder.
- `task.json` is the task definition an agent receives (see `docs/TASKS.md`).
- `results.json` has every number above with its method and source.

## Things to know

- We use N = 24 because it is the largest AutoSA LU size whose RTL passed real co-simulation.
  - A larger N = 32 in space-time 4 passed C simulation but gave wrong RTL output.

## Upstream and licence

- We use AutoSA (UCLA-VAST/AutoSA), `autosa_tests/lu`, under the MIT licence.
- See `THIRD_PARTY_NOTICES.md`.
