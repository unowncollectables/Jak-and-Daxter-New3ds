#!/usr/bin/env python3
"""Use the level-info symbol, not a later DGO-only alias, for native coast VIS."""
from argparse import ArgumentParser
from pathlib import Path

def main():
    cli=ArgumentParser(description=__doc__)
    cli.add_argument("source",type=Path)
    a=cli.parse_args();root=a.source.resolve()
    m=root/"main.c";s=m.read_text()
    n="gk_dgo_original_coast_vis_symbol"
    if s.count(n)!=2:cli.error("expected v99 coastal symbol binding")
    s=s.replace(n,"gk_find_static_data_symbol")
    k=root/"gklite.c";e=k.read_text()
    q="static const char* gk_sym_name_for_cell(uint32_t cell)"
    if e.count(q)!=1 or "uint32_t gk_find_static_data_symbol" in e:
        cli.error("unexpected static symbol table")
    e=e.replace(q,'''/* Resolve an original symbol already interned by static-data fixups.
   The caller should use it for identity-bearing fields such as level-info. */
uint32_t gk_find_static_data_symbol(const char *name)
{
    if(!name)return 0;
    for(int i=0;i<gk_dyn_sym_count;++i)
        if(!strcmp(gk_dyn_syms[i].name,name))return gk_dyn_syms[i].cell;
    return 0;
}

'''+q,1)
    b=root/"gklite_dgo.c";l=b.read_text()
    i=l.find("/* Beach's original VIS nickname")
    if i<0:i=l.find("/* The original VIS nickname for Beach")
    j=l.find("\n}",l.find("uint32_t "+n,i))
    if i<0 or j<0:cli.error("unexpected DGO alias helper")
    l=l[:i]+l[j+2:].lstrip("\n")
    inc=root/"native-beach-vis-binding.inc"
    if inc.exists():cli.error("coast VIS already resolves loaded nicknames")
    anchor='#include "native-source-world.inc"'
    if s.count(anchor)!=1:cli.error("expected combined viewport source")
    s=s.replace(anchor,anchor+'\n#include "native-beach-vis-binding.inc"',1)
    anchor="        if (source_boundary_installed && title_presented)\n            gk_native_boundaries_tick(gk_sym_value(\"*target*\"));"
    if s.count(anchor)!=1:cli.error("missing original boundary update site")
    s=s.replace(anchor,'''        if (source_boundary_installed && title_presented)
        {
            source_follow_beach_vis_symbol();
            gk_native_boundaries_tick(gk_sym_value("*target*"));
        }''',1)
    anchor="        gs_frame* f = gs_last_frame();\n        if((frames&7u)==0)"
    if s.count(anchor)!=1:cli.error("missing viewport native event site")
    s=s.replace(anchor,"        if(title_presented)source_commit_native_level_event();\n"+anchor,1)
    inc.write_bytes(Path(__file__).resolve().with_name(inc.name).read_bytes())
    m.write_text(s);k.write_text(e);b.write_text(l)
if __name__=="__main__":main()
