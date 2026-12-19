"""explain: where do the cycles of a measured design go, and what could be tried next?

Reads files an experiment already has and combines them; nothing here is specific to one kernel or one bench:
  * `cycles_summary.json`  the LightningSim timeline (`modules`: name, start, end, depth) and the cycle count;
  * the csynth report     the module and loop table (trip counts, II) and the "M_AXI Burst Information" table;
  * `synth_summary.json`  the DSP count; the task (`task.json`) for the multiply-add count.
Output (text for the agent and the user, or a dict with `--json`):
  1. a timeline with the instances of a module grouped into one row (the 160 PEs of an array are one line);
  2. per stage: the cycles it was active against trip count x II of its biggest loop (1.0 = running at its loop speed,
     larger = it waited for data or was held back by a full stream);
  3. the m_axi ports: what Vitis says about bursts (widened, inferred length, failed with which reason) next to the
     rate of the stage that uses the port;
  4. compute efficiency: multiply-adds per cycle reached against what the DSPs could do;
  5. a ranked list of likely limits with the evidence and an experiment for each (rules in `explain_rules.py`).
The list is a set of hypotheses that fit the numbers, not proofs: each entry names the experiment that would decide it.
"""
from __future__ import annotations

import json
import re
from pathlib import Path

from . import explain_rules, workdirs

# ------------------------------------------------------------------ names

_TEMPLATE = re.compile(r"<[^>]*>")
_DOT_N = re.compile(r"\.\d+$")
_US_N = re.compile(r"_\d+$")


def _base0(name: str) -> str:
    return _DOT_N.sub("", _TEMPLATE.sub("", name))


def family_map(names) -> dict[str, str]:
    """name -> family. Strips template arguments (`PE<3, 2>`) and clone suffixes (`feed_b.165`); strips `_N` (`feed_b_165`) only when
    the name without it also exists, so that `stage_1` and `stage_2` are not merged but `feed_a` and `feed_a_1` are."""
    base = {n: _base0(n) for n in names}
    known = set(base.values())
    out = {}
    for n, b in base.items():
        while _US_N.search(b) and _US_N.sub("", b) in known:
            b = _US_N.sub("", b)
        out[n] = b
    return out


# ------------------------------------------------------------------ timeline

def group_timeline(modules: list[dict], families: dict[str, str] | None = None) -> list[dict]:
    """Rows for the children of the top function: one row per family with count, first start, last end and spread.
    `serial` = the instances never overlap (a module called again and again, one call after the other); `busy` = the sum of their durations."""
    kids = [m for m in modules if m.get("depth") == 1] or [m for m in modules if m.get("depth") == 0]
    fm = families or family_map([m["name"] for m in modules])
    groups: dict[str, list[dict]] = {}
    for m in kids:
        groups.setdefault(fm.get(m["name"], _base0(m["name"])), []).append(m)
    out = []
    for f, ms in groups.items():
        ms = sorted(ms, key=lambda m: (m["start"], m["end"]))
        r = {"family": f, "count": len(ms), "start_min": min(m["start"] for m in ms), "start_max": max(m["start"] for m in ms),
             "end_min": min(m["end"] for m in ms), "end_max": max(m["end"] for m in ms), "busy": sum(m["end"] - m["start"] for m in ms)}
        r["serial"] = len(ms) > 1 and all(ms[i + 1]["start"] >= ms[i]["end"] for i in range(len(ms) - 1))
        r["active"] = r["end_max"] - r["start_min"]
        out.append(r)
    return sorted(out, key=lambda r: (r["start_min"], r["end_max"]))


def timeline_text(rows: list[dict], total: int | None = None) -> str:
    if not rows:
        return "  (no module timeline)"
    w = max(len(r["family"]) for r in rows)
    lines = [f"  {'module':<{w}}  {'n':>4}  {'first start':>11}  {'last end':>11}  {'active':>11}  note"]
    for r in rows:
        note = []
        if r.get("serial"):
            note.append(f"{r['count']} calls one after another, {r['busy'] // r['count']:,} cycles each on average")
        else:
            if r["count"] > 1 and r["end_max"] - r["end_min"] > 0:
                note.append(f"ends {r['end_min']:,}..{r['end_max']:,}")
            if r["count"] > 1 and r["start_max"] - r["start_min"] > 0:
                note.append(f"starts {r['start_min']:,}..{r['start_max']:,}")
        lines.append(f"  {r['family']:<{w}}  {r['count']:>4}  {r['start_min']:>11,}  {r['end_max']:>11,}  {r['active']:>11,}  {'; '.join(note)}")
    if total:
        lines.append(f"  total {total:,} cycles")
    return "\n".join(lines)


