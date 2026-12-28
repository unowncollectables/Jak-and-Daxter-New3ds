/* The game's render-sky-tng (engine/gfx/sky/sky-tng.gc), which the compiled
 * game code lacks (a gap stub: the compiler lost it with the PS2 vector
 * registers it sets). Step for step the same function: the dome from the
 * sky texture update-time-of-day made, the two cloud layers with their
 * scrolling offsets, the colour below the horizon, all as DMA in the frame's
 * global buffer, put in the sky-draw bucket. The polygons, the giftags, the
 * offsets and every function it calls are the game's: the drawing helpers
 * are OpenGOAL's mips2c versions (JAK_MIPS2C_SKY), close-sky-buffer and
 * dma-bucket-insert-tag are compiled. tools/sky/check.sh runs the game's own
 * source of this function in a small interpreter and compares every word
 * and call. */
#include "gklite.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

#if defined(JAK_SKY) && JAK_SKY
static uint32_t rd(uint32_t p){uint32_t v;memcpy(&v,gk_ee_base+p,4);return v;}
static uint32_t rd16(uint32_t p){uint16_t v;memcpy(&v,gk_ee_base+p,2);return v;}
static void wr(uint32_t p,uint32_t v){memcpy(gk_ee_base+p,&v,4);}
static void wr64(uint32_t p,uint64_t v){memcpy(gk_ee_base+p,&v,8);}
static bool span(uint32_t p,uint32_t n)
{
    return !(p&3u)&&p>=0x10004u&&p<=GK_EE_SIZE-n;
}

enum { BASE=4u };   /* dma-buffer base */
static uint32_t advance(uint32_t buf,uint32_t n)
{
    const uint32_t at=rd(buf+BASE);
    wr(buf+BASE,at+n);
    return at;
}
/* a dma-packet: cnt tag of qwc quadwords, sent to the GS by a VIF direct */
static void direct_tag(uint32_t at,uint32_t qwc)
{
    wr64(at,(uint64_t)(qwc&0xffffu)|(1u<<28));
    wr(at+8u,0u);
    wr(at+12u,(qwc&0xffffu)|(0x50u<<24)); /* (the vif-tag's msk is bit 28, one of direct's own) */
}
/* one A+D block: direct tag, gif tag, the registers */
static void ad_block(uint32_t buf,const uint64_t (*reg)[2],uint32_t n)
{
    direct_tag(advance(buf,16u),n+1u);
    const uint32_t gif=advance(buf,16u);
    wr64(gif,1u|(1u<<15)|((uint64_t)n<<60));
    wr64(gif+8u,0xeeeeeeeeeeeeeeeeull);
    const uint32_t r=advance(buf,16u*n);
    for(uint32_t i=0;i<n;++i){wr64(r+16u*i,reg[i][0]);wr64(r+16u*i+8u,reg[i][1]);}
}

static uint32_t sky_pp;
static void call2(uint32_t fn,uint32_t a,uint32_t b)
{
    (void)gk_call2((const void*)(uintptr_t)((uint32_t)(uintptr_t)gk_ee_base+fn),gk_ee_base,sky_pp,GK_SYMTAB_OFF,a,b);
}
static void call1(uint32_t fn,uint32_t a)
{
    (void)gk_call1((const void*)(uintptr_t)((uint32_t)(uintptr_t)gk_ee_base+fn),gk_ee_base,sky_pp,GK_SYMTAB_OFF,a);
}

/* ctx, the function's argument, is not used by it either. False: something
 * it needs is missing (logged once) and nothing was sent. */
