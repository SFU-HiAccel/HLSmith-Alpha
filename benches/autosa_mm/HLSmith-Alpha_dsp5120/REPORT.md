# REPORT: mm1024 (C = A * B^T, fp32)

## Final numbers (experiment `b1`, = current `kernel.cpp`)
- Cycles (LightningSim): **1,054,487**
- Vivado post-synthesis: DSP 5,120 (56.7%), LUT 311,705 (23.9%), FF 437,987 (16.8%), BRAM_18K 588 (14.6%), URAM 0. Synthesis period 2.306 ns.
- csim: `correct=True`
- Floors: compute floor at 5,120 DSP = 1,048,576; memory floor = 131,072. The design is 5,911 cycles (0.56%) above the compute floor.

## Architecture
- fp32 multiply-add uses 5 DSP, so 5,120 DSP gives 1,024 MAC/cycle. Each cycle computes 8x8 (i,j) output pairs, each a 16-element k dot product. The dot product is an explicit balanced adder tree, then one accumulate.
- 64x64 output tiles, 256 tiles. One 512-bit beat carries 16 consecutive k values of one row.
- Top-level dataflow, with a single invocation of each stage:
  `load_a` and `load_b` (separate m_axi bundles, one beat per cycle each) -> streams -> `compute` -> stream of 8x8 blocks -> `store_c`.
- `compute` owns manually double-buffered A and B tile buffers (BRAM, 8 banks x 16-float words, parity as an address bit).
  - While it computes tile t-1 it fills tile t from the streams. A and B each need 4,096 beats per tile and compute takes 4,096 cycles, so load and compute are balanced.
  - The loop order within a tile is kb, ig, jg. The accumulator for a given pair is revisited only every 64 cycles, so the fadd latency does not stop II=1.
  - Accumulators live in LUTRAM and are written to the output stream on the last kb.
- `store_c` reorders blocks into rows and writes them out as 512-bit bursts. It takes about 650 cycles per tile, which is hidden.

## Experiments
- `a1`: the same tiling, with a `#pragma HLS dataflow` loop over the 256 tiles and PIPO buffers.
  - csim passed; DSP 5,120; LUT 354k; 2,296,577 cycles.
  - csynth predicted II=4,171 per tile, but LightningSim shows each tile iteration (load, compute, store) running after the previous one finished, about 8,950 cycles per tile. The dataflow-in-loop iterations did not overlap.
- `b1`: moved the tile loop inside each stage, with one top-level dataflow and manual ping-pong inside `compute`.
  - csim passed; 1,054,487 cycles; fits the device.

## What limits the design now
Remaining gap to the compute floor: 5,911 cycles.
- About 4,096 cycles are the prologue. Tile 0 has to be fully loaded into the buffer before its compute starts, because the loop runs 257 supersteps. The first superstep only fills; the last only computes.
- The remainder (about 1,800 cycles) is pipeline depth of the compute loop (about 45 stages), the final tile's store drain (about 670 cycles, visible in the store_c timeline) and stream latencies. I did not measure this split separately, only the totals from the module timeline.
- Compute cannot go below the floor with 5,120 DSP. I did not try cutting the prologue by starting tile 0 in streaming (slab) order. It would save at most about 0.4%, and it needs a different buffering scheme for tile 0.
- Not checked: DRAM efficiency on real hardware. The 64-row tile reads are 4 KB contiguous bursts per row and the design is only measured with LightningSim.
