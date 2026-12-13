#!/usr/bin/env python3
"""Validate a game entity's native process ownership before calling deactivate."""
import argparse
from pathlib import Path

NAME='gkfn__x28method_x20kill_bang_x20entity_actor_x29'
OLD='''\tcmp r0, r3
\tbeq .Lgk2431_15
.Lgk2431_7:
\tadd r12, r10, r0
\tldr r3, [r12, #-4]
'''
PATCH='''\tcmp r0, r3
\tbeq .Lgk2431_15
.Lgk2431_7:
\t@ Only a live process that still owns this exact entity can be retired.
\t@ The stock entity-deactivate-handler unlinks a stale reference, with
\t@ the original pointer in r0, without dispatching on the dead slot.
\ttst r0, #3
\tbne .Lgk2431_15
\tcmp r0, #0x10000
\tblo .Lgk2431_15
\tmov r3, #0x04000000
\tsub r3, r3, #64
\tcmp r0, r3
\tbhs .Lgk2431_15
\tadd r12, r10, r0
\tldr r3, [r12, #36]
\tcmp r3, #0
\tbeq .Lgk2431_15
\tldr r3, [r12, #48]
\tcmp r3, r4
\tbne .Lgk2431_15
\tldr r3, [r12, #-4]
'''
def apply(src):
    a=src.index('\n'+NAME+':\n')
    b=src.index('\n\t.size '+NAME+',',a)
    sub=src[a:b]
    if sub.count(OLD)!=1 or sub.count('=__gk_symoff_entity_deactivate_handler')!=1:
        raise ValueError('refusing fix outside the exact native entity kill path')
    return src[:a]+sub.replace(OLD,PATCH,1)+src[b:]

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('generated_arm',type=Path)
    a=p.parse_args()
    a.generated_arm.write_text(apply(a.generated_arm.read_text()))
    print('Guarded original entity deactivation; correctly owned live actors retain the original kill methods.')