# ------------------------------------------------------------------ csynth report

def _cells(line: str) -> list[str]:
    return [c.strip() for c in line.strip().strip("|").split("|")]


def parse_csynth(text: str) -> dict:
    """modules/loops of the performance table, m_axi interface settings and the burst table."""
    out: dict = {"modules": [], "loops": [], "axi_if": {}, "axi": []}
    head = text.split("== HW Interfaces", 1)[0]
    stack: list[tuple[int, str]] = []
    for line in head.splitlines():
        m = re.match(r"^\s*\|( *)([+o]) (\S+?)\*?\s*\|(.*)$", line)
        if not m:
            continue
        depth, kind, name = len(m.group(1)), m.group(2), m.group(3)
        c = [x.strip() for x in m.group(4).split("|")]
        if len(c) < 8:
            continue
        num = lambda s: int(s.replace(",", "")) if re.fullmatch(r"[\d,]+", s or "") else None  # noqa: E731
        rec = {"name": name, "depth": depth, "latency": num(c[2]), "iter_latency": num(c[4]), "interval": num(c[5]), "trip": num(c[6]),
               "pipelined": c[7]}
        if kind == "+":
            while stack and stack[-1][0] >= depth:
                stack.pop()
            stack.append((depth, name))
            top = stack[0][1] if len(stack) == 1 else stack[1][1]
            rec.update(top=top)
            out["modules"].append(rec)
        else:
            while stack and stack[-1][0] > depth - 1:
                stack.pop()
            rec.update(top=(stack[1][1] if len(stack) > 1 else (stack[0][1] if stack else "")), parent=stack[-1][1] if stack else "")
            out["loops"].append(rec)
    sec = re.search(r"== HW Interfaces(.*?)(?:\n== |\Z)", text, re.S)
    if sec:
        for line in sec.group(1).splitlines():
            c = _cells(line) if line.startswith("| m_axi") else []
            if len(c) >= 11:
                num = lambda s: int(s) if re.fullmatch(r"\d+", s) else None  # noqa: E731
                w = re.match(r"(\d+)\s*->\s*(\d+)", c[1])
                out["axi_if"][c[0]] = {"bus_bits": int(w.group(2)) if w else None, "max_read_burst": num(c[7]), "max_write_burst": num(c[8]),
                                       "read_outstanding": num(c[9]), "write_outstanding": num(c[10])}
    sec = re.search(r"== M_AXI Burst Information(.*?)(?:\n== |\Z)", text, re.S)
    if sec:
        for line in sec.group(1).splitlines():
            c = _cells(line) if line.startswith("| m_axi") else []
            if len(c) >= 10:
                loc = lambda s: re.sub(r"^.*/", "", s)  # noqa: E731
                out["axi"].append({"port": c[0], "variable": c[1], "access": loc(c[2]), "direction": c[3], "status": c[4],
                                   "length": int(c[5]) if c[5].isdigit() else None, "loop": c[6], "loop_at": loc(c[7]),
                                   "resolution": c[8], "problem": c[9]})
    return out


# ------------------------------------------------------------------ analysis

def stage_rates(rows: list[dict], cs: dict, fm: dict[str, str]) -> list[dict]:
    """For every family: active cycles / its csynth latency (the module's own latency, so loops inside loops are counted), or,
    when csynth has no latency for it, trip count x II of its biggest pipelined loop. 1.0 = running at csynth speed."""
    lat: dict[str, int] = {}
    for m in cs["modules"]:
        if m["depth"] == 1 and m.get("latency"):
            fam = fm.get(m["name"], _base0(m["name"]))
            lat[fam] = max(lat.get(fam, 0), m["latency"])
    loop: dict[str, dict] = {}
    for lp in cs["loops"]:
        if not lp.get("trip") or not lp.get("interval") or not str(lp.get("pipelined", "")).startswith("yes"):
            continue
        fam = fm.get(lp["top"], _base0(lp["top"]))
        ideal = lp["trip"] * lp["interval"]
        if fam not in loop or ideal > loop[fam]["ideal"]:
            loop[fam] = {"loop": lp["name"], "trip": lp["trip"], "ii": lp["interval"], "ideal": ideal}
    out = []
    for r in rows:
        fam = r["family"]
        ideal = lat.get(fam) or (loop[fam]["ideal"] if fam in loop else None)
        if not ideal:
            continue
        lp = loop.get(fam, {})
        serial = bool(r.get("serial"))
        total_ideal = ideal * r["count"] if serial else ideal       # calls one after another: compare the sum with the sum
        spent = r["busy"] if serial else r["active"]
        out.append({"family": fam, "ideal": total_ideal, "ideal_per_call": ideal, "ideal_from": "csynth latency" if fam in lat else "trip x II",
                    "loop": lp.get("loop"), "trip": lp.get("trip"), "ii": lp.get("ii"), "active": spent, "ratio": round(spent / total_ideal, 3),
                    "start": r["start_min"], "end": r["end_max"], "count": r["count"], "serial": serial})
    return out


