#!/usr/bin/env python3
"""Wire Sandover whole-draw culling without changing other render paths."""
import argparse
from pathlib import Path


def one(text, old, new):
    if text.count(old)!=1:
        raise ValueError(f"expected one original renderer anchor: {old!r}")
    return text.replace(old,new,1)


def wire(source):
    marker="static bool loadRealData(void)\n{"
    start=source.index(marker)
    end=source.index("\n}\n",start)+2
    load=source[start:end]
    load=one(load,marker,
             "static void source_sandover_draw_prepare(void);\n"
             "static void source_sandover_draw_reset(void);\n"+marker+
             "\n    source_sandover_draw_reset();")
    load=one(load,"\treal_mode = true;\n\treturn true;",
             "\treal_mode = true;\n    source_sandover_draw_prepare();\n\treturn true;")
    source=source[:start]+load+source[end:]
    source=one(source,'#include "conservative-static-frustum.h"',
               '#include "conservative-static-frustum.h"\n#include "native-sandover-draw-cull.inc"')
    source=one(source,"        if(source_open_bc_cull){\n            C3D_Mtx clip;",
               "        if(source_open_bc_cull||source_sandover_ready){\n            C3D_Mtx clip;")
    marker="\t\t\t\t\t\tsourceBindTrainingMaterialTexture(ch->draws[d].tex_id,ch->draws[d].flags,authored_training_material);"
    source=one(source,marker,
               "                        if(source_sandover_ready&&\n"
               "                           !source_sandover_draw_visible(c,d,ch,&source_frustum))continue;\n"+marker)
    marker="\t\tcmdbufGuard(); // Build 25: the cast draws behind the same guard"
    source=one(source,marker,"        source_sandover_draw_report();\n"+marker)
    marker="static void unloadLevel(void)\n{"
    return one(source,marker,marker+"\n    source_sandover_draw_reset();")


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("original_main_c",type=Path)
    p.add_argument("new_main_c",type=Path)
    a=p.parse_args()
    result=wire(a.original_main_c.read_text())
    with a.new_main_c.open("x",newline="\n") as f:
        f.write(result)


if __name__=="__main__":
    main()
