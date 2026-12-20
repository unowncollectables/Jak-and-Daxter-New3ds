/* Execute actual devkitARM Citro3D/libctru encoders under qemu-arm.
   No 3DS services, GPU, game execution or writable save. */
#include <3ds.h>
#include <citro3d.h>
#include <string.h>
#include <math.h>
#define JAK_QA_VIS_FRAME 120
#define GK_EE_SIZE 0x700000u
#define GK_SYMTAB_OFF 0x10000u
#define GK_SYM_RESERVED 1
#define GK_SYM_SLOT 8
static unsigned char memory[GK_EE_SIZE];
static unsigned char *gk_ee_base=memory;
static int gk_sym_index(const char *s){(void)s;return 1;}
typedef struct {u32 index_start,index_count; s32 tex_id;u32 flags;} j3d_draw;
static u32 cmdbuf_frame_words;
#include "qa-visibility-witness.inc"
#include "sc_gate.inc"
static bool ready=true;
bool qp_ready_for_scissor(void){return ready;}
static u32 result[8],buf[SC_WORDS] __attribute__((aligned(128))),ref[SC_WORDS],actual[SC_WORDS];
static unsigned char bank[0x10800];
void qp_scissor(const u32 d[8]){memcpy(result,d,32);}
u32 __wrap_osConvertVirtToPhys(const void *v){return (u32)v<0x10000000u?0x18000000u+(u32)v:(u32)v;}
static int io(int id,int fd,void *p,unsigned n){
    register int r7 asm("r7")=id;
    register int r0 asm("r0")=fd;
    register void *r1 asm("r1")=p;
    register unsigned r2 asm("r2")=n;
    asm volatile("svc 0":"+r"(r0):"r"(r7),"r"(r1),"r"(r2):"memory");
    return r0;
}
#define CHECK(c) do{if(!(c))return __LINE__;}while(0)
static void store32(unsigned x,u32 v){memcpy(memory+x,&v,4);}
static C3D_RenderTarget t={.frameBuf={.colorBuf=(void*)0x1f000000u,.depthBuf=(void*)0x1f200000u,
    .width=240,.height=400,.colorFmt=GPU_RB_RGBA8,.depthFmt=GPU_RB_DEPTH24_STENCIL8},
    .used=true,.linked=true,.screen=GFX_TOP,.side=GFX_LEFT,.transferFlags=4096};
static void setup(void){
    const u32 lv=0x651e4,vi=0x50000,bsp=0x30000,cam=0x67d2c4;
    store32(lv,qpvs_training_sym());store32(lv+404,vi);store32(lv+44,bsp);
    store32(lv+388,0x40000);store32(lv+392,GK_SYMTAB_OFF);
    store32(vi+8,bsp);store32(vi+12,0xa000000b);store32(vi+16,480);
    store32(vi+40,0x40000);store32(vi+44,60776);store32(vi+48+479*4,60776);
    store32(bsp+124,479);store32(bsp+116,0x800001df);store32(bsp+28,0x41000);store32(bsp+32,456);
    memcpy(memory+0x40000,sc_mask,456);memcpy(memory+0x41000,sc_all,456);
    qa_pvs_publish(lv,vi);
    float eye[3]={0};
    qvw_begin(lv,cam,eye,true,120);
}
#include "rebuild.h"
#include "collision.h"
/* Run actual FrameBegin, clear, DrawOn, FrameEnd, queue pump and IRQ handler.
   Stub only platform boundaries. No GPU work is performed. */
