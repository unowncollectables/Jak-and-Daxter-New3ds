/* Isolated A/B harness, not used by the actual game. Use its real render
   path and the original camera assets; the player and scripts are unrelated
   to the static submission check and are deliberately not run. */
static void cull_private_picture_qa(void)
{
    const char *name="village1-opening.j3dl";
    if(!boot_target||!source_world_inline_textures(name,NULL)) {
        logLine("AB failure: no stage textures\n");
        return;
    }
    snprintf(cfg_data,sizeof cfg_data,"%s",name);
    vstream_on=false;
    lod_on=false;
    cfg_window_active=false;
    if(!loadRealData()||!source_sandover_ready){
        logLine("AB failure: the exact original stage did not bind\n");
        return;
    }
    const unsigned eligible=source_sandover_ready;
    char msg[180];
    snprintf(msg,sizeof msg,"AB stage loaded: chunks=%d draws=%lu verts=%lu eligible=%u\n",num_chunks,
               (unsigned long)real_total_draws,(unsigned long)real_total_verts,eligible);
    logLine(msg); fflush(logFile);
    sceneInitFlight();
    logLine("AB scene configured\n");fflush(logFile);
    num_chars=0;
    const unsigned parts[]={2,3,3,3};
    const unsigned frames[]={720,310,1120,1500};
    unsigned index=0,sp=0;
    bool debug=true;
    bool enabled=false,dirty=true;
    uint64_t cpu_sum=0;
    while(aptMainLoop()){
        hidScanInput();
        const u32 key=hidKeysDown();
        if(key&KEY_START)break;
        if(key&(KEY_A|KEY_RIGHT|KEY_LEFT)){
            if(key&KEY_A)enabled=!enabled;
            if(key&KEY_RIGHT)index=(index+1u)%4u;
            if(key&KEY_LEFT)index=(index+3u)%4u;
            dirty=true;sp=0;cpu_sum=0;source_sandover_skip_draws=source_sandover_skip_tris=source_sandover_frames=0;
        }
        if(!dirty){gspWaitForVBlank();continue;}
        const unsigned part=parts[index],artist=frames[index];
        if(!source_open_bc_begin(part)){logLine("AB failure: camera asset not loaded\n");break;}
        unsigned channel=0;
        for(unsigned i=0;i<opening_bc.h.cuts&&opening_bc.cuts[i].start<=artist;i++)channel=opening_bc.cuts[i].value;
        const struct opening_pose *pose=&opening_bc.poses[artist][channel];
        const float lens=pose->lens;
        for(unsigned i=0;i<3;++i){
            walk_eye[i]=pose->eye[i];
            walk_tgt[i]=pose->eye[i]+5.f*pose->direction[i];
            source_opening_up[i]=pose->up[i];
        }
        Mtx_PerspTilt(&projection,lens,C3D_AspectRatioTop,.15f,1000.f,false);
        if(debug){logLine("AB before begin\n");fflush(logFile);}
        if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW))continue;
        if(debug){logLine("AB after begin\n");fflush(logFile);}
        walk_active=true;source_opening_up_active=true;
        C3D_RenderTargetClear(boot_target,C3D_CLEAR_ALL,CLEAR_COLOR,0);
        C3D_FrameDrawOn(boot_target);
        C3D_CullFace(GPU_CULL_NONE);
        source_white_draw=true;
        source_sandover_ready=enabled?eligible:0u;
        const uint64_t tick=svcGetSystemTick();
        if(debug){logLine("AB before draws\n");fflush(logFile);}
        sceneRender(cfg_draws,0.f);
        if(debug){logLine("AB after draws\n");fflush(logFile);}
        cpu_sum+=svcGetSystemTick()-tick;
        walk_active=false;source_opening_up_active=false;source_white_draw=false;
        cmdbufFrameDone();
        C3D_FrameEnd(0);
        if(debug){logLine("AB first frame submitted\n");fflush(logFile);debug=false;}
        dirty=false;
        if(++sp==1u){
            snprintf(msg,sizeof msg,
                "AB part=%u artist=%u cull=%u n=%u skip_draws=%lu skip_tris=%lu cpu_ticks=%llu\n",
                part,artist,enabled,sp,(unsigned long)source_sandover_skip_draws,
                (unsigned long)source_sandover_skip_tris,(unsigned long long)cpu_sum);
            logLine(msg);fflush(logFile);
            cpu_sum=0;sp=0;source_sandover_skip_draws=source_sandover_skip_tris=source_sandover_frames=0;
        }
    }
    if(logFile)fflush(logFile);
}
