#include "gklite.h"
#include <math.h>
#include <string.h>

/* Native equivalent of the original group add-to-bounding-box method.
   Use transformed primitive spheres, their original collide masks and the
   caller's expansion. Nothing here supplies or modifies terrain. */
enum {PRIM_SPHERE=12, PRIM_MASK=60, GROUP_LEN=68, GROUP_CAP=72, GROUP_ITEMS=76};
typedef struct {
    float lo[4],hi[4],expand;
    uint32_t group_type;
    unsigned budget;
    bool any;
} ShapeBounds;
static bool bounds_span(uint32_t offset,size_t size){
    return !(offset&3u)&&offset>=0x10000u&&size<=GK_EE_SIZE&&offset<=GK_EE_SIZE-size;
}
static uint32_t bounds_word(uint32_t offset){
    uint32_t v; memcpy(&v,gk_ee_base+offset,4); return v;
}
static void add_leaf(uint32_t prim,ShapeBounds *b){
    float s[4],lo[3],hi[3];
    memcpy(s,gk_ee_base+prim+PRIM_SPHERE,sizeof s);
    const float r=s[3]+b->expand;
    if(r>=0&&isfinite(r)&&s[3]>=0&&isfinite(s[3])){
        unsigned axis;
        for(axis=0;axis<3;++axis){
            lo[axis]=s[axis]-r;hi[axis]=s[axis]+r;
            if(!isfinite(lo[axis])||!isfinite(hi[axis]))break;
        }
        if(axis==3){
            for(axis=0;axis<3;++axis){
                if(!b->any||lo[axis]<b->lo[axis])b->lo[axis]=lo[axis];
                if(!b->any||hi[axis]>b->hi[axis])b->hi[axis]=hi[axis];
            }
            b->any=true;
            return;
        }
    }
    /* No finite world-space volume can be formed for this leaf. Keep
       other genuine, transformed primitives; never substitute fake bounds. */
}
static bool add_group(uint32_t group,uint32_t mask,unsigned depth,ShapeBounds *b){
    if(depth>8||!bounds_span(group,GROUP_ITEMS)||bounds_word(group-4)!=b->group_type)return false;
    const uint32_t n=bounds_word(group+GROUP_LEN),cap=bounds_word(group+GROUP_CAP);
    if(n>cap||cap>256||!bounds_span(group,GROUP_ITEMS+4u*n))return false;
    for(unsigned i=0;i<n;++i){
        if(!b->budget)return false;
        --b->budget;
        const uint32_t prim=bounds_word(group+GROUP_ITEMS+4u*i);
        if(!bounds_span(prim,PRIM_MASK+4))return false;
        if(!(bounds_word(prim+PRIM_MASK)&mask))continue;
        if(bounds_word(prim-4)==b->group_type){
            if(!add_group(prim,mask,depth+1,b))return false;
        }else add_leaf(prim,b);
    }
    return true;
}

uint32_t gk_native_group_shape_bounds(uint32_t group,uint32_t mask,uint32_t goal_false){
    if(!gk_ee_base)return 0;
    const uint32_t work=gk_sym_value("*pc-bounding-box-work*");
    static uint32_t group_type;
    static const void *base;
    if(base!=gk_ee_base){group_type=0;base=gk_ee_base;}
    if(!group_type)group_type=gk_type_offset("collide-shape-prim-group");
    if(!group_type||!bounds_span(work,48))return 0;
    ShapeBounds b={.group_type=group_type,.budget=1024};
    memcpy(&b.expand,gk_ee_base+work+32,4);
    if(!isfinite(b.expand)||!add_group(group,mask,0,&b))return 0;
    if(!b.any)return goal_false;
    b.lo[3]=b.hi[3]=1.f;
    memcpy(gk_ee_base+work,b.lo,16);
    memcpy(gk_ee_base+work+16,b.hi,16);
    return goal_false+8u;
}
