/* Render a live level only after the original GOAL level is active and owned
   by the native target. This reads the existing builder's private J3DL mesh
   and uses the game's camera; it never creates a player or switches levels. */
static int source_world_id;
static int source_world_rejected;
static unsigned source_world_frames;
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
static bool source_world_inline_textures(const char *name)
{
    char path[96];
    snprintf(path,sizeof(path),"sdmc:/jak3ds/%s",name);
    FILE *f=fopen(path,"rb");
    if(!f)return false;
    char magic[4];
    u32 vers,count;
    bool ok=fread(magic,1,4,f)==4&&!memcmp(magic,"J3DL",4)&&
            fread(&vers,4,1,f)==1&&vers==3&&fread(&count,4,1,f)==1&&count>0&&count<=MAX_TEXTURES;
    unsigned bytes=0;
    if(ok)for(unsigned i=0;i<count;++i)
    {
        u16 w,h;u8 fmt,mip;u32 n;
        if(fread(&w,2,1,f)!=1||fread(&h,2,1,f)!=1||fread(&fmt,1,1,f)!=1||
           fread(&mip,1,1,f)!=1||fread(&n,4,1,f)!=1||!source_vs_side(w)||
           !source_vs_side(h)||fmt!=4||mip||n!=(u32)w*h*4u||n>10u*1024u*1024u-bytes)
        {ok=false;break;}
        C3D_Tex *t=&bundle_tex[i];
        if(!C3D_TexInit(t,w,h,GPU_RGBA8)){ok=false;break;}
        ++tex_count_loaded;
        bytes+=n;
        if(fread(t->data,1,n,f)!=n){ok=false;break;}
        C3D_TexSetWrap(t,GPU_REPEAT,GPU_REPEAT);
        C3D_TexSetFilter(t,GPU_LINEAR,GPU_LINEAR);
        C3D_TexFlush(t);
        tex_has_mips[i]=false;
    }
    fclose(f);
    if(!ok)
    {
        while(tex_count_loaded)C3D_TexDelete(&bundle_tex[--tex_count_loaded]);
        return false;
    }
    textures_loaded=true;
    return true;
}
static bool source_render_world(float t)
{
    if(!gk_ee_base||!boot_target)return false;
    const u32 actor=gk_sym_value("*target*");
    if(!source_vs_span(actor,476))return false;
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
        if(source_world_id)unloadLevel();
        source_world_id=0;
        const char *file=stage==VILLAGE?"village1-opening.j3dl":stage==BEACH?"sentinel-beach-live.j3dl":"training-live.j3dl";
        if(!source_world_inline_textures(file)){source_world_rejected=(int)stage;return false;}
        snprintf(cfg_data,sizeof(cfg_data),"%s",file);
        vstream_on=false;cfg_window_active=false;
        if(!loadRealData()){unloadLevel();source_world_rejected=(int)stage;return false;}
        source_world_id=(int)stage;
        source_world_frames=0;
        Mtx_PerspTilt(&projection,C3D_AngleFromDegrees(60.f),C3D_AspectRatioTop,0.5f,900.0f,false);
        sceneInitFlight();
        if(logFile){fprintf(logFile,"SOURCE VIEW stage=%u mesh=%lu tex=%lu draws=%lu\n",
               stage,(unsigned long)real_total_verts,(unsigned long)tex_count_loaded,(unsigned long)real_total_draws);fflush(logFile);}
    }
    const u32 c=gk_sym_value("*math-camera*");
    float e[3],f[3];
    if(!source_vs_span(c,924)||!source_vs_vector(c+844,e)||!source_vs_vector(c+0x20c,f))return false;
    float len=f[0]*f[0]+f[1]*f[1]+f[2]*f[2];
    if(len<0.25f||len>2.0f)return false;
    for(unsigned j=0;j<3;++j){walk_eye[j]=e[j]/4096.0f;walk_tgt[j]=walk_eye[j]+f[j]*8.0f;}
    walk_active=true;
    if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW)){walk_active=false;return false;}
    C3D_RenderTargetClear(boot_target,C3D_CLEAR_ALL,CLEAR_COLOR,0);
    C3D_FrameDrawOn(boot_target);
    sceneRender(cfg_draws,t);
    cmdbufFrameDone();
    C3D_FrameEnd(0);
    walk_active=false;
    ++source_world_frames;
    if(source_world_frames==1&&logFile){fprintf(logFile,"SOURCE VIEW first camera %.3f %.3f %.3f look %.3f %.3f %.3f\n",
          walk_eye[0],walk_eye[1],walk_eye[2],walk_tgt[0],walk_tgt[1],walk_tgt[2]);fflush(logFile);}
    return true;
}
