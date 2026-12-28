/* Host test for JAK_JOINT_MATH (source-64966/source/gk-native-world-joints.c):
 * the port's do-joint-math! on a made-up process-drawable in low memory,
 * with stand-ins for the game's functions that record how they were called,
 * and cspace<-parented-transformq-joint! against OpenGOAL's own joint.cpp
 * (joint_ref.cpp) on random skeletons. Built -no-pie so that code and the
 * memory block both sit below 4 GiB, as on the 3DS. */
#define _GNU_SOURCE
#define JAK_JOINT_MATH 1
#include <stdio.h>
#include <stdlib.h>
#include <sys/mman.h>
#include "../../source-64966/source/gk-native-world-joints.c"
unsigned char *gk_ee_base;
const uint32_t gk_func_table[GK_FUNC_COUNT],gk_func_table1[1];
extern void joint_ref_cspace(uint8_t *ee,uint32_t cs,uint32_t tq);
void gk_logf(const char *f,...){(void)f;}
uint32_t gk_kmalloc_common(uint32_t n){(void)n;return 0;}
void gk_do_joint_math_arm(void){}
void gk_cspace_parented_transformq_arm(void){}
void gk_world_joint_dispatch_arm(void){}
uint32_t gk_type_offset(const char *n){(void)n;return 0;}
int gk_sym_index(const char *n){(void)n;return -1;}
void gk_set_sym_value(const char *n,uint32_t v){(void)n;(void)v;}
enum { EE=1<<20, SPAD=0x40000, WHO=0x20004, ROOT=0x21004, NODES=0x22004, DRAW=0x24004, MGEO=0x25004,
       SKEL=0x26004, SKELETON=0x28004, NJ=70, PP=0x1234 };
