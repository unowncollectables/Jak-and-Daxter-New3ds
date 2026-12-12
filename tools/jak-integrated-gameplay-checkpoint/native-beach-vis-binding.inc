static void source_follow_beach_vis_symbol(void)
{
    static uint32_t seen;
    const uint32_t group=gk_sym_value("*level*"), expected=source_boundary_named("beach");
    const uint32_t placeholder=source_boundary_named("bea"), type=gk_type_offset("level");
    if(!source_vs_span(group,4)||!expected||!placeholder||!type)return;
    uint32_t n=source_vs_word(group), nick=0;
    if(!n||n>3)return;
    for(unsigned i=0;i<n;++i)
    {
        uint32_t lv=group+0x60+0xa30*i;
        if(source_vs_span(lv,20)&&source_vs_word(lv-4)==type&&source_vs_word(lv)==expected)
            nick=source_vs_word(lv+8);
    }
    if(nick<GK_SYMTAB_OFF+GK_SYM_SLOT*2||nick>=GK_SYMTAB_END||nick%GK_SYM_SLOT||nick==seen)return;
    uint32_t p=gk_sym_value("*load-boundary-list*"), typ=gk_type_offset("load-boundary");
    if(!typ)return;
    unsigned applied=0;
    for(unsigned i=0;i<64&&source_vs_span(p,44)&&source_vs_word(p-4)==typ;++i)
    {
        for(unsigned j=0;j<2;++j)
        {
            const uint32_t rec=p+20+j*12;
            const uint32_t old=source_vs_word(rec+4);
            if((source_vs_word(rec)&255u)==4&&(old==placeholder||(seen&&old==seen)))
            {
                memcpy(gk_ee_base+rec+4,&nick,4);
                ++applied;
            }
        }
        p=source_vs_word(p+16);
    }
    seen=nick;
    if(applied)gk_logf("SOURCE bound original Beach VIS nickname %lx to %u command(s)",(unsigned long)nick,applied);
}
/* GOAL's original checkpoint update happens after our live border pass.
   If the stock checkpoint changed during live play, run the stock target
   callback rather than selecting or writing a target level ourselves. */
static void source_commit_native_level_event(void)
{
    static uint32_t observed_cp;
    const uint32_t gi=gk_sym_value("*game-info*"), target=gk_sym_value("*target*");
    if(!source_vs_span(gi,108)||!source_vs_span(target,476)||
       source_vs_word(gi)!=source_lv_symbol("play"))
    {observed_cp=0;return;}
    const uint32_t cp=source_vs_word(gi+104);
    if(!source_vs_span(cp,8)||source_vs_word(cp-4)!=gk_type_offset("continue-point"))return;
    const uint32_t was=observed_cp;
    observed_cp=cp;
    if(!was||cp==was)return;
    const uint32_t own=source_vs_word(target+472), dest=source_vs_word(cp+4);
    if(!source_vs_span(own,20)||!dest||dest==source_vs_word(own))return;
    const uint32_t group=gk_sym_value("*level*"), level_type=gk_type_offset("level");
    bool active=false;
    unsigned n=source_vs_word(group);
    if(!source_vs_span(group,4)||n>3)return;
    for(unsigned i=0;i<n;++i)
    {
        uint32_t p=group+0x60u+0xa30u*i;
        if(source_vs_word(p-4)==level_type&&source_vs_word(p)==dest&&
           source_vs_word(p+16)==source_lv_symbol("active")){active=true;break;}
    }
    const uint32_t fn=gk_func_value("level-setup");
    if(active&&fn)
    {
        (void)gk_call1((const void *)(uintptr_t)((uint32_t)(uintptr_t)gk_ee_base+fn),
                       gk_ee_base,target,GK_SYMTAB_OFF,0);
        const uint32_t next=source_vs_word(target+472);
        gk_logf("SOURCE original level-setup after native continue %lx actual %lx",
                (unsigned long)dest,(unsigned long)source_vs_word(next));
    }
}
