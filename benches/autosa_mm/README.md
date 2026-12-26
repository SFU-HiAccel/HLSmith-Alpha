# AutoSA matrix multiply (`autosa_mm`)

This bench is a matrix multiply, C[i][j] = Σₖ A[i][k]·B[j][k] (C = A·Bᵀ, C overwritten), with I = J = K = 1024 in fp32.

- The top function of the baseline is `autosa_mm`, and that of the AutoSA-generated design is `kernel0`.
- We compare the HLSmith-Alpha designs against the baseline, ChatHLS, and AutoSA.

## Experimental setup

- Board and part: AMD Alveo U280 (`xcu280-fsvh2892-2L-e`), with a target clock period of 3.33 ns.
- Tools: Vitis HLS and Vivado 2023.2.
- Cycles are from Co-Simulation and from LightningSim.
- Resources are from the Vitis HLS synthesis report (an estimate), except where marked as Vivado RTL synthesis.

## Results

| Design                       | Cosim cycles | LightningSim cycles            | csynth latency        | DSP   | LUT     | FF        | BRAM_18K | URAM |
| ---------------------------- | -----------: | -----------------------------: | --------------------: | ----: | ------: | --------: | -------: | ---: |
| Baseline (naive triple loop) | not feasible | 167,783,694,336 (extrapolated) ² | 167,503,724,616       | 5     | 8,396   | 8,950     | 30       | 0 |
| ChatHLS                      | not feasible | not feasible                   | 167,503,724,616       | 5     | 8,396   | 8,950     | 30       | 0 |
| AutoSA (`st0_c6`)    | 1,118,511    | 1,118,441                      | 1,048,845 – 1,054,811 | 5,120 | 735,169 | 965,292   | 3,180    | 0 |
| AutoSA (`st3`, 64 PEs × SIMD 16, array partition 128×128×32) | -            | 1,063,613                  | 1,112,803             | 5,120 | 506,056 | 803,561   | 922      | 0 |
| AutoSA (`st3`, 128 PEs, j tile 128) | -            | 1,073,810                      | -                     | 5,120 | 626,917 | 880,250   | 1,498    | 0 |
| HLSmith-Alpha agent (7,040 DSP) | 801,369      | 801,254                        | 797,915 – 3,224,922 ³ | 7,040 | 754,092 ¹ | 1,079,954 ¹ | 76 ¹   | 688 |
| HLSmith-Alpha agent (6,400 DSP) | -            | 849,467                        | 841,650               | 6,399 | 607,452 ¹ | 885,752 ¹ | 976 ¹    | 0 |
| HLSmith-Alpha agent (6,400 DSP, PE-chain brief) | -            | 952,661                        | 853,243               | 6,400 | 1,101,384 ¹ | 1,495,101 ¹ | 74 ¹     | 0 |
| HLSmith-Alpha agent (5,120 DSP) | -            | 1,054,487                      | 1,053,439             | 5,120 | 311,705 ¹ | 437,987 ¹ | 588 ¹  | 0 |

- ¹ Vivado RTL synthesis. The URAM of the AutoSA rows is from the synthesis report, which shows none.
- ² The baseline cycle count is extrapolated, because LightningSim fails with an integer overflow above n=256 and co-simulation is not feasible at n=1024.
  - It is `156.25·n³ + 11·n²`, fitted to LightningSim at n=128 and n=256.
  - The fit predicts LightningSim at n=192 to within 74 cycles.
  - Co-simulation and LightningSim agree at n=128 (327,860,370 and 327,860,300).
  - The numbers are in `results.json`.
- ³ The csynth latency of the 7,040 DSP design is the range from the Vitis HLS report, minimum 797,915 and maximum 3,224,922 cycles.
  - The measured counts are 801,369 (Co-Simulation) and 801,254 (LightningSim), inside the range and close to the minimum.
  - The compute module has a fixed latency of 797,840 cycles. Only the store module has a range (26,113 to 3,224,833), because its loop bounds are not fixed at synthesis, so the maximum assumes the largest trip counts.
- The memory roofline is 131,072 cycles when reads and writes overlap on separate m_axi ports, and 196,608 cycles on one shared port.
- The RTL of the AutoSA-generated design passed the Verilator functional check (65,536 words compared, bit-exact).

## Hardware results (U280)

| Design | Achieved frequency (MHz) | Mean time | All correct |
|---|---:|---:|:---:|
| HLSmith-Alpha agent (5,120 DSP) | 200 | 5.433 ± 0.028 ms | yes |
| HLSmith-Alpha agent (5,120 DSP) | 243 | 5.212 ± 0.019 ms | yes |
| HLSmith-Alpha agent (5,120 DSP) | 255 | 5.207 ± 0.027 ms | yes |
| AutoSA `st3`, 64 PEs × SIMD 16 (5,120 DSP) | 200 | 5.402 ± 0.007 ms | yes |
| AutoSA `st3`, 64 PEs × SIMD 16 (5,120 DSP) | 206 | 5.272 ± 0.004 ms | yes |
| AutoSA `st3`, 64 PEs × SIMD 16 (5,120 DSP) | 166 | 6.533 ± 0.003 ms | yes |

