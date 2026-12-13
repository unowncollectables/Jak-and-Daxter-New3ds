#include "gk-native-sparticle-blend.h"
#include <assert.h>
#include <stdio.h>
static GkSpGsPixel apply(uint64_t reg,GkSpGsPixel s,GkSpGsPixel d,bool clamp)
{
    GkSpGsBlend b={0};
    GkSpGsPixel result={0};
    assert(gk_sp_gs_blend_decode(reg,&b));
    gk_sp_gs_blend_pixel(&result,s,d,b,clamp);
    return result;
}
int main(void)
{
    const GkSpGsPixel src={{135,11,101},64},dst={{100,22,230},128};
    GkSpGsPixel p=apply(0x44u,src,dst,true);
    assert(p.rgb[0]==117&&p.rgb[1]==16&&p.rgb[2]==165&&p.alpha==64);
    p=apply(72,src,dst,true);
    assert(p.rgb[0]==167&&p.rgb[1]==27&&p.rgb[2]==255);
    p=apply(66,src,dst,true);
    assert(p.rgb[0]==32&&p.rgb[1]==16&&p.rgb[2]==179);
    p=apply(134,src,dst,true);
    assert(p.rgb[0]==0&&p.rgb[1]==0&&p.rgb[2]==0);
    p=apply(134,src,dst,false);
    assert(p.rgb[0]==206&&p.rgb[1]==245&&p.rgb[2]==141);
    p=apply((UINT64_C(128)<<32)|0x64,src,dst,true);
    assert(p.rgb[0]==135&&p.rgb[1]==11&&p.rgb[2]==101);
    p=apply(0x54,src,dst,true);
    assert(p.rgb[0]==135&&p.rgb[1]==11&&p.rgb[2]==101);
    GkSpGsBlend bad;
    assert(!gk_sp_gs_blend_decode(0xff,&bad));
    puts("PASS GS raw alpha scale, authored modes, signed floor and clamp versus wrap");
}
