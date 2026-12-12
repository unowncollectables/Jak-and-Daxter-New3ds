#!/usr/bin/env python3
"""Install the combined source's gated original Misty cinematic presentation."""
from argparse import ArgumentParser
from pathlib import Path

def once(s,old,new):
    if s.count(old)!=1:raise ValueError(f'unexpected source anchor {old.splitlines()[0]}')
    return s.replace(old,new,1)

def update(main,rpc):
    main=once(main,'#include "native-source-opening-camera.inc"',
              '#include "native-source-opening-camera.inc"\n#include "native-source-opening-bc-camera.inc"')
    main=once(main,'if(!source_render_opening_a((float)frames/60.0f)&&!source_render_world((float)frames/60.0f))',
              'if(!source_render_opening_a((float)frames/60.0f)&&\n'
              '           !source_render_opening_bc((float)frames/60.0f)&&!source_render_world((float)frames/60.0f))')
    a='\t\tbool use_cull = cfg_cull_active && frustum_valid;'
    main=once(main,a,a+'''
        C3D_Mtx source_clip;
        if(source_open_bc_cull)Mtx_Multiply(&source_clip,&projection,&modelView);''')
    a='''                if(source_training_cull&&frustum_valid&&box->ready&&
                   !cellVisible(box->lo,box->hi))continue;'''
    main=once(main,a,a+'''
                if(source_open_bc_cull&&box->ready&&
                   !source_original_cell_visible(box,&source_clip))continue;''')
    rpc=once(rpc,'static uint32_t source_opening_a_voice;', '''static uint32_t source_opening_a_voice,source_opening_bc_voice;
static unsigned source_opening_bc_voice_part;
bool gk_source_opening_bc_position(unsigned *part,uint32_t *out)
{
    const uint32_t info=gk_sym_value("*sound-iop-info*");
    if(!part||!out||!source_opening_bc_voice||info<0x10000u||
       info+24u>=GK_EE_SIZE||ee_rd32(info+20)!=source_opening_bc_voice)return false;
    const uint32_t p=ee_rd32(info+16);
    if(p>100u*1024u)return false;
    *part=source_opening_bc_voice_part;*out=p;
    return true;
}''')
    a='source_opening_a_voice=!strcmp(nm,"sage-intro-sequence-a")?playstr.id:0;'
    rpc=once(rpc,a,a+'''
                const bool opening_b=!strcmp(nm,"sidekick-human-intro-sequence-b");
                const bool opening_c=!strcmp(nm,"sidekick-human-intro-sequence-c");
                source_opening_bc_voice=(opening_b||opening_c)?playstr.id:0;
                source_opening_bc_voice_part=opening_c?1u:0u;''')
    rpc=once(rpc,'                source_opening_a_voice=0;',
             '                source_opening_a_voice=0;\n                source_opening_bc_voice=0;')
    return main,rpc

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    for n in ('main','rpc','new_main','new_rpc'):p.add_argument(n,type=Path)
    a=p.parse_args()
    m,r=update(a.main.read_text(),a.rpc.read_text())
    with a.new_main.open('x') as out:out.write(m)
    with a.new_rpc.open('x') as out:out.write(r)
