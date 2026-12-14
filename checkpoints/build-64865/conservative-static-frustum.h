#ifndef JAK_CONSERVATIVE_STATIC_FRUSTUM_H
#define JAK_CONSERVATIVE_STATIC_FRUSTUM_H

#include <float.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>

/* Four original homogeneous side planes. No depth clipping. Row vectors
 * are supplied by the actual Citro3D projection * view, in XYZW order. */
typedef struct {
    float side[4][4], w[4];
    uint8_t positive[4];
    bool ready;
} JakStaticFrustum;

static inline void jak_static_frustum_build(JakStaticFrustum *f,
                                            const float x[4],const float y[4],
                                            const float w[4])
{
    f->ready=false;
    for(unsigned a=0;a<4;++a){
        if(!isfinite(x[a])||!isfinite(y[a])||!isfinite(w[a]))return;
        f->w[a]=fabsf(w[a]);
    }
    for(unsigned s=0;s<4;++s){
        const float *p=s<2?x:y;
        f->positive[s]=0;
        for(unsigned a=0;a<4;++a){
            const float v=w[a]+(s&1u?-p[a]:p[a]);
            if(!isfinite(v))return;
            f->side[s][a]=v;
            if(a<3u&&v>=0.f)f->positive[s]|=(uint8_t)(1u<<a);
        }
    }
    f->ready=true;
}

/* One supporting AABB corner per plane replaces eight full transforms.
 * Use a bound for original per-corner |w| tolerance, plus outward slack
 * for combining the rows. Ambiguous or invalid inputs remain visible. */
static inline bool jak_static_frustum_visible(const JakStaticFrustum *f,
                                              const float lo[3],const float hi[3])
{
    if(!f->ready)return true;
    float a[3];
    for(unsigned k=0;k<3;++k){
        if(!(isfinite(lo[k])&&isfinite(hi[k]))||lo[k]>hi[k])return true;
        a[k]=fmaxf(fabsf(lo[k]),fabsf(hi[k]));
    }
    const float w_bound=f->w[0]*a[0]+f->w[1]*a[1]+f->w[2]*a[2]+f->w[3];
    if(!isfinite(w_bound))return true;
    const float margin=fmaxf(1.f,w_bound)*.002f;
    for(unsigned s=0;s<4;++s){
        const float *p=f->side[s];
        const uint8_t bits=f->positive[s];
        const float max_support=p[0]*(bits&1u?hi[0]:lo[0])+
                                p[1]*(bits&2u?hi[1]:lo[1])+
                                p[2]*(bits&4u?hi[2]:lo[2])+p[3];
        const float magnitude=fabsf(p[0])*a[0]+fabsf(p[1])*a[1]+
                              fabsf(p[2])*a[2]+fabsf(p[3])+w_bound;
        if(!isfinite(max_support)||!isfinite(magnitude))return true;
        const float roundoff=magnitude*(32.f*FLT_EPSILON);
        if(max_support < -margin-roundoff)return false;
    }
    return true;
}
#endif
