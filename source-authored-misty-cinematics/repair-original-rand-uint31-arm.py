#!/usr/bin/env python3
"""Replace only the mistranslated native rand-uint31-gen routine."""
from argparse import ArgumentParser
from pathlib import Path
from re import search

ROUTINE='''gkfn_rand_uint31_gen:
	/* R0 is the original EE generator address, R10 the EE base.
	   R5900 mult3, mfhi, signed lo and 31-bit fold, with no stack spilling. */
	ldr r1, [r10, r0]
	ldr r12, =16807
	smull r2, r3, r1, r12
	lsl r3, r3, #1
	orr r3, r3, r2, asr #31
	add r2, r2, r3
	bic r2, r2, #0x80000000
	str r2, [r10, r0]
	mov r0, r2
	bx lr
'''
def patch(text):
    name='gkfn_rand_uint31_gen'
    a=f'{name}:\n'; b=f'\t.size {name}, .-{name}\n'
    if text.count(a)!=1 or text.count(b)!=1:raise ValueError('missing original routine bounds')
    start=text.index(a); end=text.index(b,start)
    old=text[start:end]
    if old==ROUTINE:return text
    required=('push {r0, r1}','umull r0, r1, r0, r1','str r2, [r10, r0]','pop {r8, pc}')
    if any(code not in old for code in required):raise ValueError('refuse patch on different native body')
    if 'pop {r0, r1}' in old:raise ValueError('generated stack is not the known unbalanced body')
    return text[:start]+ROUTINE+text[end:]
if __name__=='__main__':
    a=ArgumentParser(description=__doc__)
    a.add_argument('native',type=Path)
    a.add_argument('output',type=Path)
    q=a.parse_args()
    result=patch(q.native.read_text())
    with q.output.open('x') as f:f.write(result)
