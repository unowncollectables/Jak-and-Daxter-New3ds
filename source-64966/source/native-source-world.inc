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
#if JAK_TERRAIN_MIPS_RGBA8 && JAK_TERRAIN_MIPS && JAK_TRAINING_RGB8
/* Atlas slot 34 already gets Astra's verified one-level cutout mip in
   astra64953.inc; leave it to that path. */
enum { SOURCE_TRAINING_ASTRA_CUT_SLOT=34 };
/* PICA 8x8 tiles, Morton order inside a tile, 4 bytes per RGBA8 texel. */
static unsigned source_rgba8_texel(unsigned x,unsigned y,unsigned w)
{
    unsigned m=0;
    for(unsigned b=0;b<3u;++b)m|=((x>>b)&1u)<<(2u*b)|((y>>b)&1u)<<(2u*b+1u);
    return 4u*((y/8u*(w/8u)+x/8u)*64u+m);
}
/* Full mip chain for a Training terrain texture that stays RGBA8 (bytes
   A,B,G,R). Each level averages 2x2 texels: alpha is the plain mean, and
   colour is weighted by alpha so transparent texels cannot tint cutout
   edges. Fully transparent blocks keep the plain colour mean. On any
   failure the single-level texture is kept as it was. */
static bool source_make_rgba8_mips(C3D_Tex *t,unsigned *added)
{
    if(!t->data||t->maxLevel||t->fmt!=GPU_RGBA8)return false;
    const int levels=C3D_TexCalcMaxLevel(t->width,t->height);
    if(levels<1)return false;
    C3D_Tex m={0};
    if(!C3D_TexInitMipmap(&m,t->width,t->height,GPU_RGBA8))return false;
    if(m.size!=t->size||m.maxLevel!=levels||!m.data){
        C3D_TexDelete(&m);
        return false;
    }
    memcpy(m.data,t->data,t->size);
    const u8 *src=m.data;
    unsigned sw=t->width,sh=t->height;
    for(int level=1;level<=levels;++level){
        u8 *dst=(u8*)src+4u*sw*sh;
        const unsigned dw=sw/2u,dh=sh/2u;
        for(unsigned y=0;y<dh;++y)for(unsigned x=0;x<dw;++x){
            unsigned alpha=0,weighted[3]={0},plain[3]={0};
            for(unsigned k=0;k<4u;++k){
                const u8 *p=src+source_rgba8_texel(2u*x+(k&1u),2u*y+(k>>1),sw);
                alpha+=p[0];
                for(unsigned c=0;c<3u;++c){weighted[c]+=p[0]*p[c+1u];plain[c]+=p[c+1u];}
            }
            u8 *q=dst+source_rgba8_texel(x,y,dw);
            q[0]=(u8)((alpha+2u)/4u);
            for(unsigned c=0;c<3u;++c)
                q[c+1u]=(u8)(alpha?(weighted[c]+alpha/2u)/alpha:(plain[c]+2u)/4u);
        }
        src=dst;sw=dw;sh=dh;
    }
    *added+=C3D_TexCalcTotalSize(m.size,m.maxLevel)-m.size;
    C3D_TexDelete(t);
    *t=m;
    return true;
}
#endif
#if JAK_VILLAGE_MIPS && JAK_TERRAIN_MIPS_RGBA8 && JAK_TERRAIN_MIPS && JAK_TRAINING_RGB8
/* Set only around the native Sandover gameplay atlas load, so the title and
   opening scenes that share village1-opening.j3dl keep their exact atlas. */
static bool source_village_atlas_mips;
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
#if JAK_TERRAIN_MIPS_RGBA8 && JAK_TERRAIN_MIPS && JAK_TRAINING_RGB8
    unsigned rgba_mip_count=0,rgba_mip_added=0;
#endif
#if JAK_VILLAGE_MIPS && JAK_TERRAIN_MIPS_RGBA8 && JAK_TERRAIN_MIPS && JAK_TRAINING_RGB8
    const bool village_atlas=source_village_atlas_mips&&base==0&&!view&&!model&&
                             !strcmp(name,"village1-opening.j3dl");
    unsigned village_mip_count=0,village_mip_added=0;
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
#if JAK_TERRAIN_MIPS_RGBA8 && JAK_TERRAIN_MIPS && JAK_TRAINING_RGB8
        /* Textures that kept alpha (cutouts, blends) after the RGB8 pass. */
        if(rgb_atlas&&!mipped&&i!=SOURCE_TRAINING_ASTRA_CUT_SLOT&&
           source_make_rgba8_mips(t,&rgba_mip_added)){
            mipped=true;
            ++rgba_mip_count;
        }
#endif
#if JAK_VILLAGE_MIPS && JAK_TERRAIN_MIPS_RGBA8 && JAK_TERRAIN_MIPS && JAK_TRAINING_RGB8
        /* Native Sandover terrain: every texture stays RGBA8 (no RGB8 pass). */
        if(village_atlas&&!mipped&&source_make_rgba8_mips(t,&village_mip_added)){
            mipped=true;
            ++village_mip_count;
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
#if JAK_TERRAIN_MIPS_RGBA8 && JAK_TERRAIN_MIPS && JAK_TRAINING_RGB8
    if(rgb_atlas)gk_logf("SOURCE Training RGBA8 terrain mips textures=%u bytes_added=%u",rgba_mip_count,rgba_mip_added);
#endif
#if JAK_VILLAGE_MIPS && JAK_TERRAIN_MIPS_RGBA8 && JAK_TERRAIN_MIPS && JAK_TRAINING_RGB8
    if(village_atlas)gk_logf("SOURCE Sandover terrain mips textures=%u/%u bytes_added=%u",village_mip_count,count,village_mip_added);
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
    "swim-walk-to-down","swim-down-to-up","swim-up-to-stance",
    "stance-to-duck","duck-stance","duck-high-jump",
    "duck-walk","duck-roll","duck-roll-end"
};
enum { SOURCE_HERO_REGULAR=sizeof source_hero_suffix/sizeof *source_hero_suffix,
       SOURCE_HERO_BANKS=SOURCE_HERO_REGULAR+2*8 };
static AnimClip source_hero_clips[2][SOURCE_HERO_BANKS];
static uint64_t source_hero_seen[2];
static uint16_t source_hero_victory_reject[2];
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
        source_hero_victory_reject[i]=0;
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
    for(unsigned j=1;j<SOURCE_HERO_REGULAR;++j){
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
    gk_logf("SOURCE Training actor art %s cached=%u/%u",ch->name,cached,SOURCE_HERO_REGULAR);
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
static bool source_hero_channel_art(u32 actor,char name[64],float* frame,u32 *art)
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
    if(art)*art=anim;
    return true;
}

