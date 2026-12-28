/* water-anim inherits the virtual water-vol states before the parent
 * installs its completed startup/idle definitions. The original
 * training-water type overrides neither. Link only that leaf to the
 * validated finished parent states after running its original top level. */
static bool source_link_training_water_parent_states(void)
{
    const uint32_t vol=gk_type_offset("water-vol");
    const uint32_t anim=gk_type_offset("water-anim");
    const uint32_t pond=gk_type_offset("training-water");
    const uint32_t state=gk_type_offset("state");
    if(!vol||!anim||!pond||!state||vol==anim||anim==pond||
       !type_is_a(anim,vol)||!type_is_a(pond,anim))return false;

    const char *const names[]={"water-vol-idle","water-vol-startup"};
    uint32_t complete[2];
    for(unsigned i=0;i<2;++i){
        const unsigned slot=20u+i;
        const uint32_t p=type_obj(vol)->methods[slot];
        const uint32_t t=type_obj(pond)->methods[slot];
        const int id=gk_sym_index(names[i]);
        const uint32_t name=id>=0?sym_cell_off(id):gk_find_static_data_symbol(names[i]);
        if(!name||!source_actor_span(p-4u,36u)||!source_actor_span(t-4u,36u)||
           source_actor_word(p-4u)!=state||source_actor_word(t-4u)!=state||
           source_actor_word(p)!=name||source_actor_word(t)!=name||
           t!=type_obj(anim)->methods[slot]||
           source_actor_word(p+12u)==GK_SYMTAB_OFF)return false;
        for(unsigned k=0;k<6;++k)
            if(!source_linked_state_handler(source_actor_word(p+8u+4u*k)))return false;
        complete[i]=p;
    }
    /* Reject an incomplete idle definition even when the method slot exists. */
    if(source_actor_word(complete[0]+16u)==GK_SYMTAB_OFF||
       source_actor_word(complete[0]+28u)==GK_SYMTAB_OFF)return false;
    type_obj(pond)->methods[20]=complete[0];
    type_obj(pond)->methods[21]=complete[1];
    return true;
}