Each time is the mean of 30 hardware runs.

## The PE-chain run

The fourth agent session had the same 6,400 ± 2% DSP window and a changed brief.

- The brief asked for separate PE functions, each with its own accumulators, instantiated several times and connected with `hls::stream` under DATAFLOW.
  - Operands are forwarded from PE to PE, not broadcast from a shared buffer, and there is no single large compute function.
- The kernel is a 4 × 40 grid of 160 PEs with 8 MAC lanes each (1,280 MACs, 6,400 DSP).
- It passed C simulation and the Verilator functional check (65,536 words compared, bit-exact).
- It takes 952,661 LightningSim cycles, 12% more than the broadcast-style kernel above (849,467).
- It uses 1,101,384 LUT (84.5% of the device, 1.8× the broadcast kernel), 74 BRAM_18K and no URAM.
  - The accumulators are shift registers in logic (84,291 SRLs).
  - The A and B buffers are forced into LUT RAM, about 2 Mbit in total.
- The A operand stream needs a full 512-bit beat on every cycle (16 words per cycle), because a 256 × 80 tile re-reads A for each of the 13 j-tiles.
- The agent's report attributes the remaining 12% above its compute roofline to a stall of the A loader that it did not trace to its cause.

## What is in the folder

- `baseline/` has `plain.cpp`, `kernel.h` and `testbench.cpp`.
  - `plain.cpp` is the naive triple loop, which is the baseline and the agent's starting kernel.
- `AutoSA/` is the AutoSA output of candidate `st0_c6` with Vitis 2023.2 pragmas: `kernel_kernel.cpp`, `kernel_kernel.h`, `kernel.h` and AutoSA's own testbench `kernel_host.cpp`.
  - It is space-time 0, array partition 512×512×8, latency 4×8, SIMD 8 and 128 PEs.
- `AutoSA/st3_128pe_j128/` is the `st3` design with 128 PEs and a j tile of 128: the kernel, header and host files and the generation command `cmd`.
  - It is array partition N×128×16, latency 8×16 and SIMD 8.
- `AutoSA/st3_64pe_simd16/` is the best AutoSA design at 5,120 DSP: `kernel_kernel.cpp`, `kernel_kernel.h`, `kernel.h`, `kernel_host.cpp` and the generation command `cmd`.
  - It is space-time 3, array partition 128×128×32, latency 16×16, SIMD 16 and 64 PEs.
  - Its RTL passed the Verilator check (65,536 words, bit-exact, `Passed!`).
- `HLSmith-Alpha/` has what the agent wrote on this bench, unedited: its best kernel (`kernel.cpp`) and its report (`REPORT.md`).
  - The unchanged header and testbench are next to them, so the kernel can be simulated as it is.
  - A new run writes into its own workspace (`python -m hlsmith new-task`), never into this folder.
- `HLSmith-Alpha_pechain/` is the PE-chain run: its best kernel (`kernel.cpp`), its report (`REPORT.md`) and the unchanged header and testbench.
  - The DSP count was limited to 6,400 ± 2%, and results are drained through the grid.
- `HLSmith-Alpha_dsp5120/` is the same for the run with the DSP count limited to 5,120 ± 2%.
- `HLSmith-Alpha_dsp6400/` is the same for the run with the DSP count limited to 6,400 ± 2%.
- `task.json` is the task definition an agent receives (see `docs/TASKS.md`).
- `results.json` has every number above with its method and source.

## Things to know

- AutoSA drains C through a 128-bit chain.
  - The kernel's C port is 512 bits wide, but the drain modules between the PEs and the port pass 4 floats per cycle, and the last writer has II 4.
  - The drain of every tile except the last is hidden behind the next tile's compute.
  - For `st0_c6` (a 512 × 512 C tile) the PEs end at cycle 1,052,673 and the kernel at 1,118,441, so the last tile takes 65,536 cycles to drain, 5.9% of the run.
  - The `st3` designs with a j tile of 128 have small C tiles and lose about 0.2%.
  - LightningSim's unbounded-FIFO run shows that the finite stream depths cost under 0.05% in all three designs.
  - The A and B ports run at 49 to 56% of their bandwidth, so there is no load limit at a j tile of 128.

## Upstream and licence

- We use AutoSA (UCLA-VAST/AutoSA, commit `b61a1b4`), kernel `autosa_tests/mm`, under the MIT licence.
- See `THIRD_PARTY_NOTICES.md`.
