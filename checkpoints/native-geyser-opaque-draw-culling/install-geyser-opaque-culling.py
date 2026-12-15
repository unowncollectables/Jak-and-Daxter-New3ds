#!/usr/bin/env python3
"""Wire the Geyser whole-draw culler into a compatible private runtime."""
from argparse import ArgumentParser
from pathlib import Path

p=ArgumentParser(description=__doc__)
p.add_argument("source",type=Path)
p.add_argument("--check",action="store_true")
a=p.parse_args()
def patched(name,pairs):
    path=a.source/name
    text=path.read_text()
    for old,new in pairs:
        if text.count(new)==1:
            continue
        if text.count(old)!=1:
            p.error(f"{name} has an unknown implementation at {old.splitlines()[0]}")
        text=text.replace(old,new,1)
    return path,text
out=[
patched("main.c",(
('#include "native-source-bc-bounds.inc"','#include "native-source-bc-bounds.inc"\n#include "native-geyser-static-draw-cull.inc"'),
('''        C3D_Mtx source_bc_clip;
        if(source_open_bc_cull)Mtx_Multiply(&source_bc_clip,&projection,&modelView);
        JakStaticFrustum source_frustum;
        if(source_sandover_ready){
            C3D_Mtx clip;
            Mtx_Multiply(&clip,&projection,&modelView);''',
'''        C3D_Mtx source_bc_clip;
        JakStaticFrustum source_frustum={0};
        const bool geyser_cull=source_active_training_draw_level&&source_geyser_draw_active;
        if(source_open_bc_cull||source_sandover_ready||geyser_cull)
            Mtx_Multiply(&source_bc_clip,&projection,&modelView);
        if(source_sandover_ready||geyser_cull){
            const C3D_Mtx clip=source_bc_clip;'''),
('                        if(source_sandover_ready&&!source_sandover_draw_visible(c,d,ch,&source_frustum))continue;',
 '                        if(source_sandover_ready&&!source_sandover_draw_visible(c,d,ch,&source_frustum))continue;\n                        if(geyser_cull&&!source_geyser_draw_visible(c,d,ch,&source_frustum))continue;'),
('static void unloadLevel(void)\n{','static void unloadLevel(void)\n{\n    source_geyser_draw_reset();'),
)),
patched("native-original-gameplay.inc",(
('        gk_logf("SOURCE live Training conservative cull cells=%u",frustum_cells);',
 '        gk_logf("SOURCE live Training conservative cull cells=%u",frustum_cells);\n        (void)source_geyser_draw_prepare();'),
)),
]
header="native-geyser-static-draw-cull.inc"
src=Path(__file__).resolve().with_name(header)
dst=a.source/header
if dst.exists() and dst.read_bytes()!=src.read_bytes():
    p.error(f"refusing to overwrite different {header}")
if not a.check:
    for path,text in out:
        path.write_text(text)
    dst.write_bytes(src.read_bytes())
print("compatible Geyser bounds" if a.check else "installed Geyser opaque culling")
