# soda_blur report

Final: experiment **a3**, 33,075 cycles (LightningSim), csim correct=True.
Resources (Vivado): LUT 11,492, FF 8,818, DSP 64, BRAM 61, URAM 0. Clock period 2.43 ns (target 3.33).
Floor: 32,768 (separate read/write m_axi ports). Gap 307 cycles (0.9%).

## Architecture
Three-stage DATAFLOW: load -> compute -> store, with 512-bit (32 x uint16) streams.
- load: reads 32 pixels/cycle from `input` (inferred single 512-bit burst on gmem0).
- compute: one II=1 loop over a flat word stream, with two row line buffers (LUTRAM, 32 words x 512 bit).
  Each cycle it forms blur_x for 32 lanes (sum of the current, previous and pre-previous row, /3).
  The output is delayed by one word so the x+1/x+2 neighbours cross word boundaries.
  Border (x>=1022 or y>=1022) copies the oldest row, which is input[y]. Two extra drain rows (64 cycles) flush the pipeline.
- store: writes 32 pixels/cycle on a separate port (gmem1), in 256-beat chunks.

## Experiments
- a1: base design, stream depth 64. 37,115 cycles. Store was the bottleneck (compute stalled until 36.9k).
- a2: stream depth 512 and chunked store. Still 37,115, so stream depth was not the cause.
- a3: a2 plus `max_write_burst_length=256 num_write_outstanding=64` on gmem1. 33,075 cycles. LUT rises 7.0k -> 11.5k because of the write buffering.
  I did not inspect the burst splitting in the simulation. My guess for a1/a2 is that the default write bursts and outstanding limit made the writes wait on responses, but that is a guess that was not checked directly. The fix is what was measured.

## Remaining gap (307 cycles)
From the a3 timeline: load ends at 32,844 (32,768 beats + about 76 cycles read latency to first data), compute ends at 32,918 (the 2-row drain, 64 cycles, plus 10), store ends at 33,075 (157 cycles after compute, the write-response latency).
The two row-drain cycles are inherent to a 3-row vertical window. The startup read latency and the final write latency are memory-system latency. I did not try to remove them. The design is at the memory bound; the compute is not limiting.
