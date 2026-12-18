# mm1024 report (sessions 1 and 2)

## Final numbers (experiment `b2`; kernel.cpp is this design)
- Cycles (LightningSim): **801,254** (session 1 best, a2: 920,000)
- Vivado: DSP 7,040 (78.0%, inside the 6,317-7,219 window), LUT 754,092 (57.8%), FF 1,079,954 (41.4%), BRAM 76, URAM 688 (71.7%). Post-synthesis period 4.389 ns (a2: 2.808 ns). The cycle count is what is scored; the target clock of 3.33 ns is not met after synthesis.
- csim: correct=True (Passed!)

## Architecture (b2)
- Output-stationary PE grid of TI x TJ = 22 x 64 = 1,408 fp32 MACs per cycle (7,040 DSP at 5 DSP per MAC).
- A is held in 22 UltraRAM banks, B in 64 banks, both as 512-bit words (16 fp32). A is zero-padded to 1056 rows (6 blocks of 176 = 22 x R=8); J = 1024 = 16 blocks of 64 with no padding.
- Each PE interleaves R=8 output rows, so its accumulator is an 8-deep shift register. The fp-add recurrence then has distance 8 and the loop reaches II=1. Each output accumulates over k in order.
- One flattened II=1 loop over (ib, jb, kk, kl, p) does compute. The same loop also writes the incoming A and B words (one 512-bit word of each per cycle, from two streams fed by `load_A` and `load_B` on separate m_axi bundles) into the URAM buffers. Compute starts after a fixed delay D0 = 22*8*64 + 128 = 11,392 cycles (the words of A block 0 plus a margin), when A block 0 has arrived. B block 0 arrives long before it is used, because B fills at one row per 64 cycles and block 0 needs 64 rows (4,096 cycles). A and B blocks used later are always loaded before they are needed: all of B is in by cycle 65.6k, while block jb=1 of B is first needed at cycle D0 + 8,192.
- A dataflow store task takes 22 result streams of 2,048 bits, one per ti. It writes C as 4-beat bursts per row segment, and skips the padded rows >= 1024. C is overwritten, never accumulated into.

## Experiments
- a1 (session 1): csim failed, because ap_uint<2560> exceeded the default AP_INT_MAX_W.
- a2 (session 1): 16 x 80 grid, A and B loaded fully before compute (sequential load phase), J padded to 1040. 920,000 cycles, DSP 6,400. Synthesis took 1.8 h.
- b1 (session 2): 22 x 64 grid, loads overlapped with compute as described above. csim passed. Vivado: DSP 7,038, LUT 752,924, URAM 688. LightningSim: **1,441,820 cycles**, because the store task was the bottleneck. The cause was the store loop. The inner loop over beats sat inside a per-row loop, so every 4-beat row burst was followed by about 80 idle cycles (86 cycles per row, seen in the module start/end cycles of `store_Pipeline_...215_6`).
- b2 (session 2): same as b1, but the store loop is flattened into one II=1 loop over (row, beat) with the row bound clipped to the valid rows. csim passed, DSP 7,040. **801,254 cycles.** This is the final design. Note that `bin/hls diag b2` still prints a store latency of 3.2M. That value comes from the csynth module reports, which I think are an artifact of the variable trip counts, and the LightningSim number is the one that counts.

## Gap to the floor
- Memory floor: 131,072 cycles, not binding.
- Compute floor at 7,040 DSP: 1,073,741,824 / 1,408 = 762,600 cycles.
- Measured 801,254 = 786,432 (compute iterations for A padded to 1056 rows: 6 x 16 x 8,192) + 11,392 (start delay D0) + about 3.4k (pipeline fill, drain and the last store burst). By the module times, `compute` ends at cycle 797,918.
- Padding of A from 1024 to 1056 rows costs 23.8k cycles (3.1%). The PE grid sizes in the DSP window cannot divide 1024 exactly: 1,024 = 2^10, and any grid of at least 1,264 PEs that is not 2,048 has a non-power-of-two side, so some dimension has to be padded. 1,024 PEs (5,120 DSP) are below the window and 2,048 PEs do not fit. Alternatives such as 20 x 64 (padding to 1,120 rows for R=8) are worse, or about the same.
- The start delay D0 of 11.4k cycles (1.4%) exists because A is loaded row by row, so block 0 of A has to be complete before the first tile starts. Loading the first A block and the first B block in k-major order would remove most of it. I did not try that, since each synthesis takes about 2 h for a gain of at most 1.4%, and it would change the load order of the first block only.
- The post-synthesis clock is 4.389 ns, not the 3.33 ns target. This does not change the cycle count, but it would matter for wall-clock time.

## What limits the design now
The compute array is the limit. The design runs at 98% of the iteration count needed for the padded problem, and 95% of the ideal 762,600. The remaining 4.8% is A-padding (3.1%) and the start delay (1.4%), plus a small drain.
