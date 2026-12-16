/* Source-level integration candidate for gk-lite, not the exact QA image.
 * Bind after the original game top-level and after the GOAL types exist.
 * Keep all previous method paths for non-rope objects.
 */
#include "gklite.h"
#include "foreground-cache.h"
#include <string.h>
#include <math.h>

enum {
    MESH_METHOD_BOX=12, MESH_METHOD_LINE=13, MESH_METHOD_Y=14,
    PRIM_SHAPE=0, PRIM_JOINT=8, PRIM_CORE=12, PRIM_MESH=68, PRIM_MESH_ID=72,
    COL_SHAPE_ACTOR=136, COL_SHAPE_ROOT_PRIM=156, ACTOR_ROOT=108,
    ACTOR_NODES=112, ACTOR_SUBTYPE_NAME=180, NODE_MATRIX_BASE=28, NODE_STRIDE=32,
    MESH_NUM_TRIS=4, MESH_NUM_VERTICES=8, MESH_VERTICES_PTR=12,
    MESH_MAX_TMP=24*FG_MESH_FACE_BYTES
};

static struct rope_fg {
    unsigned char *ee;
    uint32_t rope, cache, prim, shape, mesh, pop, scratch, fallback[3], absent[3];
    uint32_t meta, drawable, nodes;
    uint32_t box_queries, faces, misses;
    int active, entering;
} rf;

static bool span(uint32_t o, size_t n) {
    return o>=0x10000u && (o&3u)==0 && n<=GK_EE_SIZE && o<=GK_EE_SIZE-n;
}
static uint32_t get(uint32_t i) {
    uint32_t x;
    memcpy(&x,rf.ee+i,sizeof(x));
    return x;
}
static bool typed(uint32_t o,size_t n,uint32_t kind) {
    return span(o,n) && kind && get(o-4u)==kind;
}
static uintptr_t native(uint32_t o) {
    return (uintptr_t)((uint32_t)(uintptr_t)rf.ee+o);
}
static uint32_t offset(const void *fn) {
    return (uint32_t)((uintptr_t)fn-(uintptr_t)rf.ee);
}
static bool matches_board(uint32_t a,uint32_t *mo,uint32_t *mat) {
    if(!typed(a,PRIM_MESH_ID+4,rf.prim)||get(a+PRIM_MESH_ID)!=3)return false;
    unsigned joint=rf.ee[a+PRIM_JOINT];
    if(joint<4||joint>=20)return false;
    uint32_t s=get(a+PRIM_SHAPE);
    if(!typed(s,COL_SHAPE_ROOT_PRIM+4,rf.shape))return false;
    uint32_t actor=get(s+COL_SHAPE_ACTOR);
    if(!typed(actor,ACTOR_SUBTYPE_NAME+4,rf.rope)||get(actor+ACTOR_ROOT)!=s)return false;
    uint32_t name=get(actor+ACTOR_SUBTYPE_NAME);
    static const char required[]="ropebridge-32";
    if(!span(name,4+sizeof(required))||get(name)!=sizeof(required)-1u||
       memcmp(rf.ee+name+4,required,sizeof(required)))return false;
    uint32_t m=get(a+PRIM_MESH);
    if(!typed(m,28+24*8,rf.mesh)||get(m)!=UINT32_MAX-2u||
       get(m+MESH_NUM_TRIS)!=24||get(m+MESH_NUM_VERTICES)!=20||
       !span(get(m+MESH_VERTICES_PTR),20*16))return false;
    uint32_t nodes=get(actor+ACTOR_NODES);
    uint32_t row=NODE_MATRIX_BASE+NODE_STRIDE*joint;
    if(!span(nodes,row+4))return false;
    uint32_t x=get(nodes+row);
    if(!span(x,64)||get(x+60)!=0x3f800000u)return false;
    for(unsigned i=0;i<16;++i)
        if((get(x+i*4u)&0x7f800000u)==0x7f800000u)return false;
    *mo=m;*mat=x;
    return true;
}
static bool derives(uint32_t kind,uint32_t parent)
{
    for(unsigned i=0;i<48u&&typed(kind,16u,rf.meta);++i){
        if(kind==parent)return true;
        const uint32_t next=get(kind+4u);
        if(next==kind)break;
        kind=next;
    }
    return false;
}
static bool reject_layout(unsigned stage,uint32_t a,uint32_t observed,uint32_t expected)
{
    static unsigned seen[12];
    if(stage<12u&&seen[stage]++<4u)
        gk_logf("QA foreground layout stage=%u obj=%lx observed=%lx expected=%lx",
            stage,(unsigned long)a,(unsigned long)observed,(unsigned long)expected);
    return false;
}
/* Use the same authored collide-mesh and joint transform as the
 * original push-away and rider collision. The foreground list also
 * needs these faces in its own cache for sweep, line and y queries. */
