# rtlcheck: is the generated RTL functionally right? (Verilator)

`python -m hlsmith.rtlcheck <exp_dir>` (or the job mode `rtlcheck`, `hls submit rtlcheck --tag NAME`) simulates the RTL that Vitis HLS generated for a kernel with Verilator and says whether it computes the right result.

It is meant for long designs where the real Vitis C/RTL co-simulation takes hours or days. Division of labour:

| Question | Tool |
|---|---|
| How many cycles? | LightningSim (`HLSMITH_CYCLES_BACKEND=lightningsim`) |
| Does the RTL compute the right outputs? | this check (`HLSMITH_RTL_CHECK=verilator`) |

**Cycles come from LightningSim, not from this check.** The summary has a field `rtl_cycles`, the clock cycles the Verilator testbench counted, but its AXI memory has no latency (every request is answered at once), so that number is not the design's cycle count. Do not compare designs with it.

## How it works (nothing depends on the kernel, its sizes or its testbench)

1. `cosim_design -setup` runs in the synthesized project. Vitis runs the C testbench once and writes the test vectors: for every `m_axi` bundle the memory image before the call, the image after the C kernel ran, and the value of every argument (pointer offsets and scalars). Vitis also builds a "post-check" program there. No RTL simulation is run by Vitis.
2. The RTL from `sol1/syn/verilog` is copied. AMD `floating_point` IP (fp32/fp64 add, sub, mul, div) is replaced by behavioural models with the same ports and latency; the arithmetic is a DPI-C call (`fp_dpi.c`, IEEE round to nearest even, subnormals flushed to zero as the AMD cores do). Everything else is the RTL exactly as generated.
3. A C++ testbench is generated (`tb_gen.py`): one memory per `m_axi` bundle loaded from the Vitis test vectors, an AXI memory model, and the AXI-Lite start sequence (argument registers, `ap_start`, wait for the done interrupt). Both the memory model and the start sequence are ported from TAPA's Verilator fast co-simulation (MIT licence).
4. Verilator builds and runs it. For every transaction (call of the kernel in the testbench) the final memory of each bundle the kernel writes is written in Vitis' own file format.
5. Two verdicts:
   * **C testbench verdict.** Vitis' post-check program runs the C testbench again with the RTL's output memory in place of the C kernel's output, so the testbench's own golden comparison decides (`testbench_verdict`, `testbench_line`). This is what `cosim_design` does after its RTL simulation.
   * **RTL against the C kernel.** Every word of every written bundle is compared with the image the C kernel produced (`compared_words`, `mismatches`, `first_mismatch`). Bit-exact first. If the design contains floating-point IP the comparison is also made element-wise with a relative tolerance (`relative_error`, default rtol 1e-4, atol 1e-6); if the bit-exact comparison fails but the relative one passes, `rtl_vs_c` says so and the result is reported as "relative-error", never silently.

`correct` follows the **C testbench verdict**: the task's own test, run on the RTL's output, is what defines correct for the kernel. The RTL-against-C comparison is reported next to it (`rtl_equals_c`, `mismatches`) and is not a failure by itself: the RTL output can only differ from the C kernel's in words the testbench does not check, for example a border that the task calls undefined, or in a float within the testbench's tolerance. Then `method` says how many words differ. A different number of output words, or access outside the buffers, is a failure.

If the C testbench already fails on the C kernel, Vitis stops in step 1 ("C TB simulation failed"). That is reported as `correct=false` with `testbench_verdict=failed`; the RTL is not simulated (a full cosim would stop there as well).

## Output

`<exp_dir>/rtlcheck_summary.json` and `.txt`, with at least: `correct` (true, false, or null if the check could not run), `compared_words`, `mismatches`, `first_mismatch` (transaction, bundle, word, expected and got), `method`, `testbench_verdict`, `testbench_line`, `rtl_vs_c`, `rtl_cycles`, `wall_s`, and `error` (why the check could not run). Logs and the generated testbench are in `<exp_dir>/rtlcheck_work/` (the Verilator build directory is deleted unless `HLSMITH_RTL_CHECK_KEEP=1`). Exit code of the module: 0 correct, 1 incorrect, 2 could not run.

## Requirements

* a finished `synth` job for the experiment (the project `synth_work/hls_proj`), and the Vitis settings (`HLSMITH_VITIS_SETTINGS`) as for every other job;
* Verilator 5.044 or newer (`scripts/setup_verilator.sh`, then `HLSMITH_VERILATOR_HOME`), a C++ compiler and `gcc`;
* `HLSMITH_RTL_CHECK=verilator` (the default). With `none` the job stops with a message.

Optional settings: `HLSMITH_RTL_CHECK_FLOAT` (`auto` | `float32` | `float64` | `none`; `auto` uses the floating-point IP found in the RTL), `HLSMITH_RTL_CHECK_RTOL`, `HLSMITH_RTL_CHECK_ATOL`, `HLSMITH_RTL_CHECK_MAX_CYCLES` (per call; default 10 x the csynth latency plus 1e6), `HLSMITH_RTL_CHECK_TIMEOUT` (seconds for the simulation, default 3000), `HLSMITH_RTL_CHECK_BUILD_TIMEOUT`, `HLSMITH_RTL_CHECK_KEEP`.

## What it does not check, and known limits

* It checks **functional** behaviour only: no latency, no timing, no resources, no AXI timing effects such as back-pressure from a slow memory, so a design that only works with a particular memory latency is not caught.
* It checks against what the testbench checks. If the testbench does not compare an output, a wrong value there is not found by the testbench verdict. It shows up in `rtl_equals_c` and `mismatches` when the C kernel computes the right value. If both the C kernel and the RTL are wrong in the same way, only the testbench can tell.
* A difference between C and RTL that the testbench tolerates (for example floating-point rounding) does not make `correct` false. It is reported in `rtl_equals_c`, `rtl_vs_c` and `mismatches`, with `testbench_verdict` next to them.
* Interfaces supported: Vitis flow with `s_axilite` control (`ap_ctrl_hs`) and `m_axi` pointers/arrays; scalar arguments through `s_axilite`. Not supported (the check stops with a message naming the reason): `ap_ctrl_none`, `axis`/`ap_fifo`/ `ap_memory` ports on the top function, several pointers mapped to one HBM-style multi-channel port, aggregate scalar arguments, scalar return values or `s_axilite` scalar outputs (not compared), more than one `s_axilite` bundle.
* Floating-point IP: only fp32/fp64 add, sub, add-or-sub (one IP with an operation input), mul and div have behavioural models (TAPA's flow has the first three; div was added here); other AMD IP (sqrt, exp, compare, conversions, fixed-point cores, FFT, ...) stops the check with a message. Whether the AMD cores round exactly like the DPI arithmetic in every case is not proven; that is why bit-exact and relative results are both reported.
* Several transactions (the testbench calls the kernel several times) are supported by running them one after another without reset, as Vitis cosim does; this path has had little testing.
* The simulation speed is that of Verilator on one thread; a very long design can still take hours. Raise `HLSMITH_RTL_CHECK_TIMEOUT` and run it as a batch job.
* Vitis HLS 2023.2 file formats (`sim/wrapc/apatb_<top>.cpp`, binary test vector files) are read directly; other versions may need changes in `tv.py`.
* Verilator must be able to run: on some clusters `libatomic` is missing on login nodes, so run it as a job.
