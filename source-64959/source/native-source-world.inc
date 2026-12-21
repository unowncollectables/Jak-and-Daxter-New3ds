/* Render a live level only after the original GOAL level is active and owned
   by the native target. This reads the existing builder's private J3DL mesh
   and uses the game's camera; it never creates a player or switches levels. */
static int source_world_id;
static int source_world_rejected;
static unsigned source_world_frames;
enum { SOURCE_WAVE_ARCHIVE=0x21000,SOURCE_WAVE_END=0x42000,SOURCE_WAVE_SLOT=2048,
       SOURCE_WAVE_PHASES=64,SOURCE_WAVE_INDEX_COUNT=1152 };
static bool source_waves;
static unsigned source_wave_last=0xffffffffu, source_wave_chunk;
/* The final metadata range owns the private 64-frame archive and is never
   a draw call. The original single nearshore range references just one
   immutable phase; all other terrain ranges stay intact. */
static void source_world_bind_waves_at(unsigned base)
{
    source_waves=false;
    source_wave_last=0xffffffffu;
    /* The authored ocean archive stays in chunk zero after static
       cliff/Lod pieces were split out as two additional chunks. */
    if((base!=0u&&base!=6u)||num_chunks<(int)base+1||num_chunks>(int)base+3)return;
    j3d_chunk *c=chunks+base;
    if(!c->draws||!c->indices||c->vcount!=42431u||
       c->dcount!=75||c->icount!=SOURCE_WAVE_END)return;
    j3d_draw *tail=c->draws+74,*near=c->draws+2;
    if(tail->tex_id!=-1||tail->flags||tail->index_start>=SOURCE_WAVE_ARCHIVE||
       tail->index_count!=SOURCE_WAVE_END-tail->index_start||
       near->tex_id!=-1||near->flags||near->index_count!=SOURCE_WAVE_INDEX_COUNT||
       near->index_start>=tail->index_start)return;
    for(unsigned ph=0;ph<SOURCE_WAVE_PHASES;++ph)
       for(unsigned i=0;i<SOURCE_WAVE_INDEX_COUNT;++i)
           if(c->indices[SOURCE_WAVE_ARCHIVE+ph*SOURCE_WAVE_SLOT+i]>=c->vcount)return;
    c->dcount=74;
    --real_total_draws;
    real_total_tris-=tail->index_count/3;
    source_wave_chunk=base;
    source_waves=true;
}
static void source_world_bind_waves(void)
{
    source_world_bind_waves_at(0);
}
static void source_world_wave_phase(unsigned authored_phase)
{
    if(!source_waves)return;
    const unsigned phase=authored_phase%SOURCE_WAVE_PHASES;
    if(phase==source_wave_last)return;
    source_wave_last=phase;
    chunks[source_wave_chunk].draws[2].index_start=SOURCE_WAVE_ARCHIVE+phase*SOURCE_WAVE_SLOT;
    if((phase==0||phase==16||phase==32||phase==48)&&source_world_frames<128&&logFile)
    {
        fprintf(logFile,"SOURCE VIEW wave phase=%u first=%lu indices=%lu\n",phase,
           (unsigned long)chunks[source_wave_chunk].draws[2].index_start,(unsigned long)chunks[source_wave_chunk].draws[2].index_count);
        fflush(logFile);
    }
}
static void source_world_wave_frame(void)
{
    source_world_wave_phase(source_world_frames/2u);
}
static u32 source_lv_symbol(const char *name)
{
    int s=gk_sym_index(name);
    if(s<0)return 0;
    return GK_SYMTAB_OFF+(GK_SYM_RESERVED+(uint32_t)s)*GK_SYM_SLOT;
}
static bool source_vs_span(u32 p,size_t n)
{
    return !(p&3u)&&p>=0x10000u&&n<=GK_EE_SIZE&&p<=GK_EE_SIZE-n;
}
static u32 source_vs_word(u32 p)
{
    u32 x=0;
    if(source_vs_span(p,sizeof(x)))memcpy(&x,gk_ee_base+p,sizeof(x));
    return x;
}
static bool source_vs_vector(u32 p,float out[3])
{
    if(!source_vs_span(p,12))return false;
    memcpy(out,gk_ee_base+p,12);
    return isfinite(out[0])&&isfinite(out[1])&&isfinite(out[2]);
}
static bool source_vs_side(unsigned v){return v>=8&&v<=1024&&!(v&(v-1u));}
#if JAK_TRAINING_RGB8
/* PICA's tiled formats address texels in the same Morton order;
   RGBA8 is A,B,G,R and RGB8 is B,G,R with implicit opaque alpha. */
static bool source_training_make_rgb8(const C3D_Tex *original, C3D_Tex *rgb,
                                      u16 w,u16 h,unsigned n)
{
    if(!source_vs_side(w)||!source_vs_side(h))return false;
    const unsigned texels=(unsigned)w*h;
    if(n!=4u*texels||original->size!=n||original->fmt!=GPU_RGBA8||
       original->maxLevel||!original->data)return false;
    const u8 *rgba=original->data;
    for(unsigned j=0;j<n;j+=4u)
        if(rgba[j]!=255u)return false;
    if(!C3D_TexInit(rgb,w,h,GPU_RGB8))return false;
    if(rgb->size!=3u*texels||rgb->fmt!=GPU_RGB8||rgb->maxLevel||!rgb->data){
        C3D_TexDelete(rgb);
        return false;
    }
    u8 *bgr=rgb->data;
    for(unsigned i=0,j=0;j<n;i+=3u,j+=4u){
        bgr[i]=rgba[j+1u];bgr[i+1u]=rgba[j+2u];bgr[i+2u]=rgba[j+3u];
    }
    return true;
}
#endif
#if JAK_TERRAIN_MIPS && JAK_TRAINING_RGB8
/* Full mip chain for an opaque RGB8 Training terrain texture. citro3d
   box-filters the tiled level 0 on the CPU (C3D_TexGenerateMipmap).
   Alpha stays implicit 255, so alpha tests and cutouts are unchanged.
   On any failure the single-level texture is kept as it was. */
