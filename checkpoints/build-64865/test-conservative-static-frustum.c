#define _POSIX_C_SOURCE 200809L
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "conservative-static-frustum.h"

typedef struct {float low[3],high[3];} Box;
static uint32_t seed=0x6412511eu;
static float random_between(float lo,float hi)
{
    seed=1664525u*seed+1013904223u;
    return lo+(hi-lo)*(float)(seed>>8)*0x1p-24f;
}
static float ftransform(const float p[4],float x,float y,float z)
{
    return p[0]*x+p[1]*y+p[2]*z+p[3];
}
static bool old_visible(const float p[3][4],const Box *b)
{
    unsigned outside=15u;
    for(unsigned j=0;j<8;++j){
        const float x=j&1u?b->high[0]:b->low[0],y=j&2u?b->high[1]:b->low[1];
        const float z=j&4u?b->high[2]:b->low[2];
        const float a=ftransform(p[0],x,y,z),c=ftransform(p[1],x,y,z);
        const float w=ftransform(p[2],x,y,z);
        if(!(isfinite(a)&&isfinite(c)&&isfinite(w)))return true;
        const float e=fmaxf(1.f,fabsf(w))*.002f;
        outside&=(unsigned)(a < -w-e)|((unsigned)(a > w+e)<<1)|
                 ((unsigned)(c < -w-e)<<2)|((unsigned)(c > w+e)<<3);
        if(!outside)return true;
    }
    return false;
}
static double secs(void)
{
    struct timespec t;
    assert(clock_gettime(CLOCK_MONOTONIC,&t)==0);
    return t.tv_sec+t.tv_nsec*1e-9;
}
int main(void)
{
    const float basic[3][4]={{1,0,0,0},{0,1,0,0},{0,0,1,0}};
    JakStaticFrustum f;
    jak_static_frustum_build(&f,basic[0],basic[1],basic[2]);
    const Box visible={{-1,-1,2},{1,1,3}},
        hidden={{5,0,2},{6,1,3}}, boundary={{1.9999f,.1f,2},{2.1f,.2f,2}},
        garbage={{NAN,0,0},{1,1,1}};
    assert(jak_static_frustum_visible(&f,visible.low,visible.high));
    assert(!jak_static_frustum_visible(&f,hidden.low,hidden.high));
    assert(jak_static_frustum_visible(&f,boundary.low,boundary.high));
    assert(jak_static_frustum_visible(&f,garbage.low,garbage.high));
    for(unsigned k=0;k<128;++k){
        float rows[3][4];
        for(unsigned r=0;r<3;++r)
            for(unsigned i=0;i<4;++i)rows[r][i]=random_between(-8.f,8.f);
        jak_static_frustum_build(&f,rows[0],rows[1],rows[2]);
        for(unsigned i=0;i<2048;++i){
            Box b;
            for(unsigned a=0;a<3;++a){
                b.low[a]=random_between(-2048.f,2048.f);
                b.high[a]=b.low[a]+random_between(0.f,100.f);
            }
            const bool old=old_visible(rows,&b);
            const bool new=jak_static_frustum_visible(&f,b.low,b.high);
            assert(!old||new); /* never newly hide a box in the existing test */
        }
    }
    enum {N=120000,REPEAT=22};
    Box *data=malloc(sizeof(Box)*N);
    assert(data);
    for(unsigned i=0;i<N;++i){
        const float x=random_between(-80,80),y=random_between(-80,80);
        const float z=random_between(.3f,50.f);
        data[i]=(Box){{x,y,z},{x+3.5f,y+2.9f,z+4.f}};
    }
    jak_static_frustum_build(&f,basic[0],basic[1],basic[2]);
    unsigned old_draws=0,new_draws=0;
    const double start=secs();
    for(unsigned j=0;j<REPEAT;++j)
        for(unsigned i=0;i<N;++i)old_draws+=old_visible(basic,data+i);
    const double middle=secs();
    for(unsigned j=0;j<REPEAT;++j)
        for(unsigned i=0;i<N;++i)new_draws+=jak_static_frustum_visible(&f,data[i].low,data[i].high);
    const double stop=secs();
    assert(new_draws>=old_draws&&new_draws-old_draws<=REPEAT*25u);
    printf("262144 conservative comparisons passed; old=%u new=%u\n",old_draws,new_draws);
    printf("Host cull pass only: corners %.2f ms, planes %.2f ms.\n",
           1000.*(middle-start),1000.*(stop-middle));
    free(data);
}