def axi_report(cs: dict, rates: list[dict], fm: dict[str, str]) -> list[dict]:
    """The burst table row by row, with the stage that owns the loop and that stage's rate (accesses per cycle, one bus word per iteration)."""
    by_loop = {lp["name"]: lp for lp in cs["loops"]}
    rate_of = {r["family"]: r for r in rates}
    ports: dict[tuple, dict] = {}
    for a in cs["axi"]:
        p = ports.setdefault((a["port"], a["variable"], a["direction"]), {"port": a["port"], "variable": a["variable"], "direction": a["direction"],
                                                                              "widened": False, "inferred": [], "failed": [], "loops": set()})
        if a["status"] == "Widened":
            p["widened"] = True
        elif a["status"] == "Inferred":
            p["inferred"].append(a["length"])
        elif a["status"] == "Fail":
            p["failed"].append({"at": a["loop_at"] or a["access"], "code": a["resolution"], "problem": a["problem"]})
        if a["loop"]:
            p["loops"].add(a["loop"])
    out = []
    for p in ports.values():
        fams = []
        for lname in sorted(p["loops"]):
            lp = by_loop.get(lname) or next((v for k, v in by_loop.items() if k.startswith(lname + "_") or lname.startswith(k + "_")), None)
            if not lp:
                continue
            fam = fm.get(lp["top"], _base0(lp["top"]))
            r = rate_of.get(fam)
            fams.append({"family": fam, "loop": lname, "trip": lp.get("trip"),
                         "per_cycle": round(lp["trip"] / (r["end"] - r["start"]), 3) if r and r["end"] > r["start"] and lp.get("trip") and not r["serial"] else None})
        out.append({**{k: v for k, v in p.items() if k != "loops"}, "stages": fams, "interface": cs["axi_if"].get(p["port"], {})})
    return out


def compute_efficiency(task: dict, cycles: int | None, dsp: int | None) -> dict | None:
    macs, per = task.get("total_macs") or 0, float(task.get("dsp_per_mac", 5) or 5)
    if not macs or not cycles or not dsp:
        return None
    cap = dsp / per
    return {"macs": macs, "macs_per_cycle": round(macs / cycles, 1), "capacity_per_cycle": round(cap, 1),
            "efficiency": round(macs / cycles / cap, 3), "roofline_cycles": int(macs / cap), "cycles": cycles, "dsp": dsp, "dsp_per_mac": per}


