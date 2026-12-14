/* A draw-only view of the stock animation's current, blended packet.
 * The native publisher intentionally skips some specialty matrices.
 * Rebuild the visual hierarchy from one real packet, not a mixture
 * of the latest local joints and stale previous-action world matrices.
 * This does not write into native joint, camera or collision memory. */
static struct {
    uint32_t actor,nodes,anim,phase;
    float root[4][4],root_scale[4],head[2][4][4];
    float tq[JOINT_MAX][3][4];
    unsigned count;
} draw_pose;

static bool dp_mat(const float m[4][4])
{
    for(unsigned c=0;c<4;++c)for(unsigned r=0;r<4;++r)
        if(!isfinite(m[c][r]))return false;
    return m[0][3]==0.f&&m[1][3]==0.f&&m[2][3]==0.f&&m[3][3]==1.f;
}
static bool dp_mul(float dst[4][4],const float a[4][4],const float b[4][4])
{
    for(unsigned c=0;c<4;++c)for(unsigned r=0;r<4;++r)
        dst[c][r]=((a[0][r]*b[c][0]+a[1][r]*b[c][1])+a[2][r]*b[c][2])+a[3][r]*b[c][3];
    return dp_mat(dst);
}
static void retain_original_draw_pose(uint32_t who,uint32_t a,unsigned n,uint32_t c)
{
    if(!type(who,124u,kind[0]))return;
    draw_pose.actor=0;
    if(n!=84u||!span(c,48u)||!span(a,12u+32u*n))return;
    const uint32_t r=rd(who+108u), m0=rd(a+28u);
    if(!span(r,60u)||!span(m0,64u)||!span(sample,128u+(n-3u)*48u))return;
    memcpy(draw_pose.root,gk_ee_base+m0,64u);
    if(!dp_mat(draw_pose.root))return;
    memcpy(draw_pose.root_scale,gk_ee_base+r+44u,16u);
    memcpy(draw_pose.head,gk_ee_base+sample,128u);
    if(!dp_mat(draw_pose.head[1]))return;
    memcpy(draw_pose.tq+3,gk_ee_base+sample+128u,(n-3u)*48u);
    draw_pose.anim=rd(c+12u);draw_pose.phase=rd(c+16u);
    draw_pose.nodes=a;draw_pose.count=n;draw_pose.actor=who;
}
bool gk_original_gameplay_draw_pose(uint32_t who,unsigned count,
                                     float (*out)[4][4],uint8_t *valid)
{
    if(!who||who!=draw_pose.actor||count!=draw_pose.count||count!=84u||!out||!valid||
        !type(who,124u,kind[0])||rd(who+112u)!=draw_pose.nodes)return false;
    const uint32_t sk=rd(who+120u);
    if(!type(sk,64u,skel_kind))return false;
    const uint32_t c=rd(sk+12u);
    if(!span(c,48u)||rd(c+12u)!=draw_pose.anim||rd(c+16u)!=draw_pose.phase)return false;
    const uint32_t first=draw_pose.nodes+12u;
    static float scales[JOINT_MAX][4];
    static const float unit[4]={1,1,1,0};
    memset(valid,0,count);
    memcpy(out[0],draw_pose.root,64u);memcpy(scales[0],draw_pose.root_scale,16u);
    valid[0]=1;
    for(unsigned i=1;i<count;++i){
        const uint32_t node=first+i*32u,par=rd(node),cb=rd(node+20u);
        if(i<3u){
            const float (*src)[4]=draw_pose.head[i-1u];
            if(cb==head_matrix){
                if(!dp_mat(src))continue;
                memcpy(out[i],src,64u);
            }else if(cb==head_parented){
                if(par<first||par>=node||(par-first)%32u)continue;
                const unsigned k=(par-first)/32u;
                if(!valid[k]||!dp_mat(src)||!dp_mul(out[i],out[k],src))continue;
            }else if(i==2u){
                /* Original hero prejoint is parented to placement. */
                if(!dp_mul(out[i],out[0],src))continue;
            }else continue;
            memcpy(scales[i],unit,16u);
        }else{
            if(par<first||par>=node||(par-first)%32u)continue;
            const unsigned k=(par-first)/32u;
            if(!valid[k]||!jak_compose_original_joint(out[i],out[k],scales[k],draw_pose.tq[i])||
               !dp_mat(out[i]))continue;
            memcpy(scales[i],draw_pose.tq[i][2],16u);
        }
        valid[i]=1;
    }
    return true;
}
