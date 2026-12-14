#!/usr/bin/env python3
"""Restore the original swim state method aliases after their parents exist."""
from pathlib import Path
from sys import argv

def restore(src):
    anchor = """.Lgk5081_29838:
.Lgk5081_29839:
"""
    if src.count(anchor) != 1:
        raise ValueError("Wrong AOT slice, expected the original registered swim states")
    # State ABI: code +12, enter +24, event +28. This executes once, after
    # both parent states and all children have been constructed. The original
    # early aliases see zero/stale slots when the AOT linker orders them first.
    for state in ("target_swim_stance", "target_swim_up", "target_swim_jump", "target_swim_jump_jump", "target_jump"):
        if f"=__gk_symoff_{state}\n" not in src:
            raise ValueError(f"Missing original state symbol: {state}")
    fix = """    @ Original target2.gc: reuse swim stance enter on both children.
    ldr r12, =__gk_symoff_target_swim_stance
    add r12, r12, r11
    ldr r2, [r10, r12]
    add r12, r10, r2
    ldr r2, [r12, #24]
    ldr r12, =__gk_symoff_target_swim_up
    add r12, r12, r11
    ldr r3, [r10, r12]
    add r12, r10, r3
    str r2, [r12, #24]
    ldr r12, =__gk_symoff_target_swim_jump
    add r12, r12, r11
    ldr r3, [r10, r12]
    add r12, r10, r3
    str r2, [r12, #24]
    @ Swim jump's second state uses the original land jump event/enter/code.
    ldr r12, =__gk_symoff_target_jump
    add r12, r12, r11
    ldr r2, [r10, r12]
    add r2, r10, r2
    ldr r12, =__gk_symoff_target_swim_jump_jump
    add r12, r12, r11
    ldr r3, [r10, r12]
    add r3, r10, r3
    ldr r12, [r2, #24]
    str r12, [r3, #24]
    ldr r12, [r2, #28]
    str r12, [r3, #28]
    ldr r12, [r2, #12]
    str r12, [r3, #12]
"""
    if fix in src:
        raise ValueError("Stock swim aliases are already restored")
    return src.replace(anchor, ".Lgk5081_29838:\n" + fix + ".Lgk5081_29839:\n")

if __name__ == "__main__":
    source, output = map(Path, argv[1:])
    with output.open("x") as new:
        new.write(restore(source.read_text()))
