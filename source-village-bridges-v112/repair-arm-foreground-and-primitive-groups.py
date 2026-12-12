#!/usr/bin/env python3
"""Repair the stack/result offset of packed-lane operations in the native collision cache."""
import argparse
from pathlib import Path
import re

CACHE_LABELS = {
    "gkfn__x28method_x20add_fg_prim_using_y_probe_x20collide_shape_prim_group_x29": 2,
    "gkfn__x28method_x20add_fg_prim_using_line_sphere_x20collide_shape_prim_group_x29": 2,
    "gkfn__x28method_x20add_fg_prim_using_box_x20collide_shape_prim_group_x29": 2,
    "gkfn__x28method_x20fill_from_foreground_using_box_x20collide_cache_x29": 8,
    "gkfn__x28method_x20fill_from_foreground_using_y_probe_x20collide_cache_x29": 8,
    "gkfn__x28method_x20fill_from_foreground_using_line_sphere_x20collide_cache_x29": 8,
    "gkfn__x28method_x20fill_using_line_sphere_x20collide_cache_x29": 2,
}
BLOCK = re.compile(
    r"(?P<start>\tpush \{r0, r1\}\n\tsub sp, sp, #32\n"
    r"\tvstmia sp, \{(?P<regs>s\d+-s\d+)\}\n)"
    r"(?P<body>(?:\t(?:mov r0, #0|lsr r0, r0, #8|(?:ldrh|strh|strb) r0, \[sp, #\d+\])\n)+)"
    r"(?P<end>\tvldmia sp!, \{(?P=regs)\}\n\tpop \{r0, r1\}\n)"
)

def repaired(source: str) -> str:
    def fix(match: re.Match) -> str:
        begin, last = map(int, re.findall(r"\d+", match["regs"]))
        if last - begin != 3:
            raise ValueError("packed operation does not reload four S registers")
        outputs = set()
        for size, off in re.findall(r"str([hb]) r0, \[sp, #(\d+)\]", match["body"]):
            outputs.update(range(int(off), int(off) + (2 if size == "h" else 1)))
        if outputs != set(range(16, 32)):
            raise ValueError("packed operation does not fill exactly the upper half")
        # The VFP load consumes the upper sixteen bytes and restores SP to the saved core registers.
        return match["start"] + match["body"] + "\tadd sp, sp, #16\n" + match["end"]
    for label, expected in CACHE_LABELS.items():
        start = source.index("\n" + label + ":\n")
        end = source.index("\n\t.size " + label, start)
        fixed, count = BLOCK.subn(fix, source[start:end])
        if count != expected:
            raise ValueError(f"{label}: {count} of {expected} supported operations")
        source = source[:start] + fixed + source[end:]
    return source

if __name__ == "__main__":
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("input", type=Path)
    cli.add_argument("output", type=Path)
    args = cli.parse_args()
    source = args.input.read_text()
    fixed = repaired(source)
    with args.output.open("x") as out:
        out.write(fixed)
