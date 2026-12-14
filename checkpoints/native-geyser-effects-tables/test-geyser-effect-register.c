#include "gk-geyser-effect-register.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t ee[0x38000];
enum { G=0x14000, L=0x18000, ARR=0x22000, GT=0x22010, LT=0x22020, FALSE_SYM=0x1000 };
static void word(uint32_t p,uint32_t x){memcpy(ee+p,&x,4);}
static uint32_t get(uint32_t p){uint32_t x;memcpy(&x,ee+p,4);return x;}
int main(void)
{
    const GkGeyserFxBindings t={.group_type=GT,.launcher_type=LT};
    GkGeyserFxDefs d={0};
    GkGeyserFxAddresses a={0};
    GkGeyserFxPublication pub={0};
    word(G-4,ARR);word(G,1024);word(G+4,1024);word(G+8,GT);
    word(L-4,ARR);word(L,3584);word(L+4,3584);word(L+8,LT);
    for(unsigned i=0;i<GK_GEYSER_GROUPS;++i){
        d.group[i].id=(uint16_t)(146+i);a.group[i]=0x28004+i*48;
        word(a.group[i]-4,GT);
    }
    for(unsigned i=0;i<GK_GEYSER_LAUNCHERS;++i){
        d.launcher[i].id=(uint16_t)(753+i);a.launcher[i]=0x30004+i*16;
        word(a.launcher[i]-4,LT);
    }
    const uint32_t g0=G+12+146*4,l0=L+12+753*4,last=L+12+797*4;
    word(g0,FALSE_SYM);
    word(last,0x25000);
    assert(!gk_geyser_fx_publish(ee,sizeof ee,G,L,ARR,FALSE_SYM,&t,&d,&a,&pub));
    assert(get(g0)==FALSE_SYM&&get(l0)==0&&get(last)==0x25000&&!pub.active);
    word(last,0);
    word(L+8,GT);
    assert(!gk_geyser_fx_publish(ee,sizeof ee,G,L,ARR,FALSE_SYM,&t,&d,&a,&pub));
    word(L+8,LT);
    assert(gk_geyser_fx_publish(ee,sizeof ee,G,L,ARR,FALSE_SYM,&t,&d,&a,&pub));
    assert(get(g0)==a.group[0]&&get(l0)==a.launcher[0]&&get(last)==a.launcher[44]);
    assert(gk_geyser_fx_unpublish(ee,sizeof ee,&pub));
    assert(get(g0)==FALSE_SYM&&get(l0)==0&&get(last)==0&&!pub.active);
    assert(gk_geyser_fx_publish(ee,sizeof ee,G,L,ARR,FALSE_SYM,&t,&d,&a,&pub));
    word(last,0x25000);  /* A later stock publisher now owns this slot. */
    assert(!gk_geyser_fx_unpublish(ee,sizeof ee,&pub));
    assert(get(g0)==FALSE_SYM&&get(l0)==0&&get(last)==0x25000);
    puts("PASS typed effect tables, atomic preflight, occupied slot protection, and owned rollback");
}
