#!/usr/bin/env python3
"""Expose a demanded adjacent logo part hidden behind an old locked part."""
import argparse
from pathlib import Path


BODY=r'''
/* The real early-START trace exposed all three stock records: rendered
 * part, previous locked part, then the newly demanded part. Preserve
 * the active slot and move only the demanded request ahead of stale data. */
static bool source_logo_expose_demanded_part(uint32_t ctl,uint32_t nm)
{
    const uint32_t r0=ctl+12u,r1=ctl+60u,r2=ctl+108u;
    const uint32_t record=gk_type_offset("spool-anim");
    const uint32_t bc=gk_type_offset("external-art-control");
    const uint32_t bt=gk_type_offset("external-art-buffer");
    const int act=gk_sym_index("active"),locked=gk_sym_index("locked");
    if(!record||!bc||!bt||act<0||locked<0||source_actor_word(ctl-4u)!=bc)return false;
    const uint32_t current=source_actor_word(r0+24u);
    if(current<1u||current>=14u||source_actor_word(r1+24u)!=current-1u||
       source_actor_word(r2+24u)!=current+1u)return false;
    const uint32_t slot=source_actor_word(ctl+156u),pid=source_actor_word(ctl+160u);
    if(gk_source_money_process_handle(slot,pid)==GK_SYMTAB_OFF)return false;
    for(unsigned i=0;i<3u;++i){
        const uint32_t r=ctl+12u+48u*i;
        if(source_actor_word(r)!=record||source_actor_word(r+16u)!=nm||
           source_actor_word(r+28u)!=0xc1a00000u||
           source_actor_word(r+32u)!=slot||source_actor_word(r+36u)!=pid)return false;
    }
    uint32_t active_buffer=0,stale_buffer=0;
    for(unsigned i=0;i<2u;++i){
        const uint32_t b=source_actor_word(ctl+4u*i);
        if(!source_actor_span(b,104u)||source_actor_word(b-4u)!=bt||
           source_actor_word(b+44u)!=nm||source_actor_word(b+64u)!=nm||
           source_actor_word(b+52u)!=slot||source_actor_word(b+56u)!=pid||
           source_actor_word(b+76u)!=slot||source_actor_word(b+80u)!=pid)continue;
        const uint32_t part=source_actor_word(b+68u),state=source_actor_word(b+8u);
        if(part!=source_actor_word(b+48u)||!source_actor_span(source_actor_word(b+96u),32))continue;
        if(part==current&&state==sym_cell_off(act)&&
           source_actor_word(b+12u)==GK_SYMTAB_OFF)active_buffer=b;
        if(part==current-1u&&state==sym_cell_off(locked)&&
           source_actor_word(b+12u)==GK_SYMTAB_OFF+8u)stale_buffer=b;
    }
    if(!active_buffer||!stale_buffer||source_actor_word(active_buffer+4u)!=stale_buffer||
       source_actor_word(stale_buffer+4u)!=active_buffer)return false;
    uint8_t old[48];
    memcpy(old,gk_ee_base+r1,sizeof old);
    memcpy(gk_ee_base+r1,gk_ee_base+r2,sizeof old);
    memcpy(gk_ee_base+r2,old,sizeof old);
    gk_logf("SOURCE original logo demand exposed: active=%lu stale=%lu needed=%lu",
            (unsigned long)current,(unsigned long)(current-1u),(unsigned long)(current+1u));
    return true;
}

'''


def patch(source):
    marker="void gk_source_logo_playback_queue(uint32_t ctl)\n{"
    after="    const uint32_t rec0=ctl+12u, rec1=ctl+60u;"
    if source.count(marker)!=1 or source.count(after)!=1 or "source_logo_expose_demanded_part" in source:
        raise ValueError("expected the existing single validated original logo queue hook")
    return source.replace(marker,BODY+marker,1).replace(after,
        "    if(source_logo_expose_demanded_part(ctl,nm))return;\n"+after,1)


def main():
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("original_gklite_c",type=Path)
    p.add_argument("new_gklite_c",type=Path)
    a=p.parse_args()
    new=patch(a.original_gklite_c.read_text())
    with a.new_gklite_c.open("x",newline="\n") as f:f.write(new)


if __name__=="__main__":
    main()
