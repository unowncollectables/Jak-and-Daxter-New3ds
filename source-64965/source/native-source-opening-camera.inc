/* Authored camera track for the native Sequence A request only. */
struct opening_pose { float eye[3], direction[3], up[3], lens; };
struct opening_header { char magic[4];u32 version,count,fps,ticks,cuts,spans;float anchor[3]; };
struct opening_cue {u32 start,value;};
static struct opening_pose opening_poses[2579][2];
static struct opening_cue opening_cuts[10], opening_spans[22];
static float opening_anchor[3];
static int opening_sage_segment=-1;
static bool opening_sage_loaded;
static int opening_camera_result;
static bool source_read_opening_camera(void)
{
    if(opening_camera_result)return opening_camera_result==1;
    opening_camera_result=-1;
    FILE *file=fopen("sdmc:/jak3ds/saisa-camera.j3ca","rb");
    if(!file)return false;
    struct opening_header h;
    bool ok=sizeof h==40&&sizeof(struct opening_pose)==40&&fread(&h,sizeof h,1,file)==1&&
            !memcmp(h.magic,"J3CA",4)&&h.version==1&&h.count==2579&&h.fps==30&&h.ticks==1024&&
            h.cuts==10&&h.spans==22;
    if(ok)ok=fread(opening_cuts,sizeof opening_cuts,1,file)==1&&
             fread(opening_spans,sizeof opening_spans,1,file)==1&&
             fread(opening_poses,sizeof opening_poses,1,file)==1&&fgetc(file)==EOF&&!ferror(file);
    fclose(file);
    if(!ok)return false;
    if(opening_cuts[0].start!=0)return false;
    for(unsigned i=0;i<10;++i)
        if(opening_cuts[i].value>1||opening_cuts[i].start>=h.count||
           (i&&opening_cuts[i-1].start>=opening_cuts[i].start))return false;
    if(opening_spans[0].start!=0)return false;
    for(unsigned i=0;i<3;++i){if(!isfinite(h.anchor[i]))return false;opening_anchor[i]=h.anchor[i];}
    for(unsigned i=0;i<22;++i){
        const struct opening_cue *c=&opening_spans[i];
        if(c->start>=h.count||!c->value||c->value>250||c->value>h.count-c->start||
           (i&&(c->start<=opening_spans[i-1].start||
                c->start>opening_spans[i-1].start+opening_spans[i-1].value)))return false;
    }
    opening_camera_result=1;
    return true;
}
static void source_opening_sage_start(void)
{
    opening_sage_loaded=false;
    opening_sage_segment=-1;
    num_chars=1;
    skin_rate_init=false;
    Char *sage=chars;
    memset(sage,0,sizeof *sage);
    sage->name="sage-lod0";
    sage->attach=-1;
    sage->apply_mtx=true;
    sage->t_override_on=true;
    sage->rate_div=1;
    memcpy(sage->pos3,opening_anchor,sizeof opening_anchor);
    mIdent(sage->invmain);
    mIdent(sage->attach_off);
    opening_sage_loaded=loadMercFor(sage,"sdmc:/jak3ds/sage-intro.j3dm",sage->name)&&
                        source_world_inline_textures("sage.j3dl",sage);
    if(!opening_sage_loaded)sage->loaded=false;
}
static void source_opening_sage_pose(unsigned artist,uint32_t ticks)
{
    if(!opening_sage_loaded)return;
    Char *sage=chars;
    unsigned segment=0;
    for(unsigned i=1;i<22&&opening_spans[i].start<=artist;++i)segment=i;
    const struct opening_cue *span=opening_spans+segment;
    if(opening_sage_segment!=(int)segment)
    {
        if(sage->anim_loaded){
            AnimClip old={0};
            clipSnapshot(sage,&old);
            clipFree(&old);
        }
        sage->anim_loaded=false;
        sage->skinned_once=false;
        char path[96];
        snprintf(path,sizeof path,"sdmc:/jak3ds/sage-live-a-%u.j3da",segment);
        opening_sage_segment=segment;
        if(!loadAnimFor(sage,path,"sage-sage-intro-sequence-a")||
           sage->frames!=(int)span->value||sage->fps!=30.f) {
            if(sage->anim_loaded){
                AnimClip rejected={0};clipSnapshot(sage,&rejected);clipFree(&rejected);
            }
            sage->anim_loaded=false;
            gk_logf("SOURCE OPENING A cast unavailable segment=%u",segment);
            return;
        }
        gk_logf("SOURCE OPENING A authored Sage segment=%u artist=%lu",segment,(unsigned long)artist);
    }
    const float phase=(float)ticks/1024.f-(float)span->start/30.f;
    sage->t_override=fminf(fmaxf(0.f,phase),(span->value-1.f)/30.f);
}
static void source_draw_misty_original_sky(const struct opening_pose *pose);
static bool source_render_opening_a(float t)
{
    uint32_t ticks;
    if(!gk_source_opening_a_position(&ticks)||!boot_target||!source_read_opening_camera())return false;
    const uint64_t artist=(uint64_t)ticks*30u/1024u;
    if(artist>=2579)return false;
    unsigned channel=0;
    for(unsigned i=0;i<10&&opening_cuts[i].start<=artist;++i)channel=opening_cuts[i].value;
    const struct opening_pose *p=&opening_poses[artist][channel];
    if(!isfinite(p->lens)||p->lens<0.17f||p->lens>2.7f)return false;
    for(unsigned i=0;i<3;++i)
        if(!isfinite(p->eye[i])||!isfinite(p->direction[i])||!isfinite(p->up[i]))return false;
    /* The author's original cue turns on Misty at frame 1210. */
    const int stage=artist<1210?4:5;
    if(source_world_id!=stage)
    {
        if(source_world_rejected==stage)return false;
        if(source_world_id)unloadLevel();
        source_world_id=0;
        const char *file=stage==4?"village1-opening.j3dl":"misty-opening.j3dl";
        if(!source_world_inline_textures(file,NULL)){source_world_rejected=stage;return false;}
        snprintf(cfg_data,sizeof cfg_data,"%s",file);
        vstream_on=false;cfg_window_active=false;
        if(!source_load_original_scene_data()){unloadLevel();source_world_rejected=stage;return false;}
        source_waves=false;
        source_opening_sage_start();
        source_world_id=stage;source_world_frames=0;
        gk_logf("SOURCE OPENING A world=%s artist=%lu original camera=%u",
                file,(unsigned long)artist,channel);
    }
    for(unsigned i=0;i<3;++i){
        walk_eye[i]=p->eye[i];
        walk_tgt[i]=p->eye[i]+p->direction[i]*5.f;
        source_opening_up[i]=p->up[i];
    }
    source_opening_sage_pose((unsigned)artist,ticks);
    const C3D_Mtx old_projection=projection;
    Mtx_PerspTilt(&projection,p->lens,C3D_AspectRatioTop,0.15f,1000.f,false);
    walk_active=true;
    source_opening_up_active=true;
    if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW)){
        walk_active=false;source_opening_up_active=false;projection=old_projection;return false;
    }
    C3D_RenderTargetClear(boot_target,C3D_CLEAR_ALL,CLEAR_COLOR,0);
    C3D_FrameDrawOn(boot_target);
    /* The stock frame-1210 command displays Misty. Keep its own live
       mood sky behind the authored A geometry, as in the adjacent B/C shots. */
    if(stage==5)source_draw_misty_original_sky(p);
    source_white_draw=true;C3D_CullFace(GPU_CULL_NONE);
    const int keep=num_chars;
    if(!opening_sage_loaded||!chars[0].anim_loaded)num_chars=0;
    sceneRender(cfg_draws,t);
    num_chars=keep;
    source_white_draw=false;source_opening_up_active=false;walk_active=false;
    cmdbufFrameDone();C3D_FrameEnd(0);projection=old_projection;
    gk_source_opening_picture_submitted(0u,(unsigned)artist);
    if(++source_world_frames==1)gk_logf("SOURCE OPENING A camera eye %.3f %.3f %.3f first artist %lu",
               p->eye[0],p->eye[1],p->eye[2],(unsigned long)artist);
    return true;
}
