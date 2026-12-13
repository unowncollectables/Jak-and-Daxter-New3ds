#include "gklite.h"
#include "finite-sphere-bounds.h"
#include <string.h>
#ifndef GK_BOUND_WITNESS
#define GK_BOUND_WITNESS 0
#endif
static bool span(uint32_t p,size_t n)
{
    return gk_ee_base&&!(p&3u)&&p>=0x10004u&&n<=GK_EE_SIZE&&p<=GK_EE_SIZE-n;
}
static uint32_t read32(uint32_t p)
{
    uint32_t x;
    memcpy(&x,gk_ee_base+p,4);
    return x;
}
static bool recurse(uint32_t p,uint32_t type,uint32_t sphere,uint32_t mesh,
                    uint32_t mask,float margin,JakSphereBounds *out,unsigned depth)
{
    if(depth>5||!span(p,68))return false;
    if(!(read32(p+60)&mask))return true;
    uint32_t t=read32(p-4);
    if(t!=type){
        if(t!=sphere&&t!=mesh)return false;
        float s[4];memcpy(s,gk_ee_base+p+12,sizeof s);
        (void)jak_add_finite_sphere(out,s,margin);
        return true;
    }
    if(!span(p,76))return false;
    unsigned n=read32(p+68);
    if(n>96||!span(p,76+4u*n))return false;
    for(unsigned i=0;i<n;++i)
        if(!recurse(read32(p+76+4u*i),type,sphere,mesh,mask,margin,out,depth+1u))
            return false;
    return true;
}
/* Only replaces the original result if a local, normally active child sphere
 * would otherwise poison the bounds. Valid frames use the original routine.
 * Restoring the original animated joint itself is a separate job. */
uint32_t gk_valid_shape_aabb(uint32_t shape,uint32_t destination,uint32_t margin_bits,uint32_t mask)
{
    if(!mask||!span(shape,160)||!gk_ee_base)return 0;
    const uint32_t target=gk_sym_value("*target*"),target_type=gk_type_offset("target");
    if(!target_type||!span(target,112)||read32(target-4)!=target_type||read32(target+108)!=shape)return 0;
    const uintptr_t addr=(uint32_t)((uintptr_t)gk_ee_base+destination);
    const uintptr_t here=(uintptr_t)&target;
    if((destination&3u)||(!span(destination,32u)&&!(addr>=here&&addr-here<=32768u-32u)))return 0;
    const uint32_t group=gk_type_offset("collide-shape-prim-group"), sphere=gk_type_offset("collide-shape-prim-sphere"),
                   mesh=gk_type_offset("collide-shape-prim-mesh");
    if(!group||!sphere||!mesh)return 0;
    const uint32_t root=read32(shape+156);
    if(!span(root,68)||read32(root-4)!=group||!(read32(root+60)&mask))return 0;
    float margin;memcpy(&margin,&margin_bits,4);
    JakSphereBounds box={0};
    if(!recurse(root,group,sphere,mesh,mask,margin+4.096f,&box,0)||!box.invalid||!box.valid)return 0;
    memcpy((void*)addr,box.lo,16);
    memcpy((void*)(addr+16),box.hi,16);
#if GK_BOUND_WITNESS
    static unsigned samples;
    if(samples++<12u)gk_logf("QA FINITE BOUNDS shape=%lx valid=%u refused=%u Y=%.5f..%.5f",
        (unsigned long)shape,box.valid,box.invalid,(double)box.lo[1]/4096.,(double)box.hi[1]/4096.);
#endif
    return 1;
}
