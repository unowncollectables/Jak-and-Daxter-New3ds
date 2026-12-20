/* ARM-only test. Real C3D/libctru, synthetic GPU queue delivery. No JQ2. */
#include <3ds.h>
#include <citro3d.h>
#include "fetch_remap.h"
#include "fetch_lease.h"
extern void C3Di_RenderQueueInit(void);
extern void gxCmdQueueInterrupt(GSPGPU_Event);
typedef struct {gxCmdQueue_s queue;u32 *base;u32 size;float usage;u32 flags;} Prefix;
extern Prefix __C3D_Context;
static gxCmdEntry_s entries[32];
static gxCmdQueue_s *const q=&__C3D_Context.queue;
static gxCmdQueue_s unrelated;
static u32 buf[1024] __attribute__((aligned(128)));
static C3D_RenderTarget t={.frameBuf={.colorBuf=(void*)0x1f000000,.depthBuf=(void*)0x1f300000,
  .width=240,.height=400,.colorFmt=GPU_RB_RGBA8,.depthFmt=GPU_RB_DEPTH24_STENCIL8},
  .used=true,.linked=true,.screen=GFX_TOP,.side=GFX_LEFT,.transferFlags=4096};
static unsigned issues,errors,swaps,waits,lock,runs;
static ThreadFunc cb[7];
static FetchLease s;
static FetchVertex src[3]={{{1}},{{2}},{{3}}},dst[3] __attribute__((aligned(128)));
static uint16_t ix[]={2,0,1},out[3] __attribute__((aligned(128))),map[3];
static void quit(int r){
    register int r7 asm("r7")=1;register int r0 asm("r0")=r;
    asm volatile("svc 0"::"r"(r0),"r"(r7):"memory");for(;;){}
}
#define CHECK(x) do{if(!(x))quit(__LINE__);}while(0)
u32 __wrap_osConvertVirtToPhys(const void *p){return (u32)p;}
u64 __wrap_svcGetSystemTick(void){static u64 tick;return tick+=100;}
void __wrap_gspSetEventCallback(GSPGPU_Event e,ThreadFunc f,void*p,bool once){
    CHECK((e==2||e==3)&&f&&!p&&!once);cb[e]=f;
}
void __wrap_LightLock_Lock(LightLock*l){(void)l;CHECK(!lock++);}
void __wrap_LightLock_Unlock(LightLock*l){(void)l;CHECK(lock--==1);}
Result __wrap_GSPGPU_FlushDataCache(const void*p,u32 n){(void)p;(void)n;return 0;}
u8 *__wrap_gfxGetFramebuffer(gfxScreen_t sc,gfx3dSide_t e,u16*w,u16*h){
    CHECK(!sc&&!e&&!w&&!h);return (u8*)0x30000000;
}
void __wrap_gfxScreenSwapBuffers(gfxScreen_t sc,bool st){
    CHECK(!sc&&!st&&!lock);
    /* A zero-time wait can already be true INSIDE onQueueFinish, even for a
       different queue. This is a negative control, never the release signal. */
    CHECK(gxCmdQueueWait(q,0)&&gxCmdQueueWait(&unrelated,0));
    CHECK(!fetch_take(&s,19,true));++swaps;
}
Result __wrap_gspSubmitGxCommand(const u32 *c){
    const u32 codes[]={0x01000102,0x01000101,0x01000103};
    CHECK(lock==1&&c[0]==codes[issues%3]);issues++;return 0;
}
extern void __real_gxCmdQueueRun(gxCmdQueue_s *);
void __wrap_gxCmdQueueRun(gxCmdQueue_s *p){
    if(!s.epoch){CHECK(!runs&&!issues&&p==q&&p->entries==entries&&!p->numEntries&&p->callback);__real_gxCmdQueueRun(p);return;}
    CHECK(p==q&&p->entries==entries&&p->numEntries==3&&p->callback&&!p->curEntry&&!p->lastEntry);
    runs++;__real_gxCmdQueueRun(p);
}
GSPGPU_Event __wrap_gspWaitForAnyEvent(void){
    static const unsigned events[]={0,2,3,5,4};
    if(waits>=10)quit(201);
    unsigned e=events[waits++%5];gxCmdQueueInterrupt(e);if(cb[e])cb[e](0);return e;
}
static void send_frame(void){
    C3D_RenderTargetClear(&t,C3D_CLEAR_ALL,0x203040ff,0);CHECK(C3D_FrameDrawOn(&t));
    __C3D_Context.flags|=2;
    buf[0]=0;buf[1]=0xf0040;GPUCMD_SetBufferOffset(2);
    unsigned before=runs,sub=issues;
    C3D_FrameEnd(0);
    CHECK(fetch_end(&s,q,q->entries,7,runs==before+1&&issues==sub+3));
}
void _start(void){
    CHECK(fetch_stage((FetchInput){src,ix,3,3},(FetchOutput){dst,out,3,3},map,3));
    CHECK(out[0]==0&&out[1]==1&&out[2]==2&&dst[0].b[0]==3&&ix[0]==2&&src[0].b[0]==1);
    q->entries=entries;q->maxEntries=32;__C3D_Context.flags=1;__C3D_Context.base=buf;__C3D_Context.size=1024;
    C3Di_RenderQueueInit();C3D_RenderTargetSetOutput(&t,GFX_TOP,GFX_LEFT,4096);
    s=(FetchLease){.queue=q,.entries=entries,.epoch=7,.owner=19,.copy=dst};
    CHECK(fetch_begin(&s,C3D_FrameBegin(0),q,entries,7));
    CHECK(!fetch_reference(&s,dst,18)&&!fetch_reference(&s,src,19)&&fetch_reference(&s,dst,19));
    CHECK(!fetch_detach(&s,19));send_frame();
    CHECK(!fetch_detach(&s,18)&&fetch_detach(&s,19));
    CHECK(!fetch_take(&s,19,true)&&!gxCmdQueueWait(q,0));
    CHECK(!fetch_begin(&s,C3D_FrameBegin(C3D_FRAME_NONBLOCK),q,entries,7)&&!waits);
    C3D_FrameSync();CHECK(waits==3&&!swaps&&!fetch_take(&s,19,true));
    CHECK(!fetch_begin(&s,C3D_FrameBegin(C3D_FRAME_NONBLOCK),q,entries,7)&&waits==3);
    bool acquired=C3D_FrameBegin(0);
    CHECK(acquired&&waits==5&&swaps==1&&!q->numEntries&&!q->curEntry&&!q->lastEntry);
    for(unsigned j=0;j<4;++j){
        FetchLease bad=s;if(j==3)bad.serial=UINT64_MAX;
        CHECK(!fetch_begin(&bad,acquired,j==0?&unrelated:q,j==1?entries+1:entries,j==2?8:7));
        CHECK(bad.poison&&!fetch_begin(&bad,true,q,entries,7)&&!fetch_take(&bad,19,true));
    }
    CHECK(fetch_begin(&s,acquired,q,q->entries,7));
    CHECK(!fetch_reference(&s,dst,19)&&!fetch_take(&s,19,false)&&!fetch_take(&s,18,true));
    CHECK(fetch_take(&s,19,true)==dst&&!fetch_take(&s,19,true));
    FetchLease missing=s;CHECK(!fetch_end(&missing,q,entries,7,false)&&missing.poison);
    send_frame();CHECK(gxCmdQueueWait(q,-1)&&swaps==2&&issues==6&&waits==10&&!errors&&!lock);
    quit(0);
}


