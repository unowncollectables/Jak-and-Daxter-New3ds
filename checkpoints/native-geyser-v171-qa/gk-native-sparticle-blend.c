#include "gk-native-sparticle-blend.h"

/* PS2 GS ALPHA selectors and scale: see PCSX2 GSRegs/GSDrawScanline,
 * and OpenGOAL v0.3.6 sparticle_launcher.cpp for stock override values. */
bool gk_sp_gs_blend_decode(uint64_t reg,GkSpGsBlend *blend)
{
    const GkSpGsBlend b={
        .a=(uint8_t)(reg&3u),.b=(uint8_t)((reg>>2)&3u),
        .c=(uint8_t)((reg>>4)&3u),.d=(uint8_t)((reg>>6)&3u),
        .fixed_alpha=(uint8_t)(reg>>32)
    };
    if(!blend||b.a>2u||b.b>2u||b.c>2u||b.d>2u)return false;
    *blend=b;
    return true;
}
static int color(unsigned selector,int from,int under)
{
    switch(selector){case 0:return from;case 1:return under;default:return 0;}
}
/* Explicit arithmetic right shift by seven, with no host-specific
 * right shift of a negative signed integer. */
static int gs_scale(int product)
{
    return product<0?-((-product+127)/128):product/128;
}
void gk_sp_gs_blend_pixel(GkSpGsPixel *out,GkSpGsPixel s,GkSpGsPixel d,
                           GkSpGsBlend b,bool color_clamp)
{
    const int weight=b.c==0u?s.alpha:b.c==1u?d.alpha:b.fixed_alpha;
    for(unsigned i=0;i<3;++i){
        const int src=s.rgb[i],dst=d.rgb[i];
        const int a=color(b.a,src,dst),bb=color(b.b,src,dst),dd=color(b.d,src,dst);
        const int v=gs_scale((a-bb)*weight)+dd;
        out->rgb[i]=color_clamp?(v<0?0:v>255?255:(uint8_t)v):(uint8_t)v;
    }
    out->alpha=s.alpha;
}
