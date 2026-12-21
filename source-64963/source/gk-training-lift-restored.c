#include "gklite.h"
#include "gk-training-rider-probe.h"
#include "gk-training-stock-lift-spline.h"
#include <string.h>
#include <math.h>

enum { FG_INDEX_TRI_BYTES=8 };
static uint32_t mesh_prim_type, mesh_type;
static bool span(uint32_t p,uint32_t n){
    return gk_ee_base && !(p&3u) && p>=0x10004u && p<GK_EE_SIZE && n<=GK_EE_SIZE-p;
}
static uint32_t word(uint32_t p){uint32_t w;memcpy(&w,gk_ee_base+p,4u);return w;}
/* Restore the missing sphere-support leaf for this authored lift only.
 * Stock on-platform, detect-riders and pull-riders still own the rider;
 * the general mesh routines and the actor's path are unchanged. */
static uint32_t stock_lift_entity, stock_lift_type, stock_rider_sphere;
uintptr_t gk_training_rider_original_handler;
extern void gk_training_rider_support_arm(void);

static unsigned char *overlap_result(uint32_t off)
{
    if(span(off,100u))return gk_ee_base+off;
#if defined(__arm__)
    uintptr_t sp;
    __asm__ volatile("mov %0, sp":"=r"(sp));
    const uintptr_t abs=(uint32_t)((uintptr_t)gk_ee_base+off);
    if(!(abs&3u)&&abs>=sp&&abs-sp<=65536u-100u)return (unsigned char*)abs;
#endif
    return NULL;
}
static gk_lift_v3 world_point(const float m[4][4],uint32_t v)
{
    float in[3],value[3];memcpy(in,gk_ee_base+v,12u);
    for(unsigned k=0;k<3;++k)
        value[k]=((m[3][k]+m[0][k]*in[0])+m[1][k]*in[1])+m[2][k]*in[2];
    return (gk_lift_v3){value[0],value[1],value[2]};
}
static void store_v(unsigned char *p,gk_lift_v3 in)
{
    const float v[4]={in.x,in.y,in.z,1.f};memcpy(p,v,sizeof v);
}
uint32_t gk_training_lift_sphere_support(uint32_t prim,uint32_t other,uint32_t dst)
{
    if(!span(prim,72u)||word(prim-4u)!=mesh_prim_type||!stock_rider_sphere||
       !span(other,40u)||word(other-4)!=stock_rider_sphere)return 0;
    const uint32_t root=word(prim), proc=span(root,160u)?word(root+136u):0;
    if(!stock_lift_type||!span(proc,116u)||word(proc-4u)!=stock_lift_type||
       word(proc+108u)!=root||word(root+156u)!=prim)return 0;
    const uint32_t ent=word(proc+48u);
    if(!stock_lift_entity||!span(ent,56u)||word(ent-4u)!=stock_lift_entity||
       word(ent+44u)!=17717u||(word(prim+8u)&255u))return 0;
    const uint32_t mesh=word(prim+68u),arr=word(proc+112u);
    if(!span(mesh,28u)||word(mesh-4u)!=mesh_type||!span(arr,32u)||word(arr)!=4u)return 1;
    const uint32_t matrix=word(arr+28u),nt=word(mesh+4u),nv=word(mesh+8u),v=word(mesh+12u);
    if(!span(matrix,64u)||nt!=96u||!nv||nv>256u||
       !span(v,16u*nv)||!span(mesh,28u+96u*FG_INDEX_TRI_BYTES))return 1;
    unsigned char *output=overlap_result(dst);
    if(!output)return 1;
    float w[4][4],b[4],best;
    memcpy(w,gk_ee_base+matrix,sizeof w);
    if(w[3][3]!=1.f)return 1;
    memcpy(b,gk_ee_base+other+12u,sizeof b);
    memcpy(&best,output,4u);
    const gk_lift_v3 center={b[0],b[1],b[2]};
    for(unsigned i=0;i<nt;++i){
        const uint32_t t=mesh+28u+FG_INDEX_TRI_BYTES*i;
        const unsigned char *index=gk_ee_base+t;
        if(index[0]>=nv||index[1]>=nv||index[2]>=nv)continue;
        const unsigned pat=word(t+4u);
        if((pat&56u)!=0u&&(pat&56u)!=16u)continue;
        const gk_lift_v3 face[3]={world_point(w,v+16u*index[0]),world_point(w,v+16u*index[1]),
                                  world_point(w,v+16u*index[2])};
        float dist;gk_lift_v3 near,normal;
        if(!gk_original_rider_support(center,b[3],face,pat,best,&dist,&near,&normal))continue;
        best=dist;
        memcpy(output,&best,4u);memcpy(output+4u,&prim,4u);memcpy(output+8u,&other,4u);
        for(unsigned j=0;j<3u;++j)store_v(output+16u+16u*j,face[j]);
        store_v(output+64u,near);store_v(output+80u,normal);
        memcpy(output+96u,&pat,4u);
    }
    return 1;
}


