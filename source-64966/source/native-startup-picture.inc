/* Render only camera/actors from the original active pre-menu STR.
 * The stock title still owns START, the progress menu, STOP, and all state.
 * Asset preparation is owner-local. No encoded media ships in code. */
#include "native-title-prompt.inc"
extern bool gk_source_title_progress_panel(void);
extern bool gk_source_startup_position(unsigned *sequence,uint32_t *ticks);
extern void gk_source_startup_audio_frame_submitted(unsigned seq);
typedef struct { float eye[3],forward[3],up[3],fov; } StartupPose;
typedef struct { uint32_t count; float start,per_tick; uint32_t joint; } StartupPart;
typedef struct { char magic[4]; uint32_t version,parts;float anchor[3]; } StartupHeader;
_Static_assert(sizeof(StartupPose)==40&&sizeof(StartupPart)==16&&sizeof(StartupHeader)==24,"title archive layout");

static const char *const startup_scene_names[]={"ndi-intro","logo-intro","logo-intro-2","logo-loop"};
static const unsigned startup_part_count[]={4,3,15,17};
static struct {
    StartupPart part[17];
    unsigned offset[17];
    StartupPose pose[1100]; /* largest original sequence holds 987 poses */
    float anchor[3];
    int sequence,loaded_part;
    unsigned frames;
    uint32_t last_tick;
    bool ready;
} startup_picture={.sequence=-1,.loaded_part=-1};
static const unsigned startup_stage=29u;
static uint32_t startup_disabled;

struct StartupActor { const char *actor,*model; };
static const struct StartupActor startup_ndi_visual[]={
    {"ndi","ndi-lod0"},{"eichar","eichar-lod0"},{"sidekick","sidekick-lod0"}
};
static const struct StartupActor startup_logo_visual[]={
    {"logo","logo-english-lod0"},{"logo-black","logo-black-lod0"}
};

static bool source_startup_camera_load(unsigned s)
{
    char path[96];
    snprintf(path,sizeof path,"sdmc:/jak3ds/%s-startup-camera.j3tc",startup_scene_names[s]);
    FILE *f=fopen(path,"rb");
    if(!f)return false;
    StartupHeader h;
    bool ok=fread(&h,sizeof h,1,f)==1&&!memcmp(h.magic,"J3TC",4)&&h.version==1&&
            h.parts==startup_part_count[s];
    if(ok)for(unsigned a=0;a<3u;++a)if(!isfinite(h.anchor[a])||fabsf(h.anchor[a])>2000.f)ok=false;
    unsigned n=0;
    for(unsigned i=0;ok&&i<h.parts;++i){
        StartupPart m;
        ok=fread(&m,sizeof m,1,f)==1&&m.count>=2u&&m.count<=250u&&m.count<=1100u-n&&
          isfinite(m.start)&&isfinite(m.per_tick)&&m.start>=-18.f&&m.start<102400.f&&
          m.per_tick>=.01f&&m.per_tick<=.04f&&m.joint==(s==0u?3u:4u);
        if(ok&&i){
            const StartupPart *old=startup_picture.part+i-1u;
            ok=fabsf(m.start-(old->start+(old->count-1u)/old->per_tick))<.08f;
        }
        if(!ok)break;
        startup_picture.part[i]=m;startup_picture.offset[i]=n;
        ok=fread(startup_picture.pose+n,sizeof(StartupPose),m.count,f)==m.count;
        if(ok)for(unsigned j=0;j<m.count;++j){
            const StartupPose *p=startup_picture.pose+n+j;
            if(!isfinite(p->fov)||p->fov<.12f||p->fov>2.7f){ok=false;break;}
            for(unsigned a=0;a<3u;++a)
                if(!isfinite(p->eye[a])||fabsf(p->eye[a])>2000.f||
                   !isfinite(p->forward[a])||fabsf(p->forward[a])>1.02f||
                   !isfinite(p->up[a])||fabsf(p->up[a])>1.02f)ok=false;
        }
        n+=m.count;
    }
    ok=ok&&fgetc(f)==EOF&&!ferror(f);
    fclose(f);
    if(ok)memcpy(startup_picture.anchor,h.anchor,sizeof h.anchor);
    return ok;
}

static const struct StartupActor *source_startup_actors(unsigned seq,unsigned *n)
{
    if(!seq){*n=sizeof startup_ndi_visual/sizeof startup_ndi_visual[0];return startup_ndi_visual;}
    *n=seq==1u?2u:1u;
    /* The original title actor deactivates its black slave before LOI2. */
    return startup_logo_visual;
}


