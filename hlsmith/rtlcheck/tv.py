"""Read what Vitis HLS `cosim_design -setup` writes: the test vectors and the layout of the simulation.

After `cosim_design -setup` the solution has `sim/tv/cdatafile/` and `sim/wrapc/apatb_<top>.cpp` (Vitis HLS 2023.2):

  c.<top>.autotvin_<arg>.dat      text; per transaction one value: the byte offset of a pointer argument inside its
                                  m_axi bundle's memory image, or the value of a scalar argument (hex)
  c.<top>.autotvin_<bundle>.dat   binary; the bundle's memory image before the call
  c.<top>.autotvout_<bundle>.dat  binary; the image after the C kernel ran (only bundles the kernel writes)

Binary layout, repeated per transaction: an 8-byte big-endian word count N, then N words of the bundle's data width,
each word stored most significant byte first; after the last transaction the 8-byte token 5a5aa5a50f0ff0f0.
(The C++ testbench in tb_gen.py reads these files directly; this module only extracts the layout.)
"""
from __future__ import annotations

import re
from dataclasses import dataclass, field
from pathlib import Path


class Unsupported(Exception):
    """The design uses something this check cannot drive (the message says what)."""


@dataclass
class Bundle:
    name: str
    wbytes: int                       # m_axi data width in bytes
    has_write: bool
    args: list[str] = field(default_factory=list)


@dataclass
class Reg:
    arg: str
    addr: int                         # byte address in the s_axi_control register map
    words: int                        # number of 32-bit registers
    bundle: str | None                # set for pointer arguments


@dataclass
class Layout:
    top: str
    tv_dir: Path
    bundles: list[Bundle]
    regs: list[Reg]
    transactions: int

    def tv_in(self, name: str) -> Path:
        return self.tv_dir / f"c.{self.top}.autotvin_{name}.dat"

    def tv_out(self, bundle: str) -> Path:
        return self.tv_dir / f"c.{self.top}.autotvout_{bundle}.dat"


_MEM_RE = re.compile(r"static hls::sim::Memory<[^>]*>\s+(port\d+)\s*\{(.*?)\n\s*\};", re.S)


def _list(text: str, key: str, port: str) -> list[str]:
    m = re.search(rf"\b{port}\.{key}\s*=\s*\{{([^}}]*)\}}", text)
    if not m:
        return []
    return [x.strip() for x in m.group(1).split(",") if x.strip()]


def parse_layout(sol: Path, top: str) -> Layout:
    sim = sol / "sim"
    tv_dir = sim / "tv" / "cdatafile"
    apatb = sim / "wrapc" / f"apatb_{top}.cpp"
    ctrl_v = sim / "verilog" / "AESL_axi_slave_control.v"
    if not tv_dir.is_dir() or not apatb.is_file():
        raise Unsupported("cosim_design -setup did not write test vectors (sim/tv/cdatafile or sim/wrapc missing)")
    if not ctrl_v.is_file():
        raise Unsupported("the design has no s_axi_control interface (ap_ctrl_none, or ap_ctrl_hs driven by ports); "
                          "only the Vitis-flow control interface (s_axilite with ap_start/ap_done) is supported")
    text = apatb.read_text(errors="replace")
    bundles: list[Bundle] = []
    arg_bundle: dict[str, str] = {}
    for m in _MEM_RE.finditer(text):
        port, body = m.group(1), m.group(2)
        width = re.search(r"\.width\s*=\s*(\d+)", body)
        names = re.search(r"\.name\s*=\s*\{([^}]*)\}", body)
        if not width or not names:
            raise Unsupported(f"cannot read the memory port description {port} in {apatb.name}")
        nm = re.findall(r'"([^"]+)"', names.group(1))
        if len(nm) != 1:
            raise Unsupported(f"memory port {port} maps several bundles {nm} (HBM/multi-channel pointers are not supported)")
        params = [p.replace("__xlx_apatb_param_", "") for p in _list(text, "param", port)]
        writes = [x == "true" for x in _list(text, "hasWrite", port)]
        bundles.append(Bundle(nm[0], int(width.group(1)) // 8, any(writes), params))
        for a in params:
            arg_bundle[a] = nm[0]
    if not bundles:
        raise Unsupported("the design has no m_axi memory interface; nothing to load or compare")

    cv = ctrl_v.read_text(errors="replace")
    addr = {a: int(v) for a, v in re.findall(r"parameter\s+(\w+)_data_in_addr\s*=\s*(\d+)\s*;", cv)}
    bits = {a: int(v) for a, v in re.findall(r"parameter\s+(\w+)_c_bitwidth\s*=\s*(\d+)\s*;", cv)}
    regs = []
    for a in addr:
        b = arg_bundle.get(a)
        regs.append(Reg(a, addr[a], 2 if b else max(1, (bits.get(a, 32) + 31) // 32), b))
    for a in arg_bundle:
        if a not in addr:
            raise Unsupported(f"pointer argument {a} has no control register")
    tcl = (tv_dir / "ref.tcl")
    n = 1
    if tcl.is_file():
        m = re.search(r"set\s+trans_num\s+(\d+)", tcl.read_text())
        n = int(m.group(1)) if m else 1
    return Layout(top, tv_dir, bundles, sorted(regs, key=lambda r: r.addr), n)


def read_arg_values(layout: Layout, arg: str) -> list[int]:
    """Per transaction, the value in c.<top>.autotvin_<arg>.dat (offset for pointers, argument value for scalars)."""
    path = layout.tv_in(arg)
    text = path.read_text(errors="replace")
    vals = []
    for blk in re.findall(r"\[\[transaction\]\]\s*\d*\s*\n(.*?)\[\[/transaction\]\]", text, re.S):
        lines = [l.strip() for l in blk.splitlines() if l.strip()]
        if len(lines) != 1:
            raise Unsupported(f"argument {arg} has {len(lines)} values per transaction (aggregate scalars are not supported)")
        vals.append(int(lines[0], 16))
    if len(vals) != layout.transactions:
        raise Unsupported(f"argument {arg}: {len(vals)} values for {layout.transactions} transactions")
    return vals
