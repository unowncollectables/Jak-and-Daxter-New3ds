#!/usr/bin/env python3
"""Use precombined side planes on the existing original-camera cull path."""
from argparse import ArgumentParser
from pathlib import Path
import re


def once(text, pattern, replacement):
    text, n=re.subn(pattern,replacement,text)
    if n!=1:
        raise ValueError(f"unexpected number of renderer anchors ({n}): {pattern}")
    return text


def wire(text):
    if "conservative-static-frustum.h" in text:
        raise ValueError("original camera frustum already wired")
    text=once(text,r'#include "native-source-training-background\.inc"',
              '#include "native-source-training-background.inc"\n'
              '#include "conservative-static-frustum.h"')
    text=once(text,r'C3D_Mtx source_clip;\s*if\(source_open_bc_cull\)Mtx_Multiply\(&source_clip,&projection,&modelView\);',
              '''JakStaticFrustum source_frustum={0};
        if(source_open_bc_cull){
            C3D_Mtx clip;
            Mtx_Multiply(&clip,&projection,&modelView);
            const float x[4]={clip.r[0].x,clip.r[0].y,clip.r[0].z,clip.r[0].w};
            const float y[4]={clip.r[1].x,clip.r[1].y,clip.r[1].z,clip.r[1].w};
            const float w[4]={clip.r[3].x,clip.r[3].y,clip.r[3].z,clip.r[3].w};
            jak_static_frustum_build(&source_frustum,x,y,w);
        }''')
    return once(text,r'source_original_cell_visible\(box,&source_clip\)',
                'jak_static_frustum_visible(&source_frustum,box->lo,box->hi)')


def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument("original_main_c",type=Path)
    p.add_argument("new_main_c",type=Path)
    a=p.parse_args()
    changed=wire(a.original_main_c.read_text())
    with a.new_main_c.open("x",newline="\n") as f:
        f.write(changed)


if __name__=="__main__":
    main()
