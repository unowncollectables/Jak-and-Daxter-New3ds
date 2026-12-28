/* The native C3D renderer replaces PS2 draw-bones. The stock warp-out
 * actor starts an authored draw timer and the gate waits for its death-end
 * event. Service the original timer on each submitted world frame without
 * changing its duration, player state, or the warp destination. */
enum { SOURCE_WARP_DRAW_HIDDEN=2u }; /* Original draw-status bit index 1. */
static bool source_original_warp_draw(uint32_t actor,uint32_t *out)
{
    static uint32_t target_t,draw_t,warp_out;
    if(!target_t)target_t=gk_type_offset("target");
    if(!draw_t)draw_t=gk_type_offset("draw-control");
    if(!warp_out)warp_out=gk_sym_value("target-warp-out");
    if(!target_t||!draw_t||!warp_out||!source_vs_span(actor,124)||
       source_vs_word(actor-4)!=target_t||source_vs_word(actor+52)!=warp_out)
        return false;
    const uint32_t draw=source_vs_word(actor+116);
    if(!source_vs_span(draw,88)||source_vs_word(draw-4)!=draw_t||
       source_vs_word(draw+84)!=actor)return false;
    *out=draw;
    return true;
}
static void source_original_warp_draw_tick(uint32_t actor)
{
    uint32_t draw=0;
    if(!source_original_warp_draw(actor,&draw))return;
    const uint32_t w=source_vs_word(draw+72);
    const uint8_t remaining=(uint8_t)w, authored=(uint8_t)(w>>8);
    /* Only the timer initialized by the retained original warp effect. */
    if(!remaining||remaining>authored||source_vs_word(draw+76)!=0x29u||
       (source_vs_word(draw)&SOURCE_WARP_DRAW_HIDDEN))return;
#if JAK_MERC
    /* The game's own draw-bones counts this timer down when the merc step
     * runs it, and sends death-end itself. Counting here as well ended the
     * warp in half its time. Only count for a frame it didn't. */
    static uint32_t seen_draw;
    static uint8_t seen_remaining;
    const bool counted=seen_draw!=draw||remaining!=seen_remaining;
    seen_draw=draw;
    seen_remaining=remaining;
    if(counted){
        if(remaining==authored)
            gk_logf("SOURCE warp draw timer=%u, counted down by the game's own draw",(unsigned)authored);
        return;
    }
#endif
    static uint32_t pause_pc,send_pc,end_symbol;
    /* These are live GOAL identities. The manifest has both the original
       definition and a later process-safe redefinition of event dispatch. */
    if(!pause_pc)pause_pc=gk_sym_value("paused?");
    if(!send_pc)send_pc=gk_sym_value("send-event-function");
    if(!end_symbol)end_symbol=source_lv_symbol("death-end");
    if(!pause_pc||!send_pc||pause_pc==GK_SYMTAB_OFF||send_pc==GK_SYMTAB_OFF||!end_symbol||
       gk_call1(gk_ee_base+pause_pc,gk_ee_base,0,GK_SYMTAB_OFF,0)!=GK_SYMTAB_OFF)
        return;
    const uint8_t next=(uint8_t)(remaining-1u);
    if(next<=1u){
        const uint32_t msg=gk_kmalloc_common(72u);
        if(!source_vs_span(msg,72))return;
        const uint32_t data[18]={actor,GK_SYMTAB_OFF,1u,end_symbol,draw};
        memcpy(gk_ee_base+msg,data,sizeof(data));
        gk_ee_base[draw+72]=next;
        const uint32_t response=gk_call2(gk_ee_base+send_pc,gk_ee_base,0,GK_SYMTAB_OFF,actor,msg);
        gk_kfree_common(msg);
        gk_logf("SOURCE native warp draw completed original timer=%u terminal=%u draw-status=%x event-result=%lx",
                (unsigned)authored,(unsigned)next,(unsigned)(source_vs_word(draw)&255u),(unsigned long)response);
    }else{
        gk_ee_base[draw+72]=next;
#if JAK_MERC
        seen_remaining=next;
#endif
        if(remaining==authored)
            gk_logf("SOURCE native warp draw started original timer=%u",(unsigned)authored);
    }
}

