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
/* The scale farthest from 1 that Jak's animation gives a joint this frame,
 * straight from the decompressed frame (native-merc.inc compares it with his
 * matrices when he is drawn stretched). */
float gk_jak_anim_scale[3]={1.f,1.f,1.f};
unsigned gk_jak_anim_scale_joint;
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
#if defined(JAK_JOINT_MATH) && JAK_JOINT_MATH
/* The game's do-joint-math! for process-drawable (process-drawable.gc), whole.
 * The game code this port was compiled from has no such method (it was
 * lost when the slice was built; build73-worklog.md), so methods[17] of every
 * actor was the unset-method stub and no animated actor's bones were ever
 * computed: Jak's skinning matrices were all zero (run 5, MERC hero
 * matrices) and so was the camera joint the opening is shot from. Every
 * step below is the method's own, in its order; what it calls
 * (generate-frame-function, prebind and postbind functions, each cspace's
 * param0) is the game's own compiled code. The Geyser Rock stand-ins above
 * covered three actor types; with this they are not installed. */
#if defined(__3DS__)
#include <3ds/svc.h>
#define JOINT_TICK() svcGetSystemTick()
#else
#define JOINT_TICK() 0ull
#endif
extern void gk_do_joint_math_arm(void);
extern void gk_cspace_parented_transformq_arm(void);
static struct {
    uint32_t calls,joints,skipped,no_skel,no_fn,bad,zero_scale;
    uint64_t ticks;
} jm;
static uint32_t jm_type_lift;
/* The VU has no infinity: what would be one is its largest number. */
static float ps2_clamp(float v)
{
    return v>3.40282347e38f?3.40282347e38f:v<-3.40282347e38f?-3.40282347e38f:v;
}
static float ps2_inverse(float v)
{
    return v==0.f?__builtin_copysignf(3.40282347e38f,v):ps2_clamp(1.f/v);
}
/* cspace<-parented-transformq-joint! (joint.gc is def-mips2c): the same
 * arithmetic as OpenGOAL's joint.cpp, compared with it on the host by
 * tools/mips2c-gk/joint_test.cpp. */
void gk_cspace_parented_transformq(uint32_t cs,uint32_t src)
{
    const uint32_t parent=rd(cs),bone=rd(cs+16u);
    if(!span(bone,80)||!span(src,48)||!span(parent,32)){++jm.bad;return;}
    const uint32_t pb=rd(parent+16u);
    if(!span(pb,80)){++jm.bad;return;}
    float *const out=(float*)(void*)(gk_ee_base+bone);
    const float *const tq=(const float*)(const void*)(gk_ee_base+src);
    const float *const p=(const float*)(const void*)(gk_ee_base+pb);
    const float x=tq[4],y=tq[5],z=tq[6],w=tq[7],tx=tq[0],ty=tq[1],tz=tq[2];
    const float x2=x+x,y2=y+y,z2=z+z;
    const float sx=tq[8],sy=tq[9],sz=tq[10],sw=tq[11];
    float r[3][3]={
        {((y2*-y)-(z*z2))+1.f,(z2*w)-(-y*x2),(x2*z)-(w*y2)},
        {(y2*x)-(w*z2),((z2*-z)-(x*x2))+1.f,(x2*w)-(-z*y2)},
        {(y2*w)-(-x*z2),(z2*y)-(w*x2),((x2*-x)-(y*y2))+1.f}
    };
    for(unsigned k=0;k<3u;++k){r[0][k]*=sx;r[1][k]*=sy;r[2][k]*=sz;}
    uint32_t pw;memcpy(&pw,p+19,4);
    if(pw){ /* the parent's scale is not passed on to this joint */
        /* An animation that scales a joint to nothing divides by zero here.
         * The PS2's VU answers that with its largest number, which the
         * parent's zero matrix then makes zero again, so the joints under it
         * shrink into their parent. An infinity would make them NaN. */
        if(p[16]==0.f||p[17]==0.f||p[18]==0.f)++jm.zero_scale;
        const float ix=ps2_inverse(p[16]),iy=ps2_inverse(p[17]),iz=ps2_inverse(p[18]);
        for(unsigned c=0;c<3u;++c){
            r[c][0]=ps2_clamp(r[c][0]*ix);r[c][1]=ps2_clamp(r[c][1]*iy);r[c][2]=ps2_clamp(r[c][2]*iz);
        }
    }
    float m[16];
    for(unsigned k=0;k<4u;++k){
        const float a=p[k],b=p[4u+k],c=p[8u+k];
        for(unsigned j=0;j<3u;++j)m[4u*j+k]=(a*r[j][0]+b*r[j][1])+c*r[j][2];
        m[12u+k]=((a*tx+b*ty)+c*tz)+p[12u+k];
    }
    memcpy(out,m,sizeof m);
    out[16]=sx;out[17]=sy;out[18]=sz;out[19]=sw;
}
static const void *goal(uint32_t v)
{
    return (const void*)(uintptr_t)(uint32_t)((uintptr_t)gk_ee_base+v);
}
/* A cspace's param0: #f for none; an empty cell would be a jump to memory
 * offset 0, which only a function missing from the build can leave. */
