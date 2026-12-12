#!/usr/bin/env python3
"""Advance the unified post-v116 Training renderer, with no in-place writes."""
from argparse import ArgumentParser
from pathlib import Path


def once(source, old, new):
    if source.count(old) != 1:
        raise ValueError(f'expected one qualified source anchor: {old.splitlines()[0]}')
    return source.replace(old, new, 1)


def update(main, world):
    main = once(main, '#include "native-source-opening-camera.inc"',
                '#include "native-source-opening-camera.inc"\n#include "native-source-opening-b-admission.inc"')
    main = once(main, '\t\tgk_call1(kdisp, ee, 0, symtab, 0);\n        if (!source_card_installed && title_presented',
                '\t\tif(title_presented)source_native_dispatch_allow_original_opening(kdisp,ee,symtab);\n'
                '\t\telse gk_call1(kdisp, ee, 0, symtab, 0);\n        if (!source_card_installed && title_presented')
    main = once(main, 'static void sceneRender(int draws, float t)',
                '#include "native-source-training-background.inc"\nstatic void sceneRender(int draws, float t)')
    main = once(main, '\t\t\t\tj3d_chunk* ch = &chunks[c];\n\t\t\t\tif (cfg_window_active && !ch->resident)',
                '''\t\t\t\tj3d_chunk* ch = &chunks[c];
                const SourceTrainingSceneBox *box=source_training_boxes+c;
                if(source_training_cull&&frustum_valid&&box->ready&&
                   !cellVisible(box->lo,box->hi))continue;
\t\t\t\tif (cfg_window_active && !ch->resident)''')
    world = once(world, '#include "native-source-training-effects.inc"',
                 '#include "native-source-training-effects.inc"\n#include "native-source-training-ripple.inc"')
    world = once(world, '        source_training_effects_clear();',
                 '        source_training_effects_clear();\n'
                 '        source_training_background_clear();\n'
                 '        source_training_pond_release();')
    world = once(world, '        if(stage==TRAIN)source_training_effects_bind();',
                 '''        if(stage==TRAIN){
            const unsigned cells=source_training_background_bind();
            if(cells)gk_logf("SOURCE authored Geyser static geometry: %u spatial chunks",cells);
            source_training_effects_bind();
            source_training_pond_bind();
        }''')
    world = once(world, '    if(stage==TRAIN)source_training_cloud_tick();',
                 '    if(stage==TRAIN){source_training_cloud_tick();source_training_pond_tick(walk_eye);}')
    world = once(world, '    sceneRender(cfg_draws,t);',
                 '    source_training_cull=stage==TRAIN;\n    sceneRender(cfg_draws,t);\n    source_training_cull=false;')
    return main, world


if __name__ == '__main__':
    p=ArgumentParser(description=__doc__)
    for key in ('main','world','new_main','new_world'):
        p.add_argument(key,type=Path)
    a=p.parse_args()
    main,world=update(a.main.read_text(),a.world.read_text())
    with a.new_main.open('x') as out:out.write(main)
    with a.new_world.open('x') as out:out.write(world)
