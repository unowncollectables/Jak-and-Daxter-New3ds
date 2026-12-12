/* The first intro's native B exit owns the birth request. Do not send an
 * event or spawn C here. Repair only C's original entity link to a process
 * that the original pool has already released, then forward the actual call
 * through the original GOAL entry and validator. */
extern void gk_source_opening_native_birth(void);
static uint32_t source_opening_old_birth,source_opening_birth_hook;
static bool source_opening_c_release_window;
static bool source_c_arm_logged,source_c_call_logged;
uint32_t source_opening_birth_no_kill(uint32_t e,uint32_t self,uint32_t symtab)
{
    const uint32_t et=gk_type_offset("entity-actor"), ct=gk_type_offset("sequenceC");
    const uint32_t init=gk_func_value("(method init-from-entity! sequenceC)");
    const uint32_t false_cell=GK_SYMTAB_OFF;
    if(!source_c_call_logged){
        source_c_call_logged=true;
        gk_logf("SOURCE native birth call witness e=%lx self=%lx actual tag=%lx wanted tag=%lx",
                (unsigned long)e,(unsigned long)self,(unsigned long)source_vs_word(e+52),
                (unsigned long)ct);
    }
    const uint32_t l=source_vs_word(e+20), lv=source_vs_word(l+16), p=source_vs_word(l+12);
    const bool exact=source_opening_c_release_window&&et&&ct&&init&&
         source_vs_span(e,56)&&source_vs_word(e-4)==et&&source_vs_word(e+44)==22138&&
         source_vs_word(e+52)==ct&&source_vs_span(ct,64)&&source_vs_word(ct+0x3c)==init&&
         source_vs_span(l,64)&&source_vs_word(l+8)==e&&source_vs_word(l+60)==22138&&
         source_vs_span(lv,48)&&source_vs_word(lv)==source_lv_symbol("misty")&&
         source_vs_word(lv+16)==source_lv_symbol("active");
    const uint32_t base=(uint32_t)(uintptr_t)gk_ee_base;
    const uint32_t fallback=source_opening_old_birth;
    if(!fallback)return false_cell;
    if(!exact)return gk_call1((const void *)(uintptr_t)(base+fallback),gk_ee_base,self,symtab,e);
    const uint32_t old_valid=gk_sym_value("valid?");
    const uint32_t types=gk_type_offset("type"), ft=gk_type_offset("function");
    if(!old_valid||!types||!ft||!source_vs_span(ct,64)||source_vs_word(ct-4)!=types)
        return gk_call1((const void *)(uintptr_t)(base+fallback),gk_ee_base,self,symtab,e);
    const uint32_t before_perm=source_vs_word(l+56);
    gk_logf("SOURCE original C birth input perms=%lx proc=%lx status=%lx pid=%lx entity=%lx state=%lx next=%lx",
            (unsigned long)before_perm,(unsigned long)p,(unsigned long)source_vs_word(p+32),
            (unsigned long)source_vs_word(p+36),(unsigned long)source_vs_word(p+48),
            (unsigned long)source_vs_word(p+52),(unsigned long)source_vs_word(p+72));
    /* entity-birth-no-kill itself sets bit 3 on entry, so a released
       reference can be seen with bit 3 clear or already set. Do not
       clear a permanent-dead/alive link or any other status flags. */
    if((before_perm&~8u)==0&&source_vs_span(p,76)&&
       source_vs_word(p+32)==source_lv_symbol("dead")&&!source_vs_word(p+36)&&
       source_vs_word(p+48)==false_cell&&source_vs_word(p+52)==false_cell&&
       source_vs_word(p+72)==false_cell)
    {
        memcpy(gk_ee_base+l+12,&false_cell,4);
        gk_logf("SOURCE original C birth discarded released pool link aid=22138 process=%lx",(unsigned long)p);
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
    gk_logf("SOURCE original C birth returned process=%lx",(unsigned long)result);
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
    if(!grace)return;
    --grace;
    const uint32_t gi=gk_sym_value("*game-info*"),cp=source_vs_word(gi+104);
    const uint32_t caption=source_vs_word(cp),tag=gk_type_offset("continue-point"),str=gk_type_offset("string");
    if(!tag||!str||source_vs_word(gi)!=source_lv_symbol("play")||
       !source_vs_span(cp,12)||source_vs_word(cp-4)!=tag||
       !(source_vs_word(cp+8)&0x10u)||!source_vs_span(caption,16)||
       source_vs_word(caption-4)!=str||source_vs_word(caption)!=11u||
       memcmp(gk_ee_base+caption+4,"intro-start",12))return;
    const uint32_t old=gk_sym_value("entity-birth-no-kill"),compiled=gk_func_value("entity-birth-no-kill");
    if(!source_c_arm_logged){
        source_c_arm_logged=true;
        gk_logf("SOURCE native C release window stock birth binding active=%lx compiled=%lx",
                (unsigned long)old,(unsigned long)compiled);
    }
    if(!old||old!=compiled)return;
    source_opening_c_release_window=true;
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
