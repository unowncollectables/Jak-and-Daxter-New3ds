/* The original scene scripts request the next actor and send play-anim.
 * Admit only the appropriate compiled original type and initializer under
 * the original intro checkpoint and owner. This hook cannot start a stream,
 * move the player, change a checkpoint, or spawn an actor on its own. */
static void source_native_dispatch_allow_original_opening(const void *kdisp,const void *ee,uint32_t symtab)
{
    static unsigned noted;
    const uint32_t gi=gk_sym_value("*game-info*"),target=gk_sym_value("*target*");
    const uint32_t cp=source_vs_word(gi+104),lv=source_vs_word(target+472);
    const uint32_t caption=source_vs_word(cp);
    const uint32_t level=source_vs_word(lv);
    const unsigned lane=level==source_lv_symbol("village1")?1u:level==source_lv_symbol("misty")?2u:0u;
    const uint32_t kind=lane?gk_type_offset(lane==1u?"sequenceB":"sequenceC"):0;
    const uint32_t init=lane?gk_func_value(lane==1u?"(method init-from-entity! sequenceB)":
                                                   "(method init-from-entity! sequenceC)"):0;
    const uint32_t ct=gk_type_offset("continue-point"),st=gk_type_offset("string");
    const uint32_t type_type=gk_type_offset("type"),ft=gk_type_offset("function");
    const uint32_t original=gk_sym_value("valid?");
    const bool ready=source_vs_word(gi)==source_lv_symbol("play")&&
        source_vs_span(cp,12)&&ct&&source_vs_word(cp-4)==ct&&
        (source_vs_word(cp+8)&0x10u)&&source_vs_span(caption,16)&&st&&
        source_vs_word(caption-4)==st&&source_vs_word(caption)==11u&&
        !memcmp(gk_ee_base+caption+4,"intro-start",12)&&
        source_vs_span(lv,48)&&lane&&
        source_vs_word(lv+16)==source_lv_symbol("active")&&
        source_vs_span(kind,0x40)&&type_type&&source_vs_word(kind-4)==type_type&&
        init&&source_vs_word(kind+0x3c)==init&&original&&ft;
    if(ready)
    {
        gk_bridge_valid_object=kind;gk_bridge_valid_type=type_type;
        gk_bridge_valid_initializer=init;gk_bridge_valid_function=ft;gk_bridge_valid_original=original;
        const uint32_t root=(uint32_t)(uintptr_t)gk_ee_base;
        gk_set_sym_value("valid?",(uint32_t)(uintptr_t)gk_authored_bridge_valid-root);
        if(!(noted&lane)){
            noted|=lane;
            gk_logf("SOURCE original opening %c type and initializer admitted for stock dispatch",lane==1u?'B':'C');
        }
    }
    (void)gk_call1(kdisp,ee,0,symtab,0);
    if(ready){
        gk_set_sym_value("valid?",original);
        gk_bridge_valid_object=gk_bridge_valid_initializer=0;
    }
}
