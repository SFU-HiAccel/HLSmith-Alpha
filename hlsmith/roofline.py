"""Rooflines: lower bounds on the cycle count of a kernel, and a check that a measurement does not undercut them.

Two bounds are used.
  Memory roofline   every input byte must be read and every output byte written through the m_axi ports, `bus_bits` per cycle.
                 With reads and writes on separate ports they overlap: max(read beats, write beats). On one shared port:
                 read beats + write beats.
  Compute roofline  total multiply-adds / (DSP / dsp_per_mac), for kernels whose `task.json` states `total_macs`.
The memory roofline is derived from the top function's prototype in the header (array sizes and element types) and, for the
direction of each array, from the reference implementation. Everything it assumes is returned in `assumptions`, so a reader
can check it. A measurement below a roofline means the roofline (or the measurement) is wrong: `check_cycles` reports that.
"""
from __future__ import annotations

import ast
import math
import re
from pathlib import Path

BASIC = {"bool": 1, "char": 1, "signed char": 1, "unsigned char": 1, "int8_t": 1, "uint8_t": 1, "short": 2, "unsigned short": 2,
         "int16_t": 2, "uint16_t": 2, "half": 2, "int": 4, "unsigned": 4, "unsigned int": 4, "int32_t": 4, "uint32_t": 4,
         "float": 4, "long": 8, "unsigned long": 8, "long long": 8, "unsigned long long": 8, "int64_t": 8, "uint64_t": 8,
         "double": 8}
_AP = re.compile(r"^ap_(?:u?int|u?fixed)\s*<\s*(\d+)")


def strip_comments(text: str) -> str:
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    return re.sub(r"//[^\n]*", "", text)


def _eval(expr: str, names: dict[str, int]):
    expr = re.sub(r"(?<=\d)[uUlL]+\b", "", expr.strip())
    try:
        tree = ast.parse(expr, mode="eval")
    except SyntaxError:
        return None

    def go(n):
        if isinstance(n, ast.Expression):
            return go(n.body)
        if isinstance(n, ast.Constant) and isinstance(n.value, int):
            return n.value
        if isinstance(n, ast.Name) and n.id in names:
            return names[n.id]
        if isinstance(n, ast.UnaryOp) and isinstance(n.op, (ast.USub, ast.UAdd)):
            v = go(n.operand)
            return -v if isinstance(n.op, ast.USub) else v
        if isinstance(n, ast.BinOp):
            a, b = go(n.left), go(n.right)
            if isinstance(n.op, ast.Add):
                return a + b
            if isinstance(n.op, ast.Sub):
                return a - b
            if isinstance(n.op, ast.Mult):
                return a * b
            if isinstance(n.op, (ast.FloorDiv, ast.Div)):
                return a // b
            if isinstance(n.op, ast.Mod):
                return a % b
            if isinstance(n.op, ast.LShift):
                return a << b
        raise ValueError
    try:
        return go(tree)
    except (ValueError, TypeError, ZeroDivisionError):
        return None


def defines(text: str) -> dict[str, int]:
    """Integer `#define NAME expr` constants (function-like macros are ignored), resolved against each other."""
    raw = {m.group(1): m.group(2).strip() for m in re.finditer(r"^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+([^\n]+)$", text, re.M)}
    out: dict[str, int] = {}
    for _ in range(10):
        progress = False
        for k, v in raw.items():
            if k not in out:
                r = _eval(v, out)
                if r is not None:
                    out[k] = int(r)
                    progress = True
        if not progress:
            break
    return out


def typedefs(text: str) -> dict[str, str]:
    """`typedef T NAME;` and type macros such as `#define TYPE double`."""
    out = {m.group(2): " ".join(m.group(1).split()) for m in re.finditer(r"\btypedef\s+([^;{}]+?)\s+(\w+)\s*;", text)}
    for m in re.finditer(r"^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]+([A-Za-z_][\w \t:<>,]*?)[ \t]*$", text, re.M):
        out.setdefault(m.group(1), " ".join(m.group(2).split()))
    return out


