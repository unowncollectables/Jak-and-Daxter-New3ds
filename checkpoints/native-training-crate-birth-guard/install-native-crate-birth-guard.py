#!/usr/bin/env python3
"""Admit linked original Training crate initializers in a compatible private reconstruction."""
from argparse import ArgumentParser
from pathlib import Path

p=ArgumentParser(description=__doc__)
p.add_argument("source",type=Path)
p.add_argument("--check",action="store_true")
a=p.parse_args()
core=a.source/"gklite.c"
asm=a.source/"gkslice.s"
helper="native-training-crate-birth-guard.inc"
words=Path(__file__).with_name(helper).read_text()
dst=a.source/helper
if dst.exists() and dst.read_text()!=words:
    p.error("refusing to overwrite a different crate guard")

def replace_once(s,old,new):
    if s.count(new)==1:return s
    if s.count(old)!=1:p.error("unrecognized runtime anchor "+old.splitlines()[0])
    return s.replace(old,new,1)

text=replace_once(core.read_text(),
    'uint32_t gk_source_sequence_init_is_native(uint32_t type,uint32_t proc)\n{',
    '#include "'+helper+'"\n\nuint32_t gk_source_sequence_init_is_native(uint32_t type,uint32_t proc,uint32_t entity)\n{\n    if(source_training_crate_init_is_native(type,proc,entity))return 1;')
assembly=replace_once(asm.read_text(),'    mov r1, r7\n    bl gk_source_sequence_init_is_native',
    '    mov r1, r7\n    mov r2, r5\n    bl gk_source_sequence_init_is_native')
if not a.check:
    dst.write_text(words)
    core.write_text(text)
    asm.write_text(assembly)
print("compatible original crate birth gate" if a.check else "installed original crate birth gate")
