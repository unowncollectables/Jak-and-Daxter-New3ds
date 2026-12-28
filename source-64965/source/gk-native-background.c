#include "background-collision.h"
#include "foreground-cache.h"
#include "gklite.h"
#include <string.h>
#include <math.h>

enum {
    BG_CACHE_METHOD=21, LEVEL_START=0x60, LEVEL_SIZE=0xa30,
    LEVEL_STATUS=16, LEVEL_BSP=44, BSP_TREES=36, TREE_DATA=28, ARRAY_DATA=32,
    MESH_BYTES=28, INSTANCE_BYTES=60, INSTANCE_SPHERE=12, INSTANCE_ORIGIN=28,
    CACHE_IGNORE=8, CACHE_MIN=60, CACHE_MAX=76, SHAPE_PRIM_CORE=12
};
static struct {
    const uint8_t *ee;
    uint32_t cache_type, group_type, bsp_type, mesh_type, tie_type, active;
    uint32_t tree_frag, tree_tie, inline_node, inline_frag, inline_tie, node_type, frag_type;
    uint32_t installed, requests, decoded, rejected, faces, empty;
    bool entered;
} bg;
static bool span(uint32_t p,size_t n) {
    return gk_ee_base&&p>=0x10000u&&n<=GK_EE_SIZE&&p<=GK_EE_SIZE-n;
}
static uint32_t rd(uint32_t p) {
    uint32_t v; memcpy(&v,gk_ee_base+p,4);return v;
}
static uint16_t rd16(uint32_t p) {
    uint16_t v; memcpy(&v,gk_ee_base+p,2);return v;
}
static void wr(uint32_t p,uint32_t v) { memcpy(gk_ee_base+p,&v,4); }
static bool tagged(uint32_t p,size_t n,uint32_t type) {
    return !(p&3u)&&span(p,n)&&type&&rd(p-4u)==type;
}
typedef struct { uint32_t cache, n; } CacheWriter;
static void append_face(const JakBackgroundFace *face,void *context) {
    CacheWriter *w=context;
    if(w->n>=FG_MAX_TRIS)return;
    uint8_t *dst=gk_ee_base+w->cache+FG_TRIS_OFFSET+FG_TRI_BYTES*w->n++;
    memcpy(dst,face->v,sizeof(face->v));
    memcpy(dst+48,&face->surface,4);
    memset(dst+52,0,12);  /* background prim index zero */
}
static bool decode(uint32_t mesh,uint32_t inst,const JakBackgroundQuery *q,CacheWriter *w) {
    if(!tagged(mesh,MESH_BYTES,bg.mesh_type))return false;
    const uint32_t bytes=rd(mesh), surfaces=rd(mesh+4);
    const size_t size=16u*gk_ee_base[mesh+26u];
    if(!size||!span(bytes,size)||!span(surfaces,4))return false;
    const size_t remaining=GK_EE_SIZE-surfaces;
    JakBackgroundFragment f={
        .bytes=gk_ee_base+bytes,.size=size,.vertex_count=gk_ee_base[mesh+24u],
        .vertex_bytes=16u*gk_ee_base[mesh+25u],.strip_bytes=rd16(mesh+8),
        .face_count=rd16(mesh+10),.surface_lut=gk_ee_base+surfaces,
        .surface_count=remaining>=1024u?256u:remaining/4u
    };
    memcpy(f.base,gk_ee_base+mesh+12,sizeof(f.base));
    int16_t packed_matrix[16];
    if(inst!=GK_SYMTAB_OFF&&inst!=0) {
        if(!tagged(inst,INSTANCE_BYTES,bg.tie_type))return false;
        memcpy(packed_matrix,gk_ee_base+inst+INSTANCE_ORIGIN,sizeof(packed_matrix));
        memcpy(f.instance_center,gk_ee_base+inst+INSTANCE_SPHERE,sizeof(f.instance_center));
        f.instance_matrix=packed_matrix;
    }
    return jak_background_query_fixed(&f,q,append_face,w);
}
typedef struct {
    const JakBackgroundQuery *q;
    float lo[3], hi[3];
    CacheWriter *writer;
    unsigned budget, ok, bad, visited;
} Walk;
static bool sphere_hits(uint32_t p,const Walk *w) {
    float s[4];
    if(!span(p+12,16))return false;
    memcpy(s,gk_ee_base+p+12,sizeof(s));
    if(!isfinite(s[3])||s[3]<0)return false;
    float dist2=0;
    for(unsigned j=0;j<3;++j) {
        if(!isfinite(s[j]))return false;
        /* Both bounds and the center are finite here. The sum only
         * consumes positive distances, so max(-0,+0) is immaterial. */
        const float a=w->lo[j]-s[j], b=s[j]-w->hi[j];
        const float d=a>b?a:b;
        if(d>0)dist2+=d*d;
    }
    return dist2<=s[3]*s[3];
}
static void accept_frag(uint32_t frag,uint32_t inst,Walk *w) {
    ++w->visited;
    if(decode(rd(frag+4),inst,w->q,w->writer))++w->ok;else ++w->bad;
}
static void visit_items(uint32_t item,unsigned count,unsigned depth,Walk *w) {
    if(!count||count>4096||depth>12||!span(item,32))return;
    const uint32_t first=rd(item-4);
    const unsigned stride=first==bg.tie_type?64:32;
    if(first!=bg.tie_type&&first!=bg.frag_type&&first!=bg.node_type)return;
    if(!span(item,stride*count))return;
    for(unsigned i=0;i<count&&w->budget&&w->writer->n<FG_MAX_TRIS;++i,item+=stride) {
        --w->budget;
        if(rd(item-4)!=first||!sphere_hits(item,w))continue;
        if(first==bg.node_type) {
            visit_items(rd(item+4),gk_ee_base[item+2],depth+1,w);
        } else if(first==bg.frag_type) {
            accept_frag(item,0,w);
        } else if(!(rd16(item+42)&1u)) {
            const uint32_t prototype=rd(item+8);
            if(!span(prototype,140))continue;
            const uint32_t array=rd(prototype+136);
            if(!tagged(array,ARRAY_DATA,bg.inline_frag))continue;
            const unsigned n=rd16(array+2);
            if(n>4096||!span(array+ARRAY_DATA,n*32u))continue;
            uint32_t f=array+ARRAY_DATA;
            for(unsigned j=0;j<n&&w->budget&&w->writer->n<FG_MAX_TRIS;++j,f+=32) {
                --w->budget;
                if(tagged(f,28,bg.frag_type))accept_frag(f,item,w);
            }
        }
    }
}
static void visit_bsp(uint32_t bsp,Walk *w) {
    if(!tagged(bsp,BSP_TREES+4,bg.bsp_type))return;
    const uint32_t trees=rd(bsp+BSP_TREES);
    if(!span(trees,TREE_DATA))return;
    const unsigned n=rd16(trees+2);
    if(n>64||!span(trees+TREE_DATA,n*4))return;
    for(unsigned i=0;i<n;++i) {
        const uint32_t tree=rd(trees+TREE_DATA+i*4);
        if(!span(tree,TREE_DATA+4))continue;
        const uint32_t type=rd(tree-4);
        if(type!=bg.tree_frag&&type!=bg.tree_tie)continue;
        const uint32_t top=rd(tree+TREE_DATA);
        if(!span(top,ARRAY_DATA))continue;
        const uint32_t inline_type=rd(top-4);
        if(inline_type!=bg.inline_node&&inline_type!=bg.inline_frag&&inline_type!=bg.inline_tie)continue;
        visit_items(top+ARRAY_DATA,rd16(top+2),0,w);
    }
}
extern void gk_native_background_arm(void);
extern uint32_t gk_dgo_find_linked_type(const char *name);
uint32_t gk_native_background_dispatch(uint32_t cache,uint32_t finder,uint32_t importer,uint32_t pp) {
    (void)finder;(void)importer;(void)pp;
    if(bg.ee!=gk_ee_base||bg.entered||!tagged(cache,FG_MIN_SIZE,bg.cache_type)||
       rd(cache)!=0||rd(cache+4)!=0)return 0;
    const uint32_t group=gk_sym_value("*level*"), prim=gk_sym_value("*collide-shape-prim-backgnd*");
    if(!tagged(group,4,bg.group_type)||!span(prim,44))return 0;
    const uint32_t length=rd(group);
    if(!length||length>3||!span(group,LEVEL_START+length*LEVEL_SIZE))return 0;

    JakBackgroundQuery query;
    memcpy(query.lo,gk_ee_base+cache+CACHE_MIN,sizeof(query.lo));
    memcpy(query.hi,gk_ee_base+cache+CACHE_MAX,sizeof(query.hi));
    query.ignore=rd(cache+CACHE_IGNORE);
    for(unsigned axis=0;axis<3;++axis)if(query.lo[axis]>query.hi[axis])return 0;
    if(!bg.mesh_type) bg.mesh_type=gk_dgo_find_linked_type("collide-frag-mesh");
    if(!bg.mesh_type)return 0;
    CacheWriter w={cache,0};
    Walk walk={.q=&query,.writer=&w,.budget=65536};
    for(unsigned i=0;i<3;++i){
        walk.lo[i]=(float)query.lo[i];
        walk.hi[i]=(float)query.hi[i];
    }
    bg.entered=true;
    for(unsigned i=0;i<length;++i) {
        const uint32_t level=group+LEVEL_START+i*LEVEL_SIZE;
        if(rd(level+LEVEL_STATUS)!=bg.active)continue;
        visit_bsp(rd(level+LEVEL_BSP),&walk);
    }
    if(w.n) {
        uint8_t *p=gk_ee_base+cache+FG_CACHE_HEAD;
        memcpy(p,gk_ee_base+prim+SHAPE_PRIM_CORE,32);
        const uint16_t n=(uint16_t)w.n;
        wr(cache+FG_CACHE_HEAD+32,cache);
        wr(cache+FG_CACHE_HEAD+36,prim);
        memset(p+40,0,8);memcpy(p+42,&n,2);
        wr(cache,w.n);
        wr(cache+4,1);
    }
    ++bg.requests;
    bg.decoded+=walk.ok; bg.rejected+=walk.bad; bg.faces+=w.n; bg.empty+=(walk.visited==0);
    if(bg.requests<=8||(bg.requests%300u)==0)
        gk_logf("BG source requests=%lu list=%lu good=%u bad=%u faces=%lu total=%lu empty=%lu",
                 (unsigned long)bg.requests,(unsigned long)walk.visited,walk.ok,walk.bad,(unsigned long)w.n,
                 (unsigned long)bg.faces,(unsigned long)bg.empty);
    bg.entered=false;
    return 0;
}
bool gk_install_native_background(void) {
    if(!gk_ee_base)return false;
    uint32_t t=gk_type_offset("collide-cache"), meta=gk_type_offset("type");
    if(!tagged(t,sizeof(gk_type_obj),meta))return false;
    gk_type_obj *type=(gk_type_obj *)(gk_ee_base+t);
    uint32_t p=(uint32_t)((uintptr_t)gk_native_background_arm-(uintptr_t)gk_ee_base);
    if(type->methods[BG_CACHE_METHOD]==p)return bg.installed==p;
    memset(&bg,0,sizeof(bg));
    bg.ee=gk_ee_base;bg.cache_type=t;
    bg.group_type=gk_type_offset("level-group");
    bg.bsp_type=gk_type_offset("bsp-header");
    bg.mesh_type=gk_type_offset("collide-frag-mesh");
    bg.tie_type=gk_type_offset("instance-tie");
    bg.tree_frag=gk_type_offset("drawable-tree-collide-fragment");
    bg.tree_tie=gk_type_offset("drawable-tree-instance-tie");
    bg.inline_node=gk_type_offset("drawable-inline-array-node");
    bg.inline_frag=gk_type_offset("drawable-inline-array-collide-fragment");
    bg.inline_tie=gk_type_offset("drawable-inline-array-instance-tie");
    bg.node_type=gk_type_offset("draw-node");
    bg.frag_type=gk_type_offset("collide-fragment");
    const int active=gk_sym_index("active");
    if(!bg.group_type||!bg.bsp_type||!bg.tie_type||active<0||
       !bg.tree_frag||!bg.tree_tie||!bg.inline_node||!bg.inline_frag||
       !bg.inline_tie||!bg.node_type||!bg.frag_type) {
        gk_logf("BG source type binding unavailable");
        return false;
    }
    bg.active=GK_SYMTAB_OFF+((uint32_t)active+GK_SYM_RESERVED)*GK_SYM_SLOT;
    if(bg.active>=GK_SYMTAB_END)return false;
    type->methods[BG_CACHE_METHOD]=p;
    bg.installed=p;
    return true;
}
