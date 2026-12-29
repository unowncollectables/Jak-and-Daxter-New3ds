/* JAK_GPU_EARLY: the GPU starts on a frame's ground while the CPU builds the
 * rest of the frame.
 *
 * citro3d hands the GPU nothing until C3D_FrameEnd, so the GPU waits through
 * all of the CPU's drawing of a frame and the CPU then waits for the GPU. Here
 * the commands for the sky, the far sea and the ground are handed over as soon
 * as they are written (native-source-world.inc), and the GPU draws them while
 * the CPU goes on with the characters, effects, near sea and HUD.
 *
 * What makes it safe:
 * - The CPU's cache: before any commands go to the GPU early, the whole linear
 *   heap is flushed, as C3D_FrameEnd itself does once a frame. So does every
 *   later hand-over in the same frame (a mid-frame split, a render target's
 *   clear, the heat haze's copy of the picture, a level texture copied to
 *   VRAM), through the wrapped GX_ProcessCommandList, GX_TextureCopy and
 *   GX_DisplayTransfer, and the last one before C3D_FrameEnd. Nothing the CPU
 *   wrote can reach the GPU stale, whether or not its writer flushed it.
 * - What the GPU reads after the hand-over: the vertex buffers written each
 *   frame are kept two to a renderer, one for each frame (sky, ocean far and
 *   near, sprites, shadows, generic, merc blend shapes, direct), and a sprite
 *   texture is never written into a slot used in this frame or the last one.
 *   The ground's own buffers are written before it is drawn.
 * - The swap: the picture still goes over at C3D_FrameEnd, after everything.
 *
 * It is built in with JAK_GPU_EARLY but off in play until turned on: hold a
 * finger on the bottom screen's top-left corner for about a second (it turns
 * back off the same way). FRAMESPLIT says early=on or early=off. Each extra
 * hand-over costs one more flush of the linear heap; FRAMESPLIT's
 * frame_end_ms shows what one costs. */
#include <3ds.h>
#include <citro3d.h>
#include <stdbool.h>
#include <stdint.h>
#include "gklite.h"

#if defined(JAK_GPU_EARLY) && JAK_GPU_EARLY
extern u32 __ctru_linear_heap, __ctru_linear_heap_size;
static gxCmdQueue_s *gk_gx_queue;
bool gk_gpu_early_on;       /* turned on in play */
bool gk_gpu_early_active;   /* this frame's ground was handed over early */
static bool gk_gpu_early_final; /* C3D_FrameEnd is under way */
uint32_t gk_gpu_early_frames, gk_gpu_early_flushes;

void __real_GX_BindQueue(gxCmdQueue_s *queue);
void __wrap_GX_BindQueue(gxCmdQueue_s *queue)
{
    if (queue) gk_gx_queue = queue;
    __real_GX_BindQueue(queue);
}

static void gk_gpu_flush_linear(void)
{
    GSPGPU_FlushDataCache((const void *)(uintptr_t)__ctru_linear_heap, __ctru_linear_heap_size);
    ++gk_gpu_early_flushes;
}

Result __real_GX_ProcessCommandList(u32 *buf, u32 size, u8 flags);
Result __wrap_GX_ProcessCommandList(u32 *buf, u32 size, u8 flags)
{
    /* after the early hand-over the queue runs: whatever comes now goes to
       the GPU at once, so the CPU's writes are flushed first */
    if (gk_gpu_early_active && !(flags & GX_CMDLIST_FLUSH)) {
        if (!gk_gpu_early_final) gk_gpu_flush_linear();
        flags |= GX_CMDLIST_FLUSH; /* the list's own last words are written after any flush */
    }
    return __real_GX_ProcessCommandList(buf, size, flags);
}

/* A copy queued after the early hand-over also runs at once, and its source
   may be something the CPU wrote (a level texture going to VRAM): citro3d
   splits the frame before it, but a split with no new commands sends
   nothing, so the flush is made here too. C3D_FrameEnd's own transfers of
   the picture come after gk_gpu_early_end_flags' flush (gk_gpu_early_final). */
Result __real_GX_TextureCopy(u32 *inadr, u32 indim, u32 *outadr, u32 outdim, u32 size, u32 flags);
Result __wrap_GX_TextureCopy(u32 *inadr, u32 indim, u32 *outadr, u32 outdim, u32 size, u32 flags)
{
    if (gk_gpu_early_active && !gk_gpu_early_final) gk_gpu_flush_linear();
    return __real_GX_TextureCopy(inadr, indim, outadr, outdim, size, flags);
}
Result __real_GX_DisplayTransfer(u32 *inadr, u32 indim, u32 *outadr, u32 outdim, u32 flags);
Result __wrap_GX_DisplayTransfer(u32 *inadr, u32 indim, u32 *outadr, u32 outdim, u32 flags)
{
    if (gk_gpu_early_active && !gk_gpu_early_final) gk_gpu_flush_linear();
    return __real_GX_DisplayTransfer(inadr, indim, outadr, outdim, flags);
}

/* Inside a frame, after the ground. Returns whether the GPU has started. */
bool gk_gpu_early_start(void)
{
    if (!gk_gpu_early_on || gk_gpu_early_active || !gk_gx_queue) return false;
    gk_gpu_flush_linear();
    C3D_FrameSplit(GX_CMDLIST_FLUSH);
    gk_gpu_early_active = true;
    gxCmdQueueRun(gk_gx_queue);
    ++gk_gpu_early_frames;
    return true;
}

/* Just before C3D_FrameEnd: the flags it is to be called with. */
u8 gk_gpu_early_end_flags(void)
{
    if (!gk_gpu_early_active) return 0;
    gk_gpu_flush_linear(); /* C3D_FrameEnd then flushes only its own commands */
    gk_gpu_early_final = true;
    return GX_CMDLIST_FLUSH;
}

void gk_gpu_early_frame_done(void) { gk_gpu_early_active = gk_gpu_early_final = false; }

/* Once a frame: a finger held on the bottom screen's top-left corner (80 by
 * 60 pixels) for 50 frames turns it on or off. The touch screen sends the
 * game nothing, so this takes no input from it. */
void gk_gpu_early_touch(void)
{
    static unsigned held;
    touchPosition t;
    if (hidKeysHeld() & KEY_TOUCH) {
        hidTouchRead(&t);
        if (t.px < 80 && t.py < 60) {
            if (++held == 50u) {
                gk_gpu_early_on = !gk_gpu_early_on;
                gk_logf("GPUOPT early start %s (finger on the bottom screen's corner)", gk_gpu_early_on ? "ON" : "OFF");
            }
            return;
        }
    }
    held = 0;
}
#endif