def stall_view(st: dict | None, fm_names: dict[str, str], cs: dict, total: int | None) -> dict | None:
    """LightningSim's stall analysis: what the finite FIFO depths cost, which FIFOs are full, and how each m_axi interface behaved."""
    if not st:
        return None
    fm = family_map([m["name"] for m in st.get("modules", [])])
    for f_ in st.get("fifos", []):                       # stream arrays are named `x_3`, `x_3_7`: one family per array
        fm[f_["name"]] = re.sub(r"(\[\d+\]|[_.]\d+)+$", "", _TEMPLATE.sub("", f_["name"])) or f_["name"]
    out: dict = {"end": st.get("end"), "end_optimal": st.get("end_optimal")}
    out["fifo_cost"] = (st["end"] - st["end_optimal"]) if st.get("end_optimal") is not None and st.get("end") is not None else None
    fam: dict[str, dict] = {}
    for f in st.get("fifos", []):
        g = fam.setdefault(fm.get(f["name"], f["name"]), {"family": fm.get(f["name"], f["name"]), "count": 0, "depth": f["depth"], "observed": 0, "needed": 0, "full": 0})
        g["count"] += 1
        g["observed"] = max(g["observed"], f["observed"])
        g["needed"] = max(g["needed"], f["needed"] or 0)
        if f["depth"] and f["observed"] >= f["depth"]:
            g["full"] += 1
    out["fifos"] = sorted(fam.values(), key=lambda g: -g["needed"])
    held = {}
    for m in st.get("modules", []):
        if m["depth"] == 1 and m.get("end_optimal") is not None:
            g = held.setdefault(fm.get(m["name"], m["name"]), {"family": fm.get(m["name"], m["name"]), "end": 0, "end_optimal": 0})
            g["end"], g["end_optimal"] = max(g["end"], m["end"]), max(g["end_optimal"], m["end_optimal"])
    out["held_back"] = sorted((g for g in held.values() if total and g["end"] - g["end_optimal"] > 0.01 * total), key=lambda g: g["end_optimal"] - g["end"])
    axi = []
    for name, a in st.get("axi", {}).items():
        cfg = cs["axi_if"].get(next((k for k in cs["axi_if"] if k.endswith(name) or name.endswith(k.replace("m_axi_", ""))), ""), {})
        axi.append({"name": name, **a, "read_outstanding": cfg.get("read_outstanding"), "write_outstanding": cfg.get("write_outstanding")})
    out["axi"] = axi
    return out


def analyse(timeline: list[dict], total: int | None, csynth_text: str | None, task: dict, dsp: int | None, stalls: dict | None = None) -> dict:
    cs = parse_csynth(csynth_text) if csynth_text else {"modules": [], "loops": [], "axi_if": {}, "axi": []}
    names = [m["name"] for m in timeline] + [m["name"] for m in cs["modules"]] + [m["top"] for m in cs["loops"] if m.get("top")]
    fm = family_map(names)
    rows = group_timeline(timeline, fm)
    rates = stage_rates(rows, cs, fm)
    ports = axi_report(cs, rates, fm)
    facts = {"cycles": total, "rows": rows, "rates": rates, "ports": ports, "efficiency": compute_efficiency(task, total, dsp), "loops": cs["loops"],
             "have_csynth": bool(csynth_text), "stalls": stall_view(stalls, {}, cs, total)}
    facts["findings"] = explain_rules.run(facts)
    return facts


# ------------------------------------------------------------------ text