/* Restored 64896 coast readahead. The worker only reads the exact package
 * file; stream views and both original parsers remain on the main thread. */
static const char source_coast_path[]="sdmc:/jak3ds/title-village1-water.j3dl";
enum { SOURCE_TITLE_COAST_BYTES=8496762u };
static struct {
    Thread worker;
    unsigned char *bytes;
    bool attempted, parse, discard;
} source_coast_ahead;

static void source_coast_ahead_work(void *unused)
{
    (void)unused;
    FILE *f=fopen(source_coast_path,"rb");
    if(!f)return;
    unsigned char *raw=NULL;
    if(fseek(f,0,SEEK_END)==0&&ftell(f)==SOURCE_TITLE_COAST_BYTES&&
       fseek(f,0,SEEK_SET)==0&&(raw=malloc(SOURCE_TITLE_COAST_BYTES))&&
       fread(raw,1,SOURCE_TITLE_COAST_BYTES,f)==SOURCE_TITLE_COAST_BYTES&&
       !memcmp(raw,"J3DL",4)){
        source_coast_ahead.bytes=raw;
        raw=NULL;
    }
    free(raw);
    fclose(f);
}

static void source_coast_prefetch_start(void)
{
    if(source_coast_ahead.attempted||aff_loader_core<0)return;
    source_coast_ahead.attempted=true;
    source_coast_ahead.worker=threadCreate(source_coast_ahead_work,NULL,
        48u*1024u,0x31,aff_loader_core,false);
}

static bool source_coast_prefetch_join(bool block)
{
    if(!source_coast_ahead.worker)return true;
    if(threadJoin(source_coast_ahead.worker,block?UINT64_MAX:0)!=0)return false;
    threadFree(source_coast_ahead.worker);
    source_coast_ahead.worker=NULL;
    return true;
}

static void source_coast_prefetch_discard(bool block)
{
    source_coast_ahead.parse=false;
    source_coast_ahead.discard=true;
    if(!source_coast_prefetch_join(block))return;
    free(source_coast_ahead.bytes);
    source_coast_ahead.bytes=NULL;
    source_coast_ahead.discard=false;
}

static FILE *source_coast_prefetch_view(void)
{
    return source_coast_ahead.parse ?
        fmemopen(source_coast_ahead.bytes,SOURCE_TITLE_COAST_BYTES,"rb") : NULL;
}

static FILE *source_startup_coast_fopen(const char *path)
{
    if(source_coast_ahead.parse&&!strcmp(path,source_coast_path)){
        FILE *view=source_coast_prefetch_view();
        if(view)return view;
    }
    return fopen(path,"rb");
}

static void source_startup_picture_release(void)
{
    if(source_world_id==(int)startup_stage){
        C3D_FrameSync();gpu_drain();source_title_sky_release();unloadLevel();source_world_id=0;
        startup_picture.ready=false;startup_picture.sequence=-1;
    }
}

