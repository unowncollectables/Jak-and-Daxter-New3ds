/* Draw the original three-layer Eco dial after the ordinary scene. Its
 * time, type, visibility and sliding position stay owned by stock HUD. */
#include "gk-eco-meter-state.h"

static struct {
    bool tried, ready, logged;
    C3D_Tex art[3];
    vertex *quads;
} source_eco_hud;

static void source_eco_hud_load(void)
{
    if(source_eco_hud.tried)return;
    source_eco_hud.tried=true;
    FILE *asset=fopen("sdmc:/jak3ds/original-eco-hud.j3eh","rb");
    if(!asset)return;
    uint32_t layout[5];
    const unsigned dims[3]={32,32,128};
    unsigned ready=0;
    bool ok=fread(layout,sizeof layout,1,asset)==1&&layout[0]==0x4845334au&&
        layout[1]==1u&&layout[2]==dims[0]&&layout[3]==dims[1]&&layout[4]==dims[2];
    for(unsigned i=0;ok&&i<3;++i){
        const unsigned side=dims[i]; C3D_Tex *tex=source_eco_hud.art+i;
        if(!C3D_TexInit(tex,side,side,GPU_RGBA8)){ok=false;break;}
        ++ready;
        if(fread(tex->data,1,side*side*4u,asset)!=side*side*4u){ok=false;break;}
        C3D_TexSetWrap(tex,GPU_CLAMP_TO_EDGE,GPU_CLAMP_TO_EDGE);
        C3D_TexSetFilter(tex,GPU_LINEAR,GPU_LINEAR);
        C3D_TexFlush(tex);
    }
    ok=ok&&fgetc(asset)==EOF&&!ferror(asset);
    fclose(asset);
    if(ok){
        source_eco_hud.quads=(vertex*)linearAlloc(60u*sizeof(vertex));
        ok=source_eco_hud.quads!=NULL;
    }
    if(!ok){while(ready)C3D_TexDelete(source_eco_hud.art+--ready);return;}
    source_eco_hud.ready=true;
}

static void source_eco_hud_quad(vertex *dst,float x,float y,float side,float angle,
                               float r,float g,float b)
{
    const float c=cosf(angle),s=sinf(angle);
    static const float uv[6][2]={{0,0},{1,0},{0,1},{1,0},{1,1},{0,1}};
    for(unsigned i=0;i<6;++i){
        const float u=uv[i][0],v=uv[i][1], a=(u-.5f)*side,q=(v-.5f)*side;
        /* Pixel-space positions pass through the stock 3DS tilted
           orthographic projection. No raw NDC stretching or axis swap. */
        dst[i]=(vertex){{x+a*c-q*s,y+a*s+q*c,0.f},
                        {u,v},{r,g,b}};
    }
}

static bool source_eco_hud_place(uint32_t actor,GkEcoMeterState *meter,int32_t *shift)
{
    const uint32_t fact=source_vs_word(actor+140u);
    if(!source_vs_span(fact,56)||source_vs_word(fact+36u)==0u)return false;
    const uint32_t fact_type=gk_type_offset("fact-info-target");
    const uint32_t parts=gk_sym_value("*hud-parts*");
    const uint32_t state=gk_sym_value("*master-mode*");
    if(!fact_type||state!=source_lv_symbol("game")||
       !source_vs_span(fact,56)||source_vs_word(fact-4)!=fact_type||
       source_vs_word(fact)!=actor||!source_vs_span(parts,24))return false;
    const uint32_t next=gk_sym_value("*progress-process*");
    if(source_vs_span(next,40)&&source_vs_word(next+36))return false;
    const uint32_t power=source_vs_word(source_vs_word(parts+20u));
    const uint32_t hud_type=gk_type_offset("hud-power");
    if(!hud_type||!source_vs_span(power,160)||source_vs_word(power-4)!=hud_type||
       !source_vs_word(power+36))return false;
    const uint32_t hud_state=source_vs_word(power+72u);
    if(!source_vs_span(hud_state,4)||
       source_vs_word(hud_state)==source_lv_symbol("hud-hidden"))return false;
    const int32_t offset=(int32_t)source_vs_word(power+140u);
    if(offset < -128 || offset > 128)return false;

    const uint32_t display=gk_sym_value("*display*"),bank=gk_sym_value("*FACT-bank*");
    if(!source_vs_span(display,792)||!source_vs_span(bank,24))return false;
    float level;
    const uint32_t raw=source_vs_word(fact+40u); memcpy(&level,&raw,4);
    if(!gk_eco_meter_state(source_vs_word(fact+36u),level,
        source_vs_word(display+788u),source_vs_word(fact+44u),source_vs_word(fact+52u),
        source_vs_word(bank+20u),source_world_frames,meter))return false;
    *shift=offset;
    return true;
}

