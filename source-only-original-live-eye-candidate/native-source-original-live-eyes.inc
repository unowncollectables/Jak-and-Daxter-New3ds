/* This is presentation only. The native actor retains the eye frame,
   target handle, blink state and original eye/face skeleton. */
#include "stock-live-eye.h"

typedef struct {
    bool ready, valid;
    unsigned draw[2], gpu[2];
    int original[2];
    GkStockEyePair last;
} SourceLiveEyeActor;

static SourceLiveEyeActor source_live_eye_actor[2];
static uint8_t source_live_eye_maps[4][1024];
static bool source_live_eye_inputs;

static void source_live_eye_stage(void)
{
    memset(source_live_eye_actor,0,sizeof source_live_eye_actor);
    source_live_eye_inputs=false;
    FILE *f=fopen("sdmc:/jak3ds/live-hero-eyes.j3le","rb");
    if(!f)return;
    uint32_t h[4];
    if(fread(h,sizeof h,1,f)==1&&h[0]==0x454c334au&&h[1]==1u&&h[2]==4u&&h[3]==1024u&&
       fread(source_live_eye_maps,1024,4,f)==4&&fgetc(f)==EOF&&!ferror(f))
        source_live_eye_inputs=true;
    fclose(f);
}

static uint32_t source_live_eye_word(void *unused,uint32_t p)
{
    (void)unused;
    return source_vs_word(p);
}

static bool source_live_eye_owned_draws(unsigned who)
{
    SourceLiveEyeActor *a=&source_live_eye_actor[who];
    Char *ch=chars+who;
    const unsigned expected[2][2]={{66,66},{45,45}};
    unsigned found=0;
    for(unsigned i=0;i<ch->dcount;++i){
        int side=ch->draws[i].eye_id;
        if(side<0||side>1)continue;
        unsigned bit=1u<<side;
        if(found&bit||ch->draws[i].index_count!=expected[who][side]||
           ch->draws[i].tex_id<0||(unsigned)ch->draws[i].tex_id>=tex_count_loaded)
            return false;
        found|=bit;
        a->draw[side]=i;
        a->original[side]=ch->draws[i].tex_id;
    }
    return found==3u&&a->original[0]!=a->original[1];
}

static void source_live_eye_frame(uint32_t target,unsigned show)
{
    if(!source_live_eye_inputs||show==0u||show>2u)return;
    const uint32_t native=gk_sym_value("*eye-control-array*");
    const uint32_t actor[2]={target,source_vs_word(source_vs_word(target+204u))};
    bool synced=false;
    for(unsigned who=0;who<show;++who){
        SourceLiveEyeActor *a=&source_live_eye_actor[who];
        Char *ch=&chars[who];
        GkStockEyePair now={0};
        if(!gk_stock_eye_read(source_live_eye_word,NULL,native,actor[who],&now)||
           !(now.eye[0].iris_scale>0.f&&now.eye[1].iris_scale>0.f)){
            if(a->ready&&a->valid){
                for(unsigned side=0;side<2;++side)ch->draws[a->draw[side]].tex_id=a->original[side];
                a->valid=false;
            }
            continue;
        }
        if(a->valid&&!memcmp(&now,&a->last,sizeof now))continue;
        if(!a->ready &&
           (tex_count_loaded>MAX_TEXTURES-2u||!source_live_eye_owned_draws(who)))continue;
        const GkStockEyeMap iris={source_live_eye_maps[0],16,16},
                           pupil={source_live_eye_maps[1],16,16},
                           lid={source_live_eye_maps[2u+who],16,16};
        uint8_t composed[2][GK_EYE_RGBA_BYTES];
        bool ok=true;
        for(unsigned side=0;side<2;++side)
            ok=ok&&gk_stock_eye_compose(&iris,&pupil,&lid,now.eye+side,now.blink,
                                      now.eye[0].lid_scale,composed[side]);
        if(!ok)continue;
        if(!a->ready){
            unsigned n=tex_count_loaded;
            if(!C3D_TexInit(bundle_tex+n,32,32,GPU_RGBA8))continue;
            if(!C3D_TexInit(bundle_tex+n+1u,32,32,GPU_RGBA8)){
                C3D_TexDelete(bundle_tex+n);continue;
            }
            for(unsigned side=0;side<2;++side){
                unsigned id=n+side;
                a->gpu[side]=id;
                C3D_TexSetWrap(bundle_tex+id,GPU_CLAMP_TO_EDGE,GPU_CLAMP_TO_EDGE);
                C3D_TexSetFilter(bundle_tex+id,GPU_LINEAR,GPU_LINEAR);
                tex_has_mips[id]=false;
            }
            tex_count_loaded+=2u;
            a->ready=true;
            gk_logf("SOURCE original live hero eyes actor %lu slot %lu and both animated draws bound",
                    (unsigned long)who,(unsigned long)now.slot);
        }else if(!synced){
            C3D_FrameSync();
            synced=true;
        }
        for(unsigned side=0;side<2;++side){
            C3D_Tex *tex=bundle_tex+a->gpu[side];
            memcpy(tex->data,composed[side],GK_EYE_RGBA_BYTES);
            C3D_TexFlush(tex);
            ch->draws[a->draw[side]].tex_id=(int)a->gpu[side];
        }
        a->last=now;
        a->valid=true;
    }
}
