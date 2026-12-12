#!/usr/bin/env python3
"""Wire the proven active-level renderer and approved journal into v94 source."""
from argparse import ArgumentParser
from pathlib import Path
from shutil import copyfile

def one(s,a,b):
    if s.count(a)!=1: raise ValueError(f"unexpected source anchor: {a[:55]}")
    return s.replace(a,b,1)

def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument("sources",type=Path)
    p.add_argument("authored_journal_art",type=Path,help="Generated journal_art.raw; no retail input")
    a=p.parse_args()
    src=a.sources.resolve()
    package=Path(__file__).resolve().parent
    if a.authored_journal_art.stat().st_size!=355970:
        p.error("unexpected authored journal art size")
    names=("native-source-journal.c","native-source-journal-art.s","journal_art_geometry.h","native-source-world.inc")
    for n in names+("journal_art.raw",):
        if (src/n).exists():p.error(f"exists: {n}")
    f=src/"main.c"
    s=f.read_text()
    n="extern bool gk_install_native_particle_frustum(void);"
    s=one(s,n,n+"\nextern bool gk_source_field_journal(void);")
    n="static void liveLoadFont(const void* ee, uint32_t symtab);\nstatic void gameLiveLoop"
    s=one(s,n,'#include "native-source-world.inc"\n'+n)
    x='''		gs_frame* f = gs_last_frame();
		gs_raster_frame(f, img, 0x000000);
		topBlitRgb(img);
		gfxFlushBuffers();
		gfxScreenSwapBuffers(GFX_TOP, false);
		gspWaitForVBlank();'''
    y='''        gs_frame* f = gs_last_frame();
        if((frames&7u)==0)
            (void)gk_source_field_journal();
        if(!source_render_world((float)frames/60.0f))
        {
          gs_raster_frame(f,img,0);
          topBlitRgb(img);
          gfxFlushBuffers();
          gfxScreenSwapBuffers(GFX_TOP,false);
          gspWaitForVBlank();
        }'''
    s=one(s,x,y)
    i=s.index("\tint start_held = 0;",s.index("static void gameLiveLoop"))
    j=s.index("\n\t\tif (title_presented",i)
    s=s[:i]+"\twhile (aptMainLoop())\n\t{\n\t\thidScanInput(); /* START stays game input; normal HOME/exit stays intact. */"+s[j:]
    s=s.replace("LIVE begin (top screen shows the game's frames; HOLD START ~1s exits)","LIVE begin (normal START controls and HOME handling)")
    for n in names:copyfile(package/n,src/n)
    copyfile(a.authored_journal_art,src/"journal_art.raw")
    f.write_text(s)
if __name__=="__main__":main()
