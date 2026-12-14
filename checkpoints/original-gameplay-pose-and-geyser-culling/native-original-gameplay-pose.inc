/* Prefer the actual evaluated retail skeleton, not a renderer-owned idle.
 * The original native target/joint controller owns the blend, animation
 * choice, timing, anchor and world-space matrices. The C3D skin pass
 * applies the immutable original inverse binds to those native matrices. */
static uint32_t native_hero_process;
static bool native_hero_pose_span(uint32_t p,size_t n)
{
    return gk_ee_base&&!(p&3u)&&p>=0x10004u&&n<=GK_EE_SIZE&&p<=GK_EE_SIZE-n;
}
static uint32_t native_hero_pose_read(uint32_t p)
{
    return native_hero_pose_span(p,4)?rd32(gk_ee_base+p):0;
}
static bool native_hero_pose_typed(uint32_t p,size_t n,uint32_t t)
{
    return t&&native_hero_pose_span(p,n)&&rd32(gk_ee_base+p-4u)==t;
}
static bool native_hero_bone(const Char *ch,uint32_t bone,float m[16])
{
    if(!native_hero_pose_span(bone,64u))return false;
    float raw[16];
    memcpy(raw,gk_ee_base+bone,sizeof raw);
    if(raw[3]!=0.f||raw[7]!=0.f||raw[11]!=0.f||raw[15]!=1.f)return false;
    for(unsigned r=0;r<3u;++r){
        for(unsigned k=0;k<3u;++k)
            if(!isfinite(raw[4u*k+r])||fabsf(raw[4u*k+r])>8.f)return false;
        const float pos=raw[12u+r]/4096.f;
        if(!isfinite(pos)||fabsf(pos-ch->pos3[r])>8.f)return false;
    }
    mtxFromStorage(m,(const u8*)raw);
    return true;
}
static bool native_hero_live_palette(Char *ch,uint32_t actor)
{
    if(!ch->anim_loaded||ch->bones<15||ch->bones>MERC_MAX_BONES||ch->joints!=ch->bones-1||
       !native_hero_pose_typed(actor,124u,gk_type_offset("target")))return false;
    const uint32_t nodes=native_hero_pose_read(actor+112u);
    const unsigned n=(unsigned)ch->bones;
    if(!native_hero_pose_typed(nodes,12u+32u*n,gk_type_offset("cspace-array"))||
       native_hero_pose_read(nodes)!=n)return false;
    for(unsigned j=0;j<n;++j){
        /* The shoulder is required for the true Daxter attachment even
           when it isn't directly referenced by Jak's vertex palette. */
        if(!ch->pal_referenced[j]&&j!=14u)continue;
        if(!native_hero_bone(ch,native_hero_pose_read(nodes+12u+32u*j+16u),ch->world[j]))return false;
    }
    for(unsigned j=0;j<n;++j){
        if(!ch->pal_referenced[j]){mIdent(ch->pal[j]);continue;}
        if(j==0){memcpy(ch->pal[j],ch->world[j],sizeof ch->pal[j]);continue;}
        if(ch->pal_flags[j]==2)memcpy(ch->pal[j],ch->world[j],sizeof ch->pal[j]);
        else if(ch->pal_flags[j]==1)mMul_affine_full(ch->pal[j],ch->world[j],ch->invbind[j-1u]);
        else mMul(ch->pal[j],ch->world[j],ch->invbind[j-1u]);
    }
    static bool noted;
    if(!noted){
        gk_logf("SOURCE gameplay Jak uses original evaluated live skeleton, bones=%u",n);
        noted=true;
    }
    return true;
}

/* Older data sets may not publish every referenced live joint. Preload
 * the exact original animation clips from their verified hero assets
 * on level admission and borrow the current real channel/frame instead
 * of doing disk IO on an input transition. */
