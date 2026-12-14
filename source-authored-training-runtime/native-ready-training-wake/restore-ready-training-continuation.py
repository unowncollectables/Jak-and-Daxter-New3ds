#!/usr/bin/env python3
"""Wake the exact suspended original Training continuation after its real VIS completes."""
from pathlib import Path
import sys

asm,c,main,out=map(Path,sys.argv[1:])
out.mkdir(exist_ok=False)
def once(src,old,new):
    if src.count(old)!=1:raise ValueError(old)
    return src.replace(old,new,1)

a=once(asm.read_text(),""".Lgk3944_1035:
	add r12, r10, r3
	blx r12
.Lgk3944_1036:
.Lgk3944_1037:""",""".Lgk3944_1035:
	@ Register a continuation only at the exact original blocking wait.
	push {r0,r1}
	add r0,r10,r6
	ldr r0,[r0,#8]
	ldr r1,=0x404
	cmp r0,r1
	bne .Lsource_tra_continue_suspend
	ldr r0,=gk_native_training_wait
	@ The original suspend call uses r9=cpu-thread. Recover its actual owner.
	add r1,r10,r9
	ldr r1,[r1,#4]
	str r1,[r0]
	str r6,[r0,#4]
	str r5,[r0,#8]
.Lsource_tra_continue_suspend:
	pop {r0,r1}
	add r12, r10, r3
	blx r12
.Lgk3944_1036:
	@ Stock normal dispatch or the ready-I/O notification clears it.
	push {r0,r1}
	ldr r0,=gk_native_training_wait
	ldr r1,[r0]
	cmp r1,r9
	bne .Lsource_tra_continue_resumed
	ldr r1,[r0,#4]
	cmp r1,r6
	moveq r1,#0
	streq r1,[r0]
.Lsource_tra_continue_resumed:
	pop {r0,r1}
.Lgk3944_1037:""")

helper="""/* The original target can yield one frame before the ARM I/O bridge
 * finishes its PVS read. Its normal dispatcher is then not reentering the
 * blocked continuation. Wake only the registered stock waiter after its
 * exact PVS is present. Do not write visibility, camera, checkpoint, or
 * gameplay state. The original code still evaluates its own condition. */
volatile uint32_t gk_native_training_wait[3];

bool gk_resume_native_training_wait(void);
bool gk_resume_native_training_wait(void)
{
    const uint32_t p=gk_native_training_wait[0];
    const uint32_t cp=gk_native_training_wait[1],lv=gk_native_training_wait[2];
    if(!p||!gk_ee_base||gt_depth||!gt_valid_word(p+472u)||
       !gt_valid_word(cp+8u)||!gt_valid_word(lv+436u))return false;
    const uint32_t info=gk_symval("*game-info*"),progress=gk_symval("*progress-process*");
    const uint32_t group=gk_symval("*level*"),train=gk_symoff("training");
    if(!gt_valid_word(info+104u)||!gt_valid_word(group+20u)||
       p!=gk_symval("*target*")||ee32(p-4u)!=gk_type_offset("target")||
       ee32(p+PR_STATUS)!=gk_symoff("suspended")||!ee32(p+PR_PID)||
       ee32(p+472u)!=lv||ee32(p+52u)!=ee32(p+72u)||
       ee32(info)!=gk_symoff("play")||ee32(info+104u)!=cp||
       ee32(cp-4u)!=gk_type_offset("continue-point")||
       ee32(cp+8u)!=0x404u||ee32(cp+4u)!=train||
       (gt_valid_word(progress)&&gt_valid_word(ee32(progress)))||
       ee32(lv-4u)!=gk_type_offset("level")||ee32(lv)!=train||
       ee32(lv+16u)!=gk_symoff("active")||ee32(lv+368u)!=GK_SYMTAB_OFF+8u||
       ee32(lv+392u)!=GK_SYMTAB_OFF||ee32(group+20u)!=GK_SYMTAB_OFF+8u)
        return false;
    const uint32_t self_index=ee32(lv+436u),bsp=ee32(lv+44u);
    if(self_index>=7u||!gt_valid_word(bsp+124u))return false;
    const uint32_t vis=ee32(lv+404u+4u*self_index);
    if(!gt_valid_word(vis+48u)||ee32(vis+8u)!=bsp||
       (ee32(vis+12u)&0x60000000u)!=0x20000000u||!ee32(vis+36u)||
       ee32(vis+40u)!=ee32(lv+388u)||!gt_valid_word(ee32(lv+388u)))
        return false;
    const uint32_t sample=ee32(bsp+124u)&65535u,limit=ee32(vis+16u);
    if(sample>=limit||!gt_valid_word(vis+48u+4u*sample))return false;
    const uint32_t ready=ee32(vis+44u);
    if(ready==0xffffffffu||ready!=ee32(vis+48u+4u*sample))return false;
    const uint32_t thread=ee32(p+PR_MAIN);
    if(!gt_valid_word(thread+TH_PC)||ee32(thread+TH_PROCESS)!=p||
       ee32(p+PR_TOP)!=thread)return false;
    gt_rec *r=gt_find(thread);
    if(!r||!r->live||r->running||r->pp!=p||r->owner_pid!=ee32(p+PR_PID)||
       r->args[0]!=cp||ee32(thread+TH_PC)==gt_bootstrap_val)return false;
    gk_native_training_wait[0]=0u;
    (void)bridge_thread_resume(thread);
    gk_logf("SOURCE original target-continue resumed on authenticated Training VIS leaf=%lu",
            (unsigned long)sample);
    return true;
}

"""
kernel=once(c.read_text(),"/* (thread-suspend): pp holds the thread (see the suspend macro) */",
            helper+"/* (thread-suspend): pp holds the thread (see the suspend macro) */")
m=once(main.read_text(),"static void liveLoadFont(const void* ee, uint32_t symtab);\nstatic void gameLiveLoop",
       "extern bool gk_resume_native_training_wait(void);\nstatic void liveLoadFont(const void* ee, uint32_t symtab);\nstatic void gameLiveLoop")
m=once(m,"        if(title_presented)source_commit_native_level_event();\n        gs_frame* f = gs_last_frame();",
       "        if(title_presented)source_commit_native_level_event();\n"
       "        if(title_presented&&!gk_source_intro_owns_level_boundaries())\n"
       "            (void)gk_resume_native_training_wait();\n        gs_frame* f = gs_last_frame();")
(out/"gkslice.s").write_text(a)
(out/"gklite.c").write_text(kernel)
(out/"main.c").write_text(m)
