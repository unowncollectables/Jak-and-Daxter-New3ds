#!/usr/bin/env python3
"""Attach validated original crate models to the cumulative native Geyser draw."""
from pathlib import Path
import sys

main, world, out = map(Path,sys.argv[1:])
out.mkdir(exist_ok=False)
a,b=main.read_text(),world.read_text()
def edit(s,needle,repl):
    if s.count(needle)!=1:
        raise ValueError(f'compile input drift: {needle!r}')
    return s.replace(needle,repl)
a=edit(a,"static void source_money_draw(const C3D_Mtx *camera);",
         "static void source_money_draw(const C3D_Mtx *camera);\n"
         "static void source_crates_draw(uint32_t level,const C3D_Mtx *camera);\n"
         "static uint32_t source_money_level;")
a=edit(a,"\t\tsource_money_draw(&modelView);",
         "\t\tsource_money_draw(&modelView);\n\t\tsource_crates_draw(source_money_level,&modelView);")
b=edit(b,'#include "native-source-training-money.inc"',
         '#include "native-source-training-money.inc"\n#include "native-source-training-crates.inc"')
b=edit(b,"if(stage==TRAIN){source_iris_load();source_money_load();}",
         "if(stage==TRAIN){source_iris_load();source_money_load();source_crates_load();}")
(out/'main.c').write_text(a)
(out/'native-source-world.inc').write_text(b)
