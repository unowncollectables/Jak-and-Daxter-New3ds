/* The first intro's native B exit owns the birth request. Do not send an
 * event or spawn C here. Repair only C's original entity link to a process
 * that the original pool has already released, then forward the actual call
 * through the original GOAL entry and validator. */
extern void gk_source_opening_native_birth(void);
static uint32_t source_opening_old_birth,source_opening_birth_hook;
static unsigned source_opening_c_release_window;
static unsigned source_birth_arm_logged,source_birth_call_logged;
uint32_t source_opening_birth_no_kill(uint32_t e,uint32_t self,uint32_t symtab)
{
    const bool sage=source_opening_c_release_window==2u;
    const unsigned aid=sage?15730u:22138u;
    const char *const actor=sage?"sage":"sequenceC";
    const char *const level=sage?"village1":"misty";
    const uint32_t et=gk_type_offset("entity-actor"), ct=gk_type_offset(actor);
    const uint32_t init=gk_func_value(sage?"(method init-from-entity! sage)":
                                          "(method init-from-entity! sequenceC)");
    const uint32_t false_cell=GK_SYMTAB_OFF;
    const uint32_t l=source_vs_word(e+20), lv=source_vs_word(l+16), p=source_vs_word(l+12);
    const bool exact=source_opening_c_release_window&&et&&ct&&init&&
         source_vs_span(e,56)&&source_vs_word(e-4)==et&&source_vs_word(e+44)==aid&&
         source_vs_word(e+52)==ct&&source_vs_span(ct,64)&&source_vs_word(ct+0x3c)==init&&
         source_vs_span(l,64)&&source_vs_word(l+8)==e&&source_vs_word(l+60)==aid&&
         source_vs_span(lv,48)&&source_vs_word(lv)==source_lv_symbol(level)&&
         source_vs_word(lv+16)==source_lv_symbol("active");
    if(source_vs_word(e+44)==aid&&!(source_birth_call_logged&source_opening_c_release_window)){
        source_birth_call_logged|=source_opening_c_release_window;
        gk_logf("SOURCE native birth call witness %s e=%lx self=%lx tag=%lx wanted=%lx clean=%u",
                actor,(unsigned long)e,(unsigned long)self,(unsigned long)source_vs_word(e+52),
                (unsigned long)ct,exact);
    }
    const uint32_t base=(uint32_t)(uintptr_t)gk_ee_base;
    const uint32_t fallback=source_opening_old_birth;
    if(!fallback)return false_cell;
    if(!exact)return gk_call1((const void *)(uintptr_t)(base+fallback),gk_ee_base,self,symtab,e);
    const uint32_t old_valid=gk_sym_value("valid?");
    const uint32_t types=gk_type_offset("type"), ft=gk_type_offset("function");
    if(!old_valid||!types||!ft||!source_vs_span(ct,64)||source_vs_word(ct-4)!=types)
        return gk_call1((const void *)(uintptr_t)(base+fallback),gk_ee_base,self,symtab,e);
    const uint32_t before_perm=source_vs_word(l+56);
    gk_logf("SOURCE original %s birth input perms=%lx proc=%lx status=%lx pid=%lx entity=%lx state=%lx next=%lx",
            sage?"Sage":"C",(unsigned long)before_perm,(unsigned long)p,(unsigned long)source_vs_word(p+32),
            (unsigned long)source_vs_word(p+36),(unsigned long)source_vs_word(p+48),
            (unsigned long)source_vs_word(p+52),(unsigned long)source_vs_word(p+72));
    /* entity-birth-no-kill itself sets bit 3 on entry, so a released
       reference can be seen with bit 3 clear or already set. Do not
       clear a permanent-dead/alive link or any other status flags. */
    if((before_perm&~8u)==0&&p!=self&&source_vs_span(p,76)&&
       source_vs_word(p+48)==false_cell&&source_vs_word(p+52)==false_cell)
    {
        const uint32_t status=source_vs_word(p+32),pid=source_vs_word(p+36);
        const uint32_t next=source_vs_word(p+72);
        const bool retired=status==source_lv_symbol("dead")&&!pid&&next==false_cell;
        /* The restored entity allocator can reuse this pool slot for Daxter
         * before B exits. A waiting, detached sidekick with a valid planned
         * state cannot be the original C entity's process. Unlink the stale
         * edge, not Daxter, and let the original request do its normal birth. */
        const uint32_t sidekick=gk_type_offset("sidekick"),state=gk_type_offset("state");
        const bool reused_by_daxter=!sage&&sidekick&&state&&pid&&
            source_vs_word(p-4)==sidekick&&status==source_lv_symbol("waiting-to-run")&&
            source_vs_span(next,32)&&source_vs_word(next-4)==state;
        if(retired||reused_by_daxter)
        {
            memcpy(gk_ee_base+l+12,&false_cell,4);
            gk_logf("SOURCE original %s birth discarded %s pool link aid=%u process=%lx",
                    sage?"Sage":"C",reused_by_daxter?"reused":"released",aid,(unsigned long)p);
        }
    }
    const uint32_t gk[5]={gk_bridge_valid_object,gk_bridge_valid_type,gk_bridge_valid_initializer,
                          gk_bridge_valid_function,gk_bridge_valid_original};
    gk_bridge_valid_object=ct;gk_bridge_valid_type=types;
    gk_bridge_valid_initializer=init;gk_bridge_valid_function=ft;
    gk_bridge_valid_original=gk[4]?gk[4]:old_valid;
    const uint32_t valid=(uint32_t)(uintptr_t)gk_authored_bridge_valid-base;
    gk_set_sym_value("valid?",valid);
    const uint32_t result=gk_call1((const void *)(uintptr_t)(base+fallback),gk_ee_base,self,symtab,e);
    gk_set_sym_value("valid?",old_valid);
    gk_bridge_valid_object=gk[0];gk_bridge_valid_type=gk[1];
    gk_bridge_valid_initializer=gk[2];gk_bridge_valid_function=gk[3];gk_bridge_valid_original=gk[4];
    gk_logf("SOURCE original %s birth returned process=%lx",sage?"Sage":"C",(unsigned long)result);
    return result;
}
static void source_opening_check_c_release(void)
{
    static unsigned grace;
    uint32_t ticks;
    unsigned part;
    if(gk_source_opening_bc_position(&part,&ticks)){
        if(part==0 && (uint64_t)ticks*30u>=1150u*1024u)grace=256;
        else if(part==1)grace=0;
    }else if(gk_source_opening_a_position(&ticks))grace=0;
    const uint32_t gi=gk_sym_value("*game-info*"),cp=source_vs_word(gi+104);
    const uint32_t caption=source_vs_word(cp),tag=gk_type_offset("continue-point"),str=gk_type_offset("string");
    if(!tag||!str||source_vs_word(gi)!=source_lv_symbol("play")||
       !source_vs_span(cp,12)||source_vs_word(cp-4)!=tag||
       !source_vs_span(caption,20)||source_vs_word(caption-4)!=str)return;
    unsigned window=0;
    const uint32_t flags=source_vs_word(cp+8),length=source_vs_word(caption);
    if((flags&0x10u)&&length==11u&&!memcmp(gk_ee_base+caption+4,"intro-start",12)&&grace){
        --grace;window=1u;
    }
    /* The original C exit calls start(village1-intro). The original
       target reset then performs the Sage birth and sends play-anim.
       Use that request, not a replacement event or forced state. */
    if((flags&0x24u)==0x24u&&length==14u&&!memcmp(gk_ee_base+caption+4,"village1-intro",15))
        window=2u;
    if(!window)return;
    const uint32_t old=gk_sym_value("entity-birth-no-kill"),compiled=gk_func_value("entity-birth-no-kill");
    if(!(source_birth_arm_logged&window)){
        source_birth_arm_logged|=window;
        gk_logf("SOURCE native %s release window stock birth binding active=%lx compiled=%lx",
                window==2u?"Sage":"C",
                (unsigned long)old,(unsigned long)compiled);
    }
    if(!old||old!=compiled)return;
    source_opening_c_release_window=window;
    source_opening_old_birth=old;
    source_opening_birth_hook=(uint32_t)(uintptr_t)gk_source_opening_native_birth-(uint32_t)(uintptr_t)gk_ee_base;
    gk_set_sym_value("entity-birth-no-kill",source_opening_birth_hook);
}
static void source_opening_end_c_release(void)
{
    if(!source_opening_c_release_window)return;
    if(gk_sym_value("entity-birth-no-kill")==source_opening_birth_hook)
        gk_set_sym_value("entity-birth-no-kill",source_opening_old_birth);
    source_opening_c_release_window=false;
}
