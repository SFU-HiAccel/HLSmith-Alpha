# soda_sobel2d report

## Final (experiment `a2`, kernel.cpp)
- Cycles (LightningSim): **33,043** (floor 32,768 with separate read/write ports; +275, 0.8%)
- Resources (Vivado): LUT 12,006, FF 6,995, DSP 64, BRAM_18K 105, URAM 0 (all far below the device limits, DSP in window)
- csim: correct=True. Synth period 3.357 ns (target 3.33 ns; slightly above, as reported by Vivado).

## Architecture
Three-stage DATAFLOW: `load` -> `compute` -> `store`, connected by 512-bit streams.
- load/store: 512-bit (32 x int16) beats via `max_widen_bitwidth=512`, separate m_axi bundles (gmem0 read, gmem1 write), II=1.
- compute: II=1, one 32-pixel word per cycle. Two BRAM line buffers (word per row = 32 words) give rows r-2, r-1, r. A 3-word column window (t-2, t-1, t) supplies the x±1 neighbours across word boundaries. 32 Sobel lanes are fully unrolled. Output lags input by one row plus one word (33 flush iterations).
- Border outputs (x=0, x=1023, rows 0 and 1023) are computed from wrapped or zero neighbours, so they are not a copy of the input as in plain.cpp. They are outside the valid interior and the testbench does not check them.

## Experiments
- a1: stream depth 64, burst length 64. 34,059 cycles. The compute stage ended ~943 cycles after load, and store 272 after that, so the output stream backpressured.
- a2: s_out depth 512, burst length 128. **33,043 cycles**, same resources apart from +1k LUT (FIFO). This is the final design.

Only two experiments were run, so these are the only variants checked.

## Remaining gap to the floor (275 cycles)
From the LightningSim timeline of a2: load ends at 32,844, compute at 32,886, store at 33,043.
- Load ends 76 cycles after the 32,768 floor. I did not isolate the cause. It is probably the initial AXI read latency plus burst gaps, but this is unverified.
- Compute ends 42 cycles after load. The 33-word lookahead needed for the last valid row accounts for most of it. Not removable without skipping the border row 1023 output, which would save only ~33 cycles.
- Store ends 157 cycles after compute. I did not measure this. It is probably the AXI write-response latency for the final burst, but that is unverified.
I did not try to reduce any of these further.
