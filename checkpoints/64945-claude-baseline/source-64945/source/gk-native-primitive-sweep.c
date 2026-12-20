#include "gklite.h"
#include "foreground-cache.h"
#include "sphere-primitive-response.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>
#include <math.h>

extern float jak_sweep_sphere_triangle(const float a[4],const float d[4],float r,
                                       const float p[3][4],float h[4],float n[4]);
extern void gk_primitive_sweep_arm(void);
extern void gk_primitive_sweep_sphere_arm(void);
static uint32_t cache_type, sphere_type;

static bool span(uint32_t p,size_t n)
{
    return !(p&3u)&&p>=0x10000u&&n<=GK_EE_SIZE&&p<=GK_EE_SIZE-n;
}
static void *address(uint32_t p,size_t n,uintptr_t sp)
{
    const uintptr_t a=(uint32_t)((uintptr_t)gk_ee_base+p);
    if(span(p,n)||(!(p&3u)&&a>=sp&&a-sp<=32768u-n))return (void *)a;
    return NULL;
}
static unsigned word(uint32_t pos)
{
    unsigned v;memcpy(&v,gk_ee_base+pos,4);return v;
}
static unsigned half(uint32_t pos)
{
    uint16_t v;memcpy(&v,gk_ee_base+pos,2);return v;
}
static float dot(const float a[4],const float b[4])
{
    return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];
}
uint32_t gk_native_primitive_sweep(uint32_t prim,uint32_t out,uint32_t sphere,uint32_t direction,
                                  uint32_t limit_bits,uint32_t action)
{
    float answer=-100000000.f;uint32_t answer_bits;
    uintptr_t sp=(uintptr_t)&answer;
    float *q=address(out,84,sp);
    const void *a=address(sphere,16,sp),*v=address(direction,16,sp);
    if(gk_ee_base&&cache_type&&q&&a&&v&&span(prim,FG_PRIM_BYTES))
    {
        uint32_t c=word(prim+32);
        if(span(c,FG_MIN_SIZE)&&word(c-4)==cache_type)
        {
            const unsigned count=word(c), start=half(prim+40), n=half(prim+42);
            if(count<=FG_MAX_TRIS&&start<=count&&n<=count-start)
            {
                float limit,s[4],d[4];
                memcpy(&limit,&limit_bits,4);
                if(!(limit>=0))limit=2.f;
                memcpy(s,a,16);memcpy(d,v,16);
                for(unsigned i=start;i<start+n;++i)
                {
                    const uint32_t t=c+FG_TRIS_OFFSET+i*FG_TRI_BYTES;
                    float tri[3][4],p[4],normal[4];
                    memcpy(tri,gk_ee_base+t,48);
                    float hit=jak_sweep_sphere_triangle(s,d,s[3],tri,p,normal);
                    if(!(hit>=0&&hit<limit))continue;
                    if(action&1u)
                    {
                        float toward[4]={s[0]-p[0],s[1]-p[1],s[2]-p[2],0};
                        if(dot(d,normal)>=0||dot(toward,normal)<0)continue;
                    }
                    memcpy(q,tri,48);
                    memcpy(q+12,p,16);
                    memcpy(q+16,normal,16);
                    memcpy(q+20,gk_ee_base+t+48,4);
                    answer=limit=hit;
                }
            }
        }
    }
    memcpy(&answer_bits,&answer,4);
    return answer_bits;
}
uint32_t gk_native_sphere_primitive(uint32_t prim,uint32_t out,uint32_t sphere,uint32_t direction,
                                    uint32_t limit_bits,uint32_t action)
{
    float answer=-100000000.f, limit;
    uintptr_t sp=(uintptr_t)&answer;
    void *q=address(out,sizeof(JakSphereHit),sp);
    const void *a=address(sphere,16,sp), *v=address(direction,16,sp);
    if(gk_ee_base&&cache_type&&sphere_type&&q&&a&&v&&span(prim,FG_PRIM_BYTES))
    {
        const uint32_t c=word(prim+32), src=word(prim+36);
        if(span(c,FG_MIN_SIZE)&&word(c-4)==cache_type&&span(src,72)&&word(src-4)==sphere_type&&
           prim>=c+FG_CACHE_HEAD&&prim<c+FG_TRIS_OFFSET&&
           (prim-c-FG_CACHE_HEAD)%FG_PRIM_BYTES==0&&
           (prim-c-FG_CACHE_HEAD)/FG_PRIM_BYTES<word(c+4)&&word(c+4)<=100u)
        {
            float moving[4], dir[4], fixed[4];
            memcpy(&limit,&limit_bits,4);
            memcpy(moving,a,16);
            memcpy(dir,v,16);
            memcpy(fixed,gk_ee_base+prim,16);
            JakSphereHit hit;
            answer=jak_solve_sphere_primitive(moving,dir,fixed,limit,action,word(src+68),&hit);
            if(answer>=0)memcpy(q,&hit,sizeof(hit));
        }
    }
    uint32_t bits;
    memcpy(&bits,&answer,sizeof(bits));
    return bits;
}
bool gk_install_native_primitive_sweep(void)
{
    const uint32_t t=gk_type_offset("collide-cache-prim"), meta=gk_type_offset("type");
    if(!gk_ee_base||!span(t,sizeof(gk_type_obj))||word(t-4)!=meta||gk_func_value("(method 9 collide-cache-prim)"))
        return false;
    cache_type=gk_type_offset("collide-cache");
    if(!cache_type)return false;
    const uint32_t b=(uint32_t)((uintptr_t)gk_primitive_sweep_arm-(uintptr_t)gk_ee_base);
    gk_type_obj *type=(gk_type_obj *)(gk_ee_base+t);
    type->methods[9]=b;
    sphere_type=gk_type_offset("collide-shape-prim-sphere");
    if(sphere_type&&!gk_func_value("(method 10 collide-cache-prim)"))
    {
        const uint32_t entry=(uint32_t)((uintptr_t)gk_primitive_sweep_sphere_arm-(uintptr_t)gk_ee_base);
        if(type->methods[10]!=entry)
            gk_logf("SOURCE native swept sphere primitive installed: old=%lx new=%lx",
                    (unsigned long)type->methods[10],(unsigned long)entry);
        type->methods[10]=entry;
    }
    return true;
}
