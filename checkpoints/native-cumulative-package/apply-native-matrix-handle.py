#!/usr/bin/env python3
"""Repair the native matrix-engine packed handle producers in one ARM slice."""
import re
import sys
from pathlib import Path

def convert(text):
    for start, end, slot in ((4173, (111, 119), 0), (4193, (864, 872), 400)):
        first, last = (f".Lgk{start}_{k}:\n" for k in end)
        pattern = re.compile(r"(?<=\n)" + re.escape(first) + r"(.*?)" + re.escape(last), re.S)
        found = list(pattern.finditer(text))
        if len(found) != 1:
            raise ValueError(f"Expected one native producer at {first.strip()}")
        old = found[0].group(1)
        new = f"\tmov r0, r2\n\tstr r1, [sp, #{slot}]\n"
        if old != new and not (
            "\torr " in old and re.search(r"\br2\b", old)
            and re.search(r"\br1\b", old) and f"[sp, #{slot}]" in old
        ):
            raise ValueError(f"Unexpected native producer layout at {first.strip()}")
        text = pattern.sub(lambda _: first + new + last, text)
    return text

if __name__ == "__main__":
    p = Path(sys.argv[1])
    inp = p.read_text()
    out = convert(inp)
    if out != inp:
        p.write_text(out)