static void source_eco_hud_draw(uint32_t actor)
{
    if(!source_eco_hud.ready)return;
#if JAK_SPRITE
    /* The game's own HUD sprites (hud-power among them) drew this frame. */
    if(sprite_hud_owned())return;
#endif
    GkEcoMeterState state;
    int32_t shift;
    if(!source_eco_hud_place(actor,&state,&shift))return;
    const float hto=400.f/512.f, vto=240.f/448.f, turn=6.2831853f/65536.f;
    const float x=(435.f+(float)shift)*hto,y=(370.f+(float)shift)*vto;
    const float x_fill=(432.f+(float)shift)*hto,y_fill=(368.f+(float)shift)*vto;
    vertex *list=source_eco_hud.quads+30u*(source_world_frames&1u);
    const float r=fminf(1.f,state.rgb[0]/128.f),
                g=fminf(1.f,state.rgb[1]/128.f),b=fminf(1.f,state.rgb[2]/128.f);
    /* The original sprite sizes are related 2.5:2:3.2. Use the same
       proportions at 3DS-native size, with a consistent physical circle. */
    source_eco_hud_quad(list,x,y,34.f,0.f,1.f,100.f/128.f,63.f/128.f);
    for(unsigned i=0;i<3;++i)
        source_eco_hud_quad(list+6u*(i+1u),x_fill,y_fill,27.2f,state.native_slice_angle[i]*turn,r,g,b);
    source_eco_hud_quad(list+24,x,y,43.52f,0.f,1.f,1.f,1.f);
    GSPGPU_FlushDataCache(list,30u*sizeof(vertex));

    cmdbufGuard();
    C3D_Mtx m,pixel;
    Mtx_Identity(&m);
    Mtx_OrthoTilt(&pixel,0.f,400.f,240.f,0.f,0.f,1.f,true);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_projection,&pixel);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,&m);
    C3D_DepthTest(false,GPU_ALWAYS,GPU_WRITE_COLOR);
    C3D_AlphaTest(false,GPU_ALWAYS,0);
    C3D_CullFace(GPU_CULL_NONE);
    C3D_BufInfo *buffer=C3D_GetBufInfo();
    BufInfo_Init(buffer);
    BufInfo_Add(buffer,list,sizeof(vertex),3,0x210);
    C3D_TexEnv *env=C3D_GetTexEnv(0);
    C3D_TexEnvInit(env);
    C3D_TexEnvInit(C3D_GetTexEnv(1));
    C3D_TexEnvSrc(env,C3D_Both,GPU_TEXTURE0,GPU_PRIMARY_COLOR,0);
    C3D_TexEnvFunc(env,C3D_Both,GPU_MODULATE);
    C3D_AlphaBlend(GPU_BLEND_ADD,GPU_BLEND_ADD,GPU_SRC_ALPHA,GPU_ONE_MINUS_SRC_ALPHA,
                   GPU_ONE,GPU_ONE_MINUS_SRC_ALPHA);
    C3D_TexBind(0,source_eco_hud.art); C3D_DrawArrays(GPU_TRIANGLES,0,6);
    C3D_TexBind(0,source_eco_hud.art+1); C3D_DrawArrays(GPU_TRIANGLES,6,18);
    C3D_TexBind(0,source_eco_hud.art+2); C3D_DrawArrays(GPU_TRIANGLES,24,6);
    bound_tex_id=-2;
    applied_state=0xffffffffu;
    source_original_rgb_active=source_lake_color_active=false;
    if(!source_eco_hud.logged){
        source_eco_hud.logged=true;
        gk_logf("SOURCE original Eco dial uses gameplay timer: %lu ticks, %.3f fraction",
            (unsigned long)state.remaining,(double)state.fraction);
    }
}
