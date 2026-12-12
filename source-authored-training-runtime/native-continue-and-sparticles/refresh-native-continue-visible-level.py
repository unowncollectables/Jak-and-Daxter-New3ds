#!/usr/bin/env python3
"""Re-resolve the requested live level slot at the original visibility wait."""
from pathlib import Path
import sys

src, out = map(Path, sys.argv[1:])
text = src.read_text()
needle = """.Lgk3944_1037:
	add r12, r10, r5
	ldr r3, [r12, #392]
.Lgk3944_1038:"""
replacement = """.Lgk3944_1037:
	@ A retained slot may be reused during the cooperative intro handoff.
	@ Re-resolve the exact requested level with the original level-get.
	ldr r12, =__gk_symoff__starlevel_star
	add r12, r12, r11
	ldr r0, [r10, r12]
	add r12, r10, r6
	ldr r1, [r12, #4]
	bl gkfn__x28method_x20level_get_x20level_group_x29
	cmp r0, r11
	beq .Lgk3944_991
	mov r5, r0
	add r12, r10, r5
	ldr r3, [r12, #16]
	ldr r12, =__gk_symoff_active
	add r12, r12, r11
	cmp r3, r12
	bne .Lgk3944_991
	@ Re-read the current slot's real vis state. Never mark it ready here.
	add r12, r10, r5
	ldr r3, [r12, #392]
.Lgk3944_1038:"""
assert text.count(needle) == 1 and (".Lgk3944_974:\n\tadd r12, r10, r6\n\tldr r1, [r12, #4]") in text
with out.open('x') as dest:
    dest.write(text.replace(needle, replacement))
