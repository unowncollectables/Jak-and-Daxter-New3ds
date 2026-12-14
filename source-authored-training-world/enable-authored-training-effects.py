#!/usr/bin/env python3
"""Connect the original Training effect data to the unified live renderer."""
from argparse import ArgumentParser
from pathlib import Path

def replace(src,old,new):
    if src.count(old)!=1:raise ValueError('unexpected current live renderer')
    return src.replace(old,new,1)

def stage(w,m):
    if 'source_training_cloud_tick' in w or 'SOURCE_TRAINING_CLOUD_DRAW' in m:
        raise ValueError('training effects already patched')
    w=replace(w,'#include "native-source-boundary-eye.inc"','#include "native-source-boundary-eye.inc"\n#include "native-source-training-effects.inc"')
    w=replace(w,'        const bool changing=source_world_id!=0;','        source_training_effects_clear();\n        const bool changing=source_world_id!=0;')
    w=replace(w,'        if(stage==BEACH)source_world_bind_waves();','        if(stage==BEACH)source_world_bind_waves();\n        if(stage==TRAIN)source_training_effects_bind();')
    w=replace(w,'    unsigned show=source_hero_state(actor);','    if(stage==TRAIN)source_training_camera_clip(walk_eye,walk_tgt);\n    unsigned show=source_hero_state(actor);')
    w=replace(w,'    source_world_wave_frame();','    source_world_wave_frame();\n    if(stage==TRAIN)source_training_cloud_tick();')
    m=replace(m,'\tu32 key = flags & 0xFF07u; // blend, depth-write, atest on/off + aref',
              '\tconst u32 SOURCE_TRAINING_CLOUD_DRAW=0x40000000u;\n\tu32 key = flags & (0xFF07u|SOURCE_TRAINING_CLOUD_DRAW);')
    m=replace(m,'\tapplied_state = key;\n\tif (flags & 1)',
              '''\tapplied_state = key;
    if(flags&SOURCE_TRAINING_CLOUD_DRAW)
    {
        C3D_AlphaBlend(GPU_BLEND_ADD,GPU_BLEND_ADD,GPU_ONE,GPU_ONE,GPU_ONE,GPU_ONE);
        C3D_DepthTest(true,GPU_GEQUAL,GPU_WRITE_ALL);
        C3D_AlphaTest(false,GPU_ALWAYS,0);
        return;
    }
\tif (flags & 1)''')
    return w,m

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    for name in ('world','main','new_world','new_main'):p.add_argument(name,type=Path)
    a=p.parse_args()
    w,m=stage(a.world.read_text(),a.main.read_text())
    with a.new_world.open('x') as f:f.write(w)
    with a.new_main.open('x') as f:f.write(m)
