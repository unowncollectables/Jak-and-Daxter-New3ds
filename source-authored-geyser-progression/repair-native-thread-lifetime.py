#!/usr/bin/env python3
"""Keep original GOAL thread identities aligned with their native ARM contexts."""
from argparse import ArgumentParser
from pathlib import Path

def patch(s):
    def once(a,b):
        nonlocal s
        if s.count(a)!=1:raise ValueError('unexpected source anchor: '+a)
        s=s.replace(a,b,1)
    once('#define PR_STATUS     GKF(36u)  /* process fields */',
         '#define PR_STATUS     GKF(36u)  /* process fields */\n#define PR_PID        GKF(40u)')
    once('\tuint32_t fn, pp, dead_on_return;','\tuint32_t fn, pp, dead_on_return, owner_pid;')
    once('static gt_rec* gt_find(uint32_t thread)\n{','''static bool gt_valid_word(uint32_t offset)
{
    return !(offset&3u)&&offset>=0x10000u&&offset<=GK_EE_SIZE-4u;
}

/* A host stack is disposable only after the real GOAL process died or
   the original kernel reused that process slot for a new nonzero PID. */
static bool gt_stale_record(const gt_rec *r)
{
    if(r->running||!r->live||!r->thread||!r->pp||
       !gt_valid_word(r->thread+TH_PROCESS)||r->thread>=GK_EE_SIZE||
       !gt_valid_word(r->pp+PR_PID)||r->pp>=GK_EE_SIZE)return false;
    const uint32_t actual=ee32(r->thread+TH_PROCESS);
    if(actual!=r->pp)return false;  /* Do not guess about a repurposed pointer. */
    const uint32_t pid=ee32(r->pp+PR_PID);
    return (!pid&&ee32(r->pp+PR_STATUS)==gk_symoff("dead"))||
           (pid&&r->owner_pid&&pid!=r->owner_pid);
}

static void gt_abandon_to_depth(int depth)
{
    if(depth<0||depth>gt_depth)return;
    static unsigned recovers;
    for(int i=gt_depth-1;i>=depth;--i){
        gt_rec *r=gt_stack[i];
        if(r){
            r->running=0;
            r->live=0;
        }
        gt_stack[i]=NULL;
        if(recovers++<12u)gk_logf("GK thread released an unwound host context");
    }
    gt_depth=depth;
}

static gt_rec* gt_find(uint32_t thread)
{''')
    once('''		if (gt_recs[i].thread == thread)
			return &gt_recs[i];''','''        if(gt_recs[i].thread==thread){
            if(gt_stale_record(&gt_recs[i]))gt_recs[i].live=0;
            return &gt_recs[i];
        }''')
    once('''	if (!free_r)
	{
		gk_logf("GK thread TABLE-FULL thread=0x%lx", (unsigned long)thread);''','''    if(!free_r)for(int i=0;i<GT_MAX;++i){
        if(gt_stale_record(&gt_recs[i])){
            free_r=gt_recs+i;
            static unsigned recovers;
            if(recovers++<16u)
                gk_logf("GK thread recovered retired GOAL process pid=%lu thread=%lx",
                        (unsigned long)free_r->owner_pid,(unsigned long)free_r->thread);
            break;
        }
    }
	if (!free_r)
	{
        static unsigned full;
        if(full++<8u||!(full&255u)){
            unsigned running=0,live=0;
            for(int i=0;i<GT_MAX;++i){running+=gt_recs[i].running!=0;live+=gt_recs[i].live!=0;}
            gk_logf("GK thread capacity thread=0x%lx active=%u running=%u depth=%d",
                    (unsigned long)thread,live,running,gt_depth);
        }
		gk_logf("GK thread TABLE-FULL thread=0x%lx", (unsigned long)thread);''')
    once('''	r->live = 1;
	gk_thread_starts++;''','''    r->owner_pid=r->pp<GK_EE_SIZE&&gt_valid_word(r->pp+PR_PID)?ee32(r->pp+PR_PID):0u;
	r->live = 1;
	gk_thread_starts++;''')
    once('''			gc_n = i + 1;
			gc_recs[i].value = value;
			longjmp(gc_recs[i].jb, 1);''','''            gt_abandon_to_depth(gc_recs[i].depth);
			gc_n = i + 1;
			gc_recs[i].value = value;
			longjmp(gc_recs[i].jb, 1);''')
    return s

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    p.add_argument('original',type=Path)
    p.add_argument('output',type=Path)
    a=p.parse_args()
    s=patch(a.original.read_text())
    with a.output.open('x') as f:f.write(s)
