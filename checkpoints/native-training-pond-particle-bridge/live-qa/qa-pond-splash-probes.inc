/* Internal diagnostic only. Reads native state; does not patch its values. */
#include "pond-splash-auth.h"
static struct { uint32_t tracker, group, pid, control; bool reported; } qa_pond[8];
static unsigned qa_entry_logs, qa_groups, qa_launch_logs;

static uint32_t qa_pond_word(uint32_t p) {
    return (p >= 0x10000u && !(p&3u) && p <= GK_EE_SIZE-4u)
      ? *(const uint32_t *)(gk_ee_base+p) : 0;
}
void gk_qa_pond_create(uint32_t wc, uint32_t strength, uint32_t pos, uint32_t small) {
    if (qa_entry_logs++ >= 20 || pos > GK_EE_SIZE-12u) return;
    gk_logf("QA POND create wc=%08lx flags=%08lx strength=%08lx small=%lu xyz=%08lx/%08lx/%08lx",
        (unsigned long)wc,(unsigned long)qa_pond_word(wc),(unsigned long)strength,
        (unsigned long)small,(unsigned long)qa_pond_word(pos),
        (unsigned long)qa_pond_word(pos+4),(unsigned long)qa_pond_word(pos+8));
}
void gk_qa_pond_group(uint32_t tracker,uint32_t group,uint32_t small,uint32_t pos) {
    if (tracker<0x10000u || tracker>GK_EE_SIZE-176u ||
        qa_pond_word(tracker-4u)!=gk_type_offset("part-tracker")) return;
    const uint32_t pid=qa_pond_word(tracker+36);
    unsigned i=qa_groups++%8;
    qa_pond[i].tracker=tracker; qa_pond[i].group=group; qa_pond[i].pid=pid;
    qa_pond[i].control=0; qa_pond[i].reported=false;
    if(qa_groups<=20) gk_logf("QA POND spawn tracker=%08lx pid=%lu group-id=%u group=%08lx origin-offset=%08lx",
       (unsigned long)tracker,(unsigned long)pid,small?40u:41u,
       (unsigned long)group,(unsigned long)pos);
}
void gk_qa_pond_callback(uint32_t tracker) {
    for(unsigned i=0;i<8;++i) {
        const uint32_t live_pid=qa_pond_word(tracker+36);
        if(qa_pond[i].tracker!=tracker||!live_pid||
           qa_pond_word(tracker-4u)!=gk_type_offset("part-tracker")||
           (qa_pond[i].pid && qa_pond[i].pid!=live_pid)) continue;
        qa_pond[i].pid=live_pid;
        qa_pond[i].control=qa_pond_word(tracker+112);
        if(!qa_pond[i].reported) {
            qa_pond[i].reported=true;
            gk_logf("QA POND callback tracker=%08lx control=%08lx",
                (unsigned long)tracker,(unsigned long)qa_pond[i].control);
        }
    }
}
extern void qa_pond_first_emit(uint32_t,uint32_t,uint32_t,uint32_t,uint32_t,unsigned,uint32_t,uint32_t);
void gk_qa_pond_launch(uint32_t control,uint32_t particle,uint32_t target,uint32_t route,uint32_t system,uint32_t state,uint32_t origin,uint32_t rate) {
    if(control<0x10000u||control==GK_SYMTAB_OFF)return;
    for(unsigned i=0;i<8;++i) {
        if(qa_pond[i].control!=control||qa_pond[i].pid!=qa_pond_word(qa_pond[i].tracker+36))continue;
        bool stub=false;
        for(int j=0;j<GK_GAPFN_COUNT;++j)
            if(!strcmp(gk_gapfn_names[j],"sp-launch-particles-var"))
                stub=(uintptr_t)gk_ee_base+target==(uintptr_t)gk_gapfn_fns[j];

        const GkPondSplashAuth auth={.ee=gk_ee_base,.size=GK_EE_SIZE,
            .tracker=qa_pond[i].tracker,.pid=qa_pond[i].pid,
            .tracker_type=gk_type_offset("part-tracker"),.callback=gk_sym_value("part-water-splash-callback"),
            .control_type=gk_type_offset("sparticle-launch-control"),.group_type=gk_type_offset("sparticle-launch-group"),
            .launcher_type=gk_type_offset("sparticle-launcher"),
            .groups=gk_sym_value("*part-group-id-table*"),.launchers=gk_sym_value("*part-id-table*"),
            .system_2d=gk_sym_value("*sp-particle-system-2d*"),.system_3d=gk_sym_value("*sp-particle-system-3d*")};
        const uint32_t item=qa_pond_word(state);
        if(pond_splash_auth(&auth,system,particle,state,control)&&system==auth.system_3d)
            qa_pond_first_emit(auth.tracker,state,particle,origin,rate,qa_pond_word(item),system,auth.pid);
        if(qa_launch_logs++<20u)gk_logf("QA POND native launch control=%08lx particle=%08lx callee=%08lx route=%lu gap=%u auth=%u launcher-id=%lu",
            (unsigned long)control,(unsigned long)particle,(unsigned long)target,(unsigned long)route,(unsigned)stub,
            (unsigned)pond_splash_auth(&auth,system,particle,state,control),(unsigned long)qa_pond_word(item));
        return;
    }
}

void gk_qa_pond_allocation(uint32_t owner,uint32_t strength,uint32_t pos,uint32_t selector) {
    static unsigned count;
    if(count++>=12u)return;
    const uint32_t t=gk_type_offset("part-tracker"), pool=gk_sym_value("*default-dead-pool*");
    gk_logf("QA POND allocation result=%08lx status=%s part-tracker=%08lx dead-pool=%08lx selector=%lu strength=%08lx origin-offset=%08lx",
        (unsigned long)owner, owner==GK_SYMTAB_OFF ? "refused" : "nonfalse",
        (unsigned long)t,(unsigned long)pool,(unsigned long)selector,(unsigned long)strength,
        (unsigned long)pos);
}
