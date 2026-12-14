/* Source-level integration candidate for gk-lite, not the exact QA image.
 * Bind after the original game top-level and after the GOAL types exist.
 * Keep all previous method paths for non-rope objects.
 */
#include "gklite.h"
#include "foreground-cache.h"
#include <string.h>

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
    uint32_t rope, cache, prim, shape, mesh, pop, scratch, fallback[3];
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
