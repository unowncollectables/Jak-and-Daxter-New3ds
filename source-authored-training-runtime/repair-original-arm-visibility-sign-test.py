#!/usr/bin/env python3
"""Preserve the PS2 visibility byte's sign-bit test when lowering to ARM32."""
from pathlib import Path
import argparse
from itertools import product

p=argparse.ArgumentParser(description=__doc__)
p.add_argument("input",type=Path)
p.add_argument("output",type=Path)
a=p.parse_args()
s=a.input.read_text()
method="gkfn__x28method_x20is_object_visible_q_x20level_x29:"
end=".size gkfn__x28method_x20is_object_visible_q_x20level_x29,"
assert s.count(method)==1 and s.count(end)==1
i=s.index(method)
j=s.index(end,i)
region=s[i:j]
old=".Lgk1667_35:\n\tldr r2, =0x38"
new=".Lgk1667_35:\n\tldr r2, =0x18"
assert region.count(old)==1 and region.count("ldrsb r3, [r10, r2]")==1
assert region.count("lsl r3, r3, r1")==1 and region.count("bge .Lgk1667_48")==1
# Original MIPS uses bits 56–63 of a 64-bit signed word.
# ARM logical shift by >=32 produces zero. Bits 24–31 of the signed
# 32-bit word select the same source bit, with no new visibility logic.
for byte,slot in product(range(256),range(8)):
    signed=byte if byte<128 else byte-256
    ps2=bool((signed<<(56+slot))&(1<<63))
    arm=bool((signed<<(24+slot))&(1<<31))
    assert ps2==arm==bool(byte&(128>>slot)),(byte,slot)
if a.output.exists():
    raise FileExistsError(a.output)
a.output.write_text(s[:i]+region.replace(old,new,1)+s[j:])
print("All 2,048 original byte/slot outcomes match the corrected ARM sign test.")