bool gk_render_sky_tng(uint32_t pp)
{
    static bool told;
    static const char *const names[]={"init-sky-regs","set-sky-vf27","set-sky-vf23-value","set-tex-offset",
        "render-sky-tri","render-sky-quad","close-sky-buffer","dma-bucket-insert-tag"};
    enum { REGS, VF27, VF23, OFFSET, TRI, QUAD, CLOSE, INSERT, FNS };
    uint32_t fn[FNS];
    const char *missing=0;
    for(unsigned i=0;i<FNS;++i){
        fn[i]=gk_game_function(names[i]);
        if(!fn[i]||fn[i]==GK_SYMTAB_OFF)missing=names[i];
    }
    const uint32_t roof=gk_sym_value("sky-roof-polygons"),cloud=gk_sym_value("sky-cloud-polygons"),
        base=gk_sym_value("sky-base-polygons"),data=gk_sym_value("*sky-tng-data*"),disp=gk_sym_value("*display*");
    if(!span(roof,12u*48u))missing="sky-roof-polygons";
    if(!span(cloud,72u*48u))missing="sky-cloud-polygons";
    if(!span(base,12u*48u))missing="sky-base-polygons";
    if(!span(data,120u))missing="*sky-tng-data*";
    if(!span(disp,564u+6u*32u)||rd(disp+556u)>5u)missing="*display*";
    const uint32_t frame=missing?0u:rd(disp+564u+32u*rd(disp+556u)+16u);
    const uint32_t buf=span(frame,48u)?rd(frame+36u):0u,group=buf?rd(frame+40u):0u;
    if(!missing&&(!span(buf,16u)||!span(group,16u*70u)||!span(rd(buf+BASE),65536u)))missing="global-buf";
    if(missing){
        if(!told){told=true;gk_logf("SKY render-sky-tng cannot run: %s",missing);}
        return false;
    }
    sky_pp=pp;
    const uint32_t start=rd(buf+BASE),block=gk_sym_value("*sky-base-block*");

    static const uint64_t first[3][2]={
        {0x1c0u|(1u<<24),0x4e},               /* zbuf-1: ct24, depth written */
        {1u|(1u<<1)|(1u<<16)|(1u<<17),0x47},  /* test-1: always */
        {(1u<<2)|(1u<<6),0x42}};              /* alpha-1: (Cs - Cd) * As + Cd */
    ad_block(buf,first,3u);
    call1(fn[REGS],0u);
    call1(fn[VF27],data+28u);                 /* giftag-roof */

    if(gk_sym_value("*sky-drawn*")!=GK_SYMTAB_OFF){
        const uint64_t dome[4][2]={
            {(uint64_t)(block&0x3fffu)|(1u<<14)|(5u<<26)|((uint64_t)5u<<30),0x06}, /* tex0-1: 32 x 32 */
            {(1u<<5)|(1u<<6),0x14},           /* tex1-1: linear */
            {1u|(1u<<2),0x08},                /* clamp-1 */
            {0u,0x3f}};                       /* texflush */
        ad_block(buf,dome,4u);
        const uint32_t tag=advance(buf,16u);
        for(uint32_t i=0;i<4u;++i)call2(fn[TRI],roof+144u*i,buf);
        call1(fn[CLOSE],buf);
        direct_tag(tag,(rd(buf+BASE)-tag-16u)/16u);
    }
    if(gk_sym_value("*cloud-drawn*")!=GK_SYMTAB_OFF){
        const uint64_t layer[5][2]={
            {(2u<<2)|(1u<<6),0x42},           /* alpha-1: Cs * As + Cd */
            {(uint64_t)((block+32u)&0x3fffu)|(1u<<14)|(6u<<26)|((uint64_t)6u<<30),0x06}, /* 64 x 64 */
            {(1u<<5)|(1u<<6),0x14},
            {0u,0x08},                        /* clamp-1: repeat */
            {0u,0x3f}};
        ad_block(buf,layer,5u);
        const uint32_t tag=advance(buf,16u);
        call1(fn[REGS],0u);
        uint32_t quad=cloud;
        for(uint32_t l=0;l<2u;++l){           /* off-s-0, off-t-0, then off-s-1, off-t-1 */
            call2(fn[OFFSET],rd16(data+112u+4u*l),rd16(data+114u+4u*l));
            for(uint32_t i=0;i<9u;++i,quad+=192u)call2(fn[QUAD],quad,buf);
        }
        /* below the horizon */
        call1(fn[VF27],data+12u);             /* giftag-base */
        call1(fn[VF23],0x43800000u);
        for(uint32_t i=0;i<4u;++i)call2(fn[TRI],base+144u*i,buf);
        call1(fn[CLOSE],buf);
        direct_tag(tag,(rd(buf+BASE)-tag-16u)/16u);
    }
    const uint32_t end=advance(buf,16u);
    wr64(end,2u<<28);                         /* next */
    wr64(end+8u,0u);
    (void)gk_call4((const void*)(uintptr_t)((uint32_t)(uintptr_t)gk_ee_base+fn[INSERT]),gk_ee_base,pp,GK_SYMTAB_OFF,
                   group,3u,start,end);       /* bucket sky-draw */
    /* (the function's own *dma-mem-usage* and profile bar entries are the
     * debug build's; the port runs the game as retail) */
    if(!told){
        told=true;
        gk_logf("SKY render-sky-tng bytes=%lu dome=%s clouds=%s block=%lu",(unsigned long)(end-start),
                gk_sym_value("*sky-drawn*")!=GK_SYMTAB_OFF?"yes":"no",
                gk_sym_value("*cloud-drawn*")!=GK_SYMTAB_OFF?"yes":"no",(unsigned long)block);
    }
    return true;
}
#endif
