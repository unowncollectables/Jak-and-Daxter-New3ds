#include "gklite.h"
#include "gkmanifest.h"
#include "native-joint-matrix.h"
#include <math.h>
#include <stdint.h>
#include <string.h>

/* Authored frame decoding remains in the original game's live joint
 * controller. This implements its missing world-matrix publication step. */
#define JOINT_MAX 128u
/* Restore the authored Cell joint and exit switch from the earlier route
 * checkpoint without replacing the current hero or crate dispatch. */
enum { JOINT_KIND_COUNT=3 };
static uint32_t sample,kind[JOINT_KIND_COUNT],draw_kind,nodes_kind,skel_kind,anim_kind;
static uint32_t entity_kind,level_kind,training_name,active_name;
static uint32_t generate,root_tr,root_tr_plus,root_tr_world,head_matrix,head_parented,legacy;
static bool active;
extern void gk_world_joint_dispatch_arm(void);
extern const uint32_t gk_func_table[],gk_func_table1[];
static bool span(uint32_t p,size_t n)
{
    return gk_ee_base&&!(p&3u)&&p>=0x10004u&&n<=GK_EE_SIZE&&p<=GK_EE_SIZE-n;
}
static uint32_t rd(uint32_t p)
{
    uint32_t r;memcpy(&r,gk_ee_base+p,4);return r;
}
static bool type(uint32_t p,size_t n,uint32_t wanted)
{
    return wanted&&span(p,n)&&rd(p-4)==wanted;
}
static const void *code(uint32_t v)
{
    const uintptr_t n=(uint32_t)((uintptr_t)gk_ee_base+v);
    static uint32_t ok[32];
    static unsigned n_ok;
    if(!v||v==GK_SYMTAB_OFF||n&3u)return NULL;
    for(unsigned i=0;i<n_ok;++i)if(ok[i]==n)return (const void*)n;
    bool found=false;
    for(unsigned i=0;i<GK_FUNC_COUNT;++i)if(gk_func_table[i]==n){found=true;break;}
#if GK_FUNC1_COUNT > 0
    if(!found)for(unsigned i=0;i<GK_FUNC1_COUNT;++i)if(gk_func_table1[i]==n){found=true;break;}
#endif
    if(!found)return NULL;
    if(n_ok<sizeof ok/sizeof *ok)ok[n_ok++]=(uint32_t)n;
    return (const void*)n;
}
static bool mat(uint32_t p)
{
    if(!span(p,80))return false;
    float a[16];
    memcpy(a,gk_ee_base+p,64);
    if(a[15]==0.f)return false;
    for(unsigned i=0;i<16;++i)if(!isfinite(a[i]))return false;
    return true;
}
/* Scalar ports of the two original root matrix callbacks. Root data
 * is the live transformq and original cspace-offset vector, not a render
 * transform or a fixture-supplied coordinate. */
static bool root_matrix(uint32_t out,uint32_t source,uint32_t extra,unsigned mode)
{
    static const float identity[4][4]={{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}};
    static const float no_scale_comp[4]={1,1,1,0};
    if(!span(out,80)||!span(source,48)|| (mode&&!span(extra,16)))return false;
    float tq[3][4],m[4][4];
    memcpy(tq,gk_ee_base+source,sizeof tq);
    if(!jak_compose_original_joint(m,identity,no_scale_comp,tq))return false;
    if(mode){
        float v[4];memcpy(v,gk_ee_base+extra,sizeof v);
        for(unsigned k=0;k<3;++k){
            float delta=mode==1?((m[0][k]*v[0]+m[1][k]*v[1])+m[2][k]*v[2]):v[k];
            m[3][k]+=delta;
            if(!isfinite(m[3][k]))return false;
        }
    }
    memcpy(gk_ee_base+out,m,sizeof m);
    return true;
}
/* World-space calculation equivalent to cspace<-matrix-joint! and
 * cspace<-parented-matrix-joint!, with copied real authored matrices. */
