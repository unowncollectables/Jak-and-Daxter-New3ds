#include "gk-geyser-effect-install.h"
#include <stddef.h>
#include <string.h>

static bool span(size_t total,uint32_t off,size_t len)
{
    return off>=0x10000u&&!(off&3u)&&off<=total&&len<=total-off&&off<=UINT32_MAX-len;
}
static uint32_t rd(const uint8_t *ee,uint32_t off)
{
    uint32_t x;memcpy(&x,ee+off,4);return x;
}
bool gk_geyser_fx_install(uint8_t *ee,size_t n,uint32_t heap,
                          uint32_t groups,uint32_t launchers,uint32_t array_type,uint32_t false_symbol,
                          const uint8_t *original,size_t original_bytes,const GkGeyserFxBindings *b,
                          GkGeyserFxInstallation *installation)
{
    if(!ee||!b||!installation||installation->tables.active||
       !span(n,heap,16)||!span(n,groups>=4u?groups-4u:0u,16u+1024u*4u)||
       !span(n,launchers>=4u?launchers-4u:0u,16u+3584u*4u))return false;
    GkGeyserFxDefs d;
    if(!gk_geyser_fx_decode(original,original_bytes,&d))return false;
    const uint32_t base=rd(ee,heap),top=rd(ee,heap+4),current=rd(ee,heap+8),end=rd(ee,heap+12);
    if(base>current||current>top||top>end||end>n||
       !span(n,base,16)||current>UINT32_MAX-15u)return false;
    const uint32_t arena=(current+15u)&~15u;
    if(arena>top||GK_GEYSER_EE_ARENA_BYTES>top-arena||!span(n,arena,GK_GEYSER_EE_ARENA_BYTES))
        return false;
    const uint32_t fence=arena+GK_GEYSER_EE_ARENA_BYTES;
    if((arena<heap+16u&&heap<fence)||
       (arena<groups+12u+1024u*4u&&groups-4u<fence)||
       (arena<launchers+12u+3584u*4u&&launchers-4u<fence))
        return false;
    GkGeyserFxAddresses a;
    if(!gk_geyser_fx_materialize(&d,b,ee+arena,GK_GEYSER_EE_ARENA_BYTES,arena,&a))
        return false;
    GkGeyserFxInstallation next={.ee_arena=arena,.owner_heap=heap};
    if(!gk_geyser_fx_publish(ee,n,groups,launchers,array_type,false_symbol,b,&d,&a,&next.tables))
        return false;
    /* Both native tables and the original level now own this space. */
    memcpy(ee+heap+8,&fence,4);
    *installation=next;
    return true;
}
bool gk_geyser_fx_detach(uint8_t *ee,size_t n,GkGeyserFxInstallation *installation)
{
    if(!ee||!installation||!installation->tables.active)return false;
    const bool intact=gk_geyser_fx_unpublish(ee,n,&installation->tables);
    installation->ee_arena=0;
    installation->owner_heap=0;
    return intact;
}