static bool source_training_make_mips(C3D_Tex *t,unsigned *added)
{
    if(!t->data||t->maxLevel||t->fmt!=GPU_RGB8)return false;
    const int levels=C3D_TexCalcMaxLevel(t->width,t->height);
    if(levels<1)return false;
    C3D_Tex m={0};
    if(!C3D_TexInitMipmap(&m,t->width,t->height,GPU_RGB8))return false;
    if(m.size!=t->size||m.maxLevel!=levels||!m.data){
        C3D_TexDelete(&m);
        return false;
    }
    memcpy(m.data,t->data,t->size);
    C3D_TexGenerateMipmap(&m,GPU_TEXFACE_2D);
    *added+=C3D_TexCalcTotalSize(m.size,m.maxLevel)-m.size;
    C3D_TexDelete(t);
    *t=m;
    return true;
}
#endif
static bool source_world_atlas_load(const char *name,Char *model,FILE *view)
{
    char path[96];
    snprintf(path,sizeof(path),"sdmc:/jak3ds/%s",name);
    FILE *f=view ? view : fopen(path,"rb");
    if(!f)return false;
    char magic[4];
    u32 vers,count;
    bool ok=fread(magic,1,4,f)==4&&!memcmp(magic,"J3DL",4)&&
            fread(&vers,4,1,f)==1&&vers==3&&fread(&count,4,1,f)==1&&count>0&&count<=MAX_TEXTURES;
    const unsigned base=tex_count_loaded;
    if(ok&&count>MAX_TEXTURES-base)ok=false;
#if JAK_TRAINING_RGB8
    const bool rgb_atlas=base==0&&!view&&!model&&!strcmp(name,"training-full-tfrag.j3dl");
    unsigned rgb_count=0,rgb_saved=0;
#endif
#if JAK_TERRAIN_MIPS && JAK_TRAINING_RGB8
    unsigned mip_count=0,mip_added=0;
#endif
    unsigned bytes=0;
    if(ok)for(unsigned i=0;i<count;++i)
    {
        u16 w,h;u8 fmt,mip;u32 n;
        if(fread(&w,2,1,f)!=1||fread(&h,2,1,f)!=1||fread(&fmt,1,1,f)!=1||
           fread(&mip,1,1,f)!=1||fread(&n,4,1,f)!=1||!source_vs_side(w)||
           !source_vs_side(h)||fmt!=4||mip||n!=(u32)w*h*4u||n>10u*1024u*1024u-bytes)
        {ok=false;break;}
        C3D_Tex *t=&bundle_tex[base+i];
        if(!C3D_TexInit(t,w,h,GPU_RGBA8)){ok=false;break;}
        ++tex_count_loaded;
        bytes+=n;
        if(fread(t->data,1,n,f)!=n){ok=false;break;}
#if JAK_TRAINING_RGB8
        if(rgb_atlas){
            C3D_Tex rgb={0};
            if(source_training_make_rgb8(t,&rgb,w,h,n)){
                /* If allocation fails, keep the fully loaded RGBA texture. */
                C3D_TexDelete(t);
                *t=rgb;
                ++rgb_count;
                rgb_saved+=n/4u;
            }
        }
#endif
        bool mipped=false;
#if JAK_TERRAIN_MIPS && JAK_TRAINING_RGB8
        /* Only the base Training atlas, after its lossless RGB8 conversion. */
        if(rgb_atlas&&source_training_make_mips(t,&mip_added)){
            mipped=true;
            ++mip_count;
        }
#endif
        C3D_TexSetWrap(t,GPU_REPEAT,GPU_REPEAT);
        C3D_TexSetFilter(t,GPU_LINEAR,GPU_LINEAR);
        if(mipped)C3D_TexSetFilterMipmap(t,GPU_LINEAR);
        C3D_TexFlush(t);
        tex_has_mips[base+i]=mipped;
        if(mipped)tex_maxlvl_orig[base+i]=(u8)t->maxLevel;
    }
    if(ok&&model)
    {
        u32 chunks;
        u32 dim[3];
        if(fread(&chunks,4,1,f)!=1||chunks!=1||fread(dim,4,3,f)!=3||
           dim[0]!=model->vcount||dim[1]!=model->icount||dim[2]!=model->dcount||
           dim[0]>60000u||dim[1]>300000u||dim[2]>128u||
           fseek(f,dim[0]*sizeof(vertex)+dim[1]*sizeof(uint16_t),SEEK_CUR)!=0)
            ok=false;
        if(ok)for(unsigned j=0;j<model->dcount;++j)
        {
            j3d_draw d;
            if(fread(&d,sizeof(d),1,f)!=1||d.index_start!=model->draws[j].index_start||
               d.index_count!=model->draws[j].index_count||d.tex_id<0||(u32)d.tex_id>=count)
            {ok=false;break;}
            model->draws[j].tex_id=(int)(base+(u32)d.tex_id);
        }
    }
    fclose(f);
    if(!ok)
    {
        while(tex_count_loaded>base)C3D_TexDelete(&bundle_tex[--tex_count_loaded]);
        return false;
    }
#if JAK_TRAINING_RGB8
    if(rgb_atlas)gk_logf("SOURCE Training RGB8 opaque textures=%u bytes_saved=%u",rgb_count,rgb_saved);
#endif
#if JAK_TERRAIN_MIPS && JAK_TRAINING_RGB8
    if(rgb_atlas)gk_logf("SOURCE Training terrain mips textures=%u bytes_added=%u",mip_count,mip_added);
#endif
    textures_loaded=true;
    return true;
}
static bool source_world_inline_textures(const char *name,Char *model)
{
    return source_world_atlas_load(name,model,NULL);
}
static bool crate_atlas_stream(const u8 *bytes,size_t size,const char *name,Char *model)
{
    FILE *view=fmemopen((void *)bytes,size,"rb");
    return view && source_world_atlas_load(name,model,view);
}
static unsigned source_hero_count;
static const char*const source_hero_suffix[]={
    "stance-loop","walk","run","jump","jump-loop","jump-forward","jump-land",
    "jump-short-land","attack-from-stance","attack-punch","attack-punch-end",
    "attack-punch-alt-end","flop-down","flop-down-loop","flop-down-land",
    "attack-from-stance-end","attack-from-stance-alt-end",
    "attack-from-stance-run-end","attack-from-stance-run-alt-end",
    "swim-stance","swim-walk","swim-down","swim-up","swim-jump",
    "stance-to-duck","duck-stance","duck-high-jump",
    "duck-walk","duck-roll","duck-roll-end"
};
enum { SOURCE_HERO_BANKS=sizeof source_hero_suffix/sizeof *source_hero_suffix };
static AnimClip source_hero_clips[2][SOURCE_HERO_BANKS];
static uint32_t source_hero_seen[2];
static unsigned source_hero_clip_active[2];
static bool source_hero_walk_ready[2],source_hero_last_valid,source_hero_is_moving;
static float source_hero_last_x,source_hero_last_z;
static unsigned source_hero_still;
static u64 source_hero_change_ticks;

