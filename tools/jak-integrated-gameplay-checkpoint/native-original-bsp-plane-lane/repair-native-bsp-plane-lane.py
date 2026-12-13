#!/usr/bin/env python3
"""Fix the horizontal dot product lane read by the original ARM BSP walker."""
from pathlib import Path
import re
import sys

def patch(source: str) -> str:
    begin = re.findall(r'^gkfn_bsp_camera_asm:$', source, re.M)
    if len(begin) != 1:
        raise ValueError('Expected exactly one original BSP camera walker')
    start = source.index('\ngkfn_bsp_camera_asm:\n') + 1
    end = source.index('\n\t.size gkfn_bsp_camera_asm, .-gkfn_bsp_camera_asm', start)
    body = source[start:end]
    fragment = (
        '\tvsub.f32 s4, s8, s4\n'
        '\tvsub.f32 s5, s9, s5\n'
        '\tvsub.f32 s6, s10, s6\n'
        '\tvsub.f32 s7, s11, s7\n'
        '.Lgk1084_34:\n'
        '\tvmov.f32 s9, s5\n'
        '.Lgk1084_35:\n'
        '\tvmov r3, s8\n'
        '.Lgk1084_36:\n'
    )
    if body.count(fragment) != 1 or body.count('\tvmov r3, s8\n') != 1:
        raise ValueError('Unrecognized original lane or changed BSP routine')
    fixed = fragment.replace('\tvmov r3, s8\n', '\tvmov r3, s9\n')
    return source[:start] + body.replace(fragment, fixed) + source[end:]

if __name__ == '__main__':
    if len(sys.argv) != 3:
        raise SystemExit('usage: repair-native-bsp-plane-lane.py original.s corrected.s')
    src, out = map(Path, sys.argv[1:])
    data = patch(src.read_text())
    with out.open('x') as handle:
        handle.write(data)
