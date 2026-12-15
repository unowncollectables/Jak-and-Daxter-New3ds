#ifndef JAK_CONSERVATIVE_STATIC_FRUSTUM_H
#define JAK_CONSERVATIVE_STATIC_FRUSTUM_H

#include <float.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>

/* Four original homogeneous side planes. No depth clipping. Row vectors
 * are supplied by the actual Citro3D projection * view, in XYZW order. */
typedef struct {
    float side[4][4], side_abs[4][4], w[4];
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
            f->side_abs[s][a]=fabsf(v);
            if(a<3u&&v>=0.f)f->positive[s]|=(uint8_t)(1u<<a);
        }
    }
    f->ready=true;
}

/* Bounds are immutable until the owning scene payload changes. Validate
 * once and retain the absolute coordinate envelope for later cameras. */
static inline bool jak_static_frustum_box_envelope(const float lo[3],
                                                     const float hi[3],float a[3])
{
    for(unsigned k=0;k<3;++k){
        if(!(isfinite(lo[k])&&isfinite(hi[k]))||lo[k]>hi[k])return false;
        const float l=fabsf(lo[k]),h=fabsf(hi[k]);
        a[k]=l>h?l:h;
    }
    return true;
}

/* The cached path requires an envelope from the same immutable bounds.
 * It uses the same supporting corner, tolerance, and operation order. */
static inline bool jak_static_frustum_visible_cached(const JakStaticFrustum *f,
    const float lo[3],const float hi[3],const float a[3])
{
    if(!f->ready)return true;
    const float w_bound=f->w[0]*a[0]+f->w[1]*a[1]+f->w[2]*a[2]+f->w[3];
    if(!isfinite(w_bound))return true;
    const float margin=(w_bound>1.f?w_bound:1.f)*.002f;
    for(unsigned s=0;s<4;++s){
        const float *p=f->side[s];
        const uint8_t bits=f->positive[s];
        const float max_support=p[0]*(bits&1u?hi[0]:lo[0])+
                                p[1]*(bits&2u?hi[1]:lo[1])+
                                p[2]*(bits&4u?hi[2]:lo[2])+p[3];
        const float *q=f->side_abs[s];
        const float magnitude=q[0]*a[0]+q[1]*a[1]+q[2]*a[2]+q[3]+w_bound;
        if(!isfinite(max_support)||!isfinite(magnitude))return true;
        const float roundoff=magnitude*(32.f*FLT_EPSILON);
        if(max_support < -margin-roundoff)return false;
    }
    return true;
}

/* Retain fail-open validation for callers with mutable or unowned boxes. */
static inline bool jak_static_frustum_visible(const JakStaticFrustum *f,
                                              const float lo[3],const float hi[3])
{
    float a[3];
    if(!f->ready||!jak_static_frustum_box_envelope(lo,hi,a))return true;
    return jak_static_frustum_visible_cached(f,lo,hi,a);
}
#endif
