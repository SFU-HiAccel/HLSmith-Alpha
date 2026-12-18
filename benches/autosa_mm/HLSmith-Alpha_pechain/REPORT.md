# mm1024 — PE-grid kernel report

## Final design: experiment `a3b` (source = `kernel.cpp`; csim run under tag `a3`, identical source)
| item | value |
|---|---|
| csim | correct=True, "Passed!" (tag a3) |
| **cycles (LightningSim)** | **952,661** |
| LUT / FF | 1,101,384 (84.5 %) / 1,495,101 (57.3 %) |
| DSP | 6,400 (window 6,272–6,528) |
| BRAM_18K / URAM | 74 / 0 |
| timing | met (post-synthesis period 2.78 ns vs 3.33 ns) |
Floors: compute 838,861 cycles at 6,400 DSP; memory 131,072 (not the limit). Gap to compute floor: 113,800 cycles (13.6 %).

## Architecture
* Top level (`autosa_mm`, DATAFLOW): `load_a`, `load_b` (512-bit widened m_axi, separate bundles gmem_a/gmem_b), 4 `feed_a` + 40 `feed_b`
  (ping-pong block buffers turning 16-word beats into operand streams), **a 4 x 40 grid of 160 `pe` instances** (one function, written once),
  one drain node per PE (`drain_first`/`drain_mid`), edge sinks, and a `store` task (512-bit widened writes of C, which is fully overwritten).
* Each PE has 8 fp32 MAC lanes = 1,280 MACs total (fmul 3 DSP + fadd 2 DSP forced with BIND_OP impl=dsp → 6,400 DSP).
* Operands are forwarded PE to PE: A (8-lane vectors) flows east along a PE row, B (words) flows south along a PE column; no broadcast.
  Results are drained north through the column's drain nodes to the store task.
* Output stationary. PE(r,c) owns rows r*64+ts*8+lane, cols 2c+b of a 256 x 80 tile. Each lane has 16 accumulators held in a rotating shift register
  (reuse distance 16 > fadd latency), so the inner loop is II=1 with no accumulator RAM. The previous tile's results leave through the drain during the
  first k-step of the next tile (no compute bubble); one extra k-step flushes the last tile.
* 13 j-tiles (last has 64 valid columns; B rows ≥ 1024 are loaded as zeros), 4 i-tiles: 52 tiles x 16,384 cycles = 851,968 compute cycles
  (the 1.6 % over the 838,861 floor is padding: 1,280 MACs do not divide a 1,024-wide problem).

## Experiments
* **a1** (1,280 single-MAC PEs + 1,280 drain nodes): csim correct. HLS clones every instance (~2,700 modules); synthesis ran past the 24 h Slurm limit and was
  cancelled during Vivado reporting. Its export report (post-synthesis): LUT 1,630,465 (125 % → does not fit), DSP 3,840 (fadd mapped to fabric), timing met.
  Per-PE control logic (~1,365 LUT/PE) dominated. Discarded.
* **a2 / a2b** (160 PEs x 8 lanes, fadd on DSP): csim correct; LUT 1,100,181, FF 1,493,035, DSP 6,400, BRAM 134; **1,292,861 cycles**.
  Every module is II=1 in csynth (csynth latency 853,243) but the LightningSim timeline showed tiles finishing every ~24.6k cycles instead of 16.4k.
  Diagnosis from the code: `load_a` sent all 256 beats of feeder 0, then feeder 1, ... while each feeder consumes only 1 beat per 4 cycles and its FIFO held
  one block, so the loader was throttled by one feeder at a time.
* **a3 / a3b** (final): `load_a` interleaves beats over the 4 feeders (chain index fastest), a_beat FIFO depth 256 → 32 (BRAM 134 → 74).
  csim correct, same LUT/FF/DSP, **952,661 cycles** (−26 %). This confirmed the diagnosis.

## What limits the design now (952,661 vs 838,861)
* ~13,000 cycles are inherent: 52 tiles x 16,384 = 851,968 instead of 838,861 (padding), plus start-up (first block must be fed before the PEs start: ~1,024-cycle feeder pass 0)
  and tail (last drain + store of the final tile).
* Measured: in `a3b` `load_a` runs 945,222 cycles for 851,968 beats (≈1.11 cycles/beat) and `pe` ends at 946,276 (store ends 952,661), i.e. the PEs follow the A loader.
  The A operand stream needs a full 512-bit beat on every cycle (16 words/cycle, 100 % of the gmem_a port) because the 256 x 80 tile re-reads A for each of the 13 j-tiles.
  So the remaining ~100k cycles (~11 %) are a stall of the A loader / feeders that I did **not** root-cause: csynth says the loader loop is II=1, so the stall comes from the
  simulated m_axi read path (read latency / outstanding requests at a 100 % duty cycle) or from FIFO coupling in the feeder; I did not have time left for another
  synthesis iteration (each costs 5–9 h incl. queueing) to separate these.
* Change I would try next (not run): cache the A i-tile in on-chip URAM/BRAM and replay it for the 13 j-tiles (loads A once per i-tile, cutting A read traffic 13x and removing the
  100 % port duty cycle), and/or swap the roles so the operand with the 40-PE dimension has the 16 words/cycle demand split over two ports; also raise `num_read_outstanding`.
  I could not show these cannot work; they simply were not tried.
* a1-style (1 MAC per PE) is not buildable: per-instance control cost and a >24 h synthesis make it unusable on this tool flow.
