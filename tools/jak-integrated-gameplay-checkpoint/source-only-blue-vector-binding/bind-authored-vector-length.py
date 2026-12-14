#!/usr/bin/env python3
"""Bind the already authored vector-length intrinsic rather than a live value slot."""
from argparse import ArgumentParser
from pathlib import Path
import re

def bind(source):
    if source.count('\t.set __gk_symoff_vector_length, 16\n')!=1:
        raise ValueError('unexpected original relocation')
    if source.count('\ngkfn_vector_length:\n')!=1:
        raise ValueError('expected exactly one canonical native intrinsic')
    pattern=r'\tldr r12, =__gk_symoff_vector_length\n\tadd r12, r12, r11\n\tldr (r[23]), \[r10, r12\]\n'
    if len(re.findall(pattern,source))!=164 or source.count('\tldr r12, =__gk_symoff_vector_length\n')!=165:
        raise ValueError('unexpected vector-length consumer count')
    # The generator stores a GOAL callable as an ARM address minus EE base.
    # Preserve the receiver register, arithmetic, condition flags and the
    # static initialization. Loading the compiled address keeps the
    # intrinsic independent of the observed corrupted runtime slot.
    def physical(m):
        dest=m.group(1)
        return f'\tldr r12, =gkfn_vector_length\n\tsub {dest}, r12, r10\n\tnop\n'
    out,n=re.subn(pattern,physical,source)
    assert n==164
    assert out.count('\tldr r12, =__gk_symoff_vector_length\n')==1
    assert '\tldr r12, =__gk_symoff_vector_length\n\tadd r12, r12, r11\n\tstr r3, [r10, r12]\n' in out
    return out
if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    p.add_argument('original',type=Path)
    p.add_argument('corrected',type=Path)
    a=p.parse_args()
    with a.corrected.open('x') as f:f.write(bind(a.original.read_text()))
