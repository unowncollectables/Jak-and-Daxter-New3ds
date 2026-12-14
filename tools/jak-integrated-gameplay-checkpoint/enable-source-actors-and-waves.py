#!/usr/bin/env python3
"""Apply verified native gameplay hero and wave rendering to the v95 source."""
from argparse import ArgumentParser
from pathlib import Path
from shutil import copyfile

def one(s,a,b):
    if s.count(a)!=1:raise ValueError(f"unexpected anchor: {a[:60]}")
    return s.replace(a,b,1)

def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument("sources",type=Path)
    a=p.parse_args()
    d=a.sources.resolve()
    f=d/"main.c"
    s=f.read_text()
    j=d/"native-source-world.inc"
    if not j.is_file() or "source_white_tex" in s or "source_load_heroes" in j.read_text():
        p.error("expected previous combined source viewport without hero binding")
    q="static C3D_Tex checker_tex;"
    s=one(s,q,q+"\nstatic C3D_Tex source_white_tex;\nstatic bool source_white_ready,source_white_draw;")
    q='''	if (textures_loaded && tex_id >= 0 && (u32)tex_id < tex_count_loaded)
		C3D_TexBind(0, &bundle_tex[tex_id]);
	else
		C3D_TexBind(0, &checker_tex);'''
    b=q.replace("\n\telse","\n    else if(tex_id==-1&&source_white_draw&&source_white_ready)\n        C3D_TexBind(0,&source_white_tex);\n\telse")
    s=one(s,q,b)
    copyfile(Path(__file__).resolve().with_name(j.name),j)
    f.write_text(s)
if __name__=="__main__":main()
