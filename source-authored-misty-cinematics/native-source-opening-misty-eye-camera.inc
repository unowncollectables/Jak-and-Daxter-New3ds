/* The original B/C stream selects the exact actor rig, source camera
 * channel and artist frame; no game state, runtime actor, or playback
 * request is injected by this presentation layer. */
struct SourceOpenCast {
    const char *asset,*rig,*master;
};
static const struct SourceOpenCast opening_bc_models[5][5]={
    {
        {"bonelurker-opening-bc","bonelurker-lod0","bonelurker"},
        {"game-merc","eichar-lod0","eichar"},
        {"evilbro-opening-bc","evilbro-lod0","evilbro"},
        {"evilsis-opening-bc","evilsis-lod0","evilsis"},
        {"sidekick-human-opening-bc","sidekick-human-lod0","sidekick-human"},
    },{
        {"bonelurker-opening-bc","bonelurker-lod0","bonelurker"},
        {"game-merc","eichar-lod0","eichar"},
        {"game-merc","sidekick-lod0","sidekick"},
        {"darkecocan-opening-bc","darkecocan-lod0","darkecocan"},
        {"sidekick-human-opening-bc","sidekick-human-lod0","sidekick-human"},
    },{
        {"game-merc","eichar-lod0","eichar"},
        {"game-merc","sidekick-lod0","sidekick"},
        {"sage-intro","sage-lod0","sage"},
        {"fishermans-boat-opening","fishermans-boat-lod0","fishermans-boat"},
        {NULL,NULL,NULL},
    },{
        {"game-merc","eichar-lod0","eichar"},
        {"game-merc","sidekick-lod0","sidekick"},
        {"sage-intro","sage-lod0","sage"},
        {"fishermans-boat-opening","fishermans-boat-lod0","fishermans-boat"},
        {"assistant-opening","assistant-lod0","assistant"},
    },{
        {"game-merc","eichar-lod0","eichar"},
        {"game-merc","sidekick-lod0","sidekick"},
        {"sage-intro","sage-lod0","sage"},
        {"fishermans-boat-opening","fishermans-boat-lod0","fishermans-boat"},
        {NULL,NULL,NULL},
    }};
