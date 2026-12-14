/* Run the original gameplay tail from the game's real draw-hook slot so
 * the stock display process and GOAL symbol context stay intact. */
extern void gk_source_training_native_draw_hook(void);
static uint32_t source_training_draw_hook_level(void)
{
    if(gk_source_intro_owns_level_boundaries())return 0;
    const uint32_t gi=gk_sym_value("*game-info*"),target=gk_sym_value("*target*");
    const uint32_t target_t=gk_type_offset("target"),level_t=gk_type_offset("level");
    const uint32_t level=source_vs_word(target+472);
    if(!target_t||!level_t||!source_vs_span(target,476)||source_vs_word(target-4)!=target_t||
        source_vs_word(gi)!=source_lv_symbol("play")||!source_vs_span(level,48)||
        source_vs_word(level-4)!=level_t||source_vs_word(level)!=source_lv_symbol("training")||
        source_vs_word(level+16)!=source_lv_symbol("active"))return 0;
    return level;
}
static uint32_t source_training_draw_hook_pointer(void)
{
    return (uint32_t)(uintptr_t)gk_source_training_native_draw_hook-
           (uint32_t)(uintptr_t)gk_ee_base;
}
static uint32_t source_training_begin_native_draw_tail(void)
{
    const uint32_t noop=gk_sym_value("nothing");
    if(!noop||gk_sym_value("*draw-hook*")!=noop||!source_training_draw_hook_level())return 0;
    gk_set_sym_value("*draw-hook*",source_training_draw_hook_pointer());
    return noop;
}
static void source_training_end_native_draw_tail(uint32_t previous)
{
    if(previous&&gk_sym_value("*draw-hook*")==source_training_draw_hook_pointer())
        gk_set_sym_value("*draw-hook*",previous);
}
uint32_t source_training_native_draw_hook(uint32_t pp,uint32_t symtab)
{
    const uint32_t level=source_training_draw_hook_level();
    if(!level||symtab!=GK_SYMTAB_OFF)return GK_SYMTAB_OFF;
    const uint32_t group=gk_sym_value("*level*"), gt=gk_type_offset("level-group");
    const uint32_t t=gk_type_offset("touching-list"),list=gk_sym_value("*touching-list*");
    const uint32_t actors=gk_func_value("(method actors-update level-group)");
    const uint32_t send=gk_func_value("(method send-events-for-touching-shapes touching-list)");
    const uint32_t release=gk_func_value("(method free-all-prim-nodes touching-list)");
    if(!gt||!t||!actors||!send||!release||
       !source_vs_span(group,4)||source_vs_word(group-4)!=gt||
       !source_vs_span(list,8)||source_vs_word(list-4)!=t||
       source_vs_word(gt+76)!=actors||source_vs_word(t+64)!=send||
       source_vs_word(t+72)!=release)return GK_SYMTAB_OFF;
    const unsigned length=source_vs_word(group);
    if(!length||length>3||level<group+0x60u||
       level>=group+0x60u+0xa30u*length||(level-group-0x60u)%0xa30u)return GK_SYMTAB_OFF;
    const uintptr_t ee=(uint32_t)(uintptr_t)gk_ee_base;
    static bool noted;
    if(!noted){
        noted=true;
        gk_logf("SOURCE Training original draw context pp=%lx actors=%lx send=%lx free=%lx",
                (unsigned long)pp,(unsigned long)actors,(unsigned long)send,(unsigned long)release);
    }
    (void)gk_call1((const void *)(uintptr_t)(uint32_t)(ee+send),gk_ee_base,pp,symtab,list);
    (void)gk_call1((const void *)(uintptr_t)(uint32_t)(ee+release),gk_ee_base,pp,symtab,list);
    /* The stock debug switch skips optional compaction, while retaining
     * real actor births, kills, budgets, authored visibility and touch
     * dispatch. Do not let the PS2 relocation pass move ARM pinned
     * process storage; isolate this from the permanent gameplay settings. */
    const uint32_t compact=gk_sym_value("*compact-actors*");
    if(compact&&compact!=GK_SYMTAB_OFF)gk_set_sym_value("*compact-actors*",GK_SYMTAB_OFF);
    (void)gk_call1((const void *)(uintptr_t)(uint32_t)(ee+actors),gk_ee_base,pp,symtab,group);
    if(compact&&compact!=GK_SYMTAB_OFF)gk_set_sym_value("*compact-actors*",compact);
    return GK_SYMTAB_OFF;
}
