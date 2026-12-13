#!/usr/bin/env python3
"""Add the stock-driven Eco dial to the existing cumulative source."""
from argparse import ArgumentParser
from pathlib import Path
from shutil import copyfile

EDIT = (
    ("static bool source_render_world(float t)",
        '#include "native-source-original-eco-hud.inc"\nstatic bool source_render_world(float t)'),
    ("        source_live_eye_stage();",
        "        source_live_eye_stage();\n        source_eco_hud_load();"),
    ("    sceneRender(cfg_draws,t);",
        "    sceneRender(cfg_draws,t);\n    source_eco_hud_draw(actor);"),
)
TARGETS=("gk-eco-meter-state.h","gk-eco-meter-state.c","native-source-original-eco-hud.inc")

def overlay(dest,package):
    p=dest/"native-source-world.inc"
    src=p.read_text()
    if "source_eco_hud_draw(actor)" in src:
        raise ValueError("the original Eco dial is already connected")
    for a,b in EDIT:
        if src.count(a)!=1:
            raise ValueError("unexpected duplicate or missing native render hook: "+a)
        src=src.replace(a,b,1)
    if any((dest/name).exists() for name in TARGETS):
        raise ValueError("destination unexpectedly has some meter source files")
    for name in TARGETS:
        copyfile(package/name,dest/name)
    p.write_text(src)

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    p.add_argument("cumulative_source_directory",type=Path)
    overlay(p.parse_args().cumulative_source_directory,Path(__file__).resolve().parent)
