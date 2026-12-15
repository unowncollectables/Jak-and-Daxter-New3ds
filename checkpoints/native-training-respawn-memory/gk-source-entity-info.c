#include "gklite.h"
#include <stdbool.h>
#include <string.h>

static bool span(uint32_t p,size_t n)
{
    return gk_ee_base && !(p&3u) && p>=0x10000u &&
           n<=GK_EE_SIZE && p<=GK_EE_SIZE-n;
}
static uint32_t rd(uint32_t p)
{
    uint32_t n;memcpy(&n,gk_ee_base+p,4);return n;
}
bool gk_source_entity_info_cached(uint32_t type, uint32_t cached)
{
    /* GOAL caches a record (or #f) in virtual method slot 13.
     * That slot can otherwise still contain a native method thunk. */
    if(cached==GK_SYMTAB_OFF)return true;
    if(!cached)return false;
    static uint32_t entity_info;
    if(!entity_info)entity_info=gk_type_offset("entity-info");
    if(entity_info&&cached>=0x10004u&&span(cached,20u)&&
       rd(cached-4u)==entity_info&&rd(cached)==type)return true;
    static unsigned n;
    if(n++<8u)gk_logf("SOURCE ignored non-entity-info cache type=%08lx val=%08lx",
                      (unsigned long)type,(unsigned long)cached);
    return false;
}