static void source_hero_motion_clear(void)
{
    for(unsigned i=0;i<2;++i){
        for(unsigned c=0;c<SOURCE_HERO_BANKS;++c)clipFree(&source_hero_clips[i][c]);
        source_hero_seen[i]=0;
        source_hero_clip_active[i]=0;
        source_hero_walk_ready[i]=false;
    }
    source_hero_last_valid=source_hero_is_moving=false;
    source_hero_still=0;
    source_hero_change_ticks=0;
}

static void source_hero_motion_prepare(unsigned i,const u8* bytes,size_t size)
{
    Char* ch=&chars[i];
    if(!ch->anim_loaded||!ch->tq||!bytes||!size)return;
    clipSnapshot(ch,&source_hero_clips[i][0]);
    unsigned cached=1;
    for(unsigned j=1;j<SOURCE_HERO_BANKS;++j){
        char name[64];
        snprintf(name,sizeof name,"%s-%s",i?"sidekick":"eichar",source_hero_suffix[j]);
        ch->anim_loaded=false;
        if(loadAnimForBytes(ch,bytes,size,name)&&!strcmp(ch->clip,name)&&ch->frames>1&&ch->tq&&
           ch->anim_loaded&&isfinite(ch->fps)&&ch->fps>0.f){
            clipSnapshot(ch,&source_hero_clips[i][j]);
            ++cached;
        } else if(ch->tq){
            AnimClip rejected={0};clipSnapshot(ch,&rejected);clipFree(&rejected);
        }
    }
    source_hero_walk_ready[i]=source_hero_clips[i][1].tq!=NULL;
    clipCommit(ch,&source_hero_clips[i][0]);
    gk_logf("SOURCE Training actor art %s cached=%u/%u",ch->name,cached,SOURCE_HERO_BANKS);
    ch->skinned_once=false;
    ch->t_override_on=true;
    ch->t_override=0.f;
}

static bool source_hero_channel_typed(u32 object,size_t bytes,const char* name)
{
    const u32 type=gk_type_offset(name);
    return type&&source_vs_span(object,bytes)&&source_vs_word(object-4u)==type;
}

/* Read the real native joint channel; never change target state. */
static bool source_hero_channel(u32 actor,char name[64],float* frame)
{
    if(!source_vs_span(actor,124u))return false;
    const u32 joint=source_vs_word(actor+120u);
    if(!source_hero_channel_typed(joint,64u,"joint-control")||!source_vs_word(joint+20u))return false;
    const u32 c=source_vs_word(joint+12u);
    if(!source_vs_span(c,48u))return false;
    const u32 anim=source_vs_word(c+12u);
    if(!source_hero_channel_typed(anim,48u,"art-joint-anim"))return false;
    const u32 str=source_vs_word(anim+4u);
    if(!source_hero_channel_typed(str,8u,"string"))return false;
    const u32 len=source_vs_word(str);
    if(!len||len>=64u||!source_vs_span(str,len+5u)||gk_ee_base[str+4u+len])return false;
    memcpy(frame,gk_ee_base+c+16u,sizeof *frame);
    if(!isfinite(*frame)||*frame<0.f||*frame>=10000.f)return false;
    memcpy(name,gk_ee_base+str+4u,len+1u);
    return true;
}

/* Restore only the original right-hand punch sphere's missing cspace.
 * Owner-local Eichar art supplies the same animation clip and phase as
 * the active native channel. No terrain, velocity, or live joint writes. */