typedef uint32_t (*fn3)(uint32_t,uint32_t,uint32_t);
static struct { char k; uint32_t a,b,c,pp; } calls[64];
static int ncalls;
static void note(char k,uint32_t a,uint32_t b,uint32_t c,uint32_t pp)
{
    if(ncalls<64){calls[ncalls].k=k;calls[ncalls].a=a;calls[ncalls].b=b;calls[ncalls].c=c;calls[ncalls].pp=pp;}
    ++ncalls;
}
static uint32_t cur_pp;
#define FN(k) __attribute__((aligned(16),noinline)) static uint32_t fn_##k(uint32_t a,uint32_t b,uint32_t c)
static void put(uint32_t at,const float *v,int n){memcpy(gk_ee_base+at,v,4u*n);}
static float rnd(float r){return ((float)rand()/(float)RAND_MAX*2.f-1.f)*r;}
static void rand_tq(uint32_t at)
{
    float t[12];
    for(int i=0;i<3;++i)t[i]=rnd(9000.f);
    t[3]=1.f;
    float q=0;for(int i=4;i<8;++i){t[i]=rnd(1.f);q+=t[i]*t[i];}
    for(int i=4;i<8;++i)t[i]/=__builtin_sqrtf(q);
    for(int i=8;i<11;++i)t[i]=1.f+rnd(.5f);
    t[11]=rand()&1?1.f:0.f; /* scale w: the child joints undo this scale */
    put(at,t,12);
}
FN(g){ /* generate-frame-function: the two matrices and every joint */
    note('g',a,b,c,cur_pp);
    for(int m=0;m<2;++m){
        float f[16]={0};for(int i=0;i<16;++i)f[i]=(i%5)?rnd(.3f):1.f;
        f[3]=f[7]=f[11]=0.f;f[15]=1.f;put(a+64u*m,f,16);
    }
    for(uint32_t i=0;i+2u<b;++i)rand_tq(a+128u+48u*i);
    return 0;
}
FN(b){note('b',a,b,c,cur_pp);return 0;}
FN(p){note('p',a,b,c,cur_pp);return 0;}
FN(r){ /* node 0: the root's matrix */
    note('r',a,b,c,cur_pp);
    float f[16]={1,0,0,0, 0,1,0,0, 0,0,1,0, 5,6,7,1};put(rd(a+16u),f,16);return 0;
}
FN(m){note('m',a,b,c,cur_pp);memcpy(gk_ee_base+rd(a+16u),gk_ee_base+b,64);return 0;}
FN(j){note('j',a,b,c,cur_pp);gk_cspace_parented_transformq(a,b);return 0;}
FN(t){ /* matrix<-transformq+trans! */
    note('t',a,b,c,cur_pp);float f[4]={1,2,3,1};put(a+48u,f,4);return a;
}
static uint32_t off(fn3 f){return (uint32_t)((uintptr_t)f-(uintptr_t)gk_ee_base);}
uint32_t gk_call3(const void *f,const void *ee,uint32_t pp,uint32_t st,uint32_t a,uint32_t b,uint32_t c)
{(void)ee;(void)st;cur_pp=pp;return ((fn3)(uintptr_t)f)(a,b,c);}
uint32_t gk_call2(const void *f,const void *ee,uint32_t pp,uint32_t st,uint32_t a,uint32_t b){return gk_call3(f,ee,pp,st,a,b,0);}
uint32_t gk_call1(const void *f,const void *ee,uint32_t pp,uint32_t st,uint32_t a){return gk_call3(f,ee,pp,st,a,0,0);}
uint32_t gk_func_value(const char *n){return strcmp(n,"matrix<-transformq+trans!")?0:off(fn_t);}
uint32_t gk_sym_value(const char *n){return strcmp(n,"*fake-scratchpad-data*")?0:SPAD;}
static void w32(uint32_t at,uint32_t v){memcpy(gk_ee_base+at,&v,4);}
static int bad;
#define CHECK(c) do{if(!(c)){printf("joint_test: line %d: %s\n",__LINE__,#c);++bad;}}while(0)
static void build(void)
{
    memset(gk_ee_base+0x10000,0,0x40000);
    w32(WHO+108,ROOT);w32(WHO+112,NODES);w32(WHO+116,DRAW);w32(WHO+120,SKEL);
    w32(DRAW+12,MGEO);w32(DRAW+20,SKELETON);w32(MGEO+16,NJ);
    w32(NODES,NJ+3);w32(NODES+4,NJ+3);
    w32(SKEL+24,off(fn_g));w32(SKEL+28,off(fn_b));w32(SKEL+32,off(fn_p));
    for(uint32_t i=0;i<NJ+3;++i){
        const uint32_t n=NODES+12+32*i;
        w32(n,i<3?GK_SYMTAB_OFF:NODES+12+32*(i==3?2:3+(uint32_t)rand()%(i-3)));
        w32(n+16,SKELETON+12+96*i);
        w32(n+20,i==0?off(fn_r):i<3?off(fn_m):i==20?off(fn_j):GK_SYMTAB_OFF);
    }
    w32(NODES+12+24,ROOT+12);w32(NODES+12+28,0x777c);
    gk_ee_base[DRAW+182]=33;
}
int main(void)
{
    gk_ee_base=mmap(NULL,EE,PROT_READ|PROT_WRITE,MAP_PRIVATE|MAP_ANONYMOUS|MAP_32BIT,-1,0);
    if(gk_ee_base==MAP_FAILED||(uintptr_t)fn_g>>32){puts("joint_test: needs low memory");return 1;}
    srand(7);
    double worst=0;
    for(int pass=0;pass<200;++pass){
        build();ncalls=0;
        gk_do_joint_math(WHO,PP);
        /* order and arguments: generate, prebind, root, two matrices, the
         * one node with its own function, postbind */
        CHECK(ncalls==7);
        CHECK(calls[0].k=='g'&&calls[0].a==SPAD+2416&&calls[0].b==NJ+2&&calls[0].c==WHO&&calls[0].pp==PP);
        CHECK(calls[1].k=='b'&&calls[1].a==SPAD+2416&&calls[1].b==NJ+2&&calls[1].c==WHO);
        CHECK(calls[2].k=='r'&&calls[2].a==NODES+12&&calls[2].b==ROOT+12&&calls[2].c==0x777c);
        CHECK(calls[3].k=='m'&&calls[3].b==SPAD+2416&&calls[4].k=='m'&&calls[4].b==SPAD+2480);
        CHECK(calls[5].k=='j'&&calls[5].a==NODES+12+32*20&&calls[5].b==SPAD+2544+48*17);
        CHECK(calls[6].k=='p'&&calls[6].a==WHO);
        /* every joint again with OpenGOAL's function, into the same bones */
        static float mine[(NJ+3)*24];
        memcpy(mine,gk_ee_base+SKELETON+12,sizeof mine);
        for(uint32_t i=3;i<NJ+3;++i)memset(gk_ee_base+SKELETON+12+96*i,0,80);
        for(uint32_t i=3;i<NJ+3;++i)joint_ref_cspace(gk_ee_base,NODES+12+32*i,SPAD+2544+48*(i-3));
        const float *ref=(const float*)(const void*)(gk_ee_base+SKELETON+12);
        CHECK(ref[24*40+15]==1.f&&ref[24*40]!=0.f);
        for(unsigned i=0;i<NJ+3;++i)for(unsigned k=0;k<20;++k){
            const unsigned at=24*i+k;
            double mag=1.;
            for(unsigned c=k&~3u;c<(k&~3u)+4;++c)if(fabs(ref[24*i+c])>mag)mag=fabs(ref[24*i+c]);
            const double e=fabs((double)mine[at]-ref[at])/mag;
            if(!(e<=worst))worst=e;
        }
        float o[4];memcpy(o,gk_ee_base+DRAW+108,16);
        CHECK(!memcmp(o,mine+24*33+12,12)&&o[3]==1.f);
    }
    CHECK(worst<1e-4);
    /* a joint scaled to nothing: the joints under it shrink into its place
     * (the PS2's 1/0 is a number), none of them infinite or NaN */
    build();
    {
        const uint32_t pb=SKELETON+12+96*5,cb=SKELETON+12+96*6,cs=NODES+12+32*6,tq=SPAD+2544;
        const float gone[20]={0,0,0,0, 0,0,0,0, 0,0,0,0, 40,50,60,1, 0,0,0,1};
        put(pb,gone,20);w32(cs,NODES+12+32*5);
        for(int i=0;i<100;++i){
            float o[20];
            rand_tq(tq);gk_cspace_parented_transformq(cs,tq);memcpy(o,gk_ee_base+cb,sizeof o);
            for(int k=0;k<12;++k)CHECK(o[k]==0.f);
            CHECK(o[12]==40.f&&o[13]==50.f&&o[14]==60.f&&o[15]==1.f);
        }
    }
    /* hidden or no-anim: nothing runs */
    build();ncalls=0;gk_ee_base[DRAW]=4;gk_do_joint_math(WHO,PP);CHECK(ncalls==0);
    build();ncalls=0;gk_ee_base[DRAW]=0x82;gk_do_joint_math(WHO,PP);CHECK(ncalls==0);
    /* was-drawn, skip-bones and so on do not stop it */
    build();ncalls=0;gk_ee_base[DRAW]=0xb8;gk_do_joint_math(WHO,PP);CHECK(ncalls==7);
    /* no joint-control: the root's matrix into bone 3 */
    build();ncalls=0;w32(WHO+120,0);gk_do_joint_math(WHO,PP);
    CHECK(ncalls==1&&calls[0].k=='t'&&calls[0].a==SKELETON+12+288&&calls[0].b==ROOT+12&&calls[0].c==SKELETON+12+48);
    {float o[4];memcpy(o,gk_ee_base+DRAW+108,16);CHECK(o[0]==1.f&&o[1]==2.f&&o[2]==3.f);}
    if(!bad)printf("do-joint-math!: calls as the game's method; %d joints x 200 against joint.cpp, worst relative difference %.2g\n",NJ,worst);
    return bad!=0;
}