def text(f: dict) -> str:
    out = [f"Cycles: {f['cycles']:,}" if f["cycles"] else "Cycles: unknown (run `cycles` first)", "", "Timeline (instances of one module grouped; LightningSim):",
           timeline_text(f["rows"], f["cycles"])]
    if f["rates"]:
        out += ["", "Stage rate: active cycles against the stage's csynth latency (1.00 = as fast as csynth says; larger = it waited, for data or because a stream was full):"]
        w = max(len(r["family"]) for r in f["rates"])
        for r in sorted(f["rates"], key=lambda r: -(r["ideal"] or 0)):
            out.append(f"  {r['family']:<{w}}  csynth {r['ideal']:,}{' (' + str(r['count']) + ' calls x ' + format(r['ideal_per_call'], ',') + ')' if r['serial'] else ''}  "
                       f"{'busy' if r['serial'] else 'active'} {r['active']:,}  ratio {r['ratio']:.2f}" + (f"  (biggest loop {r['loop']}: {r['trip']:,} x II {r['ii']})" if r["loop"] else "")
                       + ("  [has slack: far less work than the critical stages, so it mostly waits]" if r["ideal"] < 0.9 * max(x["ideal"] for x in f["rates"]) else ""))
    elif not f["have_csynth"]:
        out += ["", "No csynth report found: stage rates and m_axi ports are not shown."]
    if f["ports"]:
        out += ["", "m_axi ports (Vitis 'M_AXI Burst Information'; the rate assumes one bus word per loop iteration):"]
        for p in f["ports"]:
            bits = []
            if p["widened"]:
                bits.append("widened")
            if p["inferred"]:
                bits.append("burst inferred, length " + "/".join(str(x) for x in p["inferred"]))
            for x in p["failed"]:
                bits.append(f"burst FAILED at {x['at']} ({x['code']}: {x['problem']})")
            st = "; ".join(f"{s['family']} loop {s['loop']} at {s['per_cycle']:.2f}/cycle" for s in p["stages"] if s["per_cycle"] is not None)
            itf = p["interface"]
            cfg = f" [outstanding rd {itf.get('read_outstanding')}, max burst rd {itf.get('max_read_burst')}]" if p["direction"] == "read" and itf else ""
            out.append(f"  {p['port']} {p['variable']} ({p['direction']}): {', '.join(bits) or 'no burst information'}{cfg}" + (f"; {st}" if st else ""))
    st = f.get("stalls")
    if st:
        out += ["", "Stalls (LightningSim; same trace simulated again with every FIFO unbounded):"]
        if st["fifo_cost"] is not None:
            out.append(f"  with unbounded FIFOs the kernel takes {st['end_optimal']:,} cycles instead of {st['end']:,}: the finite depths cost {st['fifo_cost']:,} cycles"
                       + (" (they are not the limit)" if f["cycles"] and st["fifo_cost"] < 0.01 * f["cycles"] else ""))
        full = [g for g in st["fifos"] if g["full"]]
        for g in st["fifos"][:6]:
            out.append(f"  streams `{g['family']}` x{g['count']}: depth {g['depth']}, largest occupancy {g['observed']}, peak occupancy with unlimited depth {g['needed']}, full at depth: {g['full']}")
        if st["fifos"][:6]:
            out.append("  (the peak with unlimited depth is the backlog when nothing holds the producer back; it is a depth to set only if the unlimited run above is faster)")
        for g in st["held_back"][:6]:
            out.append(f"  `{g['family']}` would end at {g['end_optimal']:,} instead of {g['end']:,} with unbounded FIFOs")
        for a in st["axi"]:
            parts = []
            if a.get("read_beats"):
                parts.append(f"reads: {a['read_requests']:,} requests for {a['read_beats']:,} beats, {a.get('read_beats_per_cycle', 0):.3f} beats/cycle, first-request latency {a.get('first_latency')} cycles, "
                             f"peak in flight {a.get('peak_requests_minus_beats')}" + (f" (num_read_outstanding {a['read_outstanding']})" if a.get("read_outstanding") else ""))
            if a.get("write_beats"):
                parts.append(f"writes: {a['write_requests']:,} requests for {a['write_beats']:,} beats, {a.get('write_beats_per_cycle', 0):.3f} beats/cycle, last response {a.get('last_write_to_last_response')} cycles after the last beat")
            out.append(f"  m_axi {a['name']}: " + "; ".join(parts))
    e = f["efficiency"]
    if e:
        out += ["", f"Compute: {e['macs_per_cycle']:,.{0 if e['macs_per_cycle'] >= 10 else 2}f} multiply-adds per cycle reached, {e['capacity_per_cycle']:,.{0 if e['capacity_per_cycle'] >= 10 else 2}f} possible with {e['dsp']:,} DSP "
                    f"({e['dsp_per_mac']:g} DSP per multiply-add) = {e['efficiency'] * 100:.0f}%; compute roofline {e['roofline_cycles']:,} cycles."]
    out += ["", "Likely limits, largest first (hypotheses that fit the numbers; each names the experiment that decides it):"]
    if not f["findings"]:
        out.append("  nothing stands out in these numbers.")
    for i, x in enumerate(f["findings"], 1):
        at = f" (about {x['cycles_at_stake']:,} cycles)" if x.get("cycles_at_stake") else ""
        out += [f"  {i}. {x['title']}{at}", f"     evidence: {x['evidence']}", f"     try: {x['try']}"]
    return "\n".join(out)


# ------------------------------------------------------------------ entry

def load(exp: Path, task: dict, settings) -> dict:
    """Run the analysis for one experiment folder (`<ws>/exp/<tag>`)."""
    cyc = json.loads((exp / "cycles_summary.json").read_text()) if (exp / "cycles_summary.json").exists() else {}
    syn = json.loads((exp / "synth_summary.json").read_text()) if (exp / "synth_summary.json").exists() else {}
    modules, total = cyc.get("modules") or [], cyc.get("cycles")
    dsp = ((syn.get("resources") or {}).get("dsp"))
    rpt = exp / "reports" / "csynth.rpt"
    txt = rpt.read_text(errors="replace") if rpt.exists() else None
    if txt is None and syn:
        try:
            with workdirs.synth_project(exp, syn, settings) as p:
                f = p / "hls_proj" / "sol1" / "syn" / "report" / "csynth.rpt"
                txt = f.read_text(errors="replace") if f.exists() else None
        except OSError:
            txt = None
    return analyse(modules, total, txt, task, dsp, cyc.get("stalls"))
