#!/usr/bin/env python3
"""Connect native PLAYSTR stream requests to the authored VAG dialogue."""
import argparse
from pathlib import Path

def replace(src, old, new):
    if src.count(old) != 1:
        raise ValueError(f"Expected one occurrence of {old!r}")
    return src.replace(old,new,1)

def install(main, dgo):
    m=main.read_text()
    d=dgo.read_text()
    m=replace(m,'#include "native-source-world.inc"','#include "gk-cinema-voice.h"\n#include "native-source-world.inc"')
    m=replace(m,'if(title_presented)source_commit_native_level_event();',
                'gk_cinema_voice_pump();\n        if(title_presented)source_commit_native_level_event();')
    m=replace(m,'\tgfxExit();','\tgk_cinema_voice_exit();\n\tgfxExit();')
    d=replace(d,'#include "gklite_dgo.h"','#include "gklite_dgo.h"\n#include "gk-cinema-voice.h"')
    d=replace(d,' * No audio is produced; this is the stream clock only. */',
                ' * The source VAG service provides the real clock when its audio is available. */')
    d=replace(d,'\t\t\tconst char* nm = (const char*)(gk_ee_base + msg + 16);',
                '\t\t\tchar nm[49]={0};\n\t\t\tmemcpy(nm,gk_ee_base+msg+16,48);')
    d=replace(d,'\t\t\t\tplaystr.frames = 0;',
        '''\t\t\t\tplaystr.frames = 0;
                if(nm[1]&&!memchr(nm,'/',sizeof nm)&&!memchr(nm,'\\\\',sizeof nm))
                {
                    char stem[16], voice_name[24];
                    str_iso_name_from_anim(stem,nm);
                    int k=8;
                    while(k&&stem[k-1]==' ')--k;
                    stem[k]=0;
                    snprintf(voice_name,sizeof voice_name,"%s.VAG",stem);
                    gk_cinema_voice_start(str_open_file(voice_name),stem);
                }''')
    d=replace(d,'\t\t\t\tplaystr.active = 0;',
                '\t\t\t\tplaystr.active = 0;\n                gk_cinema_voice_stop();')
    d=replace(d,'\t\t\tee_wr32(info + 16, (playstr.frames * 1024u) / 60u);',
        '''            uint32_t position;
            if(!gk_cinema_voice_clock(&position))position=(playstr.frames*1024u)/60u;
            ee_wr32(info+16,position);''')
    main.write_text(m)
    dgo.write_text(d)

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('main',type=Path);p.add_argument('dgo',type=Path)
    a=p.parse_args();install(a.main,a.dgo)
