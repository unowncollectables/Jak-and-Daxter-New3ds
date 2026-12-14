#!/usr/bin/env python3
"""Repair the authored signed invalid-screen transition in generated Jak1 ARM."""
import re
import sys
from pathlib import Path

FN = "gkfn_anon_function_1204"
SITE = (
    "\tldr r12, [sp, #152]\n"
    "\tasr lr, r2, #31\n"
    "\tcmp r3, r2\n"
    "\tsbcs r12, r12, lr\n"
    "\tblt .Lgk4883_337\n"
)
FIX = (
    "\tasr r12, r3, #31\n"
    "\tasr lr, r2, #31\n"
    "\tcmp r3, r2\n"
    "\tsbcs r12, r12, lr\n"
    "\tblt .Lgk4883_337\n"
)

def patch(source: str) -> str:
    start_marker = f"\n{FN}:\n"
    end_marker = f"\n\t.size {FN}, "
    if source.count(start_marker) != 1 or source.count(end_marker) != 1:
        raise ValueError("pinned Jak1 progress-normal function did not match")
    start = source.index(start_marker) + len(start_marker)
    end = source.index(end_marker, start)
    body = source[start:end]
    # Authored progress-screen uses -1 (pop) and small nonnegative values
    # (enter). The translations of respond-memcard and the menu-screen
    # return store a zero high word. Reconstruct the sign before deciding.
    if body.count(SITE) != 1 or body.count(FIX) != 0 or not re.search(
        r"\.Lgk4883_337:\n(?:.*\n){4}\s*ldr r3, \[r12, #200\]", body
    ):
        raise ValueError("progress-screen comparison or native pop did not match")
    return source[:start] + body.replace(SITE, FIX, 1) + source[end:]

if __name__ == "__main__":
    if len(sys.argv) != 3:
        raise SystemExit("usage: fix-progress-screen-sentinel.py IN OUT")
    original, output = map(Path, sys.argv[1:])
    if original.resolve() == output.resolve():
        raise SystemExit("input and output must be distinct")
    output.write_text(patch(original.read_text()))