static bool first_node_matrix(uint32_t out,uint32_t from,uint32_t parent)
{
    if(!span(out,80)||!span(from,64)||(parent&&!mat(parent)))return false;
    float local[4][4],par[4][4],r[4][4];
    memcpy(local,gk_ee_base+from,sizeof local);
    if(parent){
        memcpy(par,gk_ee_base+parent,sizeof par);
        for(unsigned c=0;c<4;++c)for(unsigned k=0;k<4;++k)
            r[c][k]=((par[0][k]*local[c][0]+par[1][k]*local[c][1])+par[2][k]*local[c][2])+par[3][k]*local[c][3];
    }else memcpy(r,local,sizeof r);
    if(r[3][3]==0.f)return false;
    for(unsigned c=0;c<4;++c)for(unsigned k=0;k<4;++k)if(!isfinite(r[c][k]))return false;
    memcpy(gk_ee_base+out,r,sizeof r);
    return true;
}
static unsigned publish(uint32_t who,uint32_t arr,unsigned count)
{
    const uint32_t root=rd(who+108);
    if(!span(root,60))return 0;
    const uint32_t n0=arr+12u,c0=rd(n0+20),a0=rd(n0+24),b0=rd(n0+28);
    if((c0!=root_tr&&c0!=root_tr_plus&&c0!=root_tr_world)||a0!=root+12u)return 0;
    if(!root_matrix(rd(n0+16),a0,b0,c0==root_tr_plus?1u:c0==root_tr_world?2u:0u))return 0;
    unsigned written=1;
    for(unsigned i=1;i<=2;++i){
        const uint32_t node=n0+i*32u,cb=rd(node+20),bone=rd(node+16);
        if(!cb||cb==GK_SYMTAB_OFF)continue; /* stock align template can be empty */
        if(cb!=head_matrix&&cb!=head_parented)return 0;
        uint32_t parent=0;
        if(cb==head_parented){
            const uint32_t np=rd(node);
            if(np<n0||np>=node||(np-n0)%32)return 0;
            parent=rd(np+16u);
            if(!parent)return 0;
        }
        if(!first_node_matrix(bone,sample+(i-1u)*64u,parent))return 0;
        ++written;
    }
    for(unsigned i=3;i<count;++i){
        const uint32_t n=n0+i*32u,parent=rd(n),bone=rd(n+16),cb=rd(n+20);
        if(!span(bone,80)||parent<n0||parent>=n||(parent-n0)%32)continue;
        const uint32_t parent_bone=rd(parent+16);
        if(!mat(parent_bone))continue;
        if(cb&&cb!=GK_SYMTAB_OFF)continue; /* specialty callbacks are not overridden by this candidate */
        float p[4][4],ps[4],tq[3][4],w[4][4];
        memcpy(p,gk_ee_base+parent_bone,64);memcpy(ps,gk_ee_base+parent_bone+64,16);
        memcpy(tq,gk_ee_base+sample+128u+(i-3u)*48u,sizeof tq);
        if(!jak_compose_original_joint(w,p,ps,tq))continue;
        memcpy(gk_ee_base+bone,w,64);memcpy(gk_ee_base+bone+64,tq[2],16);
        ++written;
    }
    return written;
}
static void skip_joint(uint32_t who,unsigned phase,uint32_t a,uint32_t b)
{
    (void)who;(void)phase;(void)a;(void)b;
}

static bool live_training_entity(uint32_t who)
{
    const uint32_t e=rd(who+48u);
    if(!type(e,56u,entity_kind))return false;
    const uint32_t link=rd(e+20u);
    if(!span(link,64u)||rd(link+8u)!=e||rd(link+60u)!=rd(e+44u))return false;
    const uint32_t level=rd(link+16u);
    return type(level,284u,level_kind)&&rd(level)==training_name&&rd(level+16u)==active_name;
}
/* The Geyser Rock eco lift carries one rigid collision mesh on the
 * stock cspace-array root. Publish its authored rigid transform even
 * when skin animation isn't active. The original process still owns
 * the spline, Blue Eco behavior, and rider contact. */
static bool publish_training_lift_root(uint32_t who, uint32_t arr)
{
    const uint32_t ent=rd(who+48u),root=rd(who+108u);
    if(!type(ent,56,entity_kind)||rd(ent+44u)!=17717u||
       !type(arr,12,nodes_kind)||rd(arr)!=4u||
       !span(arr,12u+4u*32u)||!span(root,160u))return false;
    const uint32_t prim=rd(root+156u);
    if(!span(prim,72u)||rd(prim)!=root||(rd(prim+8u)&255u))return false;
    const uint32_t n0=arr+12u, cb=rd(n0+20u), a0=rd(n0+24u);
    if(a0!=root+12u||!cb||(cb!=root_tr&&cb!=root_tr_plus&&cb!=root_tr_world))return false;
    return root_matrix(rd(n0+16u),a0,rd(n0+28u),cb==root_tr_plus?1u:cb==root_tr_world?2u:0u);
}

