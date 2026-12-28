#ifndef GK_GUEST_MEMMOVE_H
#define GK_GUEST_MEMMOVE_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

static inline bool gk_guest_memmove(uint8_t *guest,size_t capacity,
                                    uint32_t dst,uint32_t src,uint32_t count)
{
    if(!count)return true;
    if(!guest||src>capacity||dst>capacity||
       count>capacity-src||count>capacity-dst)return false;
    memmove(guest+dst,guest+src,count);
    return true;
}
#endif