uint32_t gk_source_punch_hand_matrix(uint32_t primitive,uint32_t stock)
{
    if(!source_hero_count||!source_hero_channel_typed(primitive,64u,"collide-shape-prim-sphere")||
       !source_vs_span(stock,64u))return 0;
    for(unsigned i=0;i<16;++i)
        if(source_vs_word(stock+4u*i)&0x7fffffffu)return 0; /* Valid or partially populated stock always wins. */
    const u32 t=gk_sym_value("*target*"),c=source_vs_word(primitive);
    if(!source_hero_channel_typed(t,476u,"target")||source_vs_word(t+108u)!=c||
       !source_hero_channel_typed(c,160u,"control-info")||source_vs_word(c+136u)!=t||
       gk_ee_base[primitive+8u]!=22u)return 0;
    const u32 grp=source_vs_word(c+156u),nodes=source_vs_word(t+112u);
    if(!source_hero_channel_typed(grp,100u,"collide-shape-prim-group")||source_vs_word(grp+68u)!=6u||
       source_vs_word(grp+92u)!=primitive||!source_hero_channel_typed(nodes,736u,"cspace-array")||
       source_vs_word(nodes)<=22u||source_vs_word(nodes+4u)<=22u||
       source_vs_word(nodes+28u+22u*32u)!=stock)return 0;
    for(unsigned i=0;i<3;++i)
        if(source_vs_word(primitive+44u+4u*i)&0x7fffffffu)return 0;
    if(source_vs_word(primitive+56u)!=0x45a66666u)return 0; /* Original punch radius. */
    char name[64];float phase=0.f;
    if(!source_hero_channel(t,name,&phase)||
       (strcmp(name,"eichar-attack-punch")&&strcmp(name,"eichar-attack-punch-end")&&
        strcmp(name,"eichar-attack-punch-alt-end")))return 0;
    const Char *ch=chars;
    unsigned idx=0;
    for(;idx<SOURCE_HERO_BANKS;++idx)if(!strcmp(name+7,source_hero_suffix[idx]))break;
    if(idx>=SOURCE_HERO_BANKS||ch->joints<23||!ch->apply_mtx||ch->fold_invmain)return 0;
    const bool active=(source_hero_clip_active[0]==idx);
    const AnimClip *clip=&source_hero_clips[0][idx];
    const float *tq=active?ch->tq:clip->tq;
    const int K=active?ch->K:clip->K, frames=active?ch->frames:clip->frames;
    if(strcmp(active?ch->clip:clip->clip,name)||!tq||K<21||K>ch->joints||frames<1||phase>=(float)frames+1.f)return 0;
    phase=fminf(phase,(float)frames-.001f);
    const unsigned a=(unsigned)phase,b=(a+1u)%(unsigned)frames;
    const float f=frames==1?0.f:phase-(float)a;
    unsigned path[16],n=0,j=23u;
    while(j>2u&&n<16u){
        path[n++]=j;
        const unsigned p=(unsigned)ch->parent[j-1u];
        if(p>=j||j-3u>=(unsigned)K)return 0;
        j=p;
    }
    if(j>2u)return 0;
    float accum[16];mIdent(accum);
    if(j){
        const unsigned k=j-1u;
        const float *m=active?ch->fm_frame[k]:clip->fm_frame[k];
        const bool hasfixed=active?ch->fm_have_fixed[k]:clip->fm_have_fixed[k];
        if(m){
            for(unsigned i=0;i<16u;++i)
                accum[i]=(f==0.f||a+1u>=(unsigned)frames)?m[a*16u+i]:
                      m[a*16u+i]*(1.f-f)+m[b*16u+i]*f;
        }else if(hasfixed)memcpy(accum,active?ch->fm_fixed[k]:clip->fm_fixed[k],sizeof accum);
        else return 0;
    }
    while(n){
        const unsigned k=path[--n]-3u;
        const float *A=tq+((size_t)a*K+k)*10u,*B=tq+((size_t)b*K+k)*10u;
        const float sign=(A[3]*B[3]+A[4]*B[4]+A[5]*B[5]+A[6]*B[6])<0.f?-1.f:1.f;
        float v[10],L[16],next[16];
        for(unsigned i=0;i<10u;++i)v[i]=A[i]*(1.f-f)+(i>=3u&&i<7u?sign*B[i]:B[i])*f;
        const float qn=sqrtf(v[3]*v[3]+v[4]*v[4]+v[5]*v[5]+v[6]*v[6]);
        if(!(qn>.000001f)||!isfinite(qn))return 0;
        for(unsigned i=3u;i<7u;++i)v[i]/=qn;
        tqLocal(L,v);mMul(next,accum,L);memcpy(accum,next,sizeof accum);
    }
    /* Clip bind/animation translations are metres, stock shape transform is GOAL units. */
    float root[10],W[16];
    memcpy(root,gk_ee_base+c+12u,12u);
    memcpy(root+3,gk_ee_base+c+28u,16u);
    memcpy(root+7,gk_ee_base+c+44u,12u);
    const float qn=sqrtf(root[3]*root[3]+root[4]*root[4]+root[5]*root[5]+root[6]*root[6]);
    if(!(qn>.95f&&qn<1.05f))return 0;
    for(unsigned i=3u;i<7u;++i)root[i]/=qn;
    for(unsigned i=0;i<3u;++i)
        if(!isfinite(root[i])||fabsf(root[i])>1.e8f||!(root[7u+i]>.9f&&root[7u+i]<1.1f))return 0;
    tqLocal(W,root);
    const float tx=accum[3]*4096.f,ty=accum[7]*4096.f,tz=accum[11]*4096.f;
    if(!isfinite(tx)||!isfinite(ty)||!isfinite(tz)||tx*tx+ty*ty+tz*tz>16384.f*16384.f)return 0;
    static float matrix[16] __attribute__((aligned(16)));
    matrix[0]=matrix[5]=matrix[10]=matrix[15]=1.f;
    for(unsigned i=0;i<3u;++i)
        matrix[12u+i]=W[4u*i]*tx+W[4u*i+1u]*ty+W[4u*i+2u]*tz+W[4u*i+3u];
#ifdef JAK_QA_PUNCH_FLOOR
    static unsigned hits;
    if(hits++<12u)gk_logf("QA HAND recovered i=22 phase=%u m=%d/%d/%d stock=EMPTY",
        (unsigned)(phase*1000.f),(int)(matrix[12]/4.096f),(int)(matrix[13]/4.096f),(int)(matrix[14]/4.096f));
#endif
    return (uint32_t)((uintptr_t)matrix-(uintptr_t)gk_ee_base);
}