uint32_t gk_world_original_joints(uint32_t who)
{
    if(active||!span(who,124)){skip_joint(who,1,active,0);return 0;}
    const uint32_t typ=rd(who-4);
    if((typ!=kind[0]&&typ!=kind[1]&&(!kind[2]||typ!=kind[2]))||!live_training_entity(who))return 0;
    const uint32_t s=rd(who+120),a=rd(who+112),d=rd(who+116);
    if(kind[2]&&typ==kind[2]) return publish_training_lift_root(who,a)?GK_SYMTAB_OFF:0;
    /* Render suppression is not a reason to discard active, typed
       animation needed by native collision. Never clear the draw flags:
       the following checks still require the stock active art group. */
    if(!type(a,12,nodes_kind)||!type(d,16,draw_kind)||(rd(d)&2u)){
        skip_joint(who,3,s,span(d,4)?rd(d):0);return 0;
    }
    const uint32_t count=rd(a);
    if(!type(s,64,skel_kind)){skip_joint(who,3,s,rd(d));return 0;}
    const uint32_t ch=rd(s+12),active_ch=rd(s+20);
    if(!span(ch,48)||!active_ch||active_ch>12||count<4||count>JOINT_MAX||
       !span(a,12+32u*count)||!type(rd(ch+12),24,anim_kind)){skip_joint(who,4,count,active_ch);return 0;}
    const uint32_t decoder=rd(s+24),pre=rd(s+28),post=rd(s+32);
    const void *decoder_pc=code(decoder),*pre_pc=code(pre),*post_pc=code(post);
    if(!decoder_pc||decoder!=generate||(pre&&pre!=GK_SYMTAB_OFF&&!pre_pc)||
       (post&&post!=GK_SYMTAB_OFF&&!post_pc)){skip_joint(who,5,decoder,pre?pre:post);return 0;}
    if(!sample)sample=gk_kmalloc_common(128u+48u*JOINT_MAX);
    if(!span(sample,128u+48u*JOINT_MAX)||(sample&15u)){skip_joint(who,6,sample,0);return 0;}
    active=true;
    (void)gk_call3(decoder_pc,gk_ee_base,who,GK_SYMTAB_OFF,sample,count-1u,who);
    if(pre_pc)(void)gk_call3(pre_pc,gk_ee_base,who,GK_SYMTAB_OFF,sample,count-1u,who);
    const unsigned n=publish(who,a,count);
    if(!n)skip_joint(who,7,rd(a+12u+20u),rd(a+12u+24u));
    if(post_pc&&n)(void)gk_call1(post_pc,gk_ee_base,who,GK_SYMTAB_OFF,who);
    active=false;
    return GK_SYMTAB_OFF;
}
bool gk_install_native_world_joints(void)
{
    const uint32_t pd=gk_type_offset("process-drawable"),meta=gk_type_offset("type");
    if(!type(pd,sizeof(gk_type_obj),meta)||gk_func_value("(method do-joint-math! process-drawable)"))return false;
    draw_kind=gk_type_offset("draw-control");nodes_kind=gk_type_offset("cspace-array");
    skel_kind=gk_type_offset("joint-control");anim_kind=gk_type_offset("art-joint-anim");
    generate=gk_func_value("create-interpolated-joint-animation-frame");
    root_tr=gk_func_value("cspace<-transformq!");
    root_tr_plus=gk_func_value("cspace<-transformq+trans!");
    root_tr_world=gk_func_value("cspace<-transformq+world-trans!");
    head_matrix=gk_func_value("cspace<-matrix-joint!");
    head_parented=gk_func_value("cspace<-parented-matrix-joint!");
    legacy=rd(pd+84u);
    if(!draw_kind||!nodes_kind||!skel_kind||!anim_kind||!generate||!root_tr||!head_matrix||!head_parented)return false;
    kind[0]=gk_type_offset("fuel-cell");kind[1]=gk_type_offset("warp-gate-switch");
    kind[2]=gk_type_offset("plat-eco");
    entity_kind=gk_type_offset("entity-actor");level_kind=gk_type_offset("level");
    const int training=gk_sym_index("training"),active_id=gk_sym_index("active");
    if(!entity_kind||!level_kind||training<0||active_id<0)return false;
    training_name=GK_SYMTAB_OFF+(GK_SYM_RESERVED+(uint32_t)training)*GK_SYM_SLOT;
    active_name=GK_SYMTAB_OFF+(GK_SYM_RESERVED+(uint32_t)active_id)*GK_SYM_SLOT;
    const uint32_t entry=(uint32_t)((uintptr_t)gk_world_joint_dispatch_arm-(uintptr_t)gk_ee_base);
    bool ok=false;
    for(unsigned i=0;i<JOINT_KIND_COUNT;++i){
        if(!type(kind[i],88,meta))continue;
        gk_type_obj *t=(gk_type_obj*)(gk_ee_base+kind[i]);
        if(t->methods[17]==legacy||t->methods[17]==entry){t->methods[17]=entry;ok=true;}
    }
    return ok;
}
