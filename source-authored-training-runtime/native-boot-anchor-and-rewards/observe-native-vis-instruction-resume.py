#!/usr/bin/env python3
"""QA only: read the exact native handoff condition and suspend edge."""
from pathlib import Path
import sys

src,out=map(Path,sys.argv[1:])
s=src.read_text()
def once(old,new):
    global s
    if s.count(old)!=1:
        raise ValueError(old)
    s=s.replace(old,new,1)
def note(block):
    return "\tpush {r0-r3, r12, lr}\n\tldr r0, =gk_qa_continue_vis_condition\n"+block+"\tpop {r0-r3, r12, lr}\n"
def tick(slot):
    return f"\tldr r1, [r0, #{slot}]\n\tadd r1, r1, #1\n\tstr r1, [r0, #{slot}]\n"
once(".Lgk3944_1035:\n\tadd r12, r10, r3\n\tblx r12\n.Lgk3944_1036:\n.Lgk3944_1037:",
     ".Lgk3944_1035:\n"+note(tick(0))+"\tadd r12, r10, r3\n\tblx r12\n.Lgk3944_1036:\n"
     +note(tick(4))+".Lgk3944_1037:")
once(".Lgk3944_1039:\n\tmov r1, r11",
     ".Lgk3944_1039:\n"+note(tick(8)+
       "\tstr r3, [r0, #12]\n\tstr r2, [r0, #16]\n\tstr r5, [r0, #20]\n\tstr r6, [r0, #24]\n\tstr r9, [r0, #28]\n\tstr r10, [r0, #32]\n\tstr r11, [r0, #36]\n")
     +"\tmov r1, r11")
once(".Lgk3944_1055:\n.Lgk3944_1056:",
     ".Lgk3944_1055:\n"+note(tick(40))+".Lgk3944_1056:")
s+="\n.bss\n.align 2\n.global gk_qa_continue_vis_condition\n.type gk_qa_continue_vis_condition, %object\ngk_qa_continue_vis_condition:\n.space 44\n.size gk_qa_continue_vis_condition, 44\n"
with out.open('x') as f:
    f.write(s)