static bool source_hero_channel(u32 actor,char name[64],float* frame)
{
    return source_hero_channel_art(actor,name,frame,NULL);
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
    for(;idx<SOURCE_HERO_REGULAR;++idx)if(!strcmp(name+7,source_hero_suffix[idx]))break;
    if(idx>=SOURCE_HERO_REGULAR||ch->joints<23||!ch->apply_mtx||ch->fold_invmain)return 0;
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

/* Optional owner-local victory skeletal poses, reconstructed from the
 * native FUCV streams. The original clone-anim/ja-play-spooled-anim
 * remains the only owner of award, actor, camera, and audio timing.
 * Payloads carry the same rig as the regular hero, not alternate bones. */
typedef struct {
    uint32_t bytes,fnv;
    unsigned base,step,frames;
} SourceVictoryClip;
static const SourceVictoryClip source_victory_clip[2][8][2]={
    {{{202237u,0x0e802d42u,0u,2u,51u},{203837u,0x7e974901u,100u,2u,51u}},
     {{217473u,0x05ee4aacu,0u,2u,55u},{219201u,0x3a10d1a5u,108u,2u,55u}},
     {{423105u,0x19d71909u,0u,1u,109u},{426561u,0xe793925au,108u,1u,109u}},
     {{392641u,0x2cbe4643u,0u,1u,101u},{395841u,0x70d5f082u,100u,1u,101u}},
     {{334161u,0x51d86d83u,0u,1u,86u},{316481u,0x440fd04bu,85u,1u,86u}},
     {{423105u,0x1850f813u,0u,1u,109u},{426561u,0x3f489d0cu,108u,1u,109u}},
     {{423105u,0x92a716f1u,0u,1u,109u},{426561u,0x05837072u,108u,1u,109u}},
     {{423105u,0x74564a9fu,0u,1u,109u},{426561u,0xd3d8c8b4u,108u,1u,109u}}},
    {{{122259u,0x9f141b6du,0u,2u,51u},{128659u,0x01f47901u,100u,2u,51u}},
     {{135799u,0xf7f58b84u,0u,2u,55u},{139255u,0x49a4ce1au,108u,2u,55u}},
     {{281815u,0x622421cbu,0u,1u,109u},{280087u,0xf65e68c2u,108u,1u,109u}},
     {{237463u,0x828f6641u,0u,1u,101u},{248663u,0xbf530f19u,100u,1u,101u}},
     {{201543u,0x0ae3aec8u,0u,1u,86u},{198807u,0xf926b3dbu,85u,1u,86u}},
     {{271447u,0x0d47818cu,0u,1u,109u},{271447u,0xa18d0d9bu,108u,1u,109u}},
     {{259351u,0x30636917u,0u,1u,109u},{269719u,0x922bd7a7u,108u,1u,109u}},
     {{264535u,0xf95710d4u,0u,1u,109u},{269719u,0x78db691au,108u,1u,109u}}}
};

static unsigned source_victory_variant(const char *suffix)
{
    static const char name[]="fuel-cell-victory";
    if(strncmp(suffix,name,sizeof name-1))return 0;
    suffix+=sizeof name-1;
    if(!*suffix)return 1;
    return suffix[0]=='-'&&suffix[1]>='2'&&suffix[1]<='8'&&!suffix[2]
        ?(unsigned)(suffix[1]-'0'):0;
}

static unsigned source_victory_index(unsigned hero,unsigned var,u32 art,float phase)
{
    if(!var||!source_vs_span(art,48u))return SOURCE_HERO_BANKS;
    float base,step;
    memcpy(&base,gk_ee_base+art+20u,4);
    memcpy(&step,gk_ee_base+art+24u,4);
    const u32 frames=source_vs_word(source_vs_word(art+40u));
    for(unsigned i=0;i<2u;++i){
        const SourceVictoryClip *clip=&source_victory_clip[hero][var-1u][i];
        if(base==(float)clip->base&&step==(float)clip->step&&frames==clip->frames&&
           phase<(float)clip->frames+1.f)return SOURCE_HERO_REGULAR+2u*(var-1u)+i;
    }
    return SOURCE_HERO_BANKS;
}

static bool source_victory_load(Char *ch,unsigned hero,unsigned want,const char *name)
{
    const unsigned n=want-SOURCE_HERO_REGULAR,slot=n&1u;
    const unsigned var=n/2u;
    if(source_hero_victory_reject[hero]&(1u<<n))return false;
    const SourceVictoryClip *clip=&source_victory_clip[hero][var][slot];
    char path[64];
    snprintf(path,sizeof path,"sdmc:/jak3ds/%s-victory-%u-%u.j3da",hero?"sidekick":"eichar",var+1u,slot);
    size_t size=0;
    uint8_t *data=readAnimBytes(path,&size);
    if(!data||size!=clip->bytes)goto reject;
    /* Match the exact original decoded payload before calling the
       ordinary J3DA loader. No fallback to an arbitrary animation. */
    uint32_t check=2166136261u;
    for(size_t i=0;i<size;++i)check=(check^data[i])*16777619u;
    if(check!=clip->fnv)goto reject;
    AnimClip keep={0},failed={0};
    clipSnapshot(ch,&keep);
    ch->anim_loaded=false;
    const bool ok=loadAnimForBytes(ch,data,size,name)&&ch->tq&&ch->anim_loaded&&
        ch->fps>0.f&&ch->frames==(int)clip->frames&&!strcmp(ch->clip,name);
    if(ok)clipSnapshot(ch,&source_hero_clips[hero][want]);
    else {clipSnapshot(ch,&failed);clipFree(&failed);}
    clipCommit(ch,&keep);
    free(data);
    if(!ok)source_hero_victory_reject[hero]|=(uint16_t)(1u<<n);
    return ok;
reject:
    free(data);
    source_hero_victory_reject[hero]|=(uint16_t)(1u<<n);
    return false;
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
        u32 art=0;
        if(source_hero_channel_art(process,observed,&phase,&art)&&!strncmp(observed,prefix,pre)){
            const unsigned variant=source_victory_variant(observed+pre);
            const unsigned v=source_victory_index(i,variant,art,phase);
            if(v<SOURCE_HERO_BANKS&&
               (v==active||source_hero_clips[i][v].tq||source_victory_load(ch,i,v,observed))){
                want=v;
                authored=true;
            }
            for(unsigned j=0;!authored&&j<SOURCE_HERO_REGULAR;++j){
                if(strcmp(observed+pre,source_hero_suffix[j])||(!source_hero_clips[i][j].tq&&j!=active))continue;
                const unsigned frames=j==active?ch->frames:source_hero_clips[i][j].frames;
                if(!frames||phase>=frames+1.f)break;
                want=j;authored=true;break;
            }
        }
        if(authored&&!(source_hero_seen[i]&(UINT64_C(1)<<want))){
            source_hero_seen[i]|=UINT64_C(1)<<want;
            gk_logf("SOURCE Training native channel actor=%u clip=%s phase=%.2f",i,observed,phase);
        }
        if(want!=active&&source_hero_clips[i][want].tq){
            clipSnapshot(ch,&source_hero_clips[i][active]);
            clipCommit(ch,&source_hero_clips[i][want]);
            /* Keep normal banks; release the retired movie chunk so
               RAM use remains bounded even after all eight rewards. */
            if(active>=SOURCE_HERO_REGULAR)clipFree(&source_hero_clips[i][active]);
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
/* The held Cell may reserve one Char before the floating tutorial guide. */
static bool source_cell_victory_slot_reserved;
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
/* Retail othercam for a Geyser Rock Power Cell. Admit only the exact
 * camera installed by this live pickup and only after native update-camera
 * has copied the real camera-joint view into math-camera. The ordinary
 * follow-distance/height eligibility and wall clip are for gameplay, not
 * these stock animation shots. This adapter writes no guest fields. */
static bool source_victory_native_view(u32 level,u32 info,u32 cam,
                                      float eye[3],float fwd[3],float up[3],float *fovy)
{
    const u32 cell=source_power_cell_victory_owner(level);
    const u32 looking=gk_sym_value("*camera-look-through-other*");
    if(!cell||(looking!=1u&&looking!=2u)||
       !source_hero_channel_typed(info,308u,"game-info")||
       !source_hero_channel_typed(cam,924u,"math-camera"))return false;
    const u32 slot=source_vs_word(info+300u),pid=source_vs_word(info+304u);
    const u32 other=source_scout_process(slot),st=gk_sym_value("othercam-running");
    const u32 yes=GK_SYMTAB_OFF+GK_SYM_SLOT;
    if(!pid||!source_hero_channel_typed(other,192u,"othercam")||
       source_vs_word(other+36u)!=pid||!source_hero_channel_typed(st,32u,"state")||
       source_vs_word(other+52u)!=st||source_vs_word(other+124u)!=10u||
       source_vs_word(other+172u)!=yes||source_vs_word(other+188u)!=yes||
       source_scout_process(source_vs_word(other+108u))!=cell||
       source_vs_word(other+112u)!=source_vs_word(cell+36u))return false;

    static const char prefix[]="fuel-cell-fuel-cell-victory";
    char clip[64];float frame;
    if(!source_hero_channel(cell,clip,&frame)||strncmp(clip,prefix,sizeof prefix-1u))return false;
    const char *suffix=clip+sizeof prefix-1u;
    if(*suffix&&(*suffix!='-'||suffix[1]<'2'||suffix[1]>'8'||suffix[2]))return false;

    /* othercam-running's live source is the collecting Cell's original
       camera cspace node, not the movie hero pose or a baked replacement. */
    const u32 a=source_vs_word(cell+112u);
    if(!source_hero_channel_typed(a,12u+11u*32u,"cspace-array")||
       source_vs_word(a)<=10u||source_vs_word(a+4u)<=10u)return false;
    const u32 bone=source_vs_word(a+28u+10u*32u);
    if(!source_vs_span(bone,80u))return false;
    float cspace[20];
    memcpy(cspace,gk_ee_base+bone,sizeof cspace);
    for(unsigned i=0;i<20u;++i)if(!isfinite(cspace[i]))return false;
    if(fabsf(cspace[15]-1.f)>.001f||cspace[16]<=0.f)return false;

    const u32 other_m=gk_sym_value("*camera-other-matrix*"),
              other_p=gk_sym_value("*camera-other-trans*"),
              other_f=gk_sym_value("*camera-other-fov*");
    if(!source_vs_span(other_m,64u)||!source_vs_span(other_p,16u)||
       !source_hero_channel_typed(other_f,4u,"bfloat")||
       source_vs_word(cam+8u)!=source_vs_word(other_f)||
       memcmp(gk_ee_base+cam+0x1acu,gk_ee_base+other_m,48u)||
       source_vs_word(cam+844u)!=source_vs_word(other_p)||
       source_vs_word(cam+852u)!=source_vs_word(other_p+8u))return false;
    /* Native update-camera can add its stock smush offset to eye Y.
       Prove the published position and orientation still come from
       this camera joint before using the already-updated math camera. */
    float srcpos[3],actual[3],rot[12];
    if(!source_vs_vector(other_p,srcpos)||!source_vs_vector(cam+844u,actual))return false;
    memcpy(rot,gk_ee_base+other_m,sizeof rot);
    for(unsigned i=0;i<3u;++i){
        if(fabsf(srcpos[i]-cspace[12u+i]/cspace[15])>.25f)return false;
        const float *q=cspace+4u*i;
        const float len=sqrtf(q[0]*q[0]+q[1]*q[1]+q[2]*q[2]);
        if(!isfinite(len)||!(len>.001f))return false;
        const float factor=(i==1u?1.f:-1.f)/len;
        for(unsigned j=0;j<3u;++j)
            if(!isfinite(rot[4u*i+j])||fabsf(rot[4u*i+j]-q[j]*factor)>.004f)return false;
        if(rot[4u*i+3u]!=0.f)return false;
    }
    if(!source_training_native_view(cam,fwd,up,fovy))return false;
    for(unsigned i=0;i<3u;++i)eye[i]=actual[i]/4096.f;
    return true;
}

#if JAK_TERRAIN_PACKED_VERTS && JAK_TERRAIN_SPARSE
/* 64965: build 20-byte GPU copies of the native Training terrain chunks.
 * A chunk is packed only if every texture coordinate is an exact s16
 * multiple of one power-of-two step and every colour is exactly
 * byte/255 as the builder wrote it; otherwise it keeps its float buffer. */
static bool source_training_uv_shift(const j3d_chunk *ch,int *shift)
{
    for(int s=0;s<=15;++s){
        const float k=ldexpf(1.f,s);
        bool ok=true;
        for(u32 v=0;v<ch->vcount&&ok;++v)
            for(unsigned j=0;j<2u;++j){
                const float x=ch->verts[v].texcoord[j]*k;
                if(!(x>=-32768.f&&x<=32767.f)||x!=truncf(x)){ok=false;break;}
            }
        if(ok){*shift=s;return true;}
    }
    return false;
}
enum { SOURCE_PACK_LINEAR_RESERVE=16u<<20 };
static void source_training_pack_vertices(void)
{
    packed_verts_release();
    unsigned packed=0,eligible=0,bytes=0,low_heap=0;
    for(int c=0;c<num_chunks&&c<MAX_CHUNKS;++c){
        const j3d_chunk *ch=chunks+c;
        /* Chunk 0's cloud UVs (source_training_cloud_tick) and the last
           chunk's pond surface (source_training_pond_tick) are rewritten
           every frame on the CPU; they keep their float buffers. */
        if(c==0||c==num_chunks-1)continue;
        if(!ch->verts||!ch->vcount||!ch->resident)continue;
        ++eligible;
        int shift=0;
        if(!source_training_uv_shift(ch,&shift))continue;
        bool colours=true;
        for(u32 v=0;v<ch->vcount&&colours;++v)
            for(unsigned j=0;j<3u;++j){
                const float x=ch->verts[v].color[j];
                const long b=lrintf(x*255.f);
                if(!(b>=0&&b<=255)||(float)b/255.f!=x){colours=false;break;}
            }
        if(!colours)continue;
        /* Keep the float copy for collision and keep a large reserve for
           the heroes, actors and effects that load after this point. A
           tight heap (Azahar's smaller grant) skips packing and draws the
           float buffers exactly as before. */
        const size_t need=sizeof(packed_vertex)*ch->vcount;
        if(linearSpaceFree()<need+SOURCE_PACK_LINEAR_RESERVE){++low_heap;continue;}
        packed_vertex *p=linearAlloc(need);
        if(!p){++low_heap;continue;}
        const float k=ldexpf(1.f,shift);
        for(u32 v=0;v<ch->vcount;++v){
            const vertex *src=ch->verts+v;
            memcpy(p[v].position,src->position,sizeof p[v].position);
            for(unsigned j=0;j<2u;++j)p[v].texcoord[j]=(s16)(src->texcoord[j]*k);
            for(unsigned j=0;j<3u;++j)p[v].color[j]=(u8)lrintf(src->color[j]*255.f);
            p[v].pad=0;
        }
        GSPGPU_FlushDataCache(p,sizeof(packed_vertex)*ch->vcount);
        packed_verts[c]=p;
        packed_uv_scale[c]=ldexpf(1.f,-shift);
        ++packed;
        bytes+=sizeof(packed_vertex)*ch->vcount;
    }
    gk_logf("SOURCE Training packed terrain chunks=%u/%u bytes=%u low_heap_skips=%u linear_free=%u",
            packed,eligible,bytes,low_heap,(unsigned)linearSpaceFree());
}
#endif
static u64 source_training_dispatch_work,source_training_previous_work;
#if JAK_BG3
/* The game's own ground inputs for this frame: *tfrag-work* frag-dists (the
 * tfrag detail distances the game set for this level) and the level's mood
 * itimes (time of day). Missing or non-finite values leave the frame off. */
static void source_bg3_gather(SourceBg3Frame *out,u32 level,u32 pp)
{
    static unsigned reported;
    unsigned why=0;
    out->valid=false;
    /* The level's bsp draw method (bsp.gc) sets the distances each frame
     * with the game's own update-subdivide-settings! before its tfrag
     * draws; the port does not run that method, so run the call here, as
     * it does: *subdivide-settings*, *math-camera*, the level's index (or
     * 3 under *artist-use-menu-subdiv*). Level index is at +12. */
    {
        static u32 subdiv;
        if(!subdiv)subdiv=gk_func_value("update-subdivide-settings!");
        const u32 settings=gk_sym_value("*subdivide-settings*"),cam=gk_sym_value("*math-camera*");
        if(subdiv&&pp&&source_vs_span(level,16u)&&source_vs_span(settings,4u)&&source_vs_span(cam,4u)){
            const u32 menu=gk_sym_value("*artist-use-menu-subdiv*");
            const u32 idx=menu&&menu!=GK_SYMTAB_OFF?3u:source_vs_word(level+12u);
            if(idx<=3u){
                const uint32_t args[8]={settings,cam,idx,0,0,0,0,0};
                (void)gk_callv((const void*)(uintptr_t)((uint32_t)(uintptr_t)gk_ee_base+subdiv),
                               gk_ee_base,pp,GK_SYMTAB_OFF,args);
            }
        }
    }
    const u32 work=gk_sym_value("*tfrag-work*");
    if(!source_vs_span(work,96u)||!source_vs_span(level,392u))why=1;
    else{
        memcpy(out->dists,gk_ee_base+work+80u,sizeof out->dists);
        for(unsigned i=0;i<4u;++i)
            if(!isfinite(out->dists[i])||out->dists[i]>=0.f)why=2;
        const u32 mood=source_vs_word(level+380u);       /* level mood */
        if(!why&&!source_vs_span(mood,1852u+64u))why=3;
        if(!why)memcpy(out->itimes,gk_ee_base+mood+1852u,sizeof out->itimes);
    }
    /* What lights the ground, once per level and every 600 frames: the
     * game clock (*time-of-day-context* time, hours), its erase colour and
     * sky flag, and the eight palette weights of the level's mood itimes
     * (red channel), so a dark level reads as night, as a mood that is not
     * updated (all zero) or as something else. */
    {
        static u32 last_level[2],count[2];
        const unsigned at=out!=&source_bg3_frame;
        if(!why&&(level!=last_level[at]||++count[at]%600u==0u)){
            last_level[at]=level;count[at]=0;
            const u32 ctx=gk_sym_value("*time-of-day-context*");
            float hours=-1.f;u32 erase=0,sky=0;
            if(source_vs_span(ctx,2108u)){
                memcpy(&hours,gk_ee_base+ctx+2076u,4);
                erase=source_vs_word(ctx+2084u);
                sky=source_vs_word(ctx+2104u);
            }
            unsigned w[8];
            for(unsigned c=0;c<8u;++c)w[c]=(unsigned)((u32)out->itimes[c/2u][(c%2u)*2u]&0xFFu);
            gk_logf("BG3 light level=%08lx time=%.2f erase=%08lx sky=%s weights=%u %u %u %u %u %u %u %u",
                    (unsigned long)level,hours,(unsigned long)erase,sky==GK_SYMTAB_OFF||!sky?"#f":"#t",
                    w[0],w[1],w[2],w[3],w[4],w[5],w[6],w[7]);
        }
    }
#if JAK_BG3_VIS
    /* The level's vis-bits, kept by the game's own camera update from the
     * level's VIS file (cam-update.gc, update-vis!) or copied from the bsp's
     * all-visible list when it has none; OpenGOAL's renderers cull the
     * ground's nodes with it (add-pc-port-background-data, the occlusion
     * string). A string of all zeros means the game has not filled it yet
     * (vis-clear at load): then nothing is culled by it. */
    {
        static unsigned vis_reported;
        out->vis_valid=false;
        const u32 bits=!why?source_vs_word(level+388u):0u;
        unsigned state=1; /* 1 no string, 2 empty, 0 used */
        if(bits&&source_vs_span(bits,2048u)){
            memcpy(out->vis,gk_ee_base+bits,2048u);
            u32 any=0;
            for(unsigned i=0;i<2048u&&!any;i+=4){u32 w;memcpy(&w,out->vis+i,4);any|=w;}
            out->vis_valid=any!=0;
            state=any?0:2;
        }
        if(!(vis_reported&(1u<<state))){
            vis_reported|=1u<<state;
            gk_logf("BG3 vis %s",state==0?"from the game's vis-bits":state==1?"missing: no vis-bits":"empty: vis-bits all clear");
        }
    }
#endif
    out->valid=!why;
    if(!(reported&(1u<<why))){
        reported|=1u<<why;
        gk_logf("BG3 inputs %s (dists %.1f %.1f %.1f %.1f m)",
                why==0?"from the game":why==1?"missing: tfrag-work or level":
                why==2?"missing: detail distances not set":"missing: level mood",
                out->dists[0]/4096.f,out->dists[1]/4096.f,
                out->dists[2]/4096.f,out->dists[3]/4096.f);
    }
}
#if JAK_BG3_LEVELS
/* Jak 1 level names (engine/level/level-info.gc) that have no hand-built
 * scene here. The index keeps each level its own stage number. */
static const char *const source_bg3_levels[]={
    "jungle","jungleb","misty","firecanyon","village2","sunken","sunkenb","swamp",
    "rolling","ogre","village3","snow","maincave","darkcave","robocave","lavatube",
    "citadel","finalboss"
#if JAK_BG3_HUB
    ,"village1","beach"
#endif
#if JAK_BG3_TRAINING
    ,"training"
#endif
#if JAK_TITLE_GAME
    ,"title"
#endif
    };
enum { SOURCE_BG3_LEVELS=sizeof source_bg3_levels/sizeof *source_bg3_levels };
static unsigned source_bg3_level_index(u32 sym)
{
    for(unsigned i=0;i<SOURCE_BG3_LEVELS;++i)
        if(sym&&sym==source_lv_symbol(source_bg3_levels[i]))return i;
    return SOURCE_BG3_LEVELS;
}
static const char *source_bg3_level_name(u32 sym)
{
    const unsigned i=source_bg3_level_index(sym);
    return i<SOURCE_BG3_LEVELS?source_bg3_levels[i]:0;
}
/* Looked up once per level per boot. */
static bool source_bg3_available(const char *name)
{
    static u32 checked,present;
    unsigned i=0;
    while(i<SOURCE_BG3_LEVELS&&strcmp(source_bg3_levels[i],name))++i;
    if(i>=SOURCE_BG3_LEVELS)return false;
    if(!(checked&(1u<<i))){
        char path[96];
        snprintf(path,sizeof path,"sdmc:/jak3ds/bg3/%s.bg3",name);
        FILE *f=fopen(path,"rb");
        if(f){fclose(f);present|=1u<<i;}
        checked|=1u<<i;
        gk_logf("BG3 %s file %s",name,f?"present":"absent");
    }
    return (present>>i)&1u;
}
#endif
#endif
#if JAK_BG3_LEVELS && JAK_BG3 && JAK_BG3_PREFETCH
/* A level the game is loading (status loading or loaded, not yet active)
 * that draws from a BG3 file: start reading that file now. *level* holds
 * up to three levels at group + 0x60 + 0xa30 j (name +0, status +16). */
static void source_bg3_prefetch_poll(void)
{
    static u32 frame;
    if ((++frame & 7u) != 0u) return; /* every 8th frame is enough */
    const u32 group = gk_sym_value("*level*"), lt = gk_type_offset("level");
    if (!lt || !source_vs_span(group, 4)) return;
    const u32 n = source_vs_word(group);
    if (!n || n > 3u) return;
    const u32 loading = source_lv_symbol("loading"), loaded = source_lv_symbol("loaded");
    for (u32 j = 0; j < n; ++j) {
        const u32 lv = group + 0x60u + 0xa30u * j;
        if (!source_vs_span(lv, 20u) || source_vs_word(lv - 4u) != lt) continue;
        const u32 st = source_vs_word(lv + 16u);
        if (st != loading && st != loaded) continue;
        const char *name = source_bg3_level_name(source_vs_word(lv));
        if (name && source_bg3_available(name)) bg3_prefetch(name, aff_loader_core);
    }
}
#endif
#ifndef JAK_OPENING_GAME
#define JAK_OPENING_GAME 0
#endif
#ifndef JAK_TITLE_GAME
#define JAK_TITLE_GAME 0
#endif
#if JAK_TITLE_GAME && !(JAK_OPENING_GAME && JAK_BG3_BOTH && JAK_DIRECT)
#error JAK_TITLE_GAME needs JAK_OPENING_GAME, JAK_BG3_BOTH and JAK_DIRECT
#endif
#if JAK_OPENING_GAME
bool gk_source_intro_owns_level_boundaries(void);
#if !JAK_GAME_CAMERA || !JAK_BG3_HUB
#error JAK_OPENING_GAME needs JAK_GAME_CAMERA and JAK_BG3_HUB
#endif
/* The level whose ground comes first when the game's two levels are not both
 * in memory. The game draws a level only while its display? (+372) is not #f,
 * special or special-vis (drawable-tree-array's draw method), so a level it
 * shows goes before one it only holds: through the first part of the opening
 * Jak already stands at Misty, which is loaded and not shown yet, and the
 * picture is Sandover. Of two shown levels it is Jak's own while the game's
 * camera is inside its bsp's bounding sphere, otherwise the one whose sphere
 * holds the camera, otherwise Jak's. The spheres and the camera are the
 * game's (bsp-header bsphere, drawable +16, and *math-camera* trans, both in
 * game units). */
static bool source_level_displayed(u32 lv)
{
    if(!source_vs_span(lv,440u))return false;
    const u32 d=source_vs_word(lv+372u);
    return d&&d!=GK_SYMTAB_OFF&&d!=source_lv_symbol("special")&&d!=source_lv_symbol("special-vis");
}
static bool source_level_holds_camera(u32 lv,const float cam[3])
{
    if(!source_vs_span(lv,48u))return false;
    const u32 bsp=source_vs_word(lv+44u);
    float sph[4];
    if(!source_vs_span(bsp,28u))return false;
    memcpy(sph,gk_ee_base+bsp+12u,sizeof sph);
    if(!isfinite(sph[0])||!isfinite(sph[1])||!isfinite(sph[2])||!(sph[3]>0.f))return false;
    float d=0.f;
    for(unsigned i=0;i<3u;++i){const float e=cam[i]-sph[i];d+=e*e;}
    return d<=sph[3]*sph[3];
}
static u32 source_camera_level(u32 own)
{
    const u32 group=gk_sym_value("*level*"),lt=gk_type_offset("level"),active=source_lv_symbol("active");
    const u32 c=gk_sym_value("*math-camera*");
    float cam[3];
    const bool have_cam=source_vs_span(c,860u)&&source_vs_vector(c+844u,cam);
    const bool own_shown=source_level_displayed(own);
    if(!lt||!source_vs_span(group,4u))return own;
    if(own_shown&&(!have_cam||source_level_holds_camera(own,cam)))return own;
    const u32 n=source_vs_word(group);
    if(!n||n>3u)return own;
    for(u32 j=0;j<n&&j<2u;++j){
        const u32 lv=group+0x60u+0xa30u*j;
        if(lv==own||!source_vs_span(lv,48u)||source_vs_word(lv-4u)!=lt||source_vs_word(lv+16u)!=active)continue;
        if(!source_level_displayed(lv)||(own_shown&&!source_level_holds_camera(lv,cam)))continue;
        static u32 logged;
        if(logged!=lv){
            logged=lv;
            gk_logf("SOURCE camera level %s (Jak's %s, %s)",gk_symbol_name(source_vs_word(lv)),
                    source_vs_span(own,4u)?gk_symbol_name(source_vs_word(own)):"none",
                    own_shown?"shown, but the camera is in the other":"not shown");
        }
        return lv;
    }
    return own;
}
#endif
/* Which levels the game holds and in what state, logged whenever that
 * changes: name and status of each *level* entry, *game-info* mode and
 * the level Jak is in. For the title (stand-in 1: title with village1
 * loaded but not displayed at title-start), the opening's Misty shots and
 * the Beach, it says what the game itself would draw at each point. */
static void source_level_census(void)
{
    static u32 last[3][3],last_n,last_mode,last_jak;
    const u32 group=gk_sym_value("*level*"),lt=gk_type_offset("level");
    if(!lt||!source_vs_span(group,4u))return;
    const u32 n=source_vs_word(group);
    if(n>3u)return;
    const u32 info=gk_sym_value("*game-info*"),actor=gk_sym_value("*target*");
    const u32 mode=source_vs_span(info,4u)?source_vs_word(info):0u;
    const u32 jak=source_vs_span(actor,476u)?source_vs_word(actor+472u):0u;
    u32 now[3][3]={{0}};
    bool same=n==last_n&&mode==last_mode&&jak==last_jak;
    for(u32 j=0;j<n;++j){
        const u32 lv=group+0x60u+0xa30u*j;
        if(source_vs_span(lv,376u)&&source_vs_word(lv-4u)==lt){now[j][0]=source_vs_word(lv);now[j][1]=source_vs_word(lv+16u);now[j][2]=source_vs_word(lv+372u);}
        same&=now[j][0]==last[j][0]&&now[j][1]==last[j][1]&&now[j][2]==last[j][2];
    }
    if(same)return;
    memcpy(last,now,sizeof last);last_n=n;last_mode=mode;last_jak=jak;
    char line[360];
    int k=snprintf(line,sizeof line,"LEVELS mode=%s jak=%08lx",gk_symbol_name(mode),(unsigned long)jak);
    for(u32 j=0;j<n&&k>0&&k<(int)sizeof line;++j)
        k+=snprintf(line+k,sizeof line-(size_t)k," [%lu %08lx %s %s display=%s]",(unsigned long)j,
                    (unsigned long)(group+0x60u+0xa30u*j),gk_symbol_name(now[j][0]),gk_symbol_name(now[j][1]),gk_symbol_name(now[j][2]));
    gk_logf("%s",line);
}
/* Jak held in the game's target-continue state (target-death.gc), which
 * waits after a load for each continue level to turn active and then,
 * while the level has vis data and *level* vis? is set, for its
 * all-visible? to leave 'loading, which only the camera's update-vis!
 * does once the VIS string for the camera's leaf has been read. Run 3's
 * Beach (a jump save) never let Jak move; this says which wait holds him:
 * every 300 frames he spends in that state, his level's all-visible?,
 * inside-boxes? and vis-info, and *level* vis? and play?. */
static void source_target_continue_watch(u32 actor,u32 level)
{
    static u32 resume,frames;
    if(!resume)resume=gk_sym_value("target-continue");
    if(!resume||resume==GK_SYMTAB_OFF)return;
    if(source_vs_word(actor+52u)!=resume&&source_vs_word(actor+72u)!=resume){frames=0;return;}
    if(frames++%300u!=0u||!source_vs_span(level,440u))return;
    const u32 group=gk_sym_value("*level*");
    const u32 av=source_vs_word(level+392u);
    const char *avs=av==source_lv_symbol("loading")?"loading":av==GK_SYMTAB_OFF?"#f":"#t";
    gk_logf("TARGET in target-continue frames=%lu level=%08lx status=%s all-visible=%s inside-boxes=%s "
            "force-all-visible=%s vis-info0=%08lx vis-self=%ld level-vis=%s level-play=%s",
            (unsigned long)frames,(unsigned long)level,
            source_vs_word(level+16u)==source_lv_symbol("active")?"active":"not-active",avs,
            source_vs_word(level+368u)==GK_SYMTAB_OFF?"#f":"#t",
            source_vs_word(level+396u)==GK_SYMTAB_OFF?"#f":"#t",
            (unsigned long)source_vs_word(level+404u),(long)(int32_t)source_vs_word(level+436u),
            source_vs_span(group,40u)&&source_vs_word(group+20u)!=GK_SYMTAB_OFF?"#t":"#f",
            source_vs_span(group,40u)&&source_vs_word(group+36u)!=GK_SYMTAB_OFF?"#t":"#f");
}
#if JAK_TITLE_GAME
static bool source_title_level(u32 lv)
{
    return source_vs_span(lv,20u)&&source_vs_word(lv)==source_lv_symbol("title")&&
           source_vs_word(lv+16u)==source_lv_symbol("active");
}
/* Before the title's camera has put the target in a level its
 * current-level is #f or 0; the title is then the one level there is. */
static u32 source_title_or_own_level(u32 own)
{
    if(source_vs_span(own,48u)&&own!=GK_SYMTAB_OFF)return own;
    const u32 group=gk_sym_value("*level*"),lt=gk_type_offset("level");
    for(u32 j=0;lt&&j<2u;++j){
        const u32 lv=group+0x60u+0xa30u*j;
        if(source_vs_span(lv,48u)&&source_vs_word(lv-4u)==lt&&source_title_level(lv))return lv;
    }
    return own;
}
#endif
#if JAK_BG3_BOTH
/* The other of the game's two levels (level0, level1), when it is active
 * and the port has its BG3 file; both are in the game's own order in
 * *level*. */
static u32 source_other_level(u32 own,const char **name)
{
    const u32 group=gk_sym_value("*level*"),lt=gk_type_offset("level"),active=source_lv_symbol("active");
    *name=0;
    if(!lt||!source_vs_span(group,4u))return 0;
    for(u32 j=0;j<2u;++j){
        const u32 lv=group+0x60u+0xa30u*j;
        if(lv==own||!source_vs_span(lv,440u)||source_vs_word(lv-4u)!=lt||source_vs_word(lv+16u)!=active)continue;
        const char *n=source_bg3_level_name(source_vs_word(lv));
        if(n&&source_bg3_available(n)){*name=n;return lv;}
    }
    return 0;
}
#if !JAK_OPENING_GAME
/* The game draws a level's ground unless its display? (+372) is #f,
 * special or special-vis (drawable-tree-array's draw method). */
static bool source_level_displayed(u32 lv)
{
    if(!source_vs_span(lv,440u))return false;
    const u32 d=source_vs_word(lv+372u);
    return d&&d!=GK_SYMTAB_OFF&&d!=source_lv_symbol("special")&&d!=source_lv_symbol("special-vis");
}
#endif
/* Which level's file has the ground Jak stands on: logged when the pair of
 * levels changes and every 1800 frames. */
static void source_ground_watch(const float player[3])
{
    static char seen[2][32];
    static u32 frames;
    const char *b=bg3_second.loaded?bg3_second.name:"";
    if(!strcmp(seen[0],bg3_level.name)&&!strcmp(seen[1],b)&&++frames%1800u!=0u)return;
    snprintf(seen[0],sizeof seen[0],"%s",bg3_level.name);
    snprintf(seen[1],sizeof seen[1],"%s",b);
    bg3_log_ground_under(&bg3_level,player);
    bg3_log_ground_under(&bg3_second,player);
}
#endif
static bool source_render_world(float t)
{
    if(!gk_ee_base||!boot_target)return false;
    WORLD_LAP(game);
    const u32 actor=gk_sym_value("*target*");
#if JAK_TITLE_GAME
    const u32 own_level=source_title_or_own_level(source_vs_word(actor+472));
#else
    const u32 own_level=source_vs_word(actor+472);
#endif
    const u32 info=gk_sym_value("*game-info*");
    /* Stay out of the original title and cinematic camera path. */
    if(!source_vs_span(actor,476)||source_vs_word(info)!=source_lv_symbol("play"))return false;
#if JAK_BG3_LEVELS && JAK_BG3 && JAK_BG3_PREFETCH
    source_bg3_prefetch_poll();
#endif
#if JAK_OPENING_GAME
    const u32 level=source_camera_level(own_level);
#else
    const u32 level=own_level;
#endif
    source_target_continue_watch(actor,source_vs_word(actor+472));
#if JAK_BG3_BOTH
    const char *other_name=0;
    const u32 other=source_other_level(level,&other_name);
#endif
    if(!source_vs_span(level,48)||source_vs_word(level+16)!=source_lv_symbol("active"))return false;
    const u32 level_name=source_vs_word(level), village=source_lv_symbol("village1"),
        beach=source_lv_symbol("beach"), training=source_lv_symbol("training");
    enum { TRAIN=1, VILLAGE=2, BEACH=3, GENERIC=40 }; /* 4..29 belong to the opening and title */
    unsigned stage=level_name==village?VILLAGE:level_name==beach?BEACH:level_name==training?TRAIN:0;
#if JAK_BG3_LEVELS && JAK_BG3
    /* Every other level draws its own ground from its BG3 file (built from
       the game's data), with no hand-built scene. */
    const char *generic_name=0;
    if(!stage&&(generic_name=source_bg3_level_name(level_name))&&source_bg3_available(generic_name))
        stage=GENERIC+source_bg3_level_index(level_name);
#if JAK_BG3_HUB
    /* Sandover and the Beach the same way as every later level: the ground
     * from their BG3 files and everything on it from the game itself (its
     * own actors, merc models, sky and sea), in place of the hand-built
     * scenes and their drawers. Without a file the hand-built scene stays. */
    if((stage==VILLAGE||stage==BEACH)&&(generic_name=source_bg3_level_name(level_name))&&
       source_bg3_available(generic_name))
        stage=GENERIC+source_bg3_level_index(level_name);
#endif
#if JAK_BG3_TRAINING
    /* Geyser Rock too: the game's own ground, actors, sky, sea and effects */
    if(stage==TRAIN&&(generic_name=source_bg3_level_name(level_name))&&source_bg3_available(generic_name))
        stage=GENERIC+source_bg3_level_index(level_name);
#endif
#endif
    if(!stage)return false;
#if JAK_BG3_BOTH
    /* a level the game has let go of gives its memory back before the next
       one is loaded */
    if(!other_name||stage<GENERIC)bg3_second_update(NULL,-1);
#endif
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
            gpu_drain();
            gk_logf("SOURCE hot scene: prior GPU frame drained");
            source_hero_eye_begin(false); /* Do not carry a previous level eye pair. */
#if JAK_BG3_BOTH
            bg3_keep=stage>=GENERIC;
#endif
            unloadLevel();
#if JAK_BG3_BOTH
            bg3_keep=false;
#endif
        }
        source_world_id=0;
#if JAK_BG3_LEVELS && JAK_BG3
        if(stage>=GENERIC){
            if(!bg3_load(generic_name)){source_world_rejected=(int)stage;return false;}
            source_waves=false;
            source_load_heroes();
            source_eco_hud_load();
            /* sceneRenderNative draws the level's own scene only with real_mode
             * set, which the hand-built scene loads set; a level reached with
             * none loaded before (Jungle from a save, or Sandover and the Beach
             * with JAK_BG3_HUB) otherwise got the boot test strips (run 3) */
            real_mode=true;
            goto source_scene_ready;
        }
#endif
        const char *file=stage==VILLAGE?"village1-opening.j3dl":stage==BEACH?"sentinel-beach-live.j3dl":"training-full-tfrag.j3dl";
#if JAK_VILLAGE_MIPS && JAK_TERRAIN_MIPS_RGBA8 && JAK_TERRAIN_MIPS && JAK_TRAINING_RGB8
        source_village_atlas_mips=stage==VILLAGE;
        const bool atlas_ok=source_world_inline_textures(file,NULL);
        source_village_atlas_mips=false;
        if(!atlas_ok){source_world_rejected=(int)stage;return false;}
#else
        if(!source_world_inline_textures(file,NULL)){source_world_rejected=(int)stage;return false;}
#endif
        snprintf(cfg_data,sizeof(cfg_data),"%s",file);
        vstream_on=false;cfg_window_active=false;
        const bool loaded=source_load_original_scene_data();
        if(!loaded){unloadLevel();source_world_rejected=(int)stage;return false;}
        source_waves=false;
        if(stage==BEACH)source_world_bind_waves();
        if(stage==TRAIN){
            /* The game's own ground (BG3) first: when it loads it draws the
               middle chunks, so their packed copy (5 MB of linear memory,
               which on the PC run left too little room for training.bg3
               once GAME.bg3 was in) is not made. */
#if JAK_BG3
            const bool bg3_ground=bg3_load("training");
#else
            const bool bg3_ground=false;
#endif
#if JAK_TERRAIN_PACKED_VERTS && JAK_TERRAIN_SPARSE
            if(!bg3_ground)source_training_pack_vertices();
#endif
            (void)bg3_ground;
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
        else if(stage==BEACH){source_money_load();source_crates_load();}
#if JAK_BG3_LEVELS && JAK_BG3
source_scene_ready:
#endif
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
#if JAK_BG3_BOTH
    if(stage>=GENERIC)bg3_second_update(other_name,aff_loader_core);
#endif
    const u32 c=gk_sym_value("*math-camera*");
    float player[3];
    GkEyeResult path=source_visible_camera(actor,c,walk_eye,player);
    float native_fwd[3],native_up[3],native_fovy;
    float ceremony_eye[3];
#if JAK_OPENING_GAME
    /* Run 4's opening (build Q): *math-camera* stayed at 0,0,0 through the
     * whole intro while *camera-combiner* moved, so every shot was refused.
     * The intro is sequenceA-village1 playing the spooled anim
     * sage-intro-sequence-a; its othercam (process-taskable.gc), while the
     * spool plays, copies the sequence's camera joint into
     * *camera-other-trans* and sets *camera-look-through-other*, and
     * update-camera then fills math-camera from camera-other, not from the
     * combiner (the combiner is in cam-fixed for the intro). So the
     * combiner is not the intro's camera, and the port does not take it.
     * Exactly 0,0,0 fits a camera joint whose bone was never computed:
     * OpenGOAL's vector<-cspace! returns zeros for a bone with w = 0, and
     * do-joint-math! skips a process whose draw status is hidden or no-anim.
     * This line says which it is; the shot stays refused until math-camera
     * holds the game's own camera. */
    const bool combiner_view=false;
    if(gk_source_intro_owns_level_boundaries()&&source_vs_span(c,860u)){
        float mt[3];
        static u32 seen;
        if(source_vs_vector(c+844u,mt)&&mt[0]==0.f&&mt[1]==0.f&&mt[2]==0.f&&seen++%300u==0u){
            const u32 info=gk_sym_value("*game-info*"),op=gk_sym_value("*camera-other-trans*");
            const u32 other=source_vs_span(info,308u)?source_scout_process(source_vs_word(info+300u)):0u;
            const bool oc=source_hero_channel_typed(other,192u,"othercam");
            const u32 seq=oc?source_scout_process(source_vs_word(other+108u)):0u;
            const u32 jix=oc?source_vs_word(other+124u):0u;
            u32 dstat=0xffffffffu,sstat=0xffffffffu,nj=0xffffffffu,bone=0u;
            float bw[4]={0};
            if(source_vs_span(seq,124u)){
                const u32 draw=source_vs_word(seq+116u),skel=source_vs_word(seq+120u),nl=source_vs_word(seq+112u);
                if(source_vs_span(draw,20u)){dstat=gk_ee_base[draw]; const u32 mg=source_vs_word(draw+12u);
                    if(source_vs_span(mg,20u))nj=source_vs_word(mg+16u);}
                if(source_vs_span(skel,4u))sstat=*(const uint16_t*)(gk_ee_base+skel);
                if(jix<256u&&source_vs_span(nl,12u+32u*(jix+1u))&&source_vs_word(nl)>jix){
                    bone=source_vs_word(nl+28u+32u*jix);
                    if(source_vs_span(bone,64u))memcpy(bw,gk_ee_base+bone+48u,16);
                }
            }
            float ot[3]={0};
            if(source_vs_span(op,16u))memcpy(ot,gk_ee_base+op,12);
            gk_logf("SOURCE opening camera empty (%lu): look-through-other=%ld other-trans=%.1f/%.1f/%.1f othercam=%s spooling=%s valid=%s "
                    "seq-draw-status=%02lx (hidden %d no-anim %d) seq-skel-status=%04lx (spool %d) joints=%ld cam-joint=%lu bone=%08lx bone-trans=%.1f/%.1f/%.1f/%.3f master-mode=%s",
                (unsigned long)seen,(long)(int32_t)gk_sym_value("*camera-look-through-other*"),ot[0]/4096.f,ot[1]/4096.f,ot[2]/4096.f,
                oc?"yes":"no",oc?gk_symbol_name(source_vs_word(other+188u)):"-",oc?gk_symbol_name(source_vs_word(other+172u)):"-",
                (unsigned long)dstat,(int)((dstat>>1)&1u),(int)((dstat>>2)&1u),(unsigned long)sstat,(int)((sstat>>5)&1u),
                (long)(int32_t)nj,(unsigned long)jix,(unsigned long)bone,bw[0]/4096.f,bw[1]/4096.f,bw[2]/4096.f,bw[3],
                gk_symbol_name(gk_sym_value("*master-mode*")));
        }
    }
    const bool victory_view=combiner_view||(stage==TRAIN&&
        source_victory_native_view(level,info,c,ceremony_eye,native_fwd,native_up,&native_fovy));
#else
    const bool victory_view=stage==TRAIN&&
        source_victory_native_view(level,info,c,ceremony_eye,native_fwd,native_up,&native_fovy);
#endif
    if(victory_view){
        const u32 root=source_vs_word(actor+108u);
        if(!source_vs_vector(root+12u,player))return false;
        for(unsigned i=0;i<3u;++i){
            player[i]/=4096.f;
            walk_eye[i]=ceremony_eye[i];
        }
        path=GK_EYE_NATIVE;
    }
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
#if !JAK_GAME_CAMERA
    /* the port's pull-in of its own follow camera against the hand-built
       Geyser Rock walls; the game's camera keeps itself clear */
    if(stage==TRAIN&&!victory_view)source_training_camera_clip(walk_eye,walk_tgt);
#endif
#if JAK_GAME_CAMERA
    /* every stage looks through the game's camera: its position, its
       camera-rot forward and up and its lens (math-camera) */
    const bool native_training_view=victory_view||
        (use_native&&source_training_native_view(c,native_fwd,native_up,&native_fovy));
    if(!native_training_view&&!victory_view){
        static u32 refused;
        if(refused++%600u==0u)gk_logf("SOURCE game camera refused: math-camera rotation or lens not usable (%lu)",
                                      (unsigned long)refused);
    }
#else
    const bool native_training_view=victory_view||((stage==TRAIN
#if JAK_BG3_LEVELS && JAK_BG3
         ||stage>=GENERIC
#endif
         )&&use_native&&source_training_native_view(c,native_fwd,native_up,&native_fovy));
#endif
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
#if JAK_TITLE_GAME
    if(source_title_level(level))show=0; /* the title's own Jak and Daxter are merc requests */
#endif
#if JAK_OPENING_GAME && JAK_MERC
    /* The opening's people, Jak among them, are the game's merc requests;
       where the game does not ask for him he is not in the shot. */
    if(gk_source_intro_owns_level_boundaries())show=0;
#endif
    uint32_t warp_draw=0;
    if(source_original_warp_draw(actor,&warp_draw)&&(source_vs_word(warp_draw)&SOURCE_WARP_DRAW_HIDDEN))show=0;
    source_hero_motion_live(show,player,actor);
    if(source_world_frames==0&&logFile){fprintf(logFile,"SOURCE VIEW visible heroes=%u camera-native=%u distance2=%.3f sidekick-pptr=%lx sidekick=%lx\n",show,use_native,distance,(unsigned long)source_vs_word(actor+204),(unsigned long)source_vs_word(source_vs_word(actor+204)));fflush(logFile);}
    /* Ownership and lifetime stay in the native game. A sleeping/unloaded
       Daxter is not animated as if he were present. */
    walk_active=true;
    if(stage==TRAIN)guide_tick(level,actor,info,show);
#if JAK_BG3
    if(stage==TRAIN
#if JAK_BG3_LEVELS
       ||stage>=GENERIC
#endif
       )source_bg3_gather(&source_bg3_frame,level,actor);
    else source_bg3_frame.valid=false;
#if JAK_BG3_BOTH
    source_bg3_frame2.valid=false;
    if(stage>=GENERIC){
        /* a level the game keeps in memory but does not show (display? #f or
           special: the drawable trees' draw method) is not drawn */
        if(!source_level_displayed(level))source_bg3_frame.valid=false;
        if(bg3_second.loaded&&source_level_displayed(other)){
            source_bg3_gather(&source_bg3_frame2,other,actor);
            source_bg3_second_first=other<level;
        }
        source_ground_watch(player);
    }
#endif
#if JAK_BG3_LEVELS
    source_bg3_generic=stage>=GENERIC;
#endif
#endif
    const bool first=source_world_frames==0;
    if(first)gk_logf("SOURCE render stage %lu: try to acquire frame",(unsigned long)stage);
    WORLD_LAP(setup);
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
    const u64 acquire_start=svcGetSystemTick();
    if(stage==TRAIN){
        /* Trace the two waits in SYNCDRAW separately, in their original order. */
        C3D_FrameSync();
        source_frame_vblank_ticks=svcGetSystemTick()-acquire_start;
    }
    const u8 begin_flags=stage==TRAIN||JAK_FRAME_PACE ? 0 : C3D_FRAME_SYNCDRAW;
#else
    const u8 begin_flags=JAK_FRAME_PACE ? 0 : C3D_FRAME_SYNCDRAW;
#endif
    if(!C3D_FrameBegin(begin_flags)){walk_active=false;return false;}
    WORLD_LAP(gpu_wait);
#if JAK_FRAME_PACE
    const u64 pace_begun=svcGetSystemTick();
#endif
    const u64 acquired=stage==TRAIN?svcGetSystemTick():0;
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
    source_frame_acquire_ticks=svcGetSystemTick()-acquire_start;
    {
        /* Previous command queue, including its display transfer. */
        const float ms=C3D_GetDrawingTime();
        const u32 us=ms>=0.f && ms<10000.f ? (u32)(ms*1000.f) : 0;
        if(stage==TRAIN)source_frame_queue_us=us;
        world_time_gpu_us+=us;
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
    WORLD_LAP(moving_scenery);
    int loaded_chars=num_chars;
    const bool extra_iris=stage==TRAIN&&source_iris_frame(level);
    const bool dax_loaded=chars[1].loaded;
    if(extra_iris&&show==1)chars[1].loaded=false;
    num_chars=extra_iris&&show?3:(int)show;
    source_white_draw=true;
    C3D_CullFace(GPU_CULL_NONE); /* authored J3DL mixes winding across draw groups */
    source_training_cull=stage==TRAIN;
    source_money_level=(stage==TRAIN||stage==BEACH)?level:0;
    source_beach_sky_active=stage==BEACH;
    source_hero_eye_begin(stage==TRAIN||stage==VILLAGE||stage==BEACH);
    sceneRenderNative(cfg_draws,t,native_training_view&&stage==source_world_id);
    source_hero_eye_end();
    source_eco_hud_draw(actor);
    WORLD_LAP(hud);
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
#if JAK_FRAME_PACE
    /* C3D_FRAME_SYNCDRAW waits for a new vblank at every frame's start, even
       when the frame before took several: up to 16.7 ms, 8.4 on average, of
       nothing. What it guards is that the picture swapped in at the last
       frame's end is on screen (a vblank has passed since the swap) before
       this frame's picture is copied over the buffer that was showing. The
       swap is made when the last frame's GPU work ends, which C3D_FrameBegin
       waited for. So the wait is kept only for a frame shorter than 18 ms
       from there (a full vblank period, 16.71 ms, and room for the swap's
       callback); every longer frame has had a vblank after the swap. The
       title, opening and menus keep their SYNCDRAW. */
    if(stage!=TRAIN&&svcGetSystemTick()-pace_begun<4826223ULL){
        WORLD_LAP(finish);
        C3D_FrameSync();
        WORLD_LAP(pace);
        ++source_pace_waits;
    }
#endif
    WORLD_LAP(finish);
#if defined(JAK_GPU_EARLY) && JAK_GPU_EARLY
    C3D_FrameEnd(gk_gpu_early_end_flags());
    gk_gpu_early_frame_done();
    gk_gpu_early_touch();
#else
    C3D_FrameEnd(0);
#endif
    WORLD_LAP(frame_end); /* with flags 0 this flushes the whole linear heap's cache for the GPU */
    if(acquired)source_training_previous_work=source_training_dispatch_work+svcGetSystemTick()-acquired;
    source_original_warp_draw_tick(actor);
    walk_active=false;
    ++source_world_frames;
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
    {
        char place[24];
        const char *n=gk_symbol_name(level_name);
        snprintf(place,sizeof place,"%s",n?n:"?");
        world_time_frame((int)stage,place,source_frame_cmd_words);
    }
#endif
    if(source_world_frames==1&&logFile){fprintf(logFile,"SOURCE VIEW first camera %.3f %.3f %.3f look %.3f %.3f %.3f\n",
          walk_eye[0],walk_eye[1],walk_eye[2],walk_tgt[0],walk_tgt[1],walk_tgt[2]);fflush(logFile);}
    return true;
}
