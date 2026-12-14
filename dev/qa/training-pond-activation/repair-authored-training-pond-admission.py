#!/usr/bin/env python3
"""Repair visibility admission for the original Training water actor only."""
from argparse import ArgumentParser
from pathlib import Path
import hashlib
import os
import shutil
import sys

BASE = '21705b6251217f698cbabfae2d9d00ddf3179eec378d9c9f9f088a5c514be557'
ASM_ANCHOR = '''.Lgk2441_715:
.Lgk2441_716:
\tmov r3, r0
.Lgk2441_717:
'''
ASM_NEW = '''.Lgk2441_715:
.Lgk2441_716:
    @ A negative render hint must not strand the original Training water volume.
    cmp r0,r11
    bne .Lsource_training_pond_visibility_done
    ldr r12,[sp,#32]
    add r12,r10,r12
    ldr r2,[r12,#60]
    ldr r12,=20816
    cmp r2,r12
    bne .Lsource_training_pond_visibility_done
    push {r0-r3,r12,lr}
    vpush {d0-d7}
    mov r0,r8
    ldr r1,[sp,#120]
    bl gk_source_training_water_logic_visible
    cmp r0,#0
    vpop {d0-d7}
    pop {r0-r3,r12,lr}
    addne r0,r11,#8
.Lsource_training_pond_visibility_done:
\tmov r3,r0
.Lgk2441_717:
'''
C_ANCHOR = '\nuint32_t gk_source_training_valid_actor('
C_NEW = r'''
#include "gk-training-water-logic-visible.h"
uint32_t gk_source_training_water_logic_visible(uint32_t level, uint32_t link)
{
    /* Only a stock authored Training water link may bypass an invalid
     * render visibility hint. Do not invoke birth here, alter its flags,
     * or write water control/position: keep native birth and water logic. */
    if (!source_actor_span(link,64u)||!source_actor_span(level,284u)||
        source_actor_word(link+60u)!=20816u||source_actor_word(link+16u)!=level)
        return 0;
    const int train=gk_sym_index("training"), active=gk_sym_index("active");
    if(train<0||active<0||source_actor_word(level)!=sym_cell_off(train)||
       source_actor_word(level+16u)!=sym_cell_off(active)||
       source_actor_word(level-4u)!=gk_type_offset("level"))
        return 0;
    const uint32_t ent=source_actor_word(link+8u), target=gk_sym_value("*target*");
    const uint32_t water=gk_type_offset("training-water");
    if(!water||!type_is_a(water,gk_type_offset("water-vol"))||
       !source_actor_span(ent,56u)||!source_actor_span(target,476u)||
       source_actor_word(ent-4u)!=gk_type_offset("entity-actor")||
       source_actor_word(ent+20u)!=link||source_actor_word(ent+44u)!=20816u||
       source_actor_word(ent+52u)!=water||
       source_actor_word(target-4u)!=gk_type_offset("target")||
       source_actor_word(target+472u)!=level)
        return 0;
    const uint32_t root=source_actor_word(target+108u);
    if(!source_actor_span(root,24u))return 0;
    float player[3], origin[3];
    memcpy(player,gk_ee_base+root+12u,sizeof(player));
    memcpy(origin,gk_ee_base+link+32u,sizeof(origin));
    const uint32_t eligible=gk_training_water_logic_near(player,origin);
    if(eligible){
        static bool noted;
        if(!noted){
            noted=true;
            gk_logf("SOURCE original Training lake admitted past render-only visibility");
        }
    }
    return eligible;
}
'''

def edit_asm(source):
    if source.count(ASM_ANCHOR)!=1 or 'gk_source_training_water_logic_visible' in source:
        raise ValueError('Unexpected native actor visibility call site')
    return source.replace(ASM_ANCHOR,ASM_NEW,1)

def edit_c(source):
    if source.count(C_ANCHOR)!=1 or 'gk_source_training_water_logic_visible' in source:
        raise ValueError('Unexpected shared native runtime')
    return source.replace(C_ANCHOR,C_NEW+C_ANCHOR,1)

def setup(base, out):
    with (base/'candidate.3dsx').open('rb') as f:
        if hashlib.file_digest(f,'sha256').hexdigest()!=BASE:
            raise ValueError('Not the exact merged stock Training water candidate')
    target=out/'source'; target.mkdir(parents=True,exist_ok=False)
    for f in (base/'source').iterdir():
        if f.is_file() and f.name!='gklite.c':
            (target/f.name).symlink_to(f.resolve(strict=True))
    (target/'gklite.c').write_text(edit_c((base/'source/gklite.c').read_text()))
    shutil.copy2(Path(__file__).with_name('gk-training-water-logic-visible.h'),target)
    (out/'build').mkdir()
    for f in (base/'build').iterdir():
        if not f.is_file() or f.name in {'gklite.o','gkslice.o'} or f.suffix in {'.lst','.map','.gz','.txt'}:
            continue
        q=out/'build'/f.name
        if f.suffix=='.d':
            q.write_text(f.read_text().replace(str(base),str(out)))
        elif f.suffix in {'.o','.shbin','.h'}:
            os.link(f,q)
    for n in ('Makefile','patch_linear_heap.py','jak-icon.png'):
        if (base/n).is_file():shutil.copy2(base/n,out/n)

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    p.add_argument('--asm',action='store_true')
    p.add_argument('--base',type=Path);p.add_argument('--out',type=Path)
    a=p.parse_args()
    if a.asm:
        sys.stdout.write(edit_asm(sys.stdin.read()))
    elif a.base and a.out:
        setup(a.base,a.out)
    else:p.error('--asm or both --base and --out required')
