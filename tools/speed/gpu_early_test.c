#include <3ds.h>
#include <citro3d.h>
#include <stdio.h>
#include <string.h>
/* stand-ins for libctru/citro3d: record what happens, in order */
u32 __ctru_linear_heap = 0x14000000, __ctru_linear_heap_size = 0x6000000;
static char log_[2048]; static void L(const char*s){strcat(log_,s);strcat(log_," ");}
Result GSPGPU_FlushDataCache(const void* a, u32 n){ (void)a;(void)n; L("flush"); return 0; }
static gxCmdQueue_s *bound;
void __real_GX_BindQueue(gxCmdQueue_s* q){ bound=q; }
static int last_flags=-1;
Result __real_GX_ProcessCommandList(u32* b, u32 s, u8 f){ (void)b;(void)s; last_flags=f; L(f&GX_CMDLIST_FLUSH?"submit+cmdflush":"submit"); return 0; }
Result __real_GX_TextureCopy(u32* a,u32 b,u32* c,u32 d,u32 e,u32 f){ (void)a;(void)b;(void)c;(void)d;(void)e;(void)f; L("copy"); return 0; }
Result __real_GX_DisplayTransfer(u32* a,u32 b,u32* c,u32 d,u32 f){ (void)a;(void)b;(void)c;(void)d;(void)f; L("transfer"); return 0; }
extern Result __wrap_GX_TextureCopy(u32*,u32,u32*,u32,u32,u32); extern Result __wrap_GX_DisplayTransfer(u32*,u32,u32*,u32,u32);
void C3D_FrameSplit(u8 f){ extern Result __wrap_GX_ProcessCommandList(u32*,u32,u8); __wrap_GX_ProcessCommandList(0,0,f); }
void gxCmdQueueRun(gxCmdQueue_s* q){ L(q==bound?"run":"run-WRONG-QUEUE"); }
u32 hidKeysHeld(void){ return 0; }
void hidTouchRead(touchPosition* t){ t->px=t->py=0; }
void gk_logf(const char* f, ...){ (void)f; }
extern bool gk_gpu_early_on; bool gk_gpu_early_start(void); u8 gk_gpu_early_end_flags(void); void gk_gpu_early_frame_done(void);
extern void __wrap_GX_BindQueue(gxCmdQueue_s*); extern Result __wrap_GX_ProcessCommandList(u32*,u32,u8);
static int check(const char* name, const char* want){ int ok=!strcmp(log_,want); printf("%s: %s [%s]\n", ok?"ok  ":"FAIL", name, log_); log_[0]=0; return ok; }
int main(void){
  static gxCmdQueue_s q; int ok=1;
  __wrap_GX_BindQueue(&q);
  /* off: nothing changes */
  ok&=!gk_gpu_early_start(); __wrap_GX_ProcessCommandList(0,0,0); __wrap_GX_TextureCopy(0,0,0,0,0,0); ok&=gk_gpu_early_end_flags()==0; gk_gpu_early_frame_done();
  ok&=check("off: a mid-frame split and a copy stay as they were", "submit copy ");
  gk_gpu_early_on=true;
  ok&=gk_gpu_early_start(); ok&=check("on: flush, then the ground's commands, then the queue runs", "flush submit+cmdflush run ");
  ok&=!gk_gpu_early_start(); ok&=check("on: a second start in the same frame does nothing", "");
  __wrap_GX_ProcessCommandList(0,0,0); ok&=last_flags==GX_CMDLIST_FLUSH; ok&=check("on: a later split is flushed first", "flush submit+cmdflush ");
  __wrap_GX_TextureCopy(0,0,0,0,0,0); ok&=check("on: a copy to VRAM after it is flushed first", "flush copy ");
  u8 f=gk_gpu_early_end_flags(); ok&=f==GX_CMDLIST_FLUSH; ok&=check("on: before C3D_FrameEnd the heap is flushed", "flush ");
  __wrap_GX_ProcessCommandList(0,0,f); ok&=check("on: C3D_FrameEnd's own split is not flushed twice", "submit+cmdflush ");
  __wrap_GX_ProcessCommandList(0,0,0); __wrap_GX_DisplayTransfer(0,0,0,0,0); ok&=check("on: C3D_FrameEnd's transfers of the picture are not flushed again", "submit+cmdflush transfer ");
  gk_gpu_early_frame_done(); __wrap_GX_ProcessCommandList(0,0,0); ok&=check("on: the next frame starts as before", "submit ");
  puts(ok?"ALL PASS":"FAILED"); return !ok;
}
