#!/usr/bin/env python3
"""Enable checked native floor probe and original coast VIS identifiers."""
from argparse import ArgumentParser
from pathlib import Path
from shutil import copyfile

def one(s,a,b):
    if s.count(a)!=1:raise ValueError(f"unexpected source anchor: {a[:65]}")
    return s.replace(a,b,1)

def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument("source",type=Path)
    p.add_argument("private_coast_header",type=Path)
    a=p.parse_args()
    d=a.source.resolve()
    package=Path(__file__).resolve().parent
    private=a.private_coast_header.read_text()
    if "source_install_coast" not in private or 'source_boundary_named("bea")' not in private:
        p.error("generate the updated original typed coast/VIS header privately")
    m=d/"main.c"; source=m.read_text()
    anchor="extern bool gk_install_native_primitive_sweep(void);"
    source=one(source,anchor,anchor+"\nextern bool gk_install_native_background_y(void);")
    anchor="    if(gk_install_native_primitive_sweep())"
    source=one(source,anchor,'''    if(gk_install_native_background_y())
        logLine("SOURCE native y-probe installed\\n");
'''+anchor)
    anchor='''static uint32_t source_boundary_named(const char *name)
{
    return !strcmp(name,"#f")?GK_SYMTAB_OFF:source_boundary_cell(name);
}'''
    source=one(source,anchor,'''extern uint32_t gk_dgo_original_coast_vis_symbol(const char *name);
static uint32_t source_boundary_named(const char *name)
{
    if(!strcmp(name,"#f"))return GK_SYMTAB_OFF;
    const uint32_t c=source_boundary_cell(name);
    return c?c:gk_dgo_original_coast_vis_symbol(name);
}''')
    f=d/"gklite_dgo.c";linked=f.read_text()
    anchor='/* Look up a DGO-linked data type, without allocating a new record. */'
    if linked.count(anchor)!=1:
        anchor='/* Resolve an already linked DGO data type without allocating a type. */'
    linked=one(linked,anchor,'''/* Beach's original VIS nickname may exist only as linked game data. */
uint32_t gk_dgo_original_coast_vis_symbol(const char *name)
{
    if(!name||strcmp(name,"bea"))return 0;
    int made=0;
    return sym_cell_intern(name,&made);
}
'''+anchor)
    for n in ("background-y-probe.c","background-y-probe.h","gk-native-background-probe.c"):
        if (d/n).exists():p.error(f"exists: {n}")
    for n in ("background-y-probe.c","background-y-probe.h","gk-native-background-probe.c"):
        copyfile(package/n,d/n)
    (d/"private-coast-authored.inc").write_text(private)
    m.write_text(source);f.write_text(linked)
if __name__=="__main__":main()