/* Stock detect-riders owns the overlap, active rider group, and ridden
 * event. Correct this one actor's generated local transform and handle
 * after detection, before its normal authored update and pull pass. */
uintptr_t gk_training_rider_original_detect;
static uint32_t stock_rider_group;
extern void gk_training_rider_detect_arm(void);
uint32_t gk_training_lift_detect_riders(uint32_t root,uint32_t current)
{
    const uint32_t proc=span(root,164u)?word(root+136u):0;
    if(!stock_lift_type||!span(proc,116u)||proc!=current||word(proc-4u)!=stock_lift_type||
       word(proc+108u)!=root||!gk_training_rider_original_detect)return 0;
    const uint32_t ent=word(proc+48u),prim=word(root+156u),arr=word(proc+112u);
    if(!span(ent,56u)||word(ent-4u)!=stock_lift_entity||word(ent+44u)!=17717u||
       !span(prim,72u)||word(prim-4u)!=mesh_prim_type||word(prim)!=root||
       !span(arr,32u)||word(arr)!=4u||(word(prim+8u)&255u))return 0;
    const uint32_t matrix=word(arr+28u);
    gk_call1((const void*)gk_training_rider_original_detect,gk_ee_base,proc,GK_SYMTAB_OFF,root);
    const uint32_t g=word(root+160u),player=gk_sym_value("*target*");
    if(!span(g,44u)||word(g-4u)!=stock_rider_group||word(g)!=1u||word(g+4u)!=1u||
       word(g+20u)!=prim||!span(matrix,64u)||!span(player,116u))return 1;
    const uint32_t player_cell=word(g+12u),hpid=word(g+16u),live_pid=word(player+36u);
    if(!span(player_cell,4u)||word(player_cell)!=player||!live_pid||(hpid&&hpid!=live_pid))return 1;
    const uint32_t target_root=word(player+108u);
    if(!span(target_root,28u))return 1;
    float m[4][4],v[4];memcpy(m,gk_ee_base+matrix,sizeof m);
    memcpy(v,gk_ee_base+target_root+12u,sizeof v);
    gk_lift_v3 local;
    if(!gk_stock_rider_local(m,(gk_lift_v3){v[0],v[1],v[2]},&local)||
       fabsf(local.x)>24576.f||fabsf(local.y)>24576.f||fabsf(local.z)>24576.f)return 1;
    store_v(gk_ee_base+g+28u,local);
    memcpy(gk_ee_base+g+16u,&live_pid,4u);
    return 1;
}


/* Scope the scalar evaluator to the single authored Geyser Rock lift.
 * Timing, phase easing, mirrored travel, and all motion/rider events
 * remain owned by the original process. No replacement control points. */
