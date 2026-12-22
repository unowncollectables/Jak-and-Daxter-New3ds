#ifndef GK_TERRAIN_RANGE_BOUNDS_H
#define GK_TERRAIN_RANGE_BOUNDS_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

static inline bool gk_terrain_range_bounds(const void *vertices,unsigned nv,size_t stride,
                                            const uint16_t *indices,unsigned ni,
                                            unsigned first,unsigned count,float out_lo[3],
                                            float out_hi[3])
{
    if(!vertices||!indices||!nv||stride<3*sizeof(float)||stride>SIZE_MAX/nv||
       !count||first>ni||count>ni-first)return false;
    float lo[3]={INFINITY,INFINITY,INFINITY},
          hi[3]={-INFINITY,-INFINITY,-INFINITY};
    const uint8_t *v=vertices;
    for(unsigned n=0;n<count;++n){
        const unsigned at=indices[first+n];
        if(at>=nv)return false;
        float p[3];
        memcpy(p,v+(size_t)at*stride,sizeof(p));
        for(unsigned i=0;i<3u;++i){
            if(!isfinite(p[i]))return false;
            if(p[i]<lo[i])lo[i]=p[i];
            if(p[i]>hi[i])hi[i]=p[i];
        }
    }
    memcpy(out_lo,lo,sizeof(lo));
    memcpy(out_hi,hi,sizeof(hi));
    return true;
}
#endif
