#!/usr/bin/env python3
"""Layer native Misty skybox and original visible-cast cues on v126."""
from argparse import ArgumentParser
from pathlib import Path

def once(s,old,new):
    if s.count(old)!=1:raise ValueError('unexpected cinematic source anchor')
    return s.replace(old,new,1)

def layer(main,camera):
    a='#include "native-source-opening-camera.inc"'
    main=once(main,a,a+'\n#include "native-source-opening-misty-sky.inc"')
    a='    C3D_FrameDrawOn(boot_target);'
    camera=once(camera,a,a+'\n    source_draw_misty_original_sky(pose);')
    a='''    source_open_bc_cull=true;
    sceneRender(cfg_draws,t);
    source_open_bc_cull=false;'''
    camera=once(camera,a,'''    /* The original B command reveals both siblings together at frame 385. */
    const bool original_reveal=part==0&&artist<385;
    if(original_reveal){chars[2].loaded=false;chars[3].loaded=false;}
    source_open_bc_cull=true;
    sceneRender(cfg_draws,t);
    source_open_bc_cull=false;
    if(original_reveal){chars[2].loaded=true;chars[3].loaded=true;}''')
    return main,camera

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    for n in ('main','camera','new_main','new_camera'):p.add_argument(n,type=Path)
    a=p.parse_args()
    m,c=layer(a.main.read_text(),a.camera.read_text())
    with a.new_main.open('x') as out:out.write(m)
    with a.new_camera.open('x') as out:out.write(c)
