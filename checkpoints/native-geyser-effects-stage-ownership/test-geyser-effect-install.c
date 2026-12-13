#include "gk-geyser-effect-install.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t ee[0x40000], content[22810];
enum { H=0x14000,G=0x15000,L=0x18000,ARR=0x22000,GT=0x22010,LT=0x22020,ST=0x22030,SD=0x22040,
       START=0x29000, END=0x34000, FALSE_SYM=0x1000 };
static void word(uint32_t p,uint32_t x){memcpy(ee+p,&x,4);}
static uint32_t readword(uint32_t p){uint32_t x;memcpy(&x,ee+p,4);return x;}
int main(int n,char **v)
{
    assert(n==2);
    FILE *p=fopen(v[1],"rb");
    assert(p&&fread(content,1,sizeof content,p)==sizeof content&&fgetc(p)==EOF);
    fclose(p);
    GkGeyserFxDefs d;
    assert(gk_geyser_fx_decode(content,sizeof content,&d));
    const GkGeyserFxBindings b={
      .group_type=GT,.launcher_type=LT,.string_type=ST,.sound_type=SD,
      .callback_cells={0x2000,0x2008,0x2010,0x2018,0x2020,0x2028,0x2030,0x2038}
    };
    GkGeyserFxInstallation a={0};
    word(H,START);word(H+4,END);word(H+8,START+17);word(H+12,END);
    word(G-4,ARR);word(G,1024);word(G+4,1024);word(G+8,GT);
    word(L-4,ARR);word(L,3584);word(L+4,3584);word(L+8,LT);
    const uint32_t g0=G+12+146*4,la=L+12+4*d.launcher[0].id;
    word(g0,0x26000);
    assert(!gk_geyser_fx_install(ee,sizeof ee,H,G,L,ARR,FALSE_SYM,content,sizeof content,&b,&a));
    assert(readword(H+8)==START+17&&readword(g0)==0x26000&&!a.tables.active);
    word(g0,FALSE_SYM);
    assert(gk_geyser_fx_install(ee,sizeof ee,H,G,L,ARR,FALSE_SYM,content,sizeof content,&b,&a));
    assert(a.tables.active&&a.ee_arena==START+32);
    assert(readword(H+8)==START+32+GK_GEYSER_EE_ARENA_BYTES);
    assert(readword(readword(g0)-4)==GT&&readword(readword(la)-4)==LT);
    assert(gk_geyser_fx_detach(ee,sizeof ee,&a));
    assert(!a.tables.active&&readword(g0)==FALSE_SYM&&readword(la)==0);
    assert(readword(H+8)==START+32+GK_GEYSER_EE_ARENA_BYTES);
    puts("PASS exact original effect pack installing through owned level heap and typed tables");
}
