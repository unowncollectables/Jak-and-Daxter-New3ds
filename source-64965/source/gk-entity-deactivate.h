#ifndef GK_ENTITY_DEACTIVATE_H
#define GK_ENTITY_DEACTIVATE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

static inline bool gk_entity_unlink_process(uint8_t *link,size_t bytes,
                                            uint32_t expected_entity,uint32_t proc,
                                            uint32_t false_sym)
{
    uint32_t entity,owner;
    uint16_t flags;
    if(!link||bytes<64u)return false;
    memcpy(&entity,link+8u,sizeof entity);
    memcpy(&owner,link+12u,sizeof owner);
    if(entity!=expected_entity||owner!=proc)return false;
    memcpy(&flags,link+56u,sizeof flags);
    /* Original entity-deactivate-handler clears bit-1 and bit-3 only.
     * In particular, never turn a collected Orb (dead bit) back on. */
    flags&=(uint16_t)~((1u<<1)|(1u<<3));
    memcpy(link+56u,&flags,sizeof flags);
    memcpy(link+12u,&false_sym,sizeof false_sym);
    return true;
}
#endif
