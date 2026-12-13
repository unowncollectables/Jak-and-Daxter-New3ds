/* Show the native actor only when the whole visible palette is available.
 * Relative-root conversion avoids applying the placement a second time.
 * Read-only and scoped to live gameplay, not title/cinematics. */
static uint32_t source_native_visual_actor;
static bool source_native_pose_span(uint32_t p,size_t n)
{
    return gk_ee_base&&p>=0x10004u&&!(p&3u)&&n<=GK_EE_SIZE&&p<=GK_EE_SIZE-n;
}
static uint32_t source_native_pose_word(uint32_t p)
{
    uint32_t v;
    memcpy(&v,gk_ee_base+p,4);
    return v;
}
static bool source_native_hero_pose(Char *ch,int index,const float world_placement[16])
{
    const uint32_t t=source_native_visual_actor;
    if(!t||index||ch!=chars||ch->bones<24||ch->bones!=ch->joints+1||
       ch->bones>MERC_MAX_BONES||!source_native_pose_span(t,120))return false;
    const uint32_t a=source_native_pose_word(t+112);
    if(!source_native_pose_span(a,12+32u*(unsigned)ch->bones)||
       source_native_pose_word(a)!=(unsigned)ch->bones||
       source_native_pose_word(a-4)!=gk_type_offset("cspace-array"))return false;

    float inverse[16];
    mAffineInverse(inverse,world_placement);
    for(unsigned i=0;i<16;++i)if(!isfinite(inverse[i]))return false;
    float bone_world[MERC_MAX_BONES][16];
    unsigned admitted=0;
    for(int b=0;b<ch->bones;++b){
        mIdent(bone_world[b]);
        if(!ch->pal_referenced[b]&&b!=14&&b!=22)continue;
        const uint32_t raw=source_native_pose_word(a+12u+(unsigned)b*32u+16u);
        if(!source_native_pose_span(raw,64))return false;
        float in[16],native[16];
        memcpy(in,gk_ee_base+raw,64);
        if(!isfinite(in[15])||in[15]<.99f||in[15]>1.01f){
            static bool reported;
            if(!reported){
                reported=true;
                gk_logf("SOURCE native hero palette waits for referenced bone %d",b);
            }
            return false;
        }
        for(unsigned r=0;r<4;++r)for(unsigned k=0;k<4;++k)
            native[r*4+k]=in[k*4+r];
        native[3]/=4096.f;
        native[7]/=4096.f;
        native[11]/=4096.f;
        for(unsigned i=0;i<16;++i)if(!isfinite(native[i]))return false;
        mMul(bone_world[b],inverse,native);
        ++admitted;
    }
    for(int b=0;b<ch->bones;++b){
        memcpy(ch->world[b],bone_world[b],64);
        if(!b)mIdent(ch->pal[b]);
        else mMul(ch->pal[b],ch->world[b],ch->invbind[b-1]);
    }
    static bool logged;
    if(!logged){
        logged=true;
        gk_logf("SOURCE native hero palette admitted all %u referenced joints",admitted);
    }
    return true;
}
