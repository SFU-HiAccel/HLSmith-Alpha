# mm1024 report

## Final design: experiment `e1` (kernel.cpp)

| item | value |
|---|---|
| cycles (LightningSim) | **849,467** |
| DSP | 6,399 (window 6,272-6,528) |
| LUT / FF | 607,452 (46.6%) / 885,752 (34.0%) |
| BRAM_18K / URAM | 976 (24.2%) / 0 |
| Vivado period | 2.496 ns (target 3.33 ns, met) |
| csim | correct=True |

Floors (`bin/hls floor 6400`): memory 131,072; compute 838,861 (1,073,741,824 MAC / (6400/5)).
The design is 10,606 cycles (1.26%) above the compute floor.

## Architecture

Output-stationary compute array: a 16x16 tile of C and a 5-wide k vector per cycle = 1,280 fp32 MAC/cycle
(5 DSP per MAC: 3 for fmul, 2 for fadd), i.e. 6,400 DSP. K=1024 is processed as 205 steps of 5 (k padded to 1025
with zeros; 0.1% overhead). Each cycle: 5 products per (r,c) summed in a fixed tree, then added to the accumulator.

* The fp32 add recurrence is hidden by interleaving 8 different B tiles: the accumulators of 8 tiles form an
  8-deep shift register per output element (loop II=1, recurrence distance 8, no muxes).
* Loop order: for B group (8 tiles = 128 rows of B) { for A row-block (16 rows) { for k step { for tile } } }.
  The B group (1,640 vectors of 80 floats, double buffered) stays on chip in 80 BRAM banks (row%16, k%5);
  A is re-streamed from DRAM once per B group (8 x 4 MB, still only ~60% of one 512-bit port), so the full
  B matrix never has to be resident and the start-up is one B group, not all of B.
* Task-level dataflow of 6 processes joined by hls::stream: rd_A, rd_B (512-bit bursts, separate m_axi bundles),
  two transposers (receive 16 rows x 1024 as 512-bit beats into a ping-pong LUTRAM buffer, emit 80-float
  vectors (16 rows x 5 consecutive k) at 1/cycle), compute (A double buffer + B double buffer, prefetching next
  A block / next B group inside its pipelined loop with gated blocking reads), store (16 row streams -> 8-tile
  buffer -> 16 bursts of 8 beats per block).

## Experiments

| tag | idea | result |
|---|---|---|
| a1 | whole B resident in BRAM, `dataflow` inside a `for` loop for load/compute/store | csim ok, 6400 DSP, 2718 BRAM, but **4,266,443 cycles**: m_axi not widened (16 cycles/beat) and dataflow-in-loop iterations did not overlap |
| b1 | task-level streaming rewrite | synth error: 8192-bit stream element too wide |
| b2 | b1 with C as 16 row streams, `max_widen_bitwidth=512` on ports | **906,959 cycles**, 6399 DSP, 2824 BRAM, Vivado period 4.01 ns. Compute loop at ideal 839.7k, but 66k cycles to load all of B first |
| c1 | B group resident, A re-streamed 8x (start-up 8.7k instead of 66k) | 877,133 cycles, 904 BRAM, 2.495 ns. 28k lost to stalls |
| d1 | pop B prefetch vectors faster (every 32 iterations) | 881,957 (worse): stall cause was not the pop rate |
| e1 | stall root cause = B transposer emits 205 vectors lumpy at 1/(32 cycles) throttled by a depth-4 FIFO, then needs ~800 cycles to receive the next tile; made vB FIFO 256 deep | **849,467 cycles** (final) |

## Where the remaining 10.6k cycles over the compute floor go

(from the LightningSim module timeline of e1)
* 8,691 cycles start-up: the compute loop starts at cycle 8,691 because the first B group (8 tiles x 1024 beats =
  8,192 beats at one 512-bit beat/cycle) plus the first A block must be loaded and transposed before any MAC can
  start. This is memory-port bound for this schedule.
* 851 cycles: main loop is 840,531 vs 839,680 ideal = 8x205x8x512 iterations (K padded 1024 -> 1025 and the
  tile-group boundaries, plus stream-handshake bubbles).
* ~245 cycles drain of the last C block.
The memory floor (131k) is far below compute; reads/writes are fully hidden (compute is 100% busy, diag bottleneck=compute).

Not tried (would only save <=1%): shrinking the first B group (e.g. a smaller interleave depth, or starting compute
on tile 0 while tiles 1-7 still load). Each synth takes 2-3.5 h so I stopped here.

## What limits the design now

DSP budget: 1,280 MAC/cycle is fixed by the 6,400 DSP window, so ~839k cycles of compute is the floor;
the design is within 1.3% of it, and the remainder is the unavoidable first-B-group load.
