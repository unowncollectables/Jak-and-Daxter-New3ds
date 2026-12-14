#ifndef JAK_NATIVE_NAME_INDEX_H
#define JAK_NATIVE_NAME_INDEX_H
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

/* Immutable name-to-slot index: actual symbol values and GOAL offsets
 * are still read at use time. Zero is empty, so slot i is encoded i+1.
 * Insertion keeps the first match, exactly as the manifest's linear walk. */
static inline uint32_t gk_name_hash(const char *name)
{
    uint32_t h=UINT32_C(2166136261);
    for(const unsigned char *p=(const unsigned char*)name;*p;++p)
        h=(h^*p)*UINT32_C(16777619);
    return h^(h>>16);
}
static int gk_name_find(const char *name,const char *const *names,
                        unsigned count,const uint16_t *slots,unsigned size)
{
    if(!name)return -1;
    if(!slots){
        for(unsigned i=0;i<count;++i)if(!strcmp(names[i],name))return (int)i;
        return -1;
    }
    const unsigned mask=size-1u;
    unsigned k=gk_name_hash(name)&mask;
    for(unsigned n=0;n<size;++n,k=(k+1u)&mask){
        const unsigned encoded=slots[k];
        if(!encoded)return -1;
        if(encoded<=count&&!strcmp(names[encoded-1u],name))return (int)encoded-1;
    }
    return -1;
}
static bool gk_name_build(const char *const *names,unsigned count,
                          uint16_t *slots,unsigned size)
{
    if(!size||(size&(size-1u))||count>=size||count>=UINT16_MAX)return false;
    memset(slots,0,(size_t)size*sizeof(*slots));
    const unsigned mask=size-1u;
    for(unsigned i=0;i<count;++i){
        const char *name=names[i];
        if(!name)return false;
        unsigned k=gk_name_hash(name)&mask;
        while(slots[k]&&strcmp(names[slots[k]-1u],name))k=(k+1u)&mask;
        if(!slots[k])slots[k]=(uint16_t)(i+1u);
    }
    return true;
}
#endif