static uint32_t stock_lift_curve_type;
uintptr_t gk_training_lift_original_curve_eval;
extern void gk_training_lift_curve_arm(void);
uint32_t gk_training_lift_curve_eval(uint32_t curve,uint32_t out,uint32_t sample_bits)
{
    if(!stock_lift_curve_type||!span(curve,28u)||word(curve-4u)!=stock_lift_curve_type||
       (word(curve)&16u)||!span(out,16u))return 0;
    const uint32_t proc=word(curve+8u);
    if(!stock_lift_type||!span(proc,116u)||word(proc-4u)!=stock_lift_type)return 0;
    const uint32_t ent=word(proc+48u);
    if(!span(ent,56u)||word(ent-4u)!=stock_lift_entity||word(ent+44u)!=17717u)return 0;
    const uint32_t verts=word(curve+12u),knots=word(curve+20u);
    if(word(curve+16u)!=6u||word(curve+24u)!=10u||!span(verts,96u)||!span(knots,40u))return 0;
    float v[6][4],k[10],f,w[4];
    memcpy(v,gk_ee_base+verts,sizeof v);memcpy(k,gk_ee_base+knots,sizeof k);
    memcpy(&f,&sample_bits,sizeof f);
    if(!gk_training_eval_authored_spline(v,k,f,w))return 0;
    memcpy(gk_ee_base+out,w,sizeof w);
    return 1;
}


bool gk_install_restored_training_lift(void)
{
    const uint32_t meta=gk_type_offset("type");
    if(!meta)return false;
    mesh_prim_type=gk_type_offset("collide-shape-prim-mesh");
    mesh_type=gk_type_offset("collide-mesh");
    gk_type_obj *shape=span(mesh_prim_type,108u)&&word(mesh_prim_type-4u)==meta
        ?(gk_type_obj*)(gk_ee_base+mesh_prim_type):NULL;
    stock_lift_type=gk_type_offset("plat-eco");
    stock_lift_entity=gk_type_offset("entity-actor");
    stock_rider_sphere=gk_type_offset("collide-shape-prim-sphere");
    const uint32_t rider=gk_func_value("(method on-platform-test collide-shape-prim-mesh)");
    stock_rider_group=gk_type_offset("collide-sticky-rider-group");
    const uint32_t moving=gk_type_offset("collide-shape-moving");
    const uint32_t detect=gk_func_value("(method detect-riders! collide-shape)");
    stock_lift_curve_type=gk_type_offset("curve-control");
    const uint32_t eval=gk_func_value("(method eval-path-curve! curve-control)");
    if(!shape||!mesh_type||!stock_lift_type||!stock_lift_entity||!stock_rider_sphere||
       !stock_rider_group||!rider||!detect||!eval||
       !span(moving,160u)||word(moving-4u)!=meta||
       !span(stock_lift_curve_type,72u)||word(stock_lift_curve_type-4u)!=meta)return false;
    uint32_t *rider_slot=&shape->methods[22];
    uint32_t *detect_slot=(uint32_t*)(gk_ee_base+moving+156u);
    uint32_t *curve_slot=(uint32_t*)(gk_ee_base+stock_lift_curve_type+68u);
    if(*rider_slot!=rider||*detect_slot!=detect||*curve_slot!=eval)return false;
    gk_training_rider_original_handler=(uintptr_t)gk_ee_base+rider;
    gk_training_rider_original_detect=(uintptr_t)gk_ee_base+detect;
    gk_training_lift_original_curve_eval=(uintptr_t)gk_ee_base+eval;
    *rider_slot=(uint32_t)((uintptr_t)gk_training_rider_support_arm-(uintptr_t)gk_ee_base);
    *detect_slot=(uint32_t)((uintptr_t)gk_training_rider_detect_arm-(uintptr_t)gk_ee_base);
    *curve_slot=(uint32_t)((uintptr_t)gk_training_lift_curve_arm-(uintptr_t)gk_ee_base);
    return true;
}
