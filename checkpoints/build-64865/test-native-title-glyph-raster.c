/* Source-only fixture for original GS text alpha, crop, and source gating. */
#include "gs_raster.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

uint32_t gs_vram_gen=1;
static int available=1;
static uint32_t texel=0xff2ac374u;
int gs_tex0_available(uint64_t tex0){ return available&&(tex0&1u); }
int gs_decode_tex0(uint64_t tex0,uint32_t *dst,uint32_t *w,uint32_t *h)
{
    if(!gs_tex0_available(tex0))return 0;
    *w=*h=8;
    for(unsigned i=0;i<64u;++i)dst[i]=texel;
    return 1;
}
static uint8_t rgba[GS_RASTER_W*GS_TITLE_TEXT_H*4];
static uint8_t rgb[GS_RASTER_W*GS_RASTER_H*3];
static gs_frame f;
static void setup(unsigned psm,unsigned alpha)
{
    memset(&f,0,sizeof f);
    f.frame_w=320;f.frame_h=240;f.draws=1;f.verts=3;
    f.draws_buf[0]=(gs_draw){.first=0,.count=3,.tme=1,.abe=1,
        .tex0=1ull|((uint64_t)psm<<20)|(3ull<<26)|(3ull<<30)|(1ull<<34),.clamp=5};
    for(unsigned i=0;i<3;i++){
        f.verts_buf[i].x=i==1?30.f:20.f;
        f.verts_buf[i].y=i==2?150.f:138.f;
        f.verts_buf[i].r=f.verts_buf[i].g=f.verts_buf[i].b=128;
        f.verts_buf[i].a=alpha;
    }
}
static int any_alpha(void)
{
    for(unsigned i=3;i<sizeof rgba;i+=4)if(rgba[i])return 1;
    return 0;
}
int main(void)
{
    setup(0x24,64);
    gs_raster_title_overlay(&f,rgba);
    assert(any_alpha());
    const uint8_t *const o=rgba+4*((140-GS_TITLE_TEXT_Y)*GS_RASTER_W+62);
    assert(o[0]==0x74&&o[1]==0xc3&&o[2]==0x2a&&o[3]>=126&&o[3]<=128);
    /* The existing RGB fallback remains unchanged and has no extra overlay. */
    gs_raster_frame(&f,rgb,0);
    const uint8_t *const p=rgb+3*(140*GS_RASTER_W+62);
    assert(p[0]>=56&&p[0]<=58&&p[1]>=96&&p[1]<=98&&p[2]>=20&&p[2]<=22);
    f.draws_buf[0].tex0=(f.draws_buf[0].tex0&~(63ull<<20))|(0x2cull<<20);
    gs_raster_title_overlay(&f,rgba);
    assert(any_alpha());
    f.draws_buf[0].tme=0;gs_raster_title_overlay(&f,rgba);assert(!any_alpha());
    setup(0,128);gs_raster_title_overlay(&f,rgba);assert(!any_alpha());
    setup(0x24,128);available=0;gs_raster_title_overlay(&f,rgba);assert(!any_alpha());
    available=1;f.draws_buf[0].first=GS_MAX_VERTS;gs_raster_title_overlay(&f,rgba);assert(!any_alpha());
    puts("PASS original GS title font alpha/crop, unchanged legacy RGB, no non-font fallback");
}