static bool indexed_mesh(uint32_t a,uint32_t c,unsigned *appended)
{
    *appended=0;
    if(!typed(a,PRIM_MESH_ID+4u,rf.prim)||!typed(c,FG_MIN_SIZE,rf.cache))
        return reject_layout(1u,a,span(c,4u)?get(c-4u):0u,rf.cache);
    const uint32_t mesh=get(a+PRIM_MESH);
    if(mesh==0u||mesh==GK_SYMTAB_OFF)return true; /* inactive collision mesh */
    if(!typed(mesh,28u,rf.mesh))return reject_layout(2u,a,span(mesh,4u)?get(mesh-4u):mesh,rf.mesh);
    const uint32_t nf=get(mesh+MESH_NUM_TRIS),nv=get(mesh+MESH_NUM_VERTICES);
    const uint32_t vertices=get(mesh+MESH_VERTICES_PTR);
    if(!nf||!nv)return true;
    if(nf>2048u||nv>256u||!span(mesh,28u+nf*8u)||!span(vertices,nv*16u))
        return reject_layout(3u,a,nf,nv);
    const uint32_t s=get(a+PRIM_SHAPE);
    if(!span(s,COL_SHAPE_ROOT_PRIM+4u)||!derives(get(s-4u),rf.shape))
        return reject_layout(4u,a,span(s,4u)?get(s-4u):s,rf.shape);
    const uint32_t actor=get(s+COL_SHAPE_ACTOR);
    if(!span(actor,ACTOR_NODES+4u)||!derives(get(actor-4u),rf.drawable))
        return reject_layout(5u,a,span(actor,4u)?get(actor-4u):actor,rf.drawable);
    if(get(actor+ACTOR_ROOT)!=s)return reject_layout(6u,a,get(actor+ACTOR_ROOT),s);
    const uint32_t nodes=get(actor+ACTOR_NODES),joint=rf.ee[a+PRIM_JOINT];
    if(!typed(nodes,12u,rf.nodes))return reject_layout(7u,a,span(nodes,4u)?get(nodes-4u):nodes,rf.nodes);
    if(joint>=128u||joint>=get(nodes)||joint>=get(nodes+4u))return reject_layout(8u,a,joint,get(nodes));
    const uint32_t row=NODE_MATRIX_BASE+NODE_STRIDE*joint;
    if(!span(nodes,row+4u))return reject_layout(9u,a,nodes,row);
    const uint32_t mat=get(nodes+row);
    if(!span(mat,64u))return reject_layout(10u,a,mat,64u);
    float m[16];int32_t lo[3],hi[3];
    memcpy(m,rf.ee+mat,sizeof m);memcpy(lo,rf.ee+c+60u,sizeof lo);memcpy(hi,rf.ee+c+76u,sizeof hi);
    /* The stock transform reads XYZ and does not use a homogeneous
       bottom-right sentinel. Do reject a missing/singular XYZ basis. */
    const float det=m[0]*(m[5]*m[10]-m[9]*m[6])-
                    m[4]*(m[1]*m[10]-m[9]*m[2])+m[8]*(m[1]*m[6]-m[5]*m[2]);
    if(!isfinite(det)||fabsf(det)<1e-6f){
        static unsigned absent_matrix;
        if(absent_matrix++<6u)gk_logf("QA foreground joint matrix obj=%lx joint=%u meshjoint=%lx owner=%lx basis=%lx/%lx/%lx origin=%lx/%lx/%lx",
            (unsigned long)a,joint,(unsigned long)get(mesh),(unsigned long)actor,
            (unsigned long)get(mat),(unsigned long)get(mat+20u),(unsigned long)get(mat+40u),
            (unsigned long)get(mat+48u),(unsigned long)get(mat+52u),(unsigned long)get(mat+56u));
        return reject_layout(10u,a,get(mat+60u),0x3f800000u);
    }
    if(fg_append_indexed_faces(rf.ee+c,GK_EE_SIZE-c,c,a,rf.ee+a+PRIM_CORE,
        rf.ee+vertices,nv,rf.ee+mesh+28u,nf,m,lo,hi,get(c+8u),appended))return true;
    return reject_layout(11u,a,get(c),get(c+4u));
}
static uint32_t dispatch(unsigned which,uint32_t a,uint32_t c) {
    uint32_t m,x,pp=gk_read_pp();
    if(rf.ee==gk_ee_base&&rf.active&&!rf.entering&&typed(c,FG_MIN_SIZE,rf.cache)&&matches_board(a,&m,&x)) {
        uint32_t n=get(c),pn=get(c+4);
        if(n<=FG_MAX_TRIS-24u&&pn<FG_MAX_PRIMS) {
            rf.entering=1;
            gk_call3((const void*)native(rf.pop),rf.ee,pp,GK_SYMTAB_OFF,m,rf.scratch,x);
            rf.entering=0;
            fg_append_native_faces(rf.ee+c,GK_EE_SIZE-c,c,a,rf.ee+a+PRIM_CORE,
                                   rf.ee+rf.scratch,MESH_MAX_TMP,24);
        }
        return GK_SYMTAB_OFF;
    }
    if(rf.ee==gk_ee_base&&rf.active&&rf.fallback[which]) {
        if(!rf.entering&&rf.fallback[which]==rf.absent[which]){
            unsigned count;
            if(indexed_mesh(a,c,&count)){
                rf.faces+=count;
                if(++rf.box_queries<=3u||!(rf.box_queries&0xfffu))
                    gk_logf("SOURCE foreground mesh cache requests=%lu faces=%lu last=%u mode=%u",
                        (unsigned long)rf.box_queries,(unsigned long)rf.faces,count,which);
                return GK_SYMTAB_OFF;
            }
            if(++rf.misses<=8u)gk_logf("SOURCE unresolved foreground mesh obj=%lx mode=%u",
                       (unsigned long)a,which);
        }
        return gk_call2((const void*)native(rf.fallback[which]),rf.ee,pp,GK_SYMTAB_OFF,a,c);
    }
    return GK_SYMTAB_OFF;
}
static uint32_t box(uint32_t a,uint32_t c) { return dispatch(0,a,c); }
static uint32_t line(uint32_t a,uint32_t c) { return dispatch(1,a,c); }
static uint32_t y_probe(uint32_t a,uint32_t c) { return dispatch(2,a,c); }