static uint32_t node_fn(uint32_t node)
{
    const uint32_t f=rd(node+20u);
    if(f==GK_SYMTAB_OFF)return 0;
    if(!f||(uint32_t)((uintptr_t)gk_ee_base+f)&3u){
        if(jm.no_fn++<8u)gk_logf("JOINTS node %08lx has no function (%08lx)",(unsigned long)node,(unsigned long)f);
        return 0;
    }
    return f;
}
static void note_jak_scale(uint32_t tq,uint32_t nj)
{
    float most=0.f;
    gk_jak_anim_scale_joint=0;
    for(uint32_t i=0;i<nj;++i){
        float s[3];
        memcpy(s,gk_ee_base+tq+48u*i+32u,sizeof s);
        for(unsigned k=0;k<3u;++k){
            const float d=s[k]>1.f?s[k]-1.f:1.f-s[k];
            if(d>most){most=d;gk_jak_anim_scale_joint=i+3u;memcpy(gk_jak_anim_scale,s,sizeof s);}
        }
    }
    if(!gk_jak_anim_scale_joint)gk_jak_anim_scale[0]=gk_jak_anim_scale[1]=gk_jak_anim_scale[2]=1.f;
}
/* How far between two pictures of its animation this actor was posed: 0 to 1.
 * Until the rounding repair (tools/opengoal/repair_lanes.py) it was minus the
 * picture's number, which stretched faces, ears, hair and beards. The game
 * leaves its last request in place; the first is the actor's main animation. */
