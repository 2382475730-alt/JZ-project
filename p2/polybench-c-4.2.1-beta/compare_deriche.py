#!/usr/bin/env python3
"""Compare PolyBench deriche dump files with a small floating-point tolerance."""

from __future__ import annotations

import math
import re
import sys
from pathlib import Path


NUMBER = re.compile(r"[-+]?(?:\d+(?:\.\d*)?|\.\d+)(?:[eE][-+]?\d+)?")


def numbers(path: Path) -> list[float]:
    return [float(token) for token in NUMBER.findall(path.read_text())]


def main() -> int:
    if len(sys.argv) != 3:
        print(f"usage: {sys.argv[0]} BASELINE OPTIMIZED", file=sys.stderr)
        return 2

    base_path = Path(sys.argv[1])
    opt_path = Path(sys.argv[2])
    base = numbers(base_path)
    opt = numbers(opt_path)

    if len(base) != len(opt):
        print(f"FAIL: token count differs: {len(base)} vs {len(opt)}")
        return 1

    max_abs = 0.0
    max_rel = 0.0
    worst = -1
    mismatches = 0
    for index, (left, right) in enumerate(zip(base, opt)):
        absolute = abs(left - right)
        relative = absolute / max(abs(left), abs(right), 1e-12)
        if absolute > max_abs:
            max_abs = absolute
            worst = index
        max_rel = max(max_rel, relative)
        if not math.isclose(left, right, rel_tol=1e-5, abs_tol=1e-6):
            mismatches += 1

    # The default PolyBench dump format prints two decimals. For meaningful
    # floating-point checks, build a temporary copy with a higher-precision
    # DATA_PRINTF_MODIFIER as described in DERICHE_WORK.md.
    ok = mismatches == 0
    status = "PASS" if ok else "FAIL"
    print(f"{status}: values={len(base)} mismatches={mismatches} max_abs={max_abs:.6g} max_rel={max_rel:.6g} worst_index={worst}")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
