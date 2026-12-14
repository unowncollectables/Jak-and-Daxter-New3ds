#!/usr/bin/env python3
"""Wire one camera selection to both gameplay presentation and stock border sampling."""
from argparse import ArgumentParser
from pathlib import Path

WORLD_START='    const u32 c=gk_sym_value("*math-camera*");\n    float e[3],f[3];'
WORLD_END='    walk_tgt[0]=player[0];walk_tgt[1]=player[1]+1.25f;walk_tgt[2]=player[2];'
REPLACE='''    const u32 c=gk_sym_value("*math-camera*");
    float player[3];
    const GkEyeResult path=source_visible_camera(actor,c,walk_eye,player);
    if(path==GK_EYE_BAD)return false;
    const bool use_native=path==GK_EYE_NATIVE;
    float distance=0.f;
    for(unsigned j=0;j<3;++j){const float d=player[j]-walk_eye[j];distance+=d*d;}
'''
def apply(world,main):
    hook='#include "gk-cinema-voice.h"\n#include "native-source-world.inc"'
    w='            gk_native_boundaries_tick(gk_sym_value("*target*"));'
    decl='static bool source_render_world(float t)'
    if any(s.count(k)!=1 for s,k in ((world,WORLD_START),(world,WORLD_END),(world,decl),(main,hook),(main,w))):
        raise ValueError('unexpected live-world source')
    low,high=world.index(WORLD_START),world.index(WORLD_END)
    if low>=high:raise ValueError('unexpected camera selection order')
    world=world[:low]+REPLACE+world[high:]
    world=world.replace(decl,'#include "native-source-boundary-eye.inc"\n'+decl,1)
    main=main.replace(w,'            source_boundary_rendered_eye_tick();',1)
    return world,main

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    for arg in ('old_world','old_main','new_world','new_main'):
        p.add_argument(arg,type=Path)
    a=p.parse_args()
    w,m=apply(a.old_world.read_text(),a.old_main.read_text())
    with a.new_world.open('x') as f:f.write(w)
    with a.new_main.open('x') as f:f.write(m)
