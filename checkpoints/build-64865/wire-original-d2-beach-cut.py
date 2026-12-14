#!/usr/bin/env python3
"""Add the exact D2 camera's restored static Beach scenery presentation."""
import argparse
from pathlib import Path
import re


def one(text, old, new):
    if text.count(old)!=1:
        raise ValueError(f"expected one scene guard: {old!r}")
    return text.replace(old,new,1)


def wire(source):
    old=r"if\(\(part==3&&artist>=1246u&&artist<1369u\)\|\|\s*\(part==4&&artist>=940u&&artist<1160u\)\)return false;"
    source,n=re.subn(old,
        "const bool d2_beach=part==3u&&artist>=1246u&&artist<1369u;\n"
        "    if(part==4u&&artist>=940u&&artist<1160u)return false;",source)
    if n!=1:raise ValueError("expected the exact original D2/E omission")
    source=one(source,"const int stage=c_closing_shot?11:6+(int)part;",
               "const int stage=d2_beach?6486:c_closing_shot?11:6+(int)part;")
    source=one(source,'const char *file=c_closing_shot?"misty-c-original-village-shore.j3dl":opening_original_stage[part];',
               'const char *file=d2_beach?"d2-original-beach-camera.j3dl":\n'
               '            c_closing_shot?"misty-c-original-village-shore.j3dl":opening_original_stage[part];')
    source=one(source,"opening_bc_cast_ok=source_open_bc_cast_load(part);",
               "/* The Beach shot does not contain the Sandover speaking cast.\n"
               "           The validated stage is static scenery; original live props\n"
               "           still need their separate native presentation. */\n"
               "        if(d2_beach){\n"
               "            num_chars=0;\n"
               "            opening_bc_cast_ok=false;\n"
               "            gk_logf(\"SOURCE D2 original Beach scenery loaded at artist=%u\",artist);\n"
               "        }else opening_bc_cast_ok=source_open_bc_cast_load(part);")
    return one(source,"if(!source_open_bc_cast_pose(part,artist,ticks))return false;",
               "if(!d2_beach&&!source_open_bc_cast_pose(part,artist,ticks))return false;")


def main():
    cli=argparse.ArgumentParser(description=__doc__)
    cli.add_argument("original_camera_inc",type=Path)
    cli.add_argument("new_camera_inc",type=Path)
    a=cli.parse_args()
    result=wire(a.original_camera_inc.read_text())
    with a.new_camera_inc.open("x",newline="\n") as out:
        out.write(result)


if __name__=="__main__":
    main()