enum { SOURCE_HERO_CLIPS=4 };
static struct {AnimClip files[SOURCE_HERO_CLIPS]; unsigned active;bool ready;} native_hero_bank[2];
static const char *const native_hero_names[2][SOURCE_HERO_CLIPS]={
    {"eichar-stance-loop","eichar-walk","eichar-run","eichar-jump-loop"},
    {"sidekick-stance-loop","sidekick-walk","sidekick-run","sidekick-jump-loop"}
};
static void native_hero_banks_clear(void)
{
    for(unsigned a=0;a<2u;++a){
        for(unsigned j=0;j<SOURCE_HERO_CLIPS;++j)clipFree(&native_hero_bank[a].files[j]);
        native_hero_bank[a].active=0;native_hero_bank[a].ready=false;
    }
}
static void native_hero_bank_load(Char *ch,unsigned a,const char *path)
{
    if(a>=2u||!ch->anim_loaded||strcmp(ch->clip,native_hero_names[a][0]))return;
    AnimClip stance={0};clipSnapshot(ch,&stance);
    for(unsigned j=1;j<SOURCE_HERO_CLIPS;++j){
        ch->anim_loaded=false;
        if(loadAnimFor(ch,path,native_hero_names[a][j])&&ch->anim_loaded){
            AnimClip decoded={0};clipSnapshot(ch,&decoded);
            if(strcmp(decoded.clip,native_hero_names[a][j]))clipFree(&decoded);
            else native_hero_bank[a].files[j]=decoded;
        }
    }
    clipCommit(ch,&stance);
    native_hero_bank[a].active=0;native_hero_bank[a].ready=true;
    ch->skinned_once=false;
    unsigned n=1;for(unsigned j=1;j<SOURCE_HERO_CLIPS;++j)n+=native_hero_bank[a].files[j].tq!=NULL;
    gk_logf("SOURCE gameplay original %s animation bank %u/%u",ch->name,n,SOURCE_HERO_CLIPS);
}
static bool native_hero_channel(uint32_t actor,char name[64],float *phase)
{
    const uint32_t joint=native_hero_pose_read(actor+120u);
    if(!native_hero_pose_typed(joint,64u,gk_type_offset("joint-control")))return false;
    const uint32_t c=native_hero_pose_read(joint+12u);
    if(!native_hero_pose_span(c,48u)||!native_hero_pose_read(joint+20u))return false;
    const uint32_t anim=native_hero_pose_read(c+12u);
    if(!native_hero_pose_typed(anim,48u,gk_type_offset("art-joint-anim")))return false;
    const uint32_t n=native_hero_pose_read(anim+4u);
    if(!native_hero_pose_typed(n,8u,gk_type_offset("string")))return false;
    const unsigned len=native_hero_pose_read(n);
    if(!len||len>=64u||!native_hero_pose_span(n,len+5u)||gk_ee_base[n+4u+len])return false;
    memcpy(name,gk_ee_base+n+4u,len+1u);
    memcpy(phase,gk_ee_base+c+16u,4);
    return isfinite(*phase)&&*phase>=0.f&&*phase<10000.f;
}
static void native_hero_bank_frame(Char *ch,unsigned a,uint32_t actor)
{
    if(a>=2u||!native_hero_bank[a].ready)return;
    char clip[64];float frame;
    if(!native_hero_channel(actor,clip,&frame))return;
    unsigned want=0;
    while(want<SOURCE_HERO_CLIPS&&strcmp(native_hero_names[a][want],clip))++want;
    if(want==SOURCE_HERO_CLIPS)return;
    const unsigned old=native_hero_bank[a].active;
    if(want!=old&&native_hero_bank[a].files[want].tq){
        clipSnapshot(ch,&native_hero_bank[a].files[old]);
        clipCommit(ch,&native_hero_bank[a].files[want]);
        native_hero_bank[a].active=want;
        ch->skinned_once=false;
        gk_logf("SOURCE gameplay original %s clip %s",ch->name,ch->clip);
    }
    if(ch->fps>0.f&&frame<ch->frames+1.f){
        ch->t_override_on=true;
        ch->t_override=fminf(frame,ch->frames-.001f)/ch->fps;
    }
}
