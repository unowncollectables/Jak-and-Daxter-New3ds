#!/usr/bin/env python3
"""Bind the immutable vector-length intrinsic in the additive portal appendix."""
from argparse import ArgumentParser
from pathlib import Path

def bind(text):
    if text.count('.set __gk_symoff_vector_length, 16\n') != 1:
        raise ValueError('unexpected original vector-length relocation')
    state = ('\tldr r2, =gk_appendix_fn_anon_function_1\n'
             '\tsub r2, r2, r10\n'
             '.Lgk30_15:\n\tadd r12, r10, r3\n\tstr r2, [r12, #12]\n'
             '.Lgk30_16:\n\tldr r12, =__gk_symoff_target_warp_in\n')
    if text.count(state) != 1:
        raise ValueError('unexpected stock target-warp-in appendix')
    old = ('\tldr r12, =__gk_symoff_vector_length\n'
           '\tadd r12, r12, r11\n'
           '\tldr r3, [r10, r12]\n')
    first=text.index('\ngk_appendix_fn_anon_function_1:\n')
    last=text.index('\t.size gk_appendix_fn_anon_function_1,', first)
    if text.count(old)!=1 or text[first:last].count(old)!=1:
        raise ValueError('expected one immutable length binding in the warp-in code')
    new = ('\tldr r12, =gkfn_vector_length\n'
           '\tsub r3, r12, r10\n'
           '\tnop\n')
    return text.replace(old,new,1)

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    p.add_argument('before',type=Path)
    p.add_argument('after',type=Path)
    a=p.parse_args()
    result=bind(a.before.read_text())
    with a.after.open('x') as f:f.write(result)
