#!/usr/bin/env python3
"""Prepare isolated source overlays for the original live Geyser Orb renderer."""
from pathlib import Path
import sys
def once(s,old,new):
    if s.count(old)!=1:
        raise ValueError("expected one integration anchor: "+repr(old))
    return s.replace(old,new,1)
def stage(source, output):
    files=('main.c','native-original-gameplay.inc')
    old={f:(source/f).read_text() for f in files}
    changes=old.copy()
    s=changes[files[0]]
    s=once(s,'static u32 source_active_training_draw_level;',
              'static u32 source_active_training_draw_level;\nstatic void source_money_draw(const C3D_Mtx *camera);')
    anchor='if(source_active_training_draw_level)source_crates_draw(source_active_training_draw_level,&modelView);'
    s=once(s,anchor,anchor+'\n        if(source_active_training_draw_level)source_money_draw(&modelView);')
    changes[files[0]]=s
    s=changes[files[1]]
    s=once(s,'#include "native-source-training-crates.inc"',
           '#include "native-source-training-crates.inc"\n#include "native-source-training-money.inc"')
    s=once(s,'source_crates_load();','source_crates_load();\n        if(stage==TRAIN)source_money_load();')
    s=once(s,'    sceneRender(cfg_draws,t);','    source_money_level=stage==TRAIN?level:0;\n    sceneRender(cfg_draws,t);\n    source_money_level=0;')
    changes[files[1]]=s
    inc=Path(__file__).resolve().with_name('native-source-training-money.inc')
    if (source/inc.name).exists():
        raise ValueError('orb renderer already present; refusing to guess')
    output.mkdir()
    for f,s in changes.items():
        (output/f).write_text(s)
    (output/inc.name).write_bytes(inc.read_bytes())
if __name__=='__main__':
    if len(sys.argv)!=3:
        raise SystemExit('stage-original-orb-renderer.py EXACT_SOURCE_DIR FRESH_OVERLAY_DIR')
    stage(*(Path(x) for x in sys.argv[1:]))
