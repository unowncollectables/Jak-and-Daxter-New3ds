/* Private link-only observer. The installed SDK is never edited.
   A gate epoch is a capture label, NOT proof of event ownership. See decode.py. */
#ifdef QP_HOST
#include "mock.h"
#else
#include <3ds.h>
#include <stdint.h>
#include <stdbool.h>
#define SITE ((u32)(uintptr_t)__builtin_extract_return_addr(__builtin_return_address(0)))
_Static_assert(sizeof(gxCmdEntry_s)==32,"queue ABI");
_Static_assert(__atomic_always_lock_free(4,0),"no locks on relay");
#endif
#define PTR(x) ((u32)(uintptr_t)(x))
extern void gk_logf(const char*,...);
extern void qp_original_irq(GSPGPU_Event);
extern void __real_gxCmdQueueRun(gxCmdQueue_s*);
extern Result __real_gspSubmitGxCommand(const u32*);
extern void __real_gfxScreenSwapBuffers(gfxScreen_t,bool);
extern bool __real_gspPresentBuffer(unsigned,unsigned,const void*,const void*,u32,u32);

enum { FIRST=119, COUNT=3, MAX=256, CLOSED=0x40000000u };
typedef struct {u64 tick; u32 gen,tid,site,d[8]; char k;} Event;
static Event ring[MAX];
static u32 gate=CLOSED,used,invalid;
static unsigned frame,outer,sent;
static bool started,active,complete,done;
static void fail(u32 code){__atomic_fetch_or(&invalid,code,__ATOMIC_RELAXED);}
/* Keep the ticket through the original call, including nested publication.
   Crossing either capture boundary invalidates the run. Never wait on a writer. */
static u32 enter(void){return __atomic_fetch_add(&gate,1,__ATOMIC_ACQ_REL)>>16;}
static void leave(void){__atomic_fetch_sub(&gate,1,__ATOMIC_ACQ_REL);}
static void event(u32 g,char k,u32 site,const u32 *data)
{
    u64 t=svcGetSystemTick();
    u32 n=__atomic_fetch_add(&used,1,__ATOMIC_RELAXED);
    if(n>=MAX){fail(1);return;}
    Event *p=&ring[n];
    p->tick=t;p->gen=g;p->tid=PTR(getThreadLocalStorage());p->site=site;p->k=k;
    if(data)for(unsigned i=0;i<8;i++)p->d[i]=data[i];
}
#define NOTE(g,k,s,...) event(g,k,s,(const u32[8]){__VA_ARGS__})
#define LIVE(g) ((g)<(CLOSED>>16))
void gxCmdQueueInterrupt(GSPGPU_Event e)
{
    if(e==GSPGPU_EVENT_VBlank0||e==GSPGPU_EVENT_VBlank1){qp_original_irq(e);return;}
    u32 g=enter();
    if(LIVE(g))NOTE(g,'I',SITE,e);
    qp_original_irq(e);
    if(LIVE(g))NOTE(g,'O',0,e);
    leave();
}
void __wrap_gxCmdQueueRun(gxCmdQueue_s *q)
{
    u32 g=enter();
    if(LIVE(g))NOTE(g,'Q',SITE,PTR(q),PTR(q->entries),q->numEntries,q->curEntry,
                     q->lastEntry,PTR(q->callback),q->maxEntries);
    __real_gxCmdQueueRun(q);
    leave();
}
Result __wrap_gspSubmitGxCommand(const u32 *cmd)
{
    u32 g=enter();
    if(LIVE(g))event(g,'S',SITE,cmd);
    Result r=__real_gspSubmitGxCommand(cmd);
    if(LIVE(g))NOTE(g,'R',0,PTR(cmd),(u32)r);
    leave();
    return r;
}
void __wrap_gfxScreenSwapBuffers(gfxScreen_t s,bool stereo)
{
    if(s!=GFX_TOP){__real_gfxScreenSwapBuffers(s,stereo);return;}
    u32 g=enter();
    if(LIVE(g))NOTE(g,'W',SITE,s,stereo);
    __real_gfxScreenSwapBuffers(s,stereo);
    if(LIVE(g))event(g,'X',0,0);
    leave();
}
bool __wrap_gspPresentBuffer(unsigned s,unsigned slot,const void *a,const void *b,u32 stride,u32 mode)
{
    if(s!=GFX_TOP)return __real_gspPresentBuffer(s,slot,a,b,stride,mode);
    u32 g=enter();
    if(LIVE(g))NOTE(g,'P',SITE,slot,PTR(a),PTR(b),stride,mode);
    bool prior=__real_gspPresentBuffer(s,slot,a,b,stride,mode);
    if(LIVE(g))NOTE(g,'T',0,prior);
    leave();
    return prior;
}
static void boundary(unsigned next)
{
    /* Change only high half, preserving count even if a writer is active. */
    u32 old=__atomic_load_n(&gate,__ATOMIC_RELAXED);
    u32 delta=(next<<16)-(old&0xffff0000u);
    if(__atomic_fetch_add(&gate,delta,__ATOMIC_ACQ_REL)&65535u)fail(2);
}
static void stop(void)
{
    boundary(CLOSED>>16);
    active=false;complete=true;
}
extern bool qp_selected(void);
void qp_scissor(const u32 d[8]){if(active)event(frame,'H',0,d);}
void qp_outer(unsigned n){outer=n;}
void qp_edge(char k,unsigned f,bool native,const void *color,const void *depth,unsigned words)
{
    if(active){
        if(!native||f!=frame+(k=='B'||k=='V'||k=='A'))fail(4);
        NOTE(frame,k,0,f,outer,PTR(color),PTR(depth),words);
        if(k=='A' && f==FIRST+COUNT){stop();return;}
    }
    if(k=='A' && (active||(!started&&native&&f==FIRST&&qp_selected()))){
        active=started=true;
        frame=f;
        boundary(f);
        NOTE(frame,'D',0,f,outer,PTR(color),PTR(depth));
    }
}
void qp_poll(bool training)
{
    if(active&&!training){fail(8);stop();}
    if(!complete||done)return;
    u32 bad=__atomic_load_n(&invalid,__ATOMIC_ACQUIRE);
    if(bad){gk_logf("JQ1 reject %u",(unsigned)bad);done=true;return;}
    if(!sent)gk_logf("JQ1 begin %u",(unsigned)used);
    for(unsigned i=0;i<12&&sent<used;i++,sent++){
        Event *p=&ring[sent];
        gk_logf("JQ1 %u %u %c %llu %x %x %x %x %x %x %x %x %x %x",sent,
            (unsigned)p->gen,p->k,(unsigned long long)p->tick,(unsigned)p->tid,(unsigned)p->site,
            (unsigned)p->d[0],(unsigned)p->d[1],(unsigned)p->d[2],(unsigned)p->d[3],
            (unsigned)p->d[4],(unsigned)p->d[5],(unsigned)p->d[6],(unsigned)p->d[7]);
    }
    if(sent==used){gk_logf("JQ1 end %u",sent);done=true;}
}


bool qp_ready_for_scissor(void){
    return active && frame==120 && !__atomic_load_n(&invalid,__ATOMIC_ACQUIRE) &&
        __atomic_load_n(&gate,__ATOMIC_ACQUIRE)==(120u<<16);
}