static struct { uint32_t in,out; float worst; } part;
static void note_part_of_picture(uint32_t skel)
{
    static uint32_t work;
    if(!work)work=gk_sym_value("*new-joint-decompressor-work*");
    if(!span(work,32)||!rd(skel+20u)||!span(rd(work),16))return;
    float f;
    memcpy(&f,gk_ee_base+work+16u,4);
    if(f>=0.f&&f<=1.f){++part.in;return;}
    if(!(fabsf(f)<=fabsf(part.worst)))part.worst=f;
    if(part.out++<8u){
        const uint32_t pictures=rd(rd(work));
        gk_logf("JOINTS WRONG part of a picture: %.3f after picture %lu of %lu",(double)f,
                (unsigned long)rd(work+8u),(unsigned long)pictures);
    }
}
uint32_t gk_do_joint_math(uint32_t who,uint32_t pp)
{
    if(!span(who,124)){++jm.bad;return 0;}
    const uint32_t draw=rd(who+116u),skel=rd(who+120u);
    if(!span(draw,184)){++jm.bad;return 0;}
    const uint64_t t0=JOINT_TICK();
    ++jm.calls;
    /* the title's models and the opening's spawned ones: are they posed, and
     * did the draw step take them last time (status bit 3)? */
    static uint32_t movie_t[3],movie_who[16],movie_n,movie_lines;
    if(!movie_t[2]&&jm.calls%256u==1u){
        movie_t[0]=gk_type_offset("logo");movie_t[1]=gk_type_offset("logo-slave");movie_t[2]=gk_type_offset("manipy");
    }
    if(movie_lines<64u&&movie_t[2]){
        const uint32_t ty=rd(who-4u);
        if(ty&&(ty==movie_t[0]||ty==movie_t[1]||ty==movie_t[2])){
            if(jm.calls-movie_n>4096u){memset(movie_who,0,sizeof movie_who);movie_n=jm.calls;}
            unsigned i=0;
            while(i<16u&&movie_who[i]&&movie_who[i]!=who)++i;
            if(i<16u&&!movie_who[i]){
                movie_who[i]=who;++movie_lines;
                float o[4],b[4];
                memcpy(o,gk_ee_base+draw+108u,16);memcpy(b,gk_ee_base+draw+124u,16);
                const uint32_t name=rd(who);
                gk_logf("JOINTS movie %s %s status=%02lx lod=%d level=%u at %.1f %.1f %.1f radius %.1f",
                        ty==movie_t[0]?"logo":ty==movie_t[1]?"logo-slave":"manipy",
                        span(name,32)?(const char*)gk_ee_base+name+4u:"?",(unsigned long)gk_ee_base[draw],
                        (int)(signed char)gk_ee_base[draw+58u],(unsigned)gk_ee_base[draw+181u],
                        o[0]/4096.f,o[1]/4096.f,o[2]/4096.f,b[3]/4096.f);
            }
        }
    }
    if(rd(draw)&6u){ /* draw-status hidden, no-anim */
        ++jm.skipped;
        /* the lift's collision mesh rides on its root node: the port
         * already published it while the lift is not animated */
        if(jm_type_lift&&rd(who-4u)==jm_type_lift&&live_training_entity(who))
            (void)publish_training_lift_root(who,rd(who+112u));
        return 0;
    }
    const uint32_t bones=rd(draw+20u)+12u; /* skeleton bones, 96 bytes each */
    if(!skel){
        /* no joint-control: matrix<-transformq+trans! of the root into bone 3,
         * offset by bone 0's position, and the draw origin from there */
        static uint32_t to_matrix;
        if(!to_matrix)to_matrix=gk_func_value("matrix<-transformq+trans!");
        ++jm.no_skel;
        if(to_matrix&&span(bones,4u*96u)&&span(rd(who+108u),60)){
            (void)gk_call3(goal(to_matrix),gk_ee_base,pp,GK_SYMTAB_OFF,bones+3u*96u,rd(who+108u)+12u,bones+48u);
            memcpy(gk_ee_base+draw+108u,gk_ee_base+bones+3u*96u+48u,16);
        }
        return 0;
    }
    const uint32_t mgeo=rd(draw+12u),nodes=rd(who+112u),spad=gk_sym_value("*fake-scratchpad-data*");
    if(!span(mgeo,20)||!span(nodes,12)||!span(skel,36)||!span(spad,16384)){++jm.bad;return 0;}
    const uint32_t nj=rd(mgeo+16u),n0=nodes+12u;
    if(nj>256u||rd(nodes)<nj+3u||!span(n0,32u*(nj+3u))){++jm.bad;return 0;}
    const uint32_t frame=spad+2416u,gen=rd(skel+24u),pre=rd(skel+28u),post=rd(skel+32u);
    if(!gen||gen==GK_SYMTAB_OFF){++jm.bad;return 0;}
    (void)gk_call3(goal(gen),gk_ee_base,pp,GK_SYMTAB_OFF,frame,nj+2u,who);
    note_part_of_picture(skel);
    if(pre&&pre!=GK_SYMTAB_OFF)(void)gk_call3(goal(pre),gk_ee_base,pp,GK_SYMTAB_OFF,frame,nj+2u,who);
    static uint32_t target_kind;
    if(!target_kind)target_kind=gk_type_offset("target");
    if(rd(who-4u)==target_kind&&span(spad+2544u,48u*nj))note_jak_scale(spad+2544u,nj);
    /* node 0, the root: its own function with its two parameters */
    uint32_t f=node_fn(n0);
    if(f)(void)gk_call3(goal(f),gk_ee_base,pp,GK_SYMTAB_OFF,n0,rd(n0+24u),rd(n0+28u));
    /* nodes 1 and 2, align and prejoint: whole matrices */
    for(uint32_t i=0;i<2u;++i){
        const uint32_t n=n0+32u*(i+1u);
        f=node_fn(n);
        if(f)(void)gk_call2(goal(f),gk_ee_base,pp,GK_SYMTAB_OFF,n,frame+64u*i);
    }
    /* the other joints: a transformq each, parented unless the node has a
     * function of its own (joint mods) */
    for(uint32_t i=0;i<nj;++i){
        const uint32_t n=n0+32u*(i+3u),tq=spad+2544u+48u*i;
        f=node_fn(n);
        if(f)(void)gk_call2(goal(f),gk_ee_base,pp,GK_SYMTAB_OFF,n,tq);
        else gk_cspace_parented_transformq(n,tq);
    }
    jm.joints+=nj;
    if(post&&post!=GK_SYMTAB_OFF)(void)gk_call1(goal(post),gk_ee_base,pp,GK_SYMTAB_OFF,who);
    /* draw origin: bone 0's position, or vector<-cspace! of the origin joint */
    const uint32_t oj=gk_ee_base[draw+182u];
    if(!oj){
        if(span(bones,96))memcpy(gk_ee_base+draw+108u,gk_ee_base+bones+48u,16);
    }else if(oj<nj+3u){
        const uint32_t bone=rd(n0+32u*oj+16u);
        if(span(bone,64)){
            float v[4],o[4]={0.f,0.f,0.f,1.f};
            memcpy(v,gk_ee_base+bone+48u,16);
            if(v[3]!=0.f){const float k=1.f/v[3];for(unsigned i=0;i<3u;++i)o[i]=v[i]*k;}
            memcpy(gk_ee_base+draw+108u,o,16);
        }
    }
    jm.ticks+=JOINT_TICK()-t0;
    if(jm.calls%4096u==1u)
        gk_logf("JOINTS calls=%lu joints=%lu skipped=%lu no_skel=%lu no_fn=%lu bad=%lu zero_scale=%lu us=%lu "
                "part of a picture right=%lu wrong=%lu worst=%.2f",
                (unsigned long)jm.calls,(unsigned long)jm.joints,(unsigned long)jm.skipped,
                (unsigned long)jm.no_skel,(unsigned long)jm.no_fn,(unsigned long)jm.bad,(unsigned long)jm.zero_scale,
                (unsigned long)(jm.ticks/268u),(unsigned long)part.in,(unsigned long)part.out,(double)part.worst);
    return 0;
}
static bool install_do_joint_math(uint32_t pd)
{
    const uint32_t entry=(uint32_t)((uintptr_t)gk_do_joint_math_arm-(uintptr_t)gk_ee_base);
    unsigned n=0;
    for(unsigned i=0;i<GK_TYPE_COUNT;++i){
        const uint32_t off=GK_TYPE_OFF+i*GK_TYPE_OBJSZ;
        gk_type_obj *t=(gk_type_obj*)(gk_ee_base+off);
        uint32_t up=off;
        for(unsigned d=0;d<64u&&up&&up!=pd;++d){
            const uint32_t p=((const gk_type_obj*)(gk_ee_base+up))->parent;
            if(p==up)break;
            up=p;
        }
        if(up!=pd||t->methods[17]!=legacy)continue;
        t->methods[17]=entry;
        ++n;
    }
    gk_set_sym_value("cspace<-parented-transformq-joint!",
        (uint32_t)((uintptr_t)gk_cspace_parented_transformq_arm-(uintptr_t)gk_ee_base));
    jm_type_lift=kind[2];
    gk_logf("JOINTS do-joint-math! installed for %u types",n);
    return n!=0u;
}
#endif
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
#if defined(JAK_JOINT_MATH) && JAK_JOINT_MATH
    return install_do_joint_math(pd);
#endif
    const uint32_t entry=(uint32_t)((uintptr_t)gk_world_joint_dispatch_arm-(uintptr_t)gk_ee_base);
    bool ok=false;
    for(unsigned i=0;i<JOINT_KIND_COUNT;++i){
        if(!type(kind[i],88,meta))continue;
        gk_type_obj *t=(gk_type_obj*)(gk_ee_base+kind[i]);
        if(t->methods[17]==legacy||t->methods[17]==entry){t->methods[17]=entry;ok=true;}
    }
    return ok;
}
