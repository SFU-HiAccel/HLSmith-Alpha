"""Small helpers for reading a Vitis HLS project (`hls_proj/hls.app`)."""
from __future__ import annotations

import re

_TB_SOURCE = re.compile(r'<file\s+name="[^"]+\.(?:cpp|cc|cxx|c)"[^>]*\btb="(?:1|true)"', re.I)


def has_testbench_source(app_text: str) -> bool:
    """True if the project already has a C/C++ source registered as a testbench (add_files -tb), whatever its file name."""
    return bool(_TB_SOURCE.search(app_text))
