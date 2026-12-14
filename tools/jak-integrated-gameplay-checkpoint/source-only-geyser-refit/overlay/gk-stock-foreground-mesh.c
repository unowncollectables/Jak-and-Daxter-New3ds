#include "gklite.h"
#include "foreground-mesh.h"
#include <string.h>
#include <math.h>
#ifndef GK_FG_MESH_QA
#define GK_FG_MESH_QA 0
#endif

/* OpenGOAL Jak 1 v0.3.6: collide-cache mesh methods 12 and 14 share the
 * same GOAL Triangle/PAT/AABB layout. Method 13 compares after a further
 * change into the native probe coordinate space; cache data stays world-space. No collision is made from render meshes. */
static uint32_t mesh_prim_type,mesh_type,cache_type;
static bool span(uint32_t p,size_t n)
{
    return gk_ee_base&&!(p&3u)&&p>=0x10004u&&n<=GK_EE_SIZE&&p<=GK_EE_SIZE-n;
}
static uint32_t word(uint32_t p)
{
    uint32_t v;
    memcpy(&v,gk_ee_base+p,4);
    return v;
}
uint32_t gk_native_add_stock_foreground_mesh(uint32_t prim,uint32_t cache,uint32_t local);
uint32_t gk_native_add_stock_foreground_mesh(uint32_t prim,uint32_t cache,uint32_t local)
{
    if(!span(prim,72)||word(prim-4)!=mesh_prim_type||
       !span(cache,FG_MIN_SIZE)||word(cache-4)!=cache_type||
       word(cache)>=FG_MAX_TRIS||word(cache+4)>=FG_MAX_PRIMS)return 0;
    const uint32_t mesh=word(prim+68);
    if(!span(mesh,28)||word(mesh-4)!=mesh_type)return 0;
    const uint32_t d=word(mesh+12),nv=word(mesh+8),nt=word(mesh+4);
    if(!nv||nv>FG_MESH_MAX_VERTS||!span(d,nv*16u)||!nt||
       nt>(GK_EE_SIZE-28u)/FG_INDEX_TRI_BYTES||!span(mesh,28u+nt*FG_INDEX_TRI_BYTES))return 0;
    const uint32_t core=word(prim);
    if(!span(core,140))return 0;
    const uint32_t proc=word(core+136);
    if(!span(proc,116))return 0;
    const uint32_t joint_array=word(proc+112);
    const int joint=(int8_t)gk_ee_base[prim+8];
    if(joint<0||!span(joint_array,32u*(1u+(unsigned)joint)))return 0;
    const uint32_t matrix=word(joint_array+28u+32u*(unsigned)joint);
    if(!span(matrix,64))return 0;
    float h;
    memcpy(&h,gk_ee_base+matrix+60,4);
    if(!isfinite(h)||h==0.f)return 0;
    unsigned n;
    const float (*verts)[4]=(const float (*)[4])(gk_ee_base+d);
    const float (*world)[4]=(const float (*)[4])(gk_ee_base+matrix);
    if(local){
        const uint32_t work=gk_sym_value("*collide-work*");
        if(!span(work,112))return 0;
        int32_t low[3],high[3];
        memcpy(low,gk_ee_base+work+16,sizeof low);
        memcpy(high,gk_ee_base+work+32,sizeof high);
        n=fg_indexed_mesh_add_probe(gk_ee_base+cache,FG_MIN_SIZE,cache,prim,gk_ee_base+prim+12,
                                  gk_ee_base+mesh+28,nt,verts,nv,world,
                                  (const float (*)[4])(gk_ee_base+work+48),low,high);
    }else n=fg_indexed_mesh_add(gk_ee_base+cache,FG_MIN_SIZE,cache,prim,gk_ee_base+prim+12,
                               gk_ee_base+mesh+28,nt,verts,nv,world);
#if GK_FG_MESH_QA
    static unsigned calls,added;
    if(calls++<12u||(n&&added++<60u)){
        uint32_t aid=0, ent=word(proc+48);
        if(span(ent,48)&&word(ent-4)==gk_type_offset("entity-actor"))aid=word(ent+44);
        gk_logf("QA SOURCE FG MESH aid=%lu prim=%lx v=%lu tr=%lu appended=%u cache=%lx proc=%lx matrix=%lx local=%lu",
                (unsigned long)aid,(unsigned long)prim,(unsigned long)nv,(unsigned long)nt,n,
                (unsigned long)cache,(unsigned long)proc,(unsigned long)matrix,(unsigned long)local);
    }
#else
    (void)n;
#endif
    return 0;
}
/* Generated GOAL reserves input/callee frames. Match other native leaf
 * callbacks and enter through an ARM wrapper rather than a Thumb address. */
extern void gk_add_stock_foreground_mesh_arm(void);
extern void gk_add_stock_local_foreground_mesh_arm(void);
bool gk_install_stock_foreground_mesh(void);
bool gk_install_stock_foreground_mesh(void)
{
    const uint32_t meta=gk_type_offset("type"),base=gk_type_offset("collide-shape-prim");
    mesh_prim_type=gk_type_offset("collide-shape-prim-mesh");
    mesh_type=gk_type_offset("collide-mesh");
    cache_type=gk_type_offset("collide-cache");
    if(!meta||!mesh_type||!cache_type||
       !span(base,sizeof(gk_type_obj))||word(base-4)!=meta||
       !span(mesh_prim_type,sizeof(gk_type_obj))||word(mesh_prim_type-4)!=meta)return false;
    gk_type_obj *shape=(gk_type_obj *)(gk_ee_base+mesh_prim_type);
    const gk_type_obj *ancestor=(const gk_type_obj *)(gk_ee_base+base);
    bool installed=false;
    for(unsigned method=12;method<=14;++method){
        const uintptr_t handler=method==13?(uintptr_t)gk_add_stock_local_foreground_mesh_arm:
                                           (uintptr_t)gk_add_stock_foreground_mesh_arm;
        const uint32_t entry=(uint32_t)(handler-(uintptr_t)gk_ee_base);
        if(shape->methods[method]==entry)installed=true;
        else if(shape->methods[method]&&shape->methods[method]==ancestor->methods[method]){
            shape->methods[method]=entry;
            installed=true;
        }
    }
    return installed;
}
