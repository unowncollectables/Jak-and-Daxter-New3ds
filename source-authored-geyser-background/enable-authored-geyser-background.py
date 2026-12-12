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
    main = once(main, 'static u32 applied_state = 0xFFFFFFFFu;',
                '#define SOURCE_TRAINING_LAKE_DRAW 0x08000000u\n'
                'static u32 applied_state = 0xFFFFFFFFu;\n'
                'static bool source_lake_color_active;')
    main = once(main, 'u32 key = flags & (0xFF07u|SOURCE_TRAINING_CLOUD_DRAW);',
                'u32 key = flags & (0xFF07u|SOURCE_TRAINING_CLOUD_DRAW|SOURCE_TRAINING_LAKE_DRAW);')
    main = once(main, "\tapplied_state = key;\n    if(flags&SOURCE_TRAINING_CLOUD_DRAW)", """\tapplied_state = key;
    const bool lake=(flags&SOURCE_TRAINING_LAKE_DRAW)!=0;
    if(lake!=source_lake_color_active)
    {
        C3D_TexEnv *tint=C3D_GetTexEnv(1);
        C3D_TexEnvInit(tint);
        if(lake)
        {
            /* stock training-water draw color-mult: .01/.45/.50/.75 */
            C3D_TexEnvSrc(tint,C3D_Both,GPU_PREVIOUS,GPU_CONSTANT,0);
            C3D_TexEnvFunc(tint,C3D_Both,GPU_MODULATE);
            C3D_TexEnvColor(tint,0xBF807303u);
        }
        source_lake_color_active=lake;
    }
    if(flags&SOURCE_TRAINING_CLOUD_DRAW)""")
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
    main = once(main, '#define SOURCE_TRAINING_LAKE_DRAW 0x08000000u',
                '#define SOURCE_TRAINING_LAKE_DRAW 0x08000000u\n#define SOURCE_ORIGINAL_RGB_X2 0x04000000u')
    main = once(main, '0xFF07u|SOURCE_TRAINING_CLOUD_DRAW|SOURCE_TRAINING_LAKE_DRAW',
                '0xFF07u|SOURCE_TRAINING_CLOUD_DRAW|SOURCE_TRAINING_LAKE_DRAW|SOURCE_ORIGINAL_RGB_X2')
    main = once(main, 'static bool source_lake_color_active;\n','')
    main = once(main, 'static void sceneInitFlight(void)',
                'static bool source_lake_color_active,source_original_rgb_active;\nstatic void sceneInitFlight(void)')
    main = once(main, '''	C3D_TexEnv* env = C3D_GetTexEnv(0);
	C3D_TexEnvInit(env);
	C3D_TexEnvSrc(env, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
	C3D_TexEnvFunc(env, C3D_Both, GPU_MODULATE);
}''', '''	C3D_TexEnv* env = C3D_GetTexEnv(0);
	C3D_TexEnvInit(env);
	C3D_TexEnvSrc(env, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
	C3D_TexEnvFunc(env, C3D_Both, GPU_MODULATE);
    source_original_rgb_active=false;
    C3D_TexEnvInit(C3D_GetTexEnv(1));
    source_lake_color_active=false;
}''')
    main = once(main, '    const bool lake=(flags&SOURCE_TRAINING_LAKE_DRAW)!=0;',
                """    const bool rgb2=(flags&SOURCE_ORIGINAL_RGB_X2)!=0;
    if(rgb2!=source_original_rgb_active)
    {
        C3D_TexEnvScale(C3D_GetTexEnv(0),C3D_RGB,rgb2?GPU_TEVSCALE_2:GPU_TEVSCALE_1);
        source_original_rgb_active=rgb2;
    }
    const bool lake=(flags&SOURCE_TRAINING_LAKE_DRAW)!=0;""")
    return main, world


if __name__ == '__main__':
    p=ArgumentParser(description=__doc__)
    for key in ('main','world','new_main','new_world'):
        p.add_argument(key,type=Path)
    a=p.parse_args()
    main,world=update(a.main.read_text(),a.world.read_text())
    with a.new_main.open('x') as out:out.write(main)
    with a.new_world.open('x') as out:out.write(world)
