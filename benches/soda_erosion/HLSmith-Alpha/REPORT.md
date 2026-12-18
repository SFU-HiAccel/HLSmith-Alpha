# soda_erosion report

## Final design: experiment `a4` (kernel.cpp)
- **Cycles (LightningSim): 34,035.** Floor for overlapped read/write on separate ports is 32,768, so the design is 3.9% above it.
- Resources (Vivado synthesis): LUT 41,407, FF 38,935, DSP 0, BRAM_18K 45, URAM 0. All are far below 100% and DSP is within 0..8,121.
- csim: `correct=True` (Passed!).
- The synthesis report gives a clock period of 2.546 ns against the 3.33 ns target.

## Architecture
Three-stage DATAFLOW with two bundles: `load` -> `compute` -> `store`, connected by depth-8 streams of 512-bit words (32 int16 lanes).
- `gmem0` carries input and `gmem1` carries output, so reads and writes overlap. The loops read and write 32 unrolled int16 elements per iteration, and m_axi widening turns them into 512-bit bursts.
- `compute` is one flat II=1 loop over the 32,768 input words (+1 flush iteration).
  - The vertical 19-row min uses 18 row line buffers. They are LUTRAM, one 512-bit word per entry and 32 entries each. Every iteration reads and shifts them at the same column.
  - That min is the `tmp` word. The horizontal 19-wide min uses a sliding window of three consecutive `tmp` words (previous, current, next) with 32 lanes in parallel.
  - There are no DSPs. The design is compare/select only.
- Output word j is emitted when input word j + 9 rows + 1 has arrived, so output rows 9..1014 are written and the rest of the output is left unwritten.
  - Row-wrap contamination in the horizontal window only affects x < 9 and x >= 1015. The task says that border is not checked.
  - The last word of row 1014 needs one flush iteration. Without it csim failed (a1, 23 errors).

## Experiments
- **a1:** first single-loop version without the flush iteration. csim failed with 23 errors because the last output word of row 1014 was missing.
- **a2:** the flush iteration fixed csim. Synthesis gave Final II = 32 and latency 1,048,769, because the 16-bit m_axi reads were not widened inside the one fused loop. The cycles job was OOM-killed.
- **a3:** split into load/compute/store DATAFLOW with explicit 32-lane unrolled accesses. This gave II=1 everywhere, csynth latency 32,933, and `diag` showed full overlap. The cycles job was OOM-killed twice.
  - The LightningSim log shows `mn()` as a separate module called about 1.2M times. I believe that trace size caused the OOM, but I did not confirm it.
- **a4:** a3 with `mn()` turned into a macro. csim passes, synthesis is fine, and cycles completed: 34,035.

## Gap to the floor (34,035 vs 32,768, +1,267 cycles)
What the simulated timeline shows (`bin/hls result a4`):
- `load` ends at cycle 32,844, about 76 cycles above 32,768.
- `compute` ends at 33,818.
- `store` ends at 34,035.

What I know:
- The stream stages all run at II=1.
- The loop lengths are 32,768 for load and 32,769 for compute.
- `store` writes 32,480 words, so the unwritten border does not cost cycles.

What I did not establish: why `compute` and `store` finish about 1,000 cycles after `load`.
- The only candidate I considered is the m_axi write model, which is configured as conservative with 64-beat bursts and write responses.
- I did not test that, and I used the last of the 12 submissions on the a4 cycles run. I cannot say this gap is unavoidable.
- A next experiment would be to vary the write burst length or the depth of the `s2` stream and see whether the 1,000-cycle tail changes.
