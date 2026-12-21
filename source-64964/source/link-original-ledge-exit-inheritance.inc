/* The original source explicitly assigns target-edge-grab.exit to these
 * two states. The AOT slice registers both before the parent, so restore
 * only that authored callback after the top level has run. */
static int source_link_original_ledge_exit_inheritance(void)
{
    const uint32_t type=gk_type_offset("state");
    const uint32_t parent=gk_sym_value("target-edge-grab");
    const uint32_t jump=gk_sym_value("target-edge-grab-jump");
    const uint32_t off=gk_sym_value("target-edge-grab-off");
    if (!type || !source_actor_span(parent,32u) || !source_actor_span(jump,32u) ||
        !source_actor_span(off,32u) || parent==jump || parent==off || jump==off ||
        source_actor_word(parent-4u)!=type || source_actor_word(jump-4u)!=type ||
        source_actor_word(off-4u)!=type) return 0;

    const uint32_t exit_fn=source_actor_word(parent+8u);
    const uint32_t jump_code=source_actor_word(jump+12u);
    const uint32_t off_code=source_actor_word(off+12u);
    if (!exit_fn || exit_fn==GK_SYMTAB_OFF || exit_fn==GK_SYMTAB_OFF+8u ||
        !source_linked_state_handler(exit_fn) ||
        jump_code==GK_SYMTAB_OFF || !source_linked_state_handler(jump_code) ||
        off_code==GK_SYMTAB_OFF || !source_linked_state_handler(off_code)) return 0;
    if (source_actor_word(jump+8u)!=exit_fn)
        memcpy(gk_ee_base+jump+8u,&exit_fn,sizeof(exit_fn));
    if (source_actor_word(off+8u)!=exit_fn)
        memcpy(gk_ee_base+off+8u,&exit_fn,sizeof(exit_fn));
    return 1;
}
