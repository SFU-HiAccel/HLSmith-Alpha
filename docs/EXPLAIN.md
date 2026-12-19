# `bin/hls explain`: where do the cycles go?

`bin/hls explain NAME` (after `cycles` has run for the experiment) reads files the experiment already has and prints what limits the design.
It works on any kernel: nothing in it names a bench, a module or a port. `--json` gives the same facts as data.

| Source | Used for |
|---|---|
| `cycles_summary.json` (LightningSim timeline) | when each module starts and ends |
| csynth report (`reports/csynth.rpt`, or the kept project) | each module's latency, loop trip counts and II, the m_axi settings and the "M_AXI Burst Information" table |
| `cycles_summary.json` `stalls` (written by `hlsmith/cycles/lsim_stalls.py`, run by the `cycles` job) | the same trace simulated again with every FIFO unbounded: the cycles the finite FIFO depths cost, each stream's depth against the occupancy it needs, and per m_axi interface the requests, beats, first-request latency and peak requests in flight |
| `synth_summary.json`, `task.json` | the DSP count, and the multiply-add count (`total_macs`, `dsp_per_mac`) |

## What it prints

1. **Timeline, grouped.** The instances of one module are one row (`PE<3, 2>`, `feed_b.165` and `feed_b_165` are one family; `stage_1` and `stage_2` stay apart). A family whose instances never overlap is shown as calls one after another, with the cycles per call.
2. **Stage rate.** Active cycles (for calls one after another, the sum of their durations) against the module's csynth latency. 1.00 means as fast as csynth says; larger means the stage waited, for data or because a stream was full. A stage with far less work than the largest one (less than 90% of its latency) is marked "has slack": in a dataflow pipeline every stage stays active about as long as the slowest one, so only the heavy stages can set the pace.
3. **m_axi ports.** For every port: whether Vitis widened the access, the inferred burst length, and every failed burst analysis with its reason and source line, next to the rate of the stage that owns the loop (one bus word per iteration is assumed, so the rate is approximate). The table can list both a failure and an inferred length for one port; the output says so and does not decide which one the RTL uses.
4. **Compute efficiency.** Multiply-adds per cycle reached against DSP / `dsp_per_mac`, and the compute roofline in cycles. Skipped when the task has no `total_macs`.
5. **Stalls.** With every FIFO unbounded the kernel takes X cycles instead of Y: the difference is what the stream depths cost, and the streams that are full are listed with their peak occupancy when no depth is limited. That peak is a backlog bound, not the depth a design requires: when the unlimited run is not faster, no depth is needed beyond the current one. Stages that would end earlier with deeper streams are listed (they are held back, which only matters if they set the pace). For each m_axi interface: requests against beats, beats per cycle, first-request latency and the most requests in flight.
6. **Likely limits.** Hypotheses ranked by the cycles at stake, each with the evidence and an experiment that would decide it. They are not proofs.

## The rules

`hlsmith/explain_rules.py`: small functions over the facts, listed in `RULES`. They look at shapes only: several stages running together above their csynth latency (one pace for the group; the members that touch global memory or have II > 1 are the candidates), a failed burst analysis on a port, a port that issues one request per beat and runs close to outstanding / latency (Little's law), finite FIFO depths that cost cycles, II above 1, instances that start one after another (the fill of an array), calls one after another (dependent steps), a tail after the last module without a memory port, and compute below 90% of capacity. To add a rule, write a function that returns `{title, evidence, try, cycles_at_stake}` entries and append it to `RULES`.

## Limits

- The simulator shows modules with m_axi ports ending with the kernel, so the end time of such a module says little; the tail rule leaves them out.
- A stage can look slow because its consumer is slow and its stream is full (back-pressure) as well as because its producer is slow. The timeline cannot tell these apart, so a group of stages with one common pace is reported as a group, with the candidates that can be slow on their own.
- The m_axi numbers are the simulator's model of the interface, not the RTL's: a port can show one request per beat in the model while Vitis reports an inferred burst. The experiment that decides it is the same trace with the port setting changed.
- On the PE-chain kernel of the mm bench, raising num_read_outstanding from 64 to 128 and reading the A matrix as 4-beat bursts both gave about 907,000 cycles instead of 952,661, and the peak number of beats in flight stayed at about 72 in both: the model's read path holds about that many beats, so a port that needs one beat per cycle at 75 cycles of latency cannot be filled, and the fix is to lower its duty cycle.
- Stall counts per cycle are not available; the unbounded-FIFO run and the occupancies are what LightningSim gives.