static void source_hero_motion_live(unsigned shown,const float pos[3],u32 actor)
{
    const u64 now=svcGetSystemTick();
    if(source_hero_last_valid){
        const float dx=pos[0]-source_hero_last_x,dz=pos[2]-source_hero_last_z;
        const float d2=dx*dx+dz*dz;
        if(d2>.001225f&&d2<9.f){
            source_hero_still=0;
            if(!source_hero_is_moving)source_hero_change_ticks=now;
            source_hero_is_moving=true;
        }else if(d2<.000324f||d2>=9.f){
            if(source_hero_still<4u)++source_hero_still;
            if(source_hero_still==4u&&source_hero_is_moving){
                source_hero_is_moving=false;source_hero_change_ticks=now;
            }
        }
    }
    source_hero_last_valid=true;
    source_hero_last_x=pos[0];source_hero_last_z=pos[2];
    if(!source_hero_change_ticks)source_hero_change_ticks=now;
    const float age=(float)((double)(now-source_hero_change_ticks)/268123480.0);
    for(unsigned i=0;i<shown&&i<2u;++i){
        Char* ch=&chars[i];
        unsigned want=source_hero_walk_ready[i]&&source_hero_is_moving;
        const unsigned active=source_hero_clip_active[i];
        char observed[64];float phase=0.f;
        bool authored=false;
        const u32 process=i?source_vs_word(source_vs_word(actor+204u)):actor;
        const char* prefix=i?"sidekick-":"eichar-";
        const size_t pre=strlen(prefix);
        if(source_hero_channel(process,observed,&phase)&&!strncmp(observed,prefix,pre)){
            for(unsigned j=0;j<SOURCE_HERO_BANKS;++j){
                if(strcmp(observed+pre,source_hero_suffix[j])||(!source_hero_clips[i][j].tq&&j!=active))continue;
                const unsigned frames=j==active?ch->frames:source_hero_clips[i][j].frames;
                if(!frames||phase>=frames+1.f)break;
                want=j;authored=true;break;
            }
        }
        if(authored&&!(source_hero_seen[i]&(UINT32_C(1)<<want))){
            source_hero_seen[i]|=UINT32_C(1)<<want;
            gk_logf("SOURCE Training native channel actor=%u clip=%s phase=%.2f",i,observed,phase);
        }
        if(want!=active&&source_hero_clips[i][want].tq){
            clipSnapshot(ch,&source_hero_clips[i][active]);
            clipCommit(ch,&source_hero_clips[i][want]);
            source_hero_clip_active[i]=want;
            ch->skinned_once=false;
            if(i==0)gk_logf("SOURCE Training motion clip=%s",ch->clip);
        }
        ch->t_override=authored&&ch->fps>0.f?fminf(phase,ch->frames-.001f)/ch->fps:age;
    }
}
/* Use the same immutable pack bytes for the stance and the original
 * bank. Each character's temporary buffer is released before the next. */
static bool source_load_hero_assets(unsigned i,const char *mesh,const char *pack,
                                    const char *idle,const char *textures)
{
    Char *ch=chars+i;
    if(!loadMercFor(ch,mesh,ch->name))return false;
    size_t size=0;
    const u64 t0=svcGetSystemTick();
    u8 *bytes=readAnimBytes(pack,&size);
    if(!bytes)return false;
    const u64 read_end=svcGetSystemTick();
    const bool ok=loadAnimForBytes(ch,bytes,size,idle)&&
                  source_world_inline_textures(textures,ch);
    if(ok)source_hero_motion_prepare(i,bytes,size);
    free(bytes);
    if(ok)gk_logf("TRAIN ART hero=%u pack_reads=1 bytes=%lu read_ms=%.3f setup_ms=%.3f",
                  i,(unsigned long)size,(read_end-t0)/268123.48,
                  (svcGetSystemTick()-t0)/268123.48);
    return ok;
}

static void source_load_heroes(void)
{
    source_hero_count=0;
    num_chars=2;
    skin_rate_init=false;
    Char *jak=chars,*dax=chars+1;
    for(int i=0;i<2;++i)
    {
        Char *ch=chars+i;
        memset(ch,0,sizeof(*ch));
        ch->attach=-1;ch->rate_div=1;ch->fold_invmain=true;
        mIdent(ch->invmain);
        mIdent(ch->attach_off);
    }
    jak->name="eichar-lod0";jak->apply_mtx=true;
    /* The native target root is already at the floor anchor. The full
       original stance matrices put Jak's soles there. The cinema's inverse
       pelvis transform removes ~1.03 m of authored height a second time. */
    jak->fold_invmain=false;
    dax->name="sidekick-lod0";
    dax->attach=0;dax->attach_bone=14;
    mTrans(dax->attach_off,-0.108f,0.003f,0.026f);
    if(source_load_hero_assets(0,"sdmc:/jak3ds/game-merc.j3dm",
                              "sdmc:/jak3ds/eichar-training.j3da","eichar-stance-loop",
                              "eichar.j3dl")){
        source_hero_count=1;
        if(source_load_hero_assets(1,"sdmc:/jak3ds/game-merc.j3dm",
                                  "sdmc:/jak3ds/sidekick-training.j3da","sidekick-stance-loop",
                                  "sidekick.j3dl"))source_hero_count=2;
    }
    if(logFile){fprintf(logFile,"SOURCE VIEW hero meshes=%u\n",source_hero_count);fflush(logFile);}
}
#include "native-source-warp-draw-clock.inc"
static unsigned source_hero_state(uint32_t actor)
{
    if(!source_hero_count)return 0;
    const uint32_t root=source_vs_word(actor+108);
    float v[3],q[4];
    if(!source_vs_span(root,44)||!source_vs_vector(root+12,v))return 0;
    memcpy(q,gk_ee_base+root+28,sizeof(q));
    const float sum=q[0]*q[0]+q[1]*q[1]+q[2]*q[2]+q[3]*q[3];
    if(!(sum>.8f&&sum<1.2f))return 0;
    for(unsigned i=0;i<3;++i)chars[0].pos3[i]=v[i]/4096.f;
    chars[0].yaw=atan2f(2.f*(q[3]*q[1]+q[0]*q[2]),1.f-2.f*(q[1]*q[1]+q[2]*q[2]));
    /* The stock target owns a process-pointer in target.sidekick.
       The standalone cinematic *sidekick* global can be #f in play. */
    const uint32_t handle=source_vs_word(actor+204);
    const uint32_t sidekick=source_vs_word(handle);
    const uint32_t kind=gk_type_offset("sidekick");
    return (source_hero_count==2&&kind&&source_vs_span(sidekick,108)&&
            source_vs_word(sidekick-4)==kind)?2:1;
}
#include "native-source-boundary-eye.inc"
#include "native-source-training-effects.inc"
#include "native-training-endpoints.inc"
#include "native-source-training-ripple.inc"
#include "native-source-training-iris.inc"
#include "native-source-training-money.inc"
#include "native-source-training-crates.inc"
#include "native-source-training-pontoon.inc"
#include "native-source-training-warp-switch.inc"
#include "native-source-training-eco-lift.inc"
#include "native-training-guide.inc"
#include "native-source-training-power-cell.inc"
#include "native-source-training-eco-effects.inc"
#include "native-source-original-eco-hud.inc"
/* Gameplay already uses a validated displayed follow camera when native
 * camera is not usable. Run the original level actor activation pass against
 * that same viewpoint. Retail's distance-based VIS fallback retains authored
 * entity flags, birth budget, radii, kill behavior, and pickup events. */