#include "native-original-misty-eyes.inc"
struct SourceOpenCamera {
    struct opening_header h;
    struct opening_cue cuts[31],spans[22];
    struct opening_pose poses[2601][2];
};
/* One camera buffer, reused across original adjacent streams. */
static struct SourceOpenCamera opening_bc;
static int opening_bc_camera_id=-1,opening_bc_pose_index=-1;
static bool opening_bc_camera_ok,opening_bc_cast_ok;
static const unsigned opening_bc_frames[5]={1286,2601,2031,2371,1531};
static const unsigned opening_bc_cuts[5]={11,31,17,25,7},opening_bc_spans[5]={11,22,17,20,13};
static const unsigned opening_bc_count[5]={5,5,4,5,4};
static const char *const opening_original_token[5]={"b","c","d1","d2","e"};
static const char *const opening_original_label[5]={"B","C","D1","D2","E"};
static const char *const opening_original_camera[5]={
    "sihis-b-camera","sihis-c-camera","saisd1-camera","saisd2-camera","saise-camera"
};
static const char *const opening_original_stage[5]={
    "misty-intro-bc.j3dl","misty-intro-c-memory-fit.j3dl",
    "village1-opening.j3dl","village1-opening.j3dl","village1-opening.j3dl"
};
static bool source_open_bc_begin(unsigned part)
{
    if(opening_bc_camera_id==(int)part)return opening_bc_camera_ok;
    opening_bc_camera_id=(int)part;
    opening_bc_camera_ok=false;
    char file_path[96];
    snprintf(file_path,sizeof file_path,"sdmc:/jak3ds/%s.j3ca",opening_original_camera[part]);
    FILE *f=fopen(file_path,"rb");
    if(!f)return false;
    struct opening_header *h=&opening_bc.h;
    bool ok=fread(h,sizeof *h,1,f)==1&&!memcmp(h->magic,"J3CA",4)&&h->version==1&&
        h->fps==30&&h->ticks==1024&&h->count==opening_bc_frames[part]&&
        h->cuts==opening_bc_cuts[part]&&h->spans==opening_bc_spans[part]&&
        fread(opening_bc.cuts,sizeof(opening_bc.cuts[0]),h->cuts,f)==h->cuts&&
        fread(opening_bc.spans,sizeof(opening_bc.spans[0]),h->spans,f)==h->spans&&
        fread(opening_bc.poses,sizeof(opening_bc.poses[0]),h->count,f)==h->count&&
        fgetc(f)==EOF&&!ferror(f);
    fclose(f);
    if(!ok)return false;
    for(unsigned i=0;i<3;++i)if(!isfinite(h->anchor[i]))return false;
    if(opening_bc.cuts[0].start||opening_bc.spans[0].start)return false;
    for(unsigned i=0;i<h->cuts;++i)
        if(opening_bc.cuts[i].value>1||opening_bc.cuts[i].start>=h->count||
           (i&&opening_bc.cuts[i].start<=opening_bc.cuts[i-1].start))return false;
    for(unsigned i=0;i<h->spans;++i){
        const struct opening_cue *c=opening_bc.spans+i;
        if(!c->value||c->value>250||c->start>=h->count||c->value>h->count-c->start||
           (i&&(c->start<=opening_bc.spans[i-1].start||
                c->start>opening_bc.spans[i-1].start+opening_bc.spans[i-1].value)))return false;
    }
    return opening_bc_camera_ok=true;
}
static bool source_open_bc_cast_load(unsigned part)
{
    num_chars=(int)opening_bc_count[part];skin_rate_init=false;opening_bc_pose_index=-1;
    bool all=true;
    for(unsigned i=0;i<opening_bc_count[part];++i)
    {
        const struct SourceOpenCast *a=opening_bc_models[part]+i;
        Char *ch=chars+i;
        memset(ch,0,sizeof *ch);
        ch->name=a->rig;ch->attach=-1;ch->apply_mtx=true;ch->rate_div=1;ch->t_override_on=true;
        memcpy(ch->pos3,opening_bc.h.anchor,sizeof opening_bc.h.anchor);
        mIdent(ch->invmain);mIdent(ch->attach_off);
        char p[96];
        snprintf(p,sizeof p,"sdmc:/jak3ds/%s.j3dm",a->asset);
        bool ok=loadMercFor(ch,p,a->rig);
        if(ok){
            if(!strcmp(a->asset,"game-merc")||!strcmp(a->asset,"sage-intro"))
                snprintf(p,sizeof p,"%s.j3dl",a->master);
            else snprintf(p,sizeof p,"%s.j3dl",a->asset);
            const unsigned base=tex_count_loaded;
            ok=source_world_inline_textures(p,ch);
            if(ok)source_opening_eyes_actor(i,part,a,base);
        }
        if(!ok)gk_logf("SOURCE opening %s missing original cast: %s",opening_original_label[part],a->master);
        if(!ok)all=false;
    }
    return all;
}
static bool source_open_bc_cast_pose(unsigned part,unsigned artist,uint32_t ticks)
{
    if(!opening_bc_cast_ok)return false;
    const struct opening_header *h=&opening_bc.h;
    unsigned segment=0;
    while(segment+1<h->spans&&opening_bc.spans[segment+1].start<=artist)++segment;
    const struct opening_cue *span=opening_bc.spans+segment;
    const float phase=fminf(fmaxf(0.f,(float)ticks/1024.f-(float)span->start/30.f),(span->value-1.f)/30.f);
    const bool changed=opening_bc_pose_index!=(int)segment;
    bool all=true,synced=false;
    unsigned eyes=0;
    for(unsigned i=0;i<opening_bc_count[part];++i)
    {
        Char *ch=chars+i;
        ch->t_override=phase;
        if(changed)
        {
            if(ch->anim_loaded){AnimClip old={0};clipSnapshot(ch,&old);clipFree(&old);}
            ch->anim_loaded=false;ch->skinned_once=false;
            char p[96],clip[88];
            const struct SourceOpenCast *a=opening_bc_models[part]+i;
            snprintf(p,sizeof p,"sdmc:/jak3ds/%s-live-%s-%u.j3da",a->master,opening_original_token[part],segment);
            snprintf(clip,sizeof clip,"%s-%s-intro-sequence-%s",a->master,
                     part<2?"sidekick-human":"sage",opening_original_token[part]);
            if(source_misty_eyes[i].known)
                (void)source_opening_eyes_segment(i,part,segment,a->master,span->start,span->value);
            if(!loadAnimFor(ch,p,clip)||ch->frames!=(int)span->value||ch->fps!=30.f
               ||strcmp(ch->clip,clip)!=0)
            {
                if(ch->anim_loaded){AnimClip bad={0};clipSnapshot(ch,&bad);clipFree(&bad);}
                ch->anim_loaded=false;all=false;
                gk_logf("SOURCE opening %s missing original clip for %s segment %u",opening_original_label[part],a->master,segment);
            }
        }
        if(!ch->anim_loaded)all=false;
        if(source_opening_eyes_frame(i,ch,artist,&synced))++eyes;
    }
    if(changed&&eyes)gk_logf("SOURCE original Misty eye layers part=%u segment=%u actors=%u artist=%u",
                              part,segment,eyes,artist);
    opening_bc_pose_index=(int)segment;
    if(changed&&all)gk_logf("SOURCE original opening %s %u: rendered-authored cast ready (%d)",opening_original_label[part],segment,num_chars);
    return all;
}
bool gk_source_opening_bc_position(unsigned *part,uint32_t *out);
static bool source_render_opening_bc(float t)
{
    unsigned part;
    uint32_t ticks;
    if(!boot_target||!gk_source_opening_bc_position(&part,&ticks)){
        source_opening_eyes_clear();return false;
    }
    if(part>=5||!source_open_bc_begin(part))return false;
    const unsigned artist=(unsigned)((uint64_t)ticks*30u/1024u);
    if(artist>=opening_bc.h.count)return false;
    unsigned channel=0;
    for(unsigned i=0;i<opening_bc.h.cuts&&opening_bc.cuts[i].start<=artist;++i)
        channel=opening_bc.cuts[i].value;
    const struct opening_pose *pose=opening_bc.poses[artist]+channel;
    for(unsigned i=0;i<3;++i)
        if(!isfinite(pose->eye[i])||!isfinite(pose->direction[i])||!isfinite(pose->up[i]))return false;
    if(!(isfinite(pose->lens)&&pose->lens>=.12f&&pose->lens<=2.7f))return false;
    /* The earlier original B/C camera packs omitted the live 3DS projection
       scale. Raw original rig comparisons confirmed scale .73603m per basis,
       whereas unified 3DS authored camera calibration is 1.10405. */
    const float lens=part<2?2.f*atanf(1.5f*tanf(pose->lens*.5f)):pose->lens;
    /* At the retail frame-2536 cut, the camera is on the exact Village
       shoreline facing Misty. The private pack contains unmodified
       geometry from both active levels plus the original shared ocean. */
    const bool c_closing_shot=part==1&&artist>=2536u;
    if(part==1&&((c_closing_shot&&(pose->eye[2]<300.f||pose->eye[2]>400.f))||
                 (!c_closing_shot&&pose->eye[2]<687.f)))return false;
    /* These release the Sage cast only where the actual source map is
       loaded. D2's original cameraB leaves Village for the real Beach at
       1246; E does likewise at 940. A separate authored Beach pass is
       required rather than painting Village geometry into those shots. */
    if((part==3&&artist>=1246u&&artist<1369u)||
       (part==4&&artist>=940u&&artist<1160u))return false;
    const int stage=c_closing_shot?11:6+(int)part;
    if(source_world_id!=stage)
    {
        if(source_world_rejected==stage)return false;
        if(source_world_id){
            C3D_FrameSync();
            unloadLevel();
        }
        source_opening_eyes_clear();
        source_training_background_clear();
        source_world_id=0;
        const char *file=c_closing_shot?"misty-c-original-village-shore.j3dl":opening_original_stage[part];
        if(!source_world_inline_textures(file,NULL)){source_world_rejected=stage;return false;}
        snprintf(cfg_data,sizeof cfg_data,"%s",file);
        vstream_on=false;cfg_window_active=false;source_hot_scene_load=true;
        const bool loaded=loadRealData();
        source_hot_scene_load=false;
        if(!loaded){unloadLevel();source_world_rejected=stage;return false;}
        const unsigned cells=source_original_scene_bind_bounds(0,num_chunks);
        if(part<2&&cells!=(unsigned)num_chunks){unloadLevel();source_world_rejected=stage;return false;}
        source_waves=false;
        sceneInitFlight();
        opening_bc_cast_ok=source_open_bc_cast_load(part);
        source_world_id=stage;source_world_frames=0;
        if(c_closing_shot)
            gk_logf("SOURCE original C swapped to Village and Misty shore at artist=%u",artist);
        gk_logf("SOURCE original opening %s map cells=%u complete-geometry=%u artist=%u",opening_original_label[part],cells,opening_bc_cast_ok,artist);
    }
    if(!source_open_bc_cast_pose(part,artist,ticks))return false;
    for(unsigned i=0;i<3;++i){
        walk_eye[i]=pose->eye[i];
        walk_tgt[i]=pose->eye[i]+5.f*pose->direction[i];
        source_opening_up[i]=pose->up[i];
    }
    const C3D_Mtx projection_before=projection;
    Mtx_PerspTilt(&projection,lens,C3D_AspectRatioTop,.15f,1000.f,false);
    walk_active=true;source_opening_up_active=true;
    if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW)){
        walk_active=source_opening_up_active=false;projection=projection_before;return false;
    }
    C3D_RenderTargetClear(boot_target,C3D_CLEAR_ALL,CLEAR_COLOR,0);
    C3D_FrameDrawOn(boot_target);
    if(part<2)source_draw_misty_original_sky(pose);
    C3D_CullFace(GPU_CULL_NONE);source_white_draw=true;
    /* The original B command reveals both siblings together at frame 385. */
    const bool original_reveal=part==0&&artist<385;
    if(original_reveal){chars[2].loaded=false;chars[3].loaded=false;}
    source_open_bc_cull=part<2;
    sceneRender(cfg_draws,t);
    source_open_bc_cull=false;
    if(original_reveal){chars[2].loaded=true;chars[3].loaded=true;}
    source_white_draw=false;source_opening_up_active=false;walk_active=false;
    cmdbufFrameDone();C3D_FrameEnd(0);projection=projection_before;
    if(++source_world_frames==1)
        gk_logf("SOURCE opening %s first authored picture artist=%u cam=%u eye=%.3f %.3f %.3f",opening_original_label[part],artist,channel,
                pose->eye[0],pose->eye[1],pose->eye[2]);
    return true;
}
