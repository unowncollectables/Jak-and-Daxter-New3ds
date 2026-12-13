/* Render a live level only after the original GOAL level is active and owned
   by the native target. This reads the existing builder's private J3DL mesh
   and uses the game's camera; it never creates a player or switches levels. */
static int source_world_id;
static int source_world_rejected;
static unsigned source_world_frames;
enum { SOURCE_WAVE_ARCHIVE=0x21000,SOURCE_WAVE_END=0x42000,SOURCE_WAVE_SLOT=2048,
       SOURCE_WAVE_PHASES=64,SOURCE_WAVE_INDEX_COUNT=1152 };
static bool source_waves;
static unsigned source_wave_last=0xffffffffu;
/* The final metadata range owns the private 64-frame archive and is never
   a draw call. The original single nearshore range references just one
   immutable phase; all other terrain ranges stay intact. */
static void source_world_bind_waves(void)
{
    source_waves=false;
    source_wave_last=0xffffffffu;
    if(num_chunks!=1)return;
    j3d_chunk *c=chunks;
    if(c->dcount!=75||c->icount!=SOURCE_WAVE_END)return;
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
    source_waves=true;
}
static void source_world_wave_frame(void)
{
    if(!source_waves)return;
    const unsigned phase=(source_world_frames/2u)%SOURCE_WAVE_PHASES;
    if(phase==source_wave_last)return;
    source_wave_last=phase;
    chunks[0].draws[2].index_start=SOURCE_WAVE_ARCHIVE+phase*SOURCE_WAVE_SLOT;
    if((phase==0||phase==16||phase==32||phase==48)&&source_world_frames<128&&logFile)
    {
        fprintf(logFile,"SOURCE VIEW wave phase=%u first=%lu indices=%lu\n",phase,
           (unsigned long)chunks[0].draws[2].index_start,(unsigned long)chunks[0].draws[2].index_count);
        fflush(logFile);
    }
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
static bool source_world_inline_textures(const char *name,Char *model)
{
    char path[96];
    snprintf(path,sizeof(path),"sdmc:/jak3ds/%s",name);
    FILE *f=fopen(path,"rb");
    if(!f)return false;
    char magic[4];
    u32 vers,count;
    bool ok=fread(magic,1,4,f)==4&&!memcmp(magic,"J3DL",4)&&
            fread(&vers,4,1,f)==1&&vers==3&&fread(&count,4,1,f)==1&&count>0&&count<=MAX_TEXTURES;
    const unsigned base=tex_count_loaded;
    if(ok&&count>MAX_TEXTURES-base)ok=false;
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
        C3D_TexSetWrap(t,GPU_REPEAT,GPU_REPEAT);
        C3D_TexSetFilter(t,GPU_LINEAR,GPU_LINEAR);
        C3D_TexFlush(t);
        tex_has_mips[base+i]=false;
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
    textures_loaded=true;
    return true;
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
    if(loadMercFor(jak,"sdmc:/jak3ds/game-merc.j3dm",jak->name)&&
       loadAnimFor(jak,"sdmc:/jak3ds/eichar-lod0.j3da","eichar-stance-loop")&&
       source_world_inline_textures("eichar.j3dl",jak))
    {
        source_hero_count=1;
        if(loadMercFor(dax,"sdmc:/jak3ds/game-merc.j3dm",dax->name)&&
           loadAnimFor(dax,"sdmc:/jak3ds/sidekick-lod0.j3da","sidekick-stance-loop")&&
           source_world_inline_textures("sidekick.j3dl",dax))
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
#include "native-source-boundary-eye.inc"
#include "native-source-training-effects.inc"
#include "native-source-training-ripple.inc"
#include "native-source-training-iris.inc"
#include "native-source-training-money.inc"
#include "native-source-training-crates.inc"
#include "native-source-training-power-cell.inc"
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
        source_hot_scene_load=changing;
        const bool loaded=loadRealData();
        source_hot_scene_load=false;
        if(!loaded){unloadLevel();source_world_rejected=(int)stage;return false;}
        source_waves=false;
        if(stage==BEACH)source_world_bind_waves();
        if(stage==TRAIN){
            const unsigned cells=source_training_background_bind();
            if(cells)gk_logf("SOURCE authored Geyser static geometry: %u spatial chunks",cells);
            source_training_effects_bind();
            source_training_pond_bind();
        }
        source_load_heroes();
        if(stage==TRAIN){source_iris_load();source_money_load();source_crates_load();source_power_cell_load();}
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
    if(path==GK_EYE_BAD)return false;
    const bool use_native=path==GK_EYE_NATIVE;
    float distance=0.f;
    for(unsigned j=0;j<3;++j){const float d=player[j]-walk_eye[j];distance+=d*d;}
    walk_tgt[0]=player[0];walk_tgt[1]=player[1]+1.25f;walk_tgt[2]=player[2];
    if(stage==TRAIN)source_training_camera_clip(walk_eye,walk_tgt);
    unsigned show=source_hero_state(actor);
    if(source_world_frames==0&&logFile){fprintf(logFile,"SOURCE VIEW visible heroes=%u camera-native=%u distance2=%.3f sidekick-pptr=%lx sidekick=%lx\n",show,use_native,distance,(unsigned long)source_vs_word(actor+204),(unsigned long)source_vs_word(source_vs_word(actor+204)));fflush(logFile);}
    /* Ownership and lifetime stay in the native game. A sleeping/unloaded
       Daxter is not animated as if he were present. */
    walk_active=true;
    const bool first=source_world_frames==0;
    if(first)gk_logf("SOURCE render stage %lu: try to acquire frame",(unsigned long)stage);
    if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW)){walk_active=false;return false;}
    if(first)gk_logf("SOURCE render stage %lu: acquired frame",(unsigned long)stage);
    C3D_RenderTargetClear(boot_target,C3D_CLEAR_ALL,CLEAR_COLOR,0);
    C3D_FrameDrawOn(boot_target);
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
    source_native_visual_actor=show?actor:0;
    sceneRender(cfg_draws,t);
    source_native_visual_actor=0;
    source_money_level=0;
    source_training_cull=false;
    if(first)gk_logf("SOURCE render stage %lu: recorded draws",(unsigned long)stage);
    source_white_draw=false;
    num_chars=loaded_chars;
    chars[1].loaded=dax_loaded;
    cmdbufFrameDone();
    C3D_FrameEnd(0);
    walk_active=false;
    ++source_world_frames;
    if(source_world_frames==1&&logFile){fprintf(logFile,"SOURCE VIEW first camera %.3f %.3f %.3f look %.3f %.3f %.3f\n",
          walk_eye[0],walk_eye[1],walk_eye[2],walk_tgt[0],walk_tgt[1],walk_tgt[2]);fflush(logFile);}
    return true;
}
