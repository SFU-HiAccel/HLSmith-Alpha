#!/usr/bin/env python3
"""lsim_stalls.py SOLUTION_DIR OUT.json : one LightningSim run that prints what `lightningsim --cli` prints (the module timeline) and
writes what the stall analysis knows:

  * the cycle count again with every FIFO unbounded ("optimal"): the difference is what the finite FIFO depths cost;
  * per FIFO: the depth in the design, the largest occupancy seen with that depth, and the peak occupancy when no FIFO is limited (the key is `needed`; it is a backlog bound, not the depth a design requires);
  * per module: start and end with the real depths and with unbounded ones;
  * per m_axi interface: how many requests and data beats, the busy window, the read latency seen by the model, the most reads in flight.

Run it with the LightningSim environment (scripts/run_lightningsim.sh does, when LSIM_STALLS_OUT is set); it honours LSIM_AXI_MODEL and
LSIM_AXI_IFCFG like the CLI.
"""
import asyncio
import json
import sys
from itertools import zip_longest
from pathlib import Path

from lightningsim.trace_file import SimulationParameters
from lightningsim.model import Solution
from lightningsim.runner import Runner


def _walk(actual, optimal, depth=0, out=None):
    out = [] if out is None else out
    m = actual or optimal
    out.append({"name": m.name, "depth": depth, "start": actual.start if actual else None, "end": actual.end if actual else None,
                "start_optimal": optimal.start if optimal else None, "end_optimal": optimal.end if optimal else None})
    for a, o in zip_longest(actual.submodules if actual else (), optimal.submodules if optimal else ()):
        _walk(a, o, depth + 1, out)
    return out


def _axi_stats(io, name):
    t = lambda xs: sorted(x.time for x in xs)  # noqa: E731
    rr, rd, wr, wd = t(io.readreqs), t(io.reads), t(io.writereqs), t(io.writes)
    resp = sorted(io.writeresps)
    s = {"read_requests": len(rr), "read_beats": len(rd), "write_requests": len(wr), "write_beats": len(wd), "write_responses": len(resp)}
    if rd:
        s.update(read_first=rd[0], read_last=rd[-1], read_beats_per_cycle=round(len(rd) / max(1, rd[-1] - rd[0] + 1), 4))
    if rr and rd:
        # in-order pairing of the i-th request time with the first data beat of that request is not recoverable without lengths,
        # so give the span request->data (first request to first beat) and the peak of requests minus beats seen so far
        events = sorted([(x, 1) for x in rr] + [(x, -1) for x in rd])
        cur = peak = 0
        for _, d in events:
            cur += d
            peak = max(peak, cur)
        s.update(first_request=rr[0], first_beat=rd[0], first_latency=rd[0] - rr[0], peak_requests_minus_beats=peak)
    if wd:
        s.update(write_first=wd[0], write_last=wd[-1], write_beats_per_cycle=round(len(wd) / max(1, wd[-1] - wd[0] + 1), 4))
    if wd and resp:
        s.update(last_write_to_last_response=resp[-1] - wd[-1])
    return s


async def main(sol: Path, out_path: Path) -> int:
    trace = await Runner(Solution(sol)).run()
    try:
        sim = trace.compiled.execute(trace.params)
    except ValueError:
        print("Deadlock detected!")
        return 1
    opt = None
    try:
        p = trace.params
        opt = trace.compiled.execute(SimulationParameters(fifo_depths={k: None for k in p.fifo_depths}, fifo_widths=p.fifo_widths, axi_delays=p.axi_delays,
                                                          ap_ctrl_chain_top_port_count=p.ap_ctrl_chain_top_port_count, fifo_raw_extra=p.fifo_raw_extra))
    except Exception as e:  # noqa: BLE001
        print(f"(unbounded-FIFO run failed: {e})", file=sys.stderr)
    # the same lines as the CLI
    digits = len(str(sim.top_module.end))

    def show(m, ind=""):
        print(f"{ind}[{m.start:{digits}d}-{m.end:{digits}d}] {m.name}")
        for s in m.submodules:
            show(s, ind + "\t")
    show(sim.top_module)
    try:
        names_f = {f.id: f.get_display_name() for f in trace.fifos}
        fifos = {}
        for f, io in sim.fifo_io.items():
            n = names_f.get(f.id, f"fifo{f.id}")
            depth = trace.params.fifo_depths[f.id]
            d = fifos.setdefault(n, {"name": n, "depth": depth, "observed": 0, "needed": None})
            if depth is not None and (d["depth"] is None or depth > d["depth"]):
                d["depth"] = depth
            d["observed"] = max(d["observed"], io.get_observed_depth())
        if opt:
            for f, io in opt.fifo_io.items():
                d = fifos.get(names_f.get(f.id, f"fifo{f.id}"))
                if d is not None:
                    d["needed"] = max(d["needed"] or 0, io.get_observed_depth())
        names = {i.address: i.name for i in trace.axi_interfaces}
        out = {"end": sim.top_module.end, "end_optimal": opt.top_module.end if opt else None, "fifos": list(fifos.values()),
               "modules": _walk(sim.top_module, opt.top_module if opt else None),
               "axi": {names.get(i.address, hex(i.address)): _axi_stats(io, names.get(i.address, "")) for i, io in sim.axi_io.items()}}
    except Exception as e:  # noqa: BLE001     the stall data is extra: the timeline above is what the cycle count needs
        print(f"(stall analysis failed: {type(e).__name__}: {e})", file=sys.stderr)
        return 0
    out_path.write_text(json.dumps(out) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(asyncio.run(main(Path(sys.argv[1]), Path(sys.argv[2]))))
