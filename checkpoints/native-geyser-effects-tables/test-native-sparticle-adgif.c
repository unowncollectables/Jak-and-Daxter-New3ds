#include "gk-native-sparticle-adgif.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

static uint8_t ee[0x40000];
static unsigned calls;
static bool setup(void *mem,uint32_t dst,uint32_t material)
{
    ++calls;
    if(material==0xf0e0d0c0)return false;
    for(unsigned i=0;i<GK_SP_ADGIF_BYTES;++i)((uint8_t *)mem)[dst+i]=(uint8_t)(material>>((i%4)*8));
    return true;
}
int main(void)
{
    const uint32_t cache=0x20000,dst=0x30000;
    /* Hash zero in a fresh cache is not a hit with a null last pointer. */
    assert(gk_native_sp_adgif(ee,sizeof ee,cache,dst,1,setup,ee));
    assert(calls==1&&ee[dst]==1&&ee[cache]==1);
    assert(gk_native_sp_adgif(ee,sizeof ee,cache,dst,0x1200,setup,ee));
    assert(calls==2&&ee[dst+1]==0x12&&ee[cache]==2);
    memset(ee+dst,0,GK_SP_ADGIF_BYTES);
    assert(gk_native_sp_adgif(ee,sizeof ee,cache,dst,1,setup,ee));
    assert(calls==2&&ee[dst]==1);
    memset(ee+dst,0,GK_SP_ADGIF_BYTES);
    assert(gk_native_sp_adgif(ee,sizeof ee,cache,dst,1,setup,ee));
    assert(calls==2&&ee[dst]==1);
    uint8_t prior[GK_SP_ADGIF_BYTES];
    memcpy(prior,ee+dst,sizeof prior);
    assert(!gk_native_sp_adgif(ee,sizeof ee,cache,dst,0xf0e0d0c0,setup,ee));
    assert(calls==3&&ee[cache]==2&&!memcmp(prior,ee+dst,sizeof prior));
    const unsigned prev_calls=calls;
    for(unsigned x=32;x<32+78;++x)
        assert(gk_native_sp_adgif(ee,sizeof ee,cache,dst,x<<8,setup,ee));
    assert(calls==prev_calls+78&&ee[cache]==80);
    assert(gk_native_sp_adgif(ee,sizeof ee,cache,dst,0x8000,setup,ee));
    assert(gk_native_sp_adgif(ee,sizeof ee,cache,dst,0x8000,setup,ee));
    assert(calls==prev_calls+80&&ee[cache]==80&&ee[dst+1]==0x80);
    assert(!gk_native_sp_adgif(ee,sizeof ee,cache,cache+172,0x9000,setup,ee));
    assert(!gk_native_sp_adgif(ee,sizeof ee,cache,sizeof ee-4,0x9000,setup,ee));
    memset(ee+cache,0,GK_SP_ADGIF_CACHE_BYTES);
    assert(gk_native_sp_adgif(ee,sizeof ee,cache,dst,0x80000100u,setup,ee));
    assert(ee[cache+12]==1&&ee[cache+13]==0xf8);
    puts("PASS original ADGIF cold, cached, full, stock-failure and pointer guards");
}
