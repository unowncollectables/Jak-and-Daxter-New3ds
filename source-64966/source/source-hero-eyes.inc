/* With the game's merc requests (JAK_MERC) and the draw hook's own texture
 * uploads (JAK_TEX_UPLOAD), the game's own update-eyes draws every eye slot
 * (source_eyes_step) and merc eye draws use those rows. The VRAM model only
 * holds the textures update-eyes reads where the uploads come from the
 * game, so without JAK_TEX_UPLOAD the port's Jak and Daxter eye pass stays. */
#if JAK_MERC && JAK_TEX_UPLOAD
#define JAK_ALL_EYES 1
#else
#define JAK_ALL_EYES 0
#endif
/* The previous native submission selects which original hero pairs need
 * generation. This is not process-presence gating: only actual eye material
 * draw calls set the mask. One existing FrameBegin fence orders texture writes. */
static bool source_hero_eye_active, source_hero_eye_allocated;
static unsigned source_hero_eye_draws,source_hero_eye_previous,source_hero_eye_valid;
static C3D_Tex source_hero_eye_tex[4];
static uint32_t source_hero_eye_uploaded[4];
#if !JAK_ALL_EYES /* only the hook's own eye pass asks which pairs to draw */
static unsigned source_hero_eye_demand(void)
{
    return ((source_hero_eye_previous&3u)==3u?1u:0u)|
           ((source_hero_eye_previous&12u)==12u?2u:0u);
}
#endif
static unsigned source_hero_eye_morton(unsigned x,unsigned y)
{
    x&=7u;y&=7u;
    return (x&1u)|((y&1u)<<1)|((x&2u)<<1)|((y&2u)<<2)|((x&4u)<<2)|((y&4u)<<3);
}
static void source_hero_eye_begin(bool active)
{
    source_hero_eye_active=active;source_hero_eye_draws=0;source_hero_eye_valid=0;
#if JAK_ALL_EYES
    /* the eye rows belong to source_eyes_step, which asks for them each frame */
    if(!active){source_hero_eye_previous=0;return;}
#else
    if(!active){source_hero_eye_previous=0;gs_hero_eye_request(0,0);return;}
#endif
    for(unsigned i=0;i<4;++i){
        uint32_t seq=0;
        const uint32_t *p=gs_hero_eye_pixels(i>>1,i&1,&seq);
        if(!p)continue;
        if(!source_hero_eye_allocated){
            for(unsigned j=0;j<4;++j){
                if(!C3D_TexInit(&source_hero_eye_tex[j],32,32,GPU_RGBA8)){
                    while(j)C3D_TexDelete(&source_hero_eye_tex[--j]);
                    return;
                }
                C3D_TexSetWrap(&source_hero_eye_tex[j],GPU_CLAMP_TO_EDGE,GPU_CLAMP_TO_EDGE);
                C3D_TexSetFilter(&source_hero_eye_tex[j],GPU_LINEAR,GPU_LINEAR);
            }
            source_hero_eye_allocated=true;
        }
        if(source_hero_eye_uploaded[i]!=seq){
            uint8_t *d=source_hero_eye_tex[i].data;
            for(unsigned y=0;y<32;++y)for(unsigned x=0;x<32;++x){
                const uint32_t v=p[32*y+x]; unsigned a=v>>24;
                const unsigned at=4u*(64u*((y>>3)*4u+(x>>3))+source_hero_eye_morton(x,y));
                d[at]=(uint8_t)(a>=128?255:2*a);d[at+1]=v>>16;d[at+2]=v>>8;d[at+3]=v;
            }
            C3D_TexFlush(&source_hero_eye_tex[i]);
            source_hero_eye_uploaded[i]=seq;
        }
        source_hero_eye_valid|=1u<<i;
    }
}
static int source_hero_eye_material(const Char* ch,int eye)
{
    if(!source_hero_eye_active||eye<0||eye>1)return -1;
    const unsigned actor=ch==&chars[0]?0u:ch==&chars[1]?1u:2u;
    if(actor>=2u||strcmp(ch->name,actor?"sidekick-lod0":"eichar-lod0"))return -1;
    return (int)(2u*actor+(unsigned)eye);
}
static void source_hero_eye_end(void)
{
    source_hero_eye_previous=source_hero_eye_draws;
    source_hero_eye_active=false;
}