typedef struct {gxCmdQueue_s queue;u32 *base;u32 size;float usage;u32 flags;} ContextPrefix;
extern ContextPrefix __C3D_Context;
extern void C3Di_RenderQueueInit(void);
extern void gxCmdQueueInterrupt(GSPGPU_Event);
static gxCmdEntry_s entries[32];
static u32 issued[3][8],issue_count,swaps,flushes,errors,locks;
u64 __wrap_svcGetSystemTick(void){static u64 t;return ++t;}
void __wrap_gspSetEventCallback(GSPGPU_Event e,ThreadFunc f,void *p,bool once){
    if((e!=2&&e!=3)||!f||p||once)errors++;
}
void __wrap_LightLock_Lock(LightLock *l){(void)l;if(locks++)errors++;}
void __wrap_LightLock_Unlock(LightLock *l){(void)l;if(locks--!=1)errors++;}
Result __wrap_GSPGPU_FlushDataCache(const void *p,u32 n){(void)p;(void)n;flushes++;return 0;}
u8 *__wrap_gfxGetFramebuffer(gfxScreen_t s,gfx3dSide_t eye,u16 *w,u16 *h){
    if(s||eye||w||h)errors++;
    return (u8*)0x30000000;
}
void __wrap_gfxScreenSwapBuffers(gfxScreen_t s,bool stereo){
    if(s||stereo||locks)errors++;
    swaps++;
}
Result __wrap_gspSubmitGxCommand(const u32 *c){
    if(locks!=1||issue_count>=3){errors++;return -1;}
    memcpy(issued[issue_count++],c,32);return 0;
}
static void start_queue(void){
    __C3D_Context.queue.entries=entries;
    __C3D_Context.queue.maxEntries=32;
    __C3D_Context.flags=1;__C3D_Context.base=buf;__C3D_Context.size=SC_WORDS;
    C3Di_RenderQueueInit();
    C3D_RenderTargetSetOutput(&t,GFX_TOP,GFX_LEFT,4096);
}
static int submit(unsigned m,unsigned n){
    issue_count=0;
    C3D_FrameEnd(0);
    CHECK(issue_count==3 && !errors && !locks && flushes==m && swaps==m-1);
    const u32 clear[]={0x01000102,0x1f000000,0x203040ff,0x1f05dc00,0x1f200000,0,0x1f25dc00,0x02010201};
    const u32 transfer[]={0x01000103,0x1f000000,0x30000000,0x019000f0,0x019000f0,4096,0,0};
    CHECK(!memcmp(issued[0],clear,32)&&!memcmp(issued[2],transfer,32));
    const u32 size=issued[1][2];
    const u32 list[]={0x01000101,(u32)buf,size,0,0,0,0,0};
    CHECK(!memcmp(issued[1],list,32)&&size>4*(n+4)&&size<4*(n+32)&&!(size&7));
    CHECK(!memcmp(buf,actual,(n+4)*4));
    gxCmdQueueInterrupt(GSPGPU_EVENT_PSC0);
    gxCmdQueueInterrupt(GSPGPU_EVENT_PSC1);
    gxCmdQueueInterrupt(GSPGPU_EVENT_P3D);
    CHECK(__C3D_Context.queue.lastEntry==2&&swaps==m-1);
    gxCmdQueueInterrupt(GSPGPU_EVENT_PPF);
    CHECK(__C3D_Context.queue.lastEntry==3&&swaps==m&&!errors&&!locks);
    CHECK(io(4,1,issued,sizeof issued)==sizeof issued);
    return 0;
}

static int test(void){
    unsigned at=0;u32 m;
    CHECK(io(3,0,&m,4)==4);
    while(at<sizeof bank){int n=io(3,0,bank+at,sizeof bank-at);CHECK(n>0);at+=n;}
    candidate=m==3||m==5;sc_mode=m;sc_latched=true;
    sc_load(~0u,0,0);sc_load(0,bank,sizeof bank);
    CHECK(sc_file);
    if(m>=4)CHECK(io(3,0,&alt_view,64)==64);
    int err=prepare();if(err)return err;
    setup();start_queue();
    CHECK(C3D_FrameBegin(0)&&gpuCmdBuf==buf&&gpuCmdBufSize==SC_WORDS);
    C3D_FrameBufClear(&t.frameBuf,C3D_CLEAR_ALL,0x203040ff,0);
    CHECK(C3D_FrameDrawOn(&t));
    if(m>=3)qvw_active=false;
    err=collision_test(false);if(err)return err;
    if(m==3){err=fallback_test();if(err)return err;}
    replay();
    err=collision_test(true);if(err)return err;
    unsigned n=gpuCmdBufOffset;
    memcpy(ref,buf,4*n);
    if(m<3)sc_finish(&t);
    u32 summary[]={n,emitted_n,cull_stat_draws,cull_stat_tris,source_training_view_count,failures,qvw.header.n,qvw.header.invalid};
    io(4,1,summary,sizeof summary);io(4,1,result,sizeof result);io(4,1,emitted,emitted_n*sizeof(Span));
    if(m>=3){
        CHECK(!failures && emitted_n==cull_stat_draws && emitted_n>0);
        memcpy(actual,buf,4*n);
        err=submit(1,n-4);if(err)return err;
        io(4,1,buf,issued[1][2]);return 0;
    }
    CHECK(result[0]==m && emitted_n==512&&cull_stat_tris==316912&&!failures);
    CHECK(!memcmp(buf+n,ref+result[1],16));
    memcpy(actual,buf,(n+4)*4);
    err=submit(1,n);if(err)return err;
    io(4,1,buf,issued[1][2]);return 0;
}
void _start(void){int status=test();io(1,status,0,0);for(;;){}}