static struct {
    unsigned depth, copies;
    uint32_t training_level, address[2];
    float original[2][3], follow[3];
} source_actor_camera_scope;
void gk_source_training_actor_camera_begin(void)
{
    if(source_actor_camera_scope.depth++)return;
    source_actor_camera_scope.training_level=0;
    source_actor_camera_scope.copies=0;
    const uint32_t actor=gk_sym_value("*target*"),info=gk_sym_value("*game-info*");
    const uint32_t level=source_vs_word(actor+472u),cam=gk_sym_value("*math-camera*");
    if(!source_vs_span(actor,476u)||!source_vs_span(level,400u)||
       source_vs_word(info)!=source_lv_symbol("play")||
       source_vs_word(level)!=source_lv_symbol("training")||
       source_vs_word(level+16u)!=source_lv_symbol("active"))return;
    float eye[3],player[3];
    if(source_visible_camera(actor,cam,eye,player)!=GK_EYE_FOLLOW)return;
    float look[3]={player[0],player[1]+1.25f,player[2]};
    source_training_camera_clip(eye,look);
    const uint32_t selector=gk_sym_value("camera-pos");
    const uint32_t base=(uint32_t)(uintptr_t)gk_ee_base;
    if(!selector)return;
    const uint32_t pos=gk_call1((const void *)(uintptr_t)(base+selector),
                                   gk_ee_base,actor,GK_SYMTAB_OFF,GK_SYMTAB_OFF);
    const uint32_t combine=gk_sym_value("*camera-combiner*");
    if(!source_vs_span(pos,16u)||
       (pos!=cam+844u&&(!source_vs_span(combine,124u)||pos!=combine+108u)))return;
    const uint32_t vis=gk_sym_value("*vis-actors*");
    if(!vis)return;
    for(unsigned j=0;j<3u;++j)source_actor_camera_scope.follow[j]=eye[j]*4096.f;
    const uint32_t addresses[2]={pos,cam+844u};
    for(unsigned j=0;j<2u;++j){
        const uint32_t at=addresses[j];
        if(!source_vs_span(at,16u)||(j&&at==addresses[0]))continue;
        const unsigned i=source_actor_camera_scope.copies++;
        source_actor_camera_scope.address[i]=at;
        memcpy(source_actor_camera_scope.original[i],gk_ee_base+at,sizeof eye);
        memcpy(gk_ee_base+at,source_actor_camera_scope.follow,sizeof eye);
    }
    source_actor_camera_scope.training_level=level;
    static unsigned reports;
    if(reports++<3u)gk_logf("SOURCE Geyser actor pass uses displayed follow eye and original distance fallback eye=%.2f,%.2f,%.2f vis=%lx row=%lx",
                            eye[0],eye[1],eye[2],(unsigned long)vis,
                            (unsigned long)source_vs_word(level+388u));
}
/* Use distance mode for this one Training entry only. The same actor
 * pass can visit simultaneous Village/Beach levels, which keep stock VIS. */
uint32_t gk_source_actor_native_visibility_flag(uint32_t level)
{
    if(level&&level==source_actor_camera_scope.training_level)return GK_SYMTAB_OFF;
    return gk_sym_value("*vis-actors*");
}
void gk_source_training_actor_camera_end(void)
{
    if(!source_actor_camera_scope.depth||--source_actor_camera_scope.depth)return;
    if(!source_actor_camera_scope.training_level)return;
    for(unsigned j=0;j<source_actor_camera_scope.copies;++j){
        uint8_t *at=gk_ee_base+source_actor_camera_scope.address[j];
        if(!memcmp(at,source_actor_camera_scope.follow,sizeof(source_actor_camera_scope.follow)))
            memcpy(at,source_actor_camera_scope.original[j],sizeof(source_actor_camera_scope.follow));
    }
    source_actor_camera_scope.training_level=0;
}

#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
static u64 source_frame_acquire_ticks, source_frame_vblank_ticks;
static u32 source_frame_queue_us, source_frame_cmd_words;
#endif
/* update-camera renders the raw inverse camera rotation (not the
 * controller smoothing basis), and update-math-camera stores the active
 * vertical half-frustum slope. Preserve retail vertical framing on the
 * wider top screen, without changing the Training collision ray. */
