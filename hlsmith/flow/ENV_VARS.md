# Environment variables read by `hlsmith.flow`

| Name | Default | Meaning |
|---|---|---|
| HLSMITH_VITIS_SETTINGS | unset (auto-discover) | Path to Vitis `settings64.sh`. If unset: `vitis-run`/`vitis_hls` on PATH, else `/tools/Xilinx`, `/opt/Xilinx`; otherwise an error is raised. |
| HLSMITH_WRAPPER_CMD | empty | Optional command prefix placed before the `bash -lc` that runs Vitis (e.g. a container launcher). |
| HLSMITH_PART | xcu280-fsvh2892-2L-e | Target FPGA part. |
| HLSMITH_CLOCK_NS | 3.33 | Target clock period (ns). |
| HLSMITH_FLOW_TARGET | vitis | `vitis` (kernel flow) or `vivado` (raw IP flow). |
| HLSMITH_SYNTH_TIMEOUT | 43200 (12 h) | Max seconds for csynth_design. |
| HLSMITH_CSIM_TIMEOUT | 14400 (4 h) | Max seconds for csim_design. |
| HLSMITH_COSIM_TIMEOUT | 604800 (7 days) | Max seconds for cosim_design. |
| HLSMITH_VITIS_JOBS | unset (1) | Job count for `config_compile -jobs` and cosim `-XsimJobs`. |
| HLSMITH_VITIS_JOBS_FROM_CPUS | unset | If 1/true: use `SLURM_CPUS_PER_TASK` if set, else `os.cpu_count()`, when HLSMITH_VITIS_JOBS is not set. |
| HLSMITH_VITIS_USER_HOME | `<tmp root>/vitis_user_home` | Writable absolute HOME for Vitis/Vivado subprocesses. |
| HLSMITH_TMP_ROOT | `<system temp>/hlsmith` | Root for scratch directories. |
| HLSMITH_TMP_TAG | unset | Human-readable tag used in scratch dir names. |
| HLSMITH_TMP_RUN | unset | If set, scratch dirs nest as `<root>/<run>/<bench>/...`. |
| HLSMITH_TMP_BENCH | unset | Benchmark folder name for nested scratch dirs. |
| HLSMITH_COSIM_TRACE_LEVEL | none | Vitis cosim trace level. |
| HLSMITH_COSIM_EXTRA_ARGS | empty | Extra arguments appended to `cosim_design`. |
| HLSMITH_COSIM_XELAB_MT_OFF | 1 | Inject `xelab -mt off` into the generated `run_xsim.sh` (set 0 to disable). |
| HLSMITH_COSIM_LIBRARY_PATH | empty | If set, Tcl sets `LIBRARY_PATH` for the cosim link step. |
| HLSMITH_COSIM_COMPACT_LOGS | 1 | Compact oversized simulator logs after cosim. |
| HLSMITH_COSIM_COMPACT_LOG_MIN_BYTES | 1048576 | Only compact logs at least this large. |
| HLSMITH_COSIM_COMPACT_LOG_HEADER_LINES | 80 | Header lines kept. |
| HLSMITH_COSIM_COMPACT_LOG_FOOTER_LINES | 50 | Footer lines kept. |
| HLSMITH_COSIM_COMPACT_LOG_MAX_WARNINGS | 10 | Warnings kept. |
| HLSMITH_VERIFY_RUNS | 1 | Repeat count for repeated synthesis runs. |
| HLSMITH_STABILITY_CV | 0.05 | Coefficient-of-variation threshold for stability checks. |
| HLSMITH_EMU_ENV_SCRIPT | empty | Optional script sourced before `make check` in emulation runs. |
| HLSMITH_DEVICE_PLATFORM | xilinx_u280_gen3x16_xdma_1_202211_1 | Device platform passed to `make check`. |
| HLSMITH_EMU_TERMINAL_SETTLE_S | 10 | Seconds to wait after a terminal log marker. |
| HLSMITH_HW_EMU_DISABLE_DEBUG_SYMBOLS | unset | If 1/true/yes: strip `-g` from the staged emulation makefile. |
| HLSMITH_HW_EMU_CLOCK_MHZ | unset | Override hw_emu clock (MHz). |
| HLSMITH_HW_EMU_CLOCK_NS | unset | Override hw_emu clock (ns); used if MHZ unset. |