static bool source_startup_picture_setup(unsigned s)
{
    if(startup_disabled&(1u<<s))return false;
    const char *where="original camera";
    if(!source_startup_camera_load(s))goto fail;
    const bool same_stage=source_world_id==(int)startup_stage&&startup_picture.sequence>0&&s>0;
    if(!same_stage){
        if(source_world_id){C3D_FrameSync();gpu_drain();source_title_sky_release();unloadLevel();source_world_id=0;}
        const char *asset;
        /* This is the real coast consumer. If read-ahead is still
         * running, join it before ordinary IO so only one large copy
         * is live. On allocation/read/parse failure, keep disk fallback. */
        if(s&&!source_coast_ahead.discard&&source_coast_prefetch_join(true)&&source_coast_ahead.bytes){
            source_coast_ahead.parse=true;
            gk_logf("START COAST PREFETCH bytes=%u",SOURCE_TITLE_COAST_BYTES);
        }
        for(;;){
            const bool prefetched=source_coast_ahead.parse;
            bool ok;
            where="title textures";
            asset=s?"village1-opening.j3dl":"title-original-set.j3dl";
            if(s&&source_world_atlas_load("title-village1-water.j3dl",NULL,source_coast_prefetch_view())){
                asset="title-village1-water.j3dl";
                ok=true;
            }else{
                /* On a failed prefetched parse, release the extra buffer
                   and try the original coast from disk before its fallback. */
                if(prefetched){source_coast_prefetch_discard(false);continue;}
                /* A different asset doesn't need the prefetched bytes. */
                if(s)source_coast_prefetch_discard(false);
                ok=source_world_inline_textures(asset,NULL);
            }
            if(ok){
                source_world_id=(int)startup_stage;
                snprintf(cfg_data,sizeof cfg_data,"%s",asset);
                vstream_on=false;cfg_window_active=false;
                where="title geometry";
                ok=source_load_original_scene_data();
            }
            if(s)source_coast_prefetch_discard(false);
            if(ok)break;
            if(!prefetched)goto fail;
            /* Both FILE views have closed. Memory pressure or a bad read
             * must not strand the renderer with a partial buffered load. */
            source_startup_picture_release();
        }
        where="authored title horizon/material";
        if(!strcmp(asset,"title-village1-water.j3dl")&&!source_title_sky_prepare())goto fail;
        sceneInitFlight();
        unsigned n;
        const struct StartupActor *actors=source_startup_actors(s?1u:0u,&n);
        num_chars=(int)n;
        for(unsigned i=0;i<n;++i){
            Char *ch=chars+i;
            memset(ch,0,sizeof *ch);
            ch->name=actors[i].model;ch->apply_mtx=true;ch->t_override_on=true;ch->rate_div=1;ch->attach=-1;
            memcpy(ch->pos3,startup_picture.anchor,sizeof ch->pos3);
            mIdent(ch->invmain);
            char path[96];
            snprintf(path,sizeof path,"sdmc:/jak3ds/%s-startup.j3dm",actors[i].actor);
            where="actor mesh";
            if(!loadMercFor(ch,path,ch->name))goto fail;
            snprintf(path,sizeof path,"%s-startup.j3dl",actors[i].actor);
            where="actor textures";
            if(!source_world_inline_textures(path,ch))goto fail;
        }
    }
    if(s)source_coast_prefetch_discard(false);
    startup_picture.sequence=(int)s;
    startup_picture.loaded_part=-1;
    startup_picture.frames=0;
    return startup_picture.ready=true;
fail:
    if(s)source_coast_prefetch_discard(false);
    gk_logf("SOURCE original startup setup rejected seq=%u stage=%s chunks=%d",s,where,num_chunks);
    source_startup_picture_release();
    startup_disabled|=1u<<s;
    return false;
}

static bool source_startup_picture_transform(unsigned seq,unsigned part,float frame)
{
    unsigned n;
    const struct StartupActor *actors=source_startup_actors(seq,&n);
    const bool new_clip=(int)part!=startup_picture.loaded_part;
    if(new_clip)C3D_FrameSync();
    for(unsigned i=0;i<n;++i){
        Char *ch=chars+i;
        if(new_clip){
            AnimClip old={0};
            if(ch->anim_loaded){clipSnapshot(ch,&old);clipFree(&old);}
            ch->anim_loaded=false;ch->skinned_once=false;
            char path[96],name[64];
            snprintf(path,sizeof path,"sdmc:/jak3ds/%s-live-%s-%u.j3da",actors[i].actor,startup_scene_names[seq],part);
            snprintf(name,sizeof name,"%s-%s",actors[i].actor,startup_scene_names[seq]);
            if(!loadAnimFor(ch,path,name)||strcmp(ch->clip,name)||
               ch->frames!=(int)startup_picture.part[part].count||ch->fps<14.f||ch->fps>31.f)
                return false;
        }
        ch->t_override=frame/ch->fps;
    }
    if(new_clip&&seq==0u&&part==2u)source_coast_prefetch_start();
    startup_picture.loaded_part=(int)part;
    return true;
}