static bool source_training_native_view(u32 cam,float fwd[3],float up[3],float *fovy)
{
    float half_y;
    if(!source_vs_span(cam,0x1d8u)||
       !source_vs_vector(cam+0x1ccu,fwd)||!source_vs_vector(cam+0x1bcu,up))return false;
    memcpy(&half_y,gk_ee_base+cam+16u,sizeof half_y);
    if(!isfinite(half_y)||half_y<=0.05f||half_y>=4.f)return false;
    float nf=0.f,nu=0.f,fu=0.f;
    for(unsigned i=0;i<3u;++i){nf+=fwd[i]*fwd[i];nu+=up[i]*up[i];fu+=fwd[i]*up[i];}
    if(nf<.98f||nf>1.02f||nu<.98f||nu>1.02f||fabsf(fu)>.02f)return false;
    *fovy=2.f*atanf(half_y);
    return true;
}
static bool source_render_world(float t)
{
    if(!gk_ee_base||!boot_target)return false;
    const u32 actor=gk_sym_value("*target*");
    const u32 info=gk_sym_value("*game-info*");
    /* Stay out of the original title and cinematic camera path. */
    if(!source_vs_span(actor,476)||source_vs_word(info)!=source_lv_symbol("play"))return false;
    const u32 level=source_vs_word(actor+472);
    if(!source_vs_span(level,48)||source_vs_word(level+16)!=source_lv_symbol("active"))return false;
    const u32 level_name=source_vs_word(level), village=source_lv_symbol("village1"),
        beach=source_lv_symbol("beach"), training=source_lv_symbol("training");
    enum { TRAIN=1, VILLAGE=2, BEACH=3 };
    unsigned stage=level_name==village?VILLAGE:level_name==beach?BEACH:level_name==training?TRAIN:0;
    if(!stage)return false;
    if(source_world_id!=(int)stage)
    {
        if(source_world_rejected==(int)stage)return false;
        source_training_effects_clear();
        source_training_background_clear();
        source_training_pond_release();
        const bool changing=source_world_id!=0;
        if(changing)
        {
            gk_logf("SOURCE hot scene: drain prior GPU frame");
            C3D_FrameSync();
            gk_logf("SOURCE hot scene: prior GPU frame drained");
            unloadLevel();
        }
        source_world_id=0;
        const char *file=stage==VILLAGE?"village1-opening.j3dl":stage==BEACH?"sentinel-beach-live.j3dl":"training-full-tfrag.j3dl";
        if(!source_world_inline_textures(file,NULL)){source_world_rejected=(int)stage;return false;}
        snprintf(cfg_data,sizeof(cfg_data),"%s",file);
        vstream_on=false;cfg_window_active=false;
        const bool loaded=source_load_original_scene_data();
        if(!loaded){unloadLevel();source_world_rejected=(int)stage;return false;}
        source_waves=false;
        if(stage==BEACH)source_world_bind_waves();
        if(stage==TRAIN){
            const unsigned cells=source_training_background_bind();
            if(cells)gk_logf("SOURCE authored Geyser static geometry: %u spatial chunks",cells);
            source_training_effects_bind();
            source_training_pond_bind();
            source_eco_world_load();
        }
        source_load_heroes();
        source_eco_hud_load();
#if defined(JAK_GPU_HEROES) && JAK_GPU_HEROES
        if(stage==TRAIN)(void)hero_gpu_preload();
#endif
        if(stage==TRAIN){source_iris_load();source_money_load();source_crates_load();source_power_cell_load();source_pontoon_load();source_warp_switch_load();source_eco_lift_load();source_scout_load();guide_load();}
        source_world_id=(int)stage;
        source_world_frames=0;
        Mtx_PerspTilt(&projection,C3D_AngleFromDegrees(60.f),C3D_AspectRatioTop,0.5f,900.0f,false);
        sceneInitFlight();
        if(!source_white_ready&&C3D_TexInit(&source_white_tex,8,8,GPU_RGBA8))
        {
            memset(source_white_tex.data,255,8*8*4);
            C3D_TexSetFilter(&source_white_tex,GPU_NEAREST,GPU_NEAREST);
            C3D_TexFlush(&source_white_tex);
            source_white_ready=true;
        }
        if(logFile){fprintf(logFile,"SOURCE VIEW stage=%u mesh=%lu tex=%lu draws=%lu\n",
               stage,(unsigned long)real_total_verts,(unsigned long)tex_count_loaded,(unsigned long)real_total_draws);fflush(logFile);}
    }
    const u32 c=gk_sym_value("*math-camera*");
    float player[3];
    const GkEyeResult path=source_visible_camera(actor,c,walk_eye,player);
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
    if(stage==TRAIN&&source_world_frames<608u&&
       (source_world_frames%120u==2u)){
        float math_pos[3],com_pos[3],heading[3],root_pos[3];
        const u32 com=gk_sym_value("*camera-combiner*");
        const u32 root=source_vs_word(actor+108u);
        bool math_ok=source_vs_span(c,924u)&&source_vs_vector(c+844u,math_pos)&&
                     source_vs_vector(c+0x20cu,heading);
        bool comb_ok=source_vs_span(com,124u)&&source_vs_vector(com+108u,com_pos);
        bool root_ok=source_vs_span(root,44u)&&source_vs_vector(root+12u,root_pos);
        u32 b[12]={0};
        if(math_ok){memcpy(b,math_pos,12);memcpy(b+3,heading,12);}
        if(comb_ok)memcpy(b+6,com_pos,12);
        if(root_ok)memcpy(b+9,root_pos,12);
        gk_logf("CAMCHECK f=%u path=%u ok=%u/%u/%u math=%08lx/%08lx/%08lx head=%08lx/%08lx/%08lx com=%08lx/%08lx/%08lx root=%08lx/%08lx/%08lx",
              source_world_frames,(unsigned)path,(unsigned)math_ok,(unsigned)comb_ok,(unsigned)root_ok,
              (unsigned long)b[0],(unsigned long)b[1],(unsigned long)b[2],
              (unsigned long)b[3],(unsigned long)b[4],(unsigned long)b[5],
              (unsigned long)b[6],(unsigned long)b[7],(unsigned long)b[8],
              (unsigned long)b[9],(unsigned long)b[10],(unsigned long)b[11]);
    }
#endif
    if(path==GK_EYE_BAD)return false;
    const bool use_native=path==GK_EYE_NATIVE;
    float distance=0.f;
    for(unsigned j=0;j<3;++j){const float d=player[j]-walk_eye[j];distance+=d*d;}
    walk_tgt[0]=player[0];walk_tgt[1]=player[1]+1.25f;walk_tgt[2]=player[2];
    if(stage==TRAIN)source_training_camera_clip(walk_eye,walk_tgt);
    float native_fwd[3],native_up[3],native_fovy;
    const bool native_training_view=stage==TRAIN&&use_native&&
         source_training_native_view(c,native_fwd,native_up,&native_fovy);
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
    if(stage==TRAIN&&source_world_frames<608u&&source_world_frames%120u==2u)
        gk_logf("CAMLENS f=%u native=%u fov-h=%08lx x-slope=%08lx y-slope=%08lx fov-v-deg=%.3f fwd=%.4f/%.4f/%.4f up=%.4f/%.4f/%.4f",
            source_world_frames,(unsigned)native_training_view,(unsigned long)source_vs_word(c+8u),
            (unsigned long)source_vs_word(c+12u),(unsigned long)source_vs_word(c+16u),
            native_training_view?native_fovy*57.295779513f:0.f,
            native_training_view?native_fwd[0]:0.f,native_training_view?native_fwd[1]:0.f,
            native_training_view?native_fwd[2]:0.f,native_training_view?native_up[0]:0.f,
            native_training_view?native_up[1]:0.f,native_training_view?native_up[2]:0.f);
#endif
    unsigned show=source_hero_state(actor);
    uint32_t warp_draw=0;
    if(source_original_warp_draw(actor,&warp_draw)&&(source_vs_word(warp_draw)&SOURCE_WARP_DRAW_HIDDEN))show=0;
    source_hero_motion_live(show,player,actor);
    if(source_world_frames==0&&logFile){fprintf(logFile,"SOURCE VIEW visible heroes=%u camera-native=%u distance2=%.3f sidekick-pptr=%lx sidekick=%lx\n",show,use_native,distance,(unsigned long)source_vs_word(actor+204),(unsigned long)source_vs_word(source_vs_word(actor+204)));fflush(logFile);}
    /* Ownership and lifetime stay in the native game. A sleeping/unloaded
       Daxter is not animated as if he were present. */
    walk_active=true;
    if(stage==TRAIN)guide_tick(level,actor,info,show);
    const bool first=source_world_frames==0;
    if(first)gk_logf("SOURCE render stage %lu: try to acquire frame",(unsigned long)stage);
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
    const u64 acquire_start=svcGetSystemTick();
    if(stage==TRAIN){
        /* Trace the two waits in SYNCDRAW separately, in their original order. */
        C3D_FrameSync();
        source_frame_vblank_ticks=svcGetSystemTick()-acquire_start;
    }
    const u8 begin_flags=stage==TRAIN ? 0 : C3D_FRAME_SYNCDRAW;
#else
    const u8 begin_flags=C3D_FRAME_SYNCDRAW;
#endif
    if(!C3D_FrameBegin(begin_flags)){walk_active=false;return false;}
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
    source_frame_acquire_ticks=svcGetSystemTick()-acquire_start;
    if(stage==TRAIN){
        /* Previous command queue, including its display transfer. */
        const float ms=C3D_GetDrawingTime();
        source_frame_queue_us=ms>=0.f && ms<10000.f ? (u32)(ms*1000.f) : 0;
    }
#endif
    if(stage==TRAIN)ex_tick(source_world_frames);
    if(first)gk_logf("SOURCE render stage %lu: acquired frame",(unsigned long)stage);
    C3D_RenderTargetClear(boot_target,C3D_CLEAR_ALL,CLEAR_COLOR,0);
    C3D_FrameDrawOn(boot_target);
    const C3D_Mtx old_projection=projection;
    if(native_training_view){
        for(unsigned i=0;i<3u;++i){
            walk_tgt[i]=walk_eye[i]+native_fwd[i];
            source_opening_up[i]=native_up[i];
        }
        source_opening_up_active=true;
        Mtx_PerspTilt(&projection,native_fovy,C3D_AspectRatioTop,0.5f,900.0f,false);
    }
    source_world_wave_frame();
    if(stage==TRAIN){source_training_cloud_tick();source_training_pond_tick(walk_eye);}
    int loaded_chars=num_chars;
    const bool extra_iris=stage==TRAIN&&source_iris_frame(level);
    const bool dax_loaded=chars[1].loaded;
    if(extra_iris&&show==1)chars[1].loaded=false;
    num_chars=extra_iris&&show?3:(int)show;
    source_white_draw=true;
    C3D_CullFace(GPU_CULL_NONE); /* authored J3DL mixes winding across draw groups */
    source_training_cull=stage==TRAIN;
    source_money_level=stage==TRAIN?level:0;
    source_beach_sky_active=stage==BEACH;
    source_hero_eye_begin(stage==TRAIN);
    sceneRenderNative(cfg_draws,t,native_training_view&&stage==source_world_id);
    source_hero_eye_end();
    source_eco_hud_draw(actor);
    if(native_training_view){
        source_opening_up_active=false;
        projection=old_projection;
    }
    source_beach_sky_active=false;
    source_money_level=0;
    source_training_cull=false;
    if(first)gk_logf("SOURCE render stage %lu: recorded draws",(unsigned long)stage);
    source_white_draw=false;
    num_chars=loaded_chars;
    chars[1].loaded=dax_loaded;
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
    source_frame_cmd_words=cmdbuf_frame_words+gpuCmdBufOffset;
#endif
    cmdbufFrameDone();
    C3D_FrameEnd(0);
    source_original_warp_draw_tick(actor);
    walk_active=false;
    ++source_world_frames;
    if(source_world_frames==1&&logFile){fprintf(logFile,"SOURCE VIEW first camera %.3f %.3f %.3f look %.3f %.3f %.3f\n",
          walk_eye[0],walk_eye[1],walk_eye[2],walk_tgt[0],walk_tgt[1],walk_tgt[2]);fflush(logFile);}
    return true;
}
