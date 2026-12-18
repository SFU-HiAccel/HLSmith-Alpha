# lud24 report

## Final (experiment b3, kernel.cpp)

- Cycles (LightningSim): **1559**
- Resources (Vivado): DSP 115, LUT 39,431, FF 78,385, BRAM_18K 47, URAM 0 (all far below 100%); period 2.306 ns
- csim: correct=True (Passed!)

## Architecture

- Wide m_axi bursts (16 floats/beat via a 16-way unrolled loop, max_widen_bitwidth=512) into fully-partitioned register arrays; same on the output side.
- Matrix M[24][24] partitioned completely along columns. For each pivot k:
  1. `dv`: pipelined II=1 loop computing l[j] = M[k][j]/M[k][k] for j>k (one pipelined divider), stored to L and a register copy.
  2. `upd`: pipelined II=1 loop over rows i>k doing 23 parallel multiply-subtracts per row (M[i][j] -= M[i][k]*l[j]).
- U row k is copied from M[k][*] before the update.

## Experiments

- a1: fully unrolled 24x24 register array, 576 mul/sub per step. csim passed; synthesis (slurm-4202405) ran >2 h with no progress and never finished, so it has no resource or cycle numbers. Abandoned.
- b1: row-pipelined update, but division in an unrolled non-pipelined block (the 23 divisions were serialized): 8669 cycles, 115 DSP.
- b2: division in a pipelined loop: 2648 cycles (read and write each 579 cycles, 1 word/beat).
- b3: widened read/write to 16 words/beat: **1559 cycles**.

## Gap to floor (floor: 72 cycles memory; compute floor 4608/(9024/5) ≈ 3)

Per the b3 timeline, I/O now takes ~40 cycles at the start and similar at the end (a small part). The rest of the ~1300 cycles is the 24 sequential steps, each ≈ 36 (dv) + 36 (upd) cycles: the divider latency (~28 cycles) plus the fp multiply-subtract pipeline depth are paid every step because step k+1's pivot depends on step k's update (true loop-carried dependency), and the dv and upd loops run back to back, not overlapped. I did not measure how much each divider/multiplier stage contributes separately beyond the per-loop times in the timeline.

## What was not done / possible further work

- Updating row k+1 first so the next division can start while the remaining rows update (lookahead), or a reciprocal-multiply instead of division (could change rounding, not tried). These could remove perhaps 30% of the remaining cycles; not tried.
- Dataflow overlap of load/compute/store is not possible beyond the above since compute needs all of A before the first U row is final, only the output could overlap with the last steps.
