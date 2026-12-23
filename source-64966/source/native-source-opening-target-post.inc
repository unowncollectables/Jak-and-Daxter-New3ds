/* The live draw replacement presents the original cinematic cast without
 * integrating the ordinary player body a second time below the authored shot.
 * Use the stock no-move cinematic post only for a real running intro and only
 * if the current target is still on an ordinary post path. Leave actor
 * handlers and the transition itself entirely owned by the original game. */
static uint32_t source_open_scoped_target_post(uint32_t *id,uint32_t *old)
{
#if JAK_OPENING_GAME
    /* no authored shot: Jak keeps the post the game gave him */
    (void)id;(void)old;
    return 0;
#endif
    if(!gk_source_intro_owns_level_boundaries())return 0;
    const uint32_t t=gk_sym_value("*target*"),typ=gk_type_offset("target");
    const uint32_t old_post=gk_func_value("target-post");
    const uint32_t old_no_stick=gk_func_value("target-no-stick-post");
    const uint32_t cinema=gk_func_value("target-no-ja-move-post");
    if(!typ||!cinema||!source_vs_span(t,76)||source_vs_word(t-4)!=typ)return 0;
    *id=source_vs_word(t+36);
    *old=source_vs_word(t+60);
    if(!*id||(*old!=old_post&&*old!=old_no_stick&&*old!=GK_SYMTAB_OFF))return 0;
    memcpy(gk_ee_base+t+60,&cinema,4);
    static uint32_t logged_target;
    if(logged_target!=*id){
        logged_target=*id;
        gk_logf("SOURCE original cinematic target post attached to native process id=%lx prior=%lx",
                (unsigned long)*id,(unsigned long)*old);
    }
    return t;
}
static void source_open_restore_target_post(uint32_t t,uint32_t id,uint32_t old)
{
    if(!t||t!=gk_sym_value("*target*")||source_vs_word(t+36)!=id)return;
    const uint32_t cinema=gk_func_value("target-no-ja-move-post");
    if(cinema&&source_vs_word(t+60)==cinema)memcpy(gk_ee_base+t+60,&old,4);
}
