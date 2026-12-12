#!/usr/bin/env python3
"""Restore the retail B-to-C handoff on the updated native 3DS source."""
from argparse import ArgumentParser
from pathlib import Path

def once(s,anchor,replacement):
    if s.count(anchor)!=1:
        raise ValueError(f'expected exactly one native source anchor: {anchor}')
    return s.replace(anchor,replacement,1)

def update(main):
    decl='bool gk_source_opening_a_position(uint32_t *out);'
    bc='bool gk_source_opening_bc_position(unsigned *part,uint32_t *out);'
    if bc not in main:
        main=once(main,decl,decl+'\n'+bc)
    a='#include "native-source-opening-target-post.inc"'
    main=once(main,a,a+'\n#include "native-source-opening-c-release.inc"')
    a='            source_native_dispatch_allow_original_opening(kdisp,ee,symtab);'
    return once(main,a,'            source_opening_check_c_release();\n'+a+'\n            source_opening_end_c_release();')

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    p.add_argument('main',type=Path)
    p.add_argument('output',type=Path)
    a=p.parse_args()
    out=update(a.main.read_text())
    with a.output.open('x') as f:f.write(out)
