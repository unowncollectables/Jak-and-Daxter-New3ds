#include "gk-native-sparticle-adgif.h"
#include <string.h>

static uint32_t rd32(const uint8_t *p)
{
    return (uint32_t)p[0]|(uint32_t)p[1]<<8|(uint32_t)p[2]<<16|(uint32_t)p[3]<<24;
}
static uint16_t rd16(const uint8_t *p)
{
    return (uint16_t)((uint16_t)p[0]|(uint16_t)p[1]<<8);
}
static void wr32(uint8_t *p,uint32_t x)
{
    for(unsigned i=0;i<4;++i)p[i]=(uint8_t)(x>>(i*8));
}
static void wr16(uint8_t *p,uint16_t x)
{
    p[0]=(uint8_t)x;p[1]=(uint8_t)(x>>8);
}
static bool span(size_t n,uint32_t off,size_t len)
{
    return off>=0x10000u&&!(off&3u)&&off<=n&&len<=n-off&&off<=UINT32_MAX-len;
}

/* Original cache offsets and hash/two-stage lookup from Jak 1 particle-adgif,
 * OpenGOAL v0.3.6 sparticle_launcher.cpp. The full-cache path intentionally
 * runs uncached and does not evict authored blend/texture state. */
bool gk_native_sp_adgif(uint8_t *ee,size_t n,uint32_t cache,uint32_t dst,
                        uint32_t material,GkSpStockSetupAdgif stock,void *self)
{
    enum { COUNT=0, LAST_HASH=4, LAST_PTR=8, HASHES=12, PACKETS=172 };
    if(!ee||!stock||!material||!span(n,cache,GK_SP_ADGIF_CACHE_BYTES)||
       !span(n,dst,GK_SP_ADGIF_BYTES)||
       (dst<cache+GK_SP_ADGIF_CACHE_BYTES&&cache<dst+GK_SP_ADGIF_BYTES))
        return false;
    uint8_t *const c=ee+cache;
    const uint32_t count=rd32(c+COUNT);
    if(count>GK_SP_ADGIF_CAPACITY)return false;
    /* The source runner passes the selector through EE lw, then dsra.
     * Extend before shifting so high-bit selectors have the same hash. */
    const uint64_t selector=(uint64_t)material|
        ((material&UINT32_C(0x80000000))?UINT64_C(0xffffffff00000000):0);
    const uint16_t hash=(uint16_t)((selector>>20)^(selector>>8));
    uint32_t row=count;
    if(hash==rd16(c+LAST_HASH)){
        const uint32_t base=cache+PACKETS,last=rd32(c+LAST_PTR);
        if(last>=base&&(last-base)%GK_SP_ADGIF_BYTES==0u){
            const uint32_t prev=(last-base)/GK_SP_ADGIF_BYTES;
            if(prev<count&&rd16(c+HASHES+2u*prev)==hash)row=prev;
        }
    }
    if(row==count)
        for(uint32_t i=0;i<count;++i)
            if(rd16(c+HASHES+2u*i)==hash){row=i;break;}
    if(row==count&&count==GK_SP_ADGIF_CAPACITY)return stock(self,dst,material);
    const uint32_t packet=cache+PACKETS+row*GK_SP_ADGIF_BYTES;
    if(row==count){
        if(!stock(self,packet,material))return false;
        wr16(c+HASHES+2u*row,hash);
        wr32(c+COUNT,count+1u);
    }
    memcpy(ee+dst,ee+packet,GK_SP_ADGIF_BYTES);
    wr16(c+LAST_HASH,hash);
    wr32(c+LAST_PTR,packet);
    return true;
}
