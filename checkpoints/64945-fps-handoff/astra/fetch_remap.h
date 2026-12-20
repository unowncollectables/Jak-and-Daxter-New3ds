/* Private render-only staging kernel. Original chunks never become writable
   aliases. Scratch + outputs must form fresh exclusive allocations. */
#include <stdint.h>
#include <stdbool.h>
#include <string.h>
typedef struct { uint8_t b[32]; } FetchVertex;
typedef struct {
    const FetchVertex *v; const uint16_t *ix;
    uint32_t nv,ni;
} FetchInput;
typedef struct { FetchVertex *v; uint16_t *ix; uint32_t nv,ni; } FetchOutput;
static inline bool fetch_stage(FetchInput src,FetchOutput dst,uint16_t *map,uint32_t entries){
    if(!src.v||!src.ix||!map||!dst.v||!dst.ix||!src.nv||src.nv>60000||
       src.nv!=dst.nv||entries<src.nv||!src.ni||src.ni%3||src.ni>360000||src.ni!=dst.ni)return false;
    const uintptr_t p[]={(uintptr_t)src.v,(uintptr_t)src.ix,(uintptr_t)dst.v,(uintptr_t)dst.ix,(uintptr_t)map};
    const size_t len[]={32u*src.nv,2u*src.ni,32u*src.nv,2u*src.ni,2u*src.nv};
    if((p[2]|p[3])&127u)return false;
    for(unsigned j=0;j<5;++j){
        if((p[j]&1)||p[j]>UINTPTR_MAX-len[j])return false;
        for(unsigned k=0;k<j;++k)
            if(p[k]<p[j]+len[j]&&p[j]<p[k]+len[k])return false;
    }
    memset(map,255,src.nv*2u);
    uint32_t next=0;
    for(uint32_t j=0;j<src.ni;++j){
        const uint16_t old=src.ix[j];
        if(old>=src.nv)return false;
        if(map[old]==UINT16_MAX){
            dst.v[next]=src.v[old];
            map[old]=(uint16_t)next++;
        }
        dst.ix[j]=map[old];
    }
    /* A failure discards only unpublished output. No mutation of src. */
    return next==src.nv;
}
