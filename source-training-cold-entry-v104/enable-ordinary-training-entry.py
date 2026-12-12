#!/usr/bin/env python3
"""Use the native ordinary landing only when the Training warp state is absent."""
import argparse
from pathlib import Path
KEY = ".Lgk3944_2079:\n\tldr r12, =__gk_symoff_target_warp_in\n\tadd r12, r12, r11\n\tldr r3, [r10, r12]\n"
REPLACE = KEY + """    cmp r3,#0
    bne .Lgk3944_2080
    push {r0-r3,r12,lr}
    mov r0,r6
    mov r1,r9
    bl gk_source_ordinary_training_entry
    cmp r0,#0
    pop {r0-r3,r12,lr}
    bne .Lgk3944_2155
"""
def patched(s: str) -> str:
    if s.count(KEY)!=1 or s.count(".Lgk3944_2155:\n")!=1 or "bl gk_source_ordinary_training_entry" in s:
        raise ValueError("expected exact unpatched original target-dead state")
    return s.replace(KEY,REPLACE,1)
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("input",type=Path);p.add_argument("output",type=Path)
    a=p.parse_args()
    s=patched(a.input.read_text())
    with a.output.open("x") as f:f.write(s)
