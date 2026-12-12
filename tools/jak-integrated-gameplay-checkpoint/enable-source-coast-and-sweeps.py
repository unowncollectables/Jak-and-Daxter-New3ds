#!/usr/bin/env python3
"""Apply the verified sweep services and authored coast template to v97."""
from argparse import ArgumentParser
from pathlib import Path
from shutil import copyfile

def one(s,a,b):
    if s.count(a)!=1:raise ValueError(f"source anchor not found: {a[:60]}")
    return s.replace(a,b,1)

def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument("sources",type=Path)
    p.add_argument("private_coast_header",type=Path)
    a=p.parse_args();s=a.sources.resolve()
    here=Path(__file__).resolve().parent
    if "source_install_coast" not in a.private_coast_header.read_text():
        p.error("the authored coast header must be generated privately")
    f=s/"main.c"; text=f.read_text()
    n="extern bool gk_install_native_particle_frustum(void);"
    text=one(text,n,n+"\nextern bool gk_install_native_moving_sphere(void);\nextern bool gk_install_native_primitive_sweep(void);")
    n="static int source_boundary_installed;"
    text=one(text,n,'''static uint32_t source_boundary_named(const char *name)
{
    return !strcmp(name,"#f")?GK_SYMTAB_OFF:source_boundary_cell(name);
}
#include "private-coast-authored.inc"
'''+n)
    n="    const bool rope=gk_bind_rope_foreground_cache();"
    text=one(text,n,'''    if(gk_install_native_moving_sphere())
        logLine("SOURCE native swept triangle service restored\\n");
    if(gk_install_native_primitive_sweep())
        logLine("SOURCE native primitive sweep installed\\n");
'''+n)
    l=text.index("    static const JAKBoundaryPoint line[]")
    r=text.index("    logLine(source_boundary_installed?",l)
    text=text[:l]+"    source_boundary_installed=source_install_coast();\n"+text[r:]
    copies={"moving-sphere.c":"moving-sphere.c",
            "gk-native-moving-sphere.c":"gk-native-moving-sphere.c",
            "gk-native-moving-sphere.s":"gk-native-moving-sphere-arm.s",
            "gk-native-primitive-sweep.c":"gk-native-primitive-sweep.c",
            "gk-native-primitive-sweep-arm.s":"gk-native-primitive-sweep-arm.s"}
    for name in list(copies.values())+["private-coast-authored.inc"]:
        if (s/name).exists():p.error(f"exists: {name}")
    for x,y in copies.items():copyfile(here/x,s/y)
    copyfile(a.private_coast_header,s/"private-coast-authored.inc")
    f.write_text(text)
if __name__=="__main__":main()