def struct_sizes(text: str, consts: dict[str, int], tdefs: dict[str, str]) -> dict[str, int]:
    """Sizes in bytes of `typedef struct [tag] {...} NAME;` and `struct NAME {...};`, with the usual C member alignment. A struct
    with a member that cannot be sized (pointer, bit-field, nested type not found) is left out."""
    out: dict[str, int] = {}
    found = [(m.group(3), m.group(2)) for m in re.finditer(r"\btypedef\s+struct\s*(\w*)\s*\{([^{}]*)\}\s*(\w+)\s*;", text)]
    found += [(m.group(1), m.group(2)) for m in re.finditer(r"\bstruct\s+(\w+)\s*\{([^{}]*)\}\s*;", text)]
    for _ in range(5):  # structs may contain earlier structs
        for name, body in found:
            if name in out:
                continue
            off, align, ok = 0, 1, True
            for decl in [d.strip() for d in body.split(";") if d.strip()]:
                mm = re.match(r"^(?P<type>[\w: <>,]+?)\s+(?P<names>[^()]+)$", " ".join(decl.split()))
                b = elem_bytes(mm.group("type"), tdefs, out) if mm else None
                if b is None or "*" in decl or ":" in mm.group("names"):
                    ok = False
                    break
                for item in mm.group("names").split(","):
                    cnt = 1
                    for d in re.findall(r"\[([^\]]*)\]", item):
                        v = _eval(d, consts)
                        if v is None:
                            ok = False
                            break
                        cnt *= v
                    a = min(b, 8) if b in (1, 2, 4, 8) else 1
                    off = -(-off // a) * a + b * cnt
                    align = max(align, a)
            if ok:
                out[name] = -(-off // align) * align
    return out


def elem_bytes(type_name: str, tdefs: dict[str, str], sizes: dict[str, int] | None = None) -> int | None:
    t = " ".join(type_name.replace("struct ", "").split())
    for _ in range(10):
        if sizes and t in sizes:
            return sizes[t]
        if t in BASIC:
            return BASIC[t]
        m = _AP.match(t)
        if m:
            return math.ceil(int(m.group(1)) / 8)
        if t in tdefs:
            t = tdefs[t]
        else:
            return None
    return None


def _split_params(s: str) -> list[str]:
    out, depth, cur = [], 0, ""
    for ch in s:
        if ch in "<([":
            depth += 1
        elif ch in ">)]":
            depth -= 1
        if ch == "," and depth == 0:
            out.append(cur)
            cur = ""
        else:
            cur += ch
    if cur.strip():
        out.append(cur)
    return [p.strip() for p in out]


def _find_signature(text: str, top: str):
    """(start, end) of the parameter list of a declaration or definition of `top` (the parenthesis is followed by `;` or `{`,
    which skips calls)."""
    for m in re.finditer(rf"\b{re.escape(top)}\s*\(", text):
        i, depth, j = m.end(), 1, m.end()
        while j < len(text) and depth:
            depth += {"(": 1, ")": -1}.get(text[j], 0)
            j += 1
        if depth == 0 and re.match(r"\s*(?:;|\{|$)", text[j:]) and re.search(r"[\w*&>]\s+[*&]*\s*$", text[:m.start()]):
            return i, j
    return None


def parse_prototype(header_text: str, top: str, fallback_text: str | None = None) -> list[dict]:
    """Parameters of the top function as {name, type, const, dims:[expr...], pointer}. Looked up in the header, then in
    `fallback_text` (the reference source) when the header does not declare it."""
    text = strip_comments(header_text)
    sig = _find_signature(text, top)
    if sig is None and fallback_text:
        text = strip_comments(fallback_text)
        sig = _find_signature(text, top)
    if sig is None:
        raise ValueError(f"no prototype of {top} found in the header or the reference")
    i, j = sig
    params = []
    for p in _split_params(text[i:j - 1]):
        if p in ("", "void"):
            continue
        const = bool(re.search(r"\bconst\b", p))
        p2 = re.sub(r"\b(const|volatile|restrict|__restrict)\b", " ", p)
        mm = re.match(r"^(?P<type>.+?)\s*(?P<ptr>[*&]*)\s*(?P<name>\w+)\s*(?P<dims>(?:\[[^\]]*\]\s*)*)$", p2.strip(), re.S)
        if not mm:
            params.append({"name": p, "type": "", "const": const, "dims": [], "pointer": False, "unparsed": True})
            continue
        params.append({"name": mm.group("name"), "type": " ".join(mm.group("type").split()), "const": const,
                       "dims": re.findall(r"\[([^\]]*)\]", mm.group("dims")), "pointer": "*" in mm.group("ptr")})
    return params


def directions(names: list[str], reference_text: str | None, consts: dict[str, bool]) -> tuple[dict[str, str], str, list[str]]:
    """'in' or 'out' for each array. An array the reference implementation writes is an output (reads of it, such as an
    accumulator, are treated as internal: that keeps the roofline a safe lower bound); every other array is an input. Without a
    reference, `const` marks the inputs."""
    if not reference_text:
        return {n: ("in" if consts[n] else "out") for n in names}, "const = input, non-const = output (no reference given)", []
    ref = strip_comments(reference_text)
    res, readback = {}, []
    for n in names:
        tgt = re.compile(rf"\b{re.escape(n)}\s*(?:\[[^\]]*\]\s*)+(=(?!=)|[-+*/%&|^]=|<<=|>>=)")
        writes = list(tgt.finditer(ref))
        res[n] = "out" if writes else "in"
        rest = tgt.sub(" ", ref) if writes else ref
        if writes and (any(m.group(1) != "=" for m in writes) or re.search(rf"\b{re.escape(n)}\s*\[", rest)):
            readback.append(n)
    return res, "the arrays the reference implementation writes (outputs) and the rest (inputs)", readback


def memory_roofline(header_text: str, top: str, reference_text: str | None = None, bus_bits: int = 512) -> dict:
    """Memory roofline of one call of `top`, with the working shown. Unsized arguments make it a lower bound ("partial")."""
    clean = strip_comments(header_text)
    ref_clean = strip_comments(reference_text) if reference_text else ""
    both = clean + "\n" + ref_clean  # sizes and types may be defined in either file
    consts, tdefs = defines(both), typedefs(both)
    sizes = struct_sizes(both, consts, tdefs)
    params = parse_prototype(header_text, top, reference_text)
    arrays, partial, notes = [], False, []
    for p in params:
        if not p.get("unparsed") and not p["dims"] and not p["pointer"] and elem_bytes(p["type"], tdefs, sizes) is not None:
            continue  # a scalar passed by value (alpha, beta, n): no memory traffic
        if p.get("unparsed") or not p["dims"]:
            partial = True
            notes.append(f"argument '{p['name']}' has no static size in the prototype; it is not counted")
            continue
        n = 1
        for d in p["dims"]:
            v = _eval(d, consts)
            if v is None:
                n = None
                break
            n *= v
        b = elem_bytes(p["type"], tdefs, sizes)
        if n is None or b is None:
            partial = True
            notes.append(f"argument '{p['name']}': size or element type could not be resolved; it is not counted")
            continue
        arrays.append({"name": p["name"], "type": p["type"], "elements": n, "elem_bytes": b, "bytes": n * b, "const": p["const"]})
    dirs, how, readback = directions([a["name"] for a in arrays], reference_text, {a["name"]: a["const"] for a in arrays})
    if readback:
        notes.append("the reference also reads back " + ", ".join(readback) + " (accumulators or in-place updates); that is not counted, so the roofline is a lower bound")
    beat = bus_bits // 8
    rd = sum(a["bytes"] for a in arrays if dirs[a["name"]] == "in")
    wr = sum(a["bytes"] for a in arrays if dirs[a["name"]] == "out")
    rb, wb = math.ceil(rd / beat), math.ceil(wr / beat)
    for a in arrays:
        a["direction"] = dirs[a["name"]]
    parts = [f"{a['name']} {a['elements']:,} x {a['elem_bytes']} B = {a['bytes']:,} B ({a['direction']})" for a in arrays]
    deriv = (f"arrays: {'; '.join(parts)}. Reads {rd:,} B = {rb:,} beats, writes {wr:,} B = {wb:,} beats of {beat} B ({bus_bits} bit). "
             f"Reads and writes overlapped (separate m_axi ports): {max(rb, wb):,} cycles; on one shared port: {rb + wb:,} cycles. "
             f"Direction taken from {how}.")
    return {"bus_bits": bus_bits, "arrays": arrays, "read_bytes": rd, "write_bytes": wr, "read_beats": rb, "write_beats": wb,
            "memory_cycles_overlapped": max(rb, wb), "memory_cycles_shared_port": rb + wb, "partial": partial,
            "derivation": deriv + (" PARTIAL: " + "; ".join(notes) if notes else ""),
            "assumptions": ["one pass over the data (fused iterations)", "a perfectly utilised bus", f"direction from: {how}"] + notes}


def dependency_summary(dep: dict) -> str:
    """One line for a `roofline_dependency` entry: the parts that add up to its cycle count."""
    parts = " + ".join(f"{name} {n:,}" for name, n in (dep.get("parts") or {}).items())
    return parts or dep.get("derivation", "see task.json")


def check_cycles(task: dict, cycles: int | None, dsp: int | None = None) -> list[str]:
    """Warnings when a measured cycle count is below a stated roofline (the roofline, or the measurement, is probably wrong)."""
    out: list[str] = []
    if not cycles:
        return out
    fl = task.get("roofline") or {}
    mem = fl.get("memory_cycles_overlapped")
    if mem and cycles < 0.999 * mem:
        out.append(f"WARNING: {cycles:,} cycles is below the memory roofline of {mem:,} cycles ({fl.get('derivation', 'see task.json')}). "
                   "The roofline is probably wrong for this kernel, or the measurement is.")
    dep = task.get("roofline_dependency") or {}
    dc = dep.get("cycles")
    if dc and cycles < 0.999 * dc:
        out.append(f"WARNING: {cycles:,} cycles is below the dependency roofline of {dc:,} cycles ({dependency_summary(dep)}). "
                   "The roofline is probably wrong for this kernel, or the measurement is.")
    macs = task.get("total_macs") or 0
    if macs and dsp:
        comp = macs / (dsp / float(task.get("dsp_per_mac", 5)))
        if cycles < 0.95 * comp:
            out.append(f"WARNING: {cycles:,} cycles is below the compute roofline of {comp:,.0f} cycles for {dsp:,} DSP "
                       f"({macs:,} multiply-adds / ({dsp:,} DSP / {task.get('dsp_per_mac', 5)})). Check total_macs and dsp_per_mac in task.json.")
    return out


# Sustained bandwidth of one memory bank, for the bandwidth check below. Measured on an Alveo U280 (XRT 2.16,
# `xbutil validate -r mem-bw`): one HBM bank 12,383 MB/s, two DDR banks together 33,933 MB/s. A task can set `bank_gbps` to override it.
BANK_GBPS = 12.4


def bandwidth_warnings(task: dict, cycles: dict | None) -> list[str]:
    """Warnings when an m_axi port of the simulated run needs more bandwidth than one memory bank gives at the task's clock.

    LightningSim models the latency of the memory but not its bandwidth, so a kernel that asks for a 512-bit beat every cycle
    looks fast in simulation and runs slower on the board (an Alveo U280 HBM bank gives about 12 GB/s, a 512-bit port at
    300 MHz asks for 19 GB/s). It uses the beats each port moves over the whole simulated run (a port that moves a few
    beats in a short burst does not limit the run), `bus_bits` of the memory roofline (512 if absent) as the beat size and the task's
    `clock_ns`. Each port is taken to have a bank of its own; two ports on one bank would be worse."""
    axi = ((cycles or {}).get("stalls") or {}).get("axi") or {}
    if not axi:
        return []
    bus_bytes = ((task.get("roofline") or {}).get("bus_bits") or 512) / 8
    clock_ns = float(task.get("clock_ns") or 3.33)
    bank = float(task.get("bank_gbps") or BANK_GBPS)
    out: list[str] = []
    for port, st in axi.items():
        for kind in ("read", "write"):
            total = (cycles or {}).get("cycles")
            rate = (st.get(f"{kind}_beats") or 0) / total if total else (st.get(f"{kind}_beats_per_cycle") or 0)
            need = rate * bus_bytes / clock_ns                      # bytes per ns = GB/s
            if need > bank:
                out.append(f"WARNING: port {port} {kind}s {rate:.2f} beats per cycle = {need:.1f} GB/s at {1000 / clock_ns:.0f} MHz, but one memory bank gives "
                           f"about {bank:.1f} GB/s. On the board this port would limit the design to about {bank / need:.0%} of the simulated speed, "
                           "which the simulation does not show. Reuse the data more (a larger tile means fewer bytes per FLOP) or spread the port over more banks.")
    return out


_DEV = {"lut": "lut", "ff": "ff", "dsp": "dsp", "bram": "bram_18k", "uram": "uram"}


def resource_warnings(task: dict, synth: dict | None) -> list[str]:
    """Warnings about the resource numbers of a synthesized design: a design that exceeds the device, and csynth and Vivado
    disagreeing (they can place the same array in different memory types, so BRAM and LUT counts differ by large factors)."""
    out: list[str] = []
    if not synth:
        return out
    dev = task.get("device") or {}
    res = synth.get("resources") or {}
    src = synth.get("resources_source", "csynth")
    for k, name in _DEV.items():
        cap, v = dev.get(name), res.get(k)
        if cap and isinstance(v, (int, float)) and v > cap:
            out.append(f"WARNING: {k.upper()} {v:,} ({src}) is {100 * v / cap:.0f}% of the device ({cap:,}): this design does not fit.")
    cs, viv = synth.get("csynth") or {}, synth.get("vivado") or {}
    if viv and not viv.get("failed") and cs:
        for k in ("lut", "bram", "ff", "dsp"):
            a, b, cap = cs.get(k), viv.get(k), dev.get(_DEV[k])
            if not (isinstance(a, (int, float)) and isinstance(b, (int, float)) and a > 0 and b > 0):
                continue
            ratio = max(a, b) / min(a, b)
            if ratio >= 1.5 and (not cap or abs(a - b) >= 0.02 * cap):
                out.append(f"WARNING: Vivado reports {b:,} {k.upper()} but csynth estimated {a:,} ({ratio:.1f}x apart). The two tools can place the same array "
                           "in different memory types (LUT memory, block RAM, UltraRAM). To choose it yourself, use "
                           "`#pragma HLS bind_storage variable=NAME type=ram_2p impl=bram|lutram|uram` on the buffers.")
    return out
