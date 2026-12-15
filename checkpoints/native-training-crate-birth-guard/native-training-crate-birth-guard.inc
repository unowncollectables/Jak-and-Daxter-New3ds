/* PS2's valid?(function) expects an EE object, not the linked ARM entry.
 * Match the compiled original for genuine Training crates only. */
static bool source_training_crate_init_is_native(uint32_t type,uint32_t proc,uint32_t e)
{
    const uint32_t crate=gk_type_offset("crate"), entity=gk_type_offset("entity-actor");
    if(!crate||type!=crate||!entity||!source_actor_span(e,56)||
       !source_actor_span(proc,52)||source_actor_word(proc-4u)!=crate||
       source_actor_word(e-4u)!=entity||source_actor_word(e+52u)!=crate)return false;
    if(source_actor_word(crate-4u)!=gk_type_offset("type")||
       !type_is_a(crate,gk_type_offset("process")))return false;
    const uint32_t fn=gk_func_value("(method init-from-entity! crate)");
    if(!fn||source_actor_word(crate+60u)!=fn)return false;
    const uint32_t link=source_actor_word(e+20u),lv=source_actor_word(link+16u);
    const uint32_t aid=source_actor_word(e+44u);
    const int training=gk_sym_index("training"),active=gk_sym_index("active");
    if(!aid||training<0||active<0||!source_actor_span(link,64)||!source_actor_span(lv,24)||
       source_actor_word(link+8u)!=e||source_actor_word(link+60u)!=aid||
       source_actor_word(lv-4u)!=gk_type_offset("level")||
       source_actor_word(lv)!=sym_cell_off(training)||source_actor_word(lv+16u)!=sym_cell_off(active))return false;
    return true;
}

