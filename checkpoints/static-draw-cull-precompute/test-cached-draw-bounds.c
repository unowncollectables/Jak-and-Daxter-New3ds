#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <stdio.h>
#include <time.h>
#include "conservative-static-frustum.h"
#define JakStaticFrustum OldFrustum
#define jak_static_frustum_visible old_visible
#define jak_static_frustum_build old_build
#undef JAK_CONSERVATIVE_STATIC_FRUSTUM_H
#include "../build-64865/conservative-static-frustum.h"
#undef JakStaticFrustum
#undef jak_static_frustum_visible
#undef jak_static_frustum_build

enum { DRAWS=702, CAMERAS=6000 };
static struct {float lo[3],hi[3],abs[3];} boxes[DRAWS];
static JakStaticFrustum newer[CAMERAS];
static OldFrustum older[CAMERAS];
static uint32_t rng=0x13a2f123u;
static float sample(float lo,float hi)
{
    rng=rng*1664525u+1013904223u;
    return lo + (hi-lo)*(float)(rng>>8)*0x1p-24f;
}
static double seconds(void)
{
    struct timespec t;
    assert(clock_gettime(CLOCK_MONOTONIC,&t)==0);
    return (double)t.tv_sec+(double)t.tv_nsec*1e-9;
}
int main(void)
{
    for(unsigned i=0;i<DRAWS;++i){
        for(unsigned a=0;a<3u;++a){
            boxes[i].lo[a]=sample(-800.f,800.f);
            boxes[i].hi[a]=boxes[i].lo[a]+sample(0.f,80.f);
        }
        assert(jak_static_frustum_box_envelope(boxes[i].lo,boxes[i].hi,boxes[i].abs));
    }
    for(unsigned c=0;c<CAMERAS;++c){
        const float angle=sample(-3.14159f,3.14159f);
        const float s=sinf(angle),k=cosf(angle);
        const float x[4]={k,0,s,sample(-180.f,180.f)};
        const float y[4]={0,1.67f,0,sample(-180.f,180.f)};
        const float w[4]={-s,0,k,sample(-110.f,110.f)};
        old_build(older+c,x,y,w);
        jak_static_frustum_build(newer+c,x,y,w);
    }
    unsigned n1=0,n2=0;
    for(unsigned c=0;c<CAMERAS;++c)
        for(unsigned i=0;i<DRAWS;++i)
            assert(old_visible(older+c,boxes[i].lo,boxes[i].hi)==
                   jak_static_frustum_visible_cached(newer+c,boxes[i].lo,boxes[i].hi,boxes[i].abs));
    const double start=seconds();
    for(unsigned c=0;c<CAMERAS;++c)
        for(unsigned i=0;i<DRAWS;++i)
            n1+=old_visible(older+c,boxes[i].lo,boxes[i].hi);
    const double middle=seconds();
    for(unsigned c=0;c<CAMERAS;++c)
        for(unsigned i=0;i<DRAWS;++i)
            n2+=jak_static_frustum_visible_cached(newer+c,boxes[i].lo,boxes[i].hi,boxes[i].abs);
    const double finish=seconds();
    assert(n1==n2 && n1>0 && n1<CAMERAS*DRAWS);
    const float bad[3]={NAN,0.f,1.f}, good[3]={1.f,1.f,1.f};
    float envelope[3];
    assert(!jak_static_frustum_box_envelope(bad,good,envelope));
    assert(!jak_static_frustum_box_envelope(good,(float[]){0.f,1.f,1.f},envelope));
    assert(jak_static_frustum_visible(newer,bad,good));
    printf("%u identical decisions; baseline %.2f ms; cached %.2f ms\n",
           CAMERAS*DRAWS,1000.*(middle-start),1000.*(finish-middle));
}
