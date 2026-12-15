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
static unsigned source_hero_count;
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
    if(loadMercFor(jak,"sdmc:/jak3ds/eichar-opening-bc.j3dm",jak->name)&&
       loadAnimFor(jak,"sdmc:/jak3ds/eichar-training.j3da","eichar-stance-loop")&&
       source_world_inline_textures("eichar-opening-bc.j3dl",jak))
    {
        source_hero_count=1;
        if(loadMercFor(dax,"sdmc:/jak3ds/sidekick-opening-bc.j3dm",dax->name)&&
           loadAnimFor(dax,"sdmc:/jak3ds/sidekick-training.j3da","sidekick-stance-loop")&&
           source_world_inline_textures("sidekick-opening-bc.j3dl",dax))
            source_hero_count=2;
    }
    if(logFile){fprintf(logFile,"SOURCE VIEW hero meshes=%u\n",source_hero_count);fflush(logFile);}
}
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
static bool source_render_world(float t)
{
    if(!gk_ee_base||!boot_target)return false;
    const u32 actor=gk_sym_value("*target*");
    const u32 info=gk_sym_value("*game-info*");
    /* Stay out of the original title and cinematic camera path. */
    if(!source_vs_span(actor,476)||source_vs_word(info)!=source_lv_symbol("play"))return false;
    const u32 level=source_vs_word(actor+472);
    if(!source_vs_span(level,48)||source_vs_word(level+16)!=source_lv_symbol("active"))return false;
    /* The stock intro already sets play while its actors are in Village,
       so a generic play/level match can replace a cutscene on a frame
       where its camera is not ready. Open only the proven Training route. */
    const u32 training=source_lv_symbol("training");
    if(!training||source_vs_word(level)!=training)return false;
    uint32_t film_ticks;
    unsigned film_scene;
    if(gk_source_opening_a_position(&film_ticks)||
       gk_source_opening_bc_position(&film_scene,&film_ticks))return false;
    enum { TRAIN=1 };
    const unsigned stage=TRAIN;
    if(source_world_id!=(int)stage)
    {
        if(source_world_rejected==(int)stage)return false;
        if(source_world_id){C3D_FrameSync();unloadLevel();}
        source_world_id=0;
        const char *file="training-full-tfrag.j3dl";
        if(!source_world_inline_textures(file,NULL)){source_world_rejected=(int)stage;return false;}
        snprintf(cfg_data,sizeof(cfg_data),"%s",file);
        vstream_on=false;cfg_window_active=false;
        if(!loadRealData()){unloadLevel();source_world_rejected=(int)stage;return false;}
        source_training_background_clear();
        const unsigned frustum_cells=stage==TRAIN?source_original_scene_bind_bounds(0,num_chunks):0;
        gk_logf("SOURCE live Training conservative cull cells=%u",frustum_cells);
        source_load_heroes();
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
    /* Training's logic can be active before the native camera exposes
       a valid basis. Always take the target position from its walkable
       native actor; a presentation-only orbit follows it until the
       game's camera reports a valid pose in this level. */
    const uint32_t root=source_vs_word(actor+108u);
    float player[3];
    if(!source_vs_span(root,44)||!source_vs_vector(root+12u,player)){
        static bool logged_bad_target;
        if(!logged_bad_target){
            logged_bad_target=true;
            const u32 cp=source_vs_word(info+104u);
            gk_logf("SOURCE live Training missing native target actor=%08lx root=%08lx xyz=%08lx/%08lx/%08lx state=%08lx next=%08lx flags=%08lx allvis=%08lx",
                (unsigned long)actor,(unsigned long)root,(unsigned long)source_vs_word(root+12u),
                (unsigned long)source_vs_word(root+16u),(unsigned long)source_vs_word(root+20u),
                (unsigned long)source_vs_word(actor+52u),(unsigned long)source_vs_word(actor+72u),
                (unsigned long)source_vs_word(cp+8u),(unsigned long)source_vs_word(level+392u));
        }
        return false;
    }
    for(unsigned j=0;j<3;++j)player[j]/=4096.f;
    const u32 c=gk_sym_value("*math-camera*");
    float e[3]={0.f,0.f,0.f},f[3]={0.f,0.f,0.f};
    const bool vectors=source_vs_span(c,924)&&source_vs_vector(c+844,e)&&source_vs_vector(c+0x20c,f);
    const float len=f[0]*f[0]+f[1]*f[1]+f[2]*f[2];
    const bool camera_ready=vectors&&len>=.25f&&len<=2.f;
    float distance=0.f;
    if(camera_ready)for(unsigned j=0;j<3;++j){
        e[j]/=4096.f;
        const float dx=player[j]-e[j];distance+=dx*dx;
    }
    const bool use_native=camera_ready&&distance>=4.f&&distance<=250.f&&e[1]>=player[1]+.75f;
    if(use_native)for(unsigned j=0;j<3;++j)walk_eye[j]=e[j];
    else{
        float yaw=0.f,q[4];
        memcpy(q,gk_ee_base+root+28u,sizeof q);
        const float norm=q[0]*q[0]+q[1]*q[1]+q[2]*q[2]+q[3]*q[3];
        if(norm>.8f&&norm<1.2f)
            yaw=atan2f(2.f*(q[3]*q[1]+q[0]*q[2]),1.f-2.f*(q[1]*q[1]+q[2]*q[2]));
        const float h=camera_ready?sqrtf(f[0]*f[0]+f[2]*f[2]):0.f;
        const float dx=h>.05f?f[0]/h:sinf(yaw);
        const float dz=h>.05f?f[2]/h:cosf(yaw);
        walk_eye[0]=player[0]-7.5f*dx;
        walk_eye[1]=player[1]+4.f;
        walk_eye[2]=player[2]-7.5f*dz;
    }
    if(!source_world_frames)
        gk_logf("SOURCE initial Training camera guest=%08lx native-basis=%u native-view=%u target-root=%08lx",
                (unsigned long)c,camera_ready,use_native,(unsigned long)root);
    walk_tgt[0]=player[0];walk_tgt[1]=player[1]+1.25f;walk_tgt[2]=player[2];
    unsigned show=source_hero_state(actor);
    if(source_world_frames==0&&logFile){fprintf(logFile,"SOURCE VIEW visible heroes=%u camera-native=%u distance2=%.3f sidekick-pptr=%lx sidekick=%lx\n",show,use_native,distance,(unsigned long)source_vs_word(actor+204),(unsigned long)source_vs_word(source_vs_word(actor+204)));fflush(logFile);}
    /* Ownership and lifetime stay in the native game. A sleeping/unloaded
       Daxter is not animated as if he were present. */
    walk_active=true;
    if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW)){walk_active=false;return false;}
    C3D_RenderTargetClear(boot_target,C3D_CLEAR_ALL,CLEAR_COLOR,0);
    C3D_FrameDrawOn(boot_target);
    int loaded_chars=num_chars;
    num_chars=(int)show;
    const bool old_white=source_white_draw;
    source_white_draw=true;
    source_open_bc_cull=stage==TRAIN;
    C3D_CullFace(GPU_CULL_NONE); /* authored J3DL mixes winding across draw groups */
    sceneRender(cfg_draws,t);
    source_open_bc_cull=false;
    source_white_draw=old_white;
    num_chars=loaded_chars;
    cmdbufFrameDone();
    C3D_FrameEnd(0);
    walk_active=false;
    ++source_world_frames;
    if(stage==TRAIN&&(source_world_frames==1||source_world_frames%120u==0))
        gk_logf("SOURCE live Training target=(%.4f,%.4f,%.4f) frame=%u owns-level=1",
            player[0],player[1],player[2],source_world_frames);
    if(source_world_frames==1&&logFile){fprintf(logFile,"SOURCE VIEW first camera %.3f %.3f %.3f look %.3f %.3f %.3f\n",
          walk_eye[0],walk_eye[1],walk_eye[2],walk_tgt[0],walk_tgt[1],walk_tgt[2]);fflush(logFile);}
    return true;
}