static bool source_render_startup_pose(unsigned seq,uint32_t tick,bool title_waiting)
{
    if(!boot_target||seq>=4u||tick>102400u)return false;
    if(!startup_picture.ready||startup_picture.sequence!=(int)seq)
        if(!source_startup_picture_setup(seq))return false;
    unsigned part=0;
    while(part+1<startup_part_count[seq]&&startup_picture.part[part+1].start<=(float)tick)part++;
    const StartupPart *p=startup_picture.part+part;
    const float frame=fminf(fmaxf(0.f,((float)tick-p->start)*p->per_tick),p->count-1.f);
    if(!source_startup_picture_transform(seq,part,frame)){
        gk_logf("SOURCE original startup pose rejected seq=%u part=%u",seq,part);
        startup_disabled|=1u<<seq;
        source_startup_picture_release();
        return false;
    }
    const unsigned sample=(unsigned)frame;
    const float weight=frame-(float)sample;
    const StartupPose *a=startup_picture.pose+startup_picture.offset[part]+sample;
    const StartupPose *b=weight>0.f?a+1:a;
    for(unsigned i=0;i<3u;++i){
        walk_eye[i]=a->eye[i]+(b->eye[i]-a->eye[i])*weight;
        walk_tgt[i]=walk_eye[i]+a->forward[i]+(b->forward[i]-a->forward[i])*weight;
        source_opening_up[i]=a->up[i]+(b->up[i]-a->up[i])*weight;
    }
    const C3D_Mtx before=projection;
    const bool title_coast=seq&&source_title_sky;
    Mtx_PerspTilt(&projection,a->fov+(b->fov-a->fov)*weight,C3D_AspectRatioTop,.15f,title_coast?4096.f:1000.f,false);
    if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW)){projection=before;return false;}
    C3D_RenderTargetClear(boot_target,C3D_CLEAR_ALL,0x000000ffu,0);
    C3D_FrameDrawOn(boot_target);
    walk_active=true;source_opening_up_active=true;
    const bool old_white=source_white_draw;
    source_white_draw=true;
    C3D_CullFace(GPU_CULL_NONE);
    unsigned visible_actors;
    (void)source_startup_actors(seq,&visible_actors);
    const int allocated_actors=num_chars;
    num_chars=(int)visible_actors;
    source_title_sky_active=title_coast;
    sceneRender(cfg_draws,0.f);
    source_title_sky_active=false;
    num_chars=allocated_actors;
    const uint32_t text=gk_sym_value("*common-text*");
    if(seq&&title_waiting&&text&&text!=GK_SYMTAB_OFF)source_draw_title_prompt(gs_last_frame());
    source_white_draw=old_white;source_opening_up_active=false;walk_active=false;
    cmdbufFrameDone();C3D_FrameEnd(0);projection=before;
    startup_picture.last_tick=tick;
    gk_source_startup_audio_frame_submitted(seq);
    if(++startup_picture.frames==1u)
        gk_logf("SOURCE original startup picture seq=%u part=%u tick=%lu",seq,part,(unsigned long)tick);
    return true;
}

#if JAK_TITLE_GAME
/* Stand-in 1: the title, from the company logo to the flyover behind PRESS
 * START, is the game's own: its spooled animations' camera joint, its logo
 * and character models (title.bg3), Sandover's ground when the game
 * displays it, its text and menu (JAK_DIRECT), all through
 * source_render_world. What stays here is the port's bottom-screen copy of
 * the menu and the start of each animation's sound with its first picture. */
static void source_title_game_tick(uint32_t atwait,const void *ee,uint32_t symtab)
{
    const uint32_t progress=gk_sym_value("*progress-process*");
    if(!progress||progress==GK_SYMTAB_OFF||!atwait)return;
    if(gk_call1((const void*)(gk_ee_base+atwait),ee,0,symtab,0))(void)gk_source_title_progress_panel();
}
static void source_title_game_drawn(void)
{
    static unsigned last=~0u;
    unsigned seq;uint32_t tick;
    if(!gk_source_startup_position(&seq,&tick))return;
    gk_source_startup_audio_frame_submitted(seq);
    if(seq!=last){
        last=seq;
        gk_logf("TITLE %s drawn from the game's own levels, tick=%lu",startup_scene_names[seq],(unsigned long)tick);
    }
}
#endif

static bool source_render_startup_picture(uint32_t atwait,const void *ee,uint32_t symtab)
{
    if(source_coast_ahead.discard)source_coast_prefetch_discard(false);
    if(gk_source_intro_owns_level_boundaries()){
        source_coast_prefetch_discard(false);
        if(startup_picture.ready)source_startup_picture_release();
        return false;
    }
    unsigned seq;uint32_t tick;
    const bool clock=gk_source_startup_position(&seq,&tick);
    const bool is_title=clock?seq>0u:startup_picture.ready&&startup_picture.sequence>0;
    const bool native_wait=is_title&&atwait&&
        gk_call1((const void*)(gk_ee_base+atwait),ee,0,symtab,0);
    const uint32_t progress=gk_sym_value("*progress-process*");
    if(progress&&progress!=GK_SYMTAB_OFF){
        source_coast_prefetch_discard(false);
        /* Mirror progress on the Journal, but leave the stock GS scene
         * (including the original PS2 menu) in charge of the top screen. */
        if(native_wait)(void)gk_source_title_progress_panel();
        return false;
    }
    return clock&&source_render_startup_pose(seq,tick,native_wait);
}