bool gk_bind_rope_foreground_cache(void) {
    if(!gk_ee_base)return false;
    if(rf.ee==gk_ee_base&&rf.active&&span(rf.prim,sizeof(gk_type_obj))) {
        gk_type_obj *existing=(gk_type_obj*)(rf.ee+rf.prim);
        bool one=existing->methods[MESH_METHOD_BOX]==offset((const void*)box);
        bool two=existing->methods[MESH_METHOD_LINE]==offset((const void*)line);
        bool three=existing->methods[MESH_METHOD_Y]==offset((const void*)y_probe);
        if(one||two||three)return one&&two&&three;
        /* gk_init may reuse the EE address but has rebuilt its method tables. */
    }
    memset(&rf,0,sizeof(rf));
    rf.ee=gk_ee_base;
    rf.rope=gk_type_offset("ropebridge");
    rf.cache=gk_type_offset("collide-cache");
    rf.prim=gk_type_offset("collide-shape-prim-mesh");
    rf.shape=gk_type_offset("collide-shape");
    rf.mesh=gk_type_offset("collide-mesh");
    rf.pop=gk_func_value("(method populate-cache! collide-mesh)");
    uint32_t type=gk_type_offset("type");
    rf.meta=type;
    rf.drawable=gk_type_offset("process-drawable");
    rf.nodes=gk_type_offset("cspace-array");
    rf.absent[0]=gk_func_value("(method add-fg-prim-using-box collide-shape-prim)");
    rf.absent[1]=gk_func_value("(method add-fg-prim-using-line-sphere collide-shape-prim)");
    rf.absent[2]=gk_func_value("(method add-fg-prim-using-y-probe collide-shape-prim)");
    if(!typed(rf.prim,sizeof(gk_type_obj),type)||!typed(rf.rope,sizeof(gk_type_obj),type)||
       !typed(rf.cache,sizeof(gk_type_obj),type)||!typed(rf.shape,sizeof(gk_type_obj),type)||
       !typed(rf.mesh,sizeof(gk_type_obj),type)||!rf.pop)return false;
    gk_type_obj *t=(gk_type_obj *)(rf.ee+rf.prim);
    uint32_t *meth=t->methods;
    rf.fallback[0]=meth[MESH_METHOD_BOX];
    rf.fallback[1]=meth[MESH_METHOD_LINE];
    rf.fallback[2]=meth[MESH_METHOD_Y];
    uint32_t scratch=gk_kmalloc_common(MESH_MAX_TMP+15u);
    if(!scratch)return false;
    rf.scratch=(scratch+15u)&~15u;
    if(!span(rf.scratch,MESH_MAX_TMP)) {
        gk_kfree_common(scratch);
        return false;
    }
    rf.active=1; /* Install only after all prerequisites and the work area passed. */
    meth[MESH_METHOD_BOX]=offset((const void*)box);
    meth[MESH_METHOD_LINE]=offset((const void*)line);
    meth[MESH_METHOD_Y]=offset((const void*)y_probe);
    return true;
}
