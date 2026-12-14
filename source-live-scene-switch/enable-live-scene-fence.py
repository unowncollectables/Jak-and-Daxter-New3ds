#!/usr/bin/env python3
"""Fence the last gameplay draw before swapping its resident render assets."""
from argparse import ArgumentParser
from pathlib import Path

def change_once(s,old,new):
    if s.count(old)!=1:raise ValueError('unrecognized live render source')
    return s.replace(old,new,1)

def apply(w,m):
    if "source_hot_scene_load" in w or "source_hot_scene_load" in m:
        raise ValueError("live render source already patched or mixed")
    m=change_once(m,'static u64 prog_last_tick = 0;',
                  'static bool source_hot_scene_load;\nstatic u64 prog_last_tick = 0;')
    m=change_once(m,'\tJakWitnessLoadProgress(stage, done, total); // Build 69 (Witness 5.2): every load stage rides the witness',
                  '\tJakWitnessLoadProgress(stage, done, total); // Build 69 (Witness 5.2): every load stage rides the witness\n'
                  '\tif(source_hot_scene_load)return; /* Keep the already-presented game frame at seamless borders. */')
    w=change_once(w,'        if(source_world_id)unloadLevel();\n        source_world_id=0;',
                  '''        const bool changing=source_world_id!=0;
        if(changing)
        {
            gk_logf("SOURCE hot scene: drain prior GPU frame");
            C3D_FrameSync();
            gk_logf("SOURCE hot scene: prior GPU frame drained");
            unloadLevel();
        }
        source_world_id=0;''')
    w=change_once(w,'        if(!loadRealData()){unloadLevel();source_world_rejected=(int)stage;return false;}',
                  '''        source_hot_scene_load=changing;
        const bool loaded=loadRealData();
        source_hot_scene_load=false;
        if(!loaded){unloadLevel();source_world_rejected=(int)stage;return false;}''')
    w=change_once(w,'    if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW)){walk_active=false;return false;}',
                  '''    const bool first=source_world_frames==0;
    if(first)gk_logf("SOURCE render stage %lu: try to acquire frame",(unsigned long)stage);
    if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW)){walk_active=false;return false;}
    if(first)gk_logf("SOURCE render stage %lu: acquired frame",(unsigned long)stage);''')
    w=change_once(w,'    sceneRender(cfg_draws,t);','    sceneRender(cfg_draws,t);\n'
                  '    if(first)gk_logf("SOURCE render stage %lu: recorded draws",(unsigned long)stage);')
    return w,m

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    for k in ('world','main','new_world','new_main'):p.add_argument(k,type=Path)
    a=p.parse_args()
    w,m=apply(a.world.read_text(),a.main.read_text())
    with a.new_world.open('x') as f:f.write(w)
    with a.new_main.open('x') as f:f.write(m)
