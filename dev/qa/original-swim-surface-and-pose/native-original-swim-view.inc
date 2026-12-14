/* Draw the live original swimplay skeleton without altering native
 * collision or the game's cspace bones. The AOT publisher skips some
 * specialty callbacks (including weighted bone 7). Retain the authentic
 * interpolated transformqs, and let the draw-only view finish any
 * required bone chains using the same original composition routine. */
static uint32_t swim_view_owner,swim_view_array,swim_view_art;
static unsigned swim_view_count;
static float swim_view_pose[JOINT_MAX][3][4];
static float swim_view_pre[4][4];

static uint32_t world_swim_art(uint32_t who)
{
    if(!type(who,156u,kind[0]))return 0;
    const uint32_t water=rd(who+152u),skel=rd(who+120u);
    if(!span(water,4)||!(rd(water)&0x800u)||!type(skel,64,skel_kind))return 0;
    const uint32_t channel=rd(skel+12u);
    if(!span(channel,48))return 0;
    const uint32_t art=rd(channel+12u);
    if(!type(art,24,anim_kind))return 0;
    const uint32_t str=rd(art+4u);
    if(!span(str,17u)||rd(str)<15u||rd(str)>64u||
       memcmp(gk_ee_base+str+4u,"eichar-swim-",12u))return 0;
    return art;
}

static void retain_original_swim_pose(uint32_t who,uint32_t arr,unsigned count)
{
    if(!type(who,156u,kind[0]))return;
    swim_view_owner=0;
    const uint32_t art=world_swim_art(who);
    if(!art||count<4u||count>JOINT_MAX||!mat(sample+64u))return;
    memcpy(swim_view_pre,gk_ee_base+sample+64u,sizeof swim_view_pre);
    memcpy(swim_view_pose+3,gk_ee_base+sample+128u,(count-3u)*sizeof swim_view_pose[0]);
    swim_view_array=arr;
    swim_view_count=count;
    swim_view_art=art;
    swim_view_owner=who;
}

unsigned gk_original_swim_render_pose(uint32_t who, unsigned count,
                                     float (*out)[4][4], uint8_t *valid)
{
    if(!out||!valid||count<4u||count!=swim_view_count||who!=swim_view_owner||
       rd(who+112u)!=swim_view_array||world_swim_art(who)!=swim_view_art)return 0;
    const uint32_t first=swim_view_array+12u,root=rd(who+108u);
    if(!span(root,60u))return 0;
    static float scales[JOINT_MAX][4];
    static const float unit[4]={1,1,1,0};
    static const float identity[4][4]={{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}};
    memset(valid,0,count);
    float root_tq[3][4];
    memcpy(root_tq,gk_ee_base+root+12u,sizeof root_tq);
    if(!jak_compose_original_joint(out[0],identity,unit,root_tq))return 0;
    memcpy(scales[0],root_tq[2],16);
    valid[0]=1;
    unsigned total=1;
    for(unsigned i=1;i<count;++i){
        const uint32_t node=first+32u*i,bone=rd(node+16u);
        /* Preserve good native outputs only when their callback/branch
         * was published by the original packet. A valid stock joint
         * agrees with the rendered actor's placement and units. */
        if(mat(bone)){
            memcpy(out[i],gk_ee_base+bone,64);
            memcpy(scales[i],gk_ee_base+bone+64,16);
        }
        else if(i==2){
            for(unsigned col=0;col<4u;++col)for(unsigned row=0;row<4u;++row)
                out[i][col][row]=((out[0][0][row]*swim_view_pre[col][0]+out[0][1][row]*swim_view_pre[col][1])+
                                  out[0][2][row]*swim_view_pre[col][2])+out[0][3][row]*swim_view_pre[col][3];
            memcpy(scales[i],unit,sizeof unit);
        }
        else if(i>=3u){
            const uint32_t parent=rd(node);
            if(parent<first||parent>=node||(parent-first)%32u)continue;
            const unsigned pi=(parent-first)/32u;
            if(!valid[pi]||!jak_compose_original_joint(out[i],out[pi],scales[pi],swim_view_pose[i]))continue;
            memcpy(scales[i],swim_view_pose[i][2],16);
        }
        else continue; /* childless alignment bone is not a draw joint */
        valid[i]=1;
        ++total;
    }
    return total;
}
