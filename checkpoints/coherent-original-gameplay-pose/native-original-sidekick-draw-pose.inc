/* Daxter copies/remaps Jak's native animation channels. The decoded
 * fourth scale component controls parent-scale compensation, which is
 * not present in the legacy ten-float converted tracks. Without it,
 * stretch frames multiply shoulder and elbow scaling along the arm.
 * Decode the real current sidekick channels into a display-only copy.
 * No code here changes the rider process, original pose, or collision. */
bool gk_original_sidekick_draw_pose(uint32_t who,uint32_t hero,unsigned count,
                                     const int *rig_parent,float (*out)[4][4])
{
    if(active||!generate||count!=50u||!rig_parent||!out||
       !type(who,124u,gk_type_offset("sidekick"))||
       !type(hero,208u,kind[0]))return false;
    const uint32_t handle=rd(hero+204u);
    if(!span(handle,4u)||rd(handle)!=who)return false;
    const uint32_t sk=rd(who+120u),nodes=rd(who+112u),draw=rd(who+116u);
    if(!type(sk,64u,skel_kind)||!type(nodes,12u+32u*count,nodes_kind)||
       rd(nodes)!=count||!type(draw,16u,draw_kind)||(rd(draw)&2u))return false;
    const uint32_t ch=rd(sk+12u),n=rd(sk+20u),fn=rd(sk+24u);
    if(!span(ch,48u)||!n||n>12u||fn!=generate||!type(rd(ch+12u),24u,anim_kind))return false;
    const void *pc=code(fn);
    if(!pc||!span(sample,128u+(count-3u)*48u)||(sample&15u))return false;
    /* Do not decode again if draw was requested during a native joint call. */
    active=true;
    (void)gk_call3(pc,gk_ee_base,who,GK_SYMTAB_OFF,sample,count-1u,who);
    active=false;
    static const float ident[4][4]={{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}};
    static const float unit[4]={1,1,1,0};
    static float scales[50][4];
    /* Root stays local. The renderer already attaches this local body to
       Jak's live shoulder; don't add a second world placement. */
    memcpy(out[0],ident,64u);memcpy(scales[0],unit,16u);
    for(unsigned i=1;i<3u;++i){
        memcpy(out[i],gk_ee_base+sample+(i-1u)*64u,64u);
        if(!dp_mat(out[i]))return false;
        memcpy(scales[i],unit,16u);
    }
    for(unsigned i=3;i<50u;++i){
        const int p=rig_parent[i-1u];
        if(p<0||(unsigned)p>=i)return false;
        float tq[3][4];
        memcpy(tq,gk_ee_base+sample+128u+(i-3u)*48u,48u);
        if(!jak_compose_original_joint(out[i],out[p],scales[p],tq)||!dp_mat(out[i]))return false;
        memcpy(scales[i],tq[2],16u);
    }
    return true;
}
