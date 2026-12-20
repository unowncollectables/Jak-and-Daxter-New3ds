# Claude's review of the 64945 FPS handoff (2026-12-20)

Source review only. No build, installer, game data or hardware test here.
Reviewed: `checkpoints/64945-fps-handoff/` at 3eab111, the 64941 trace patch
(`31-split-training-frame-wait-trace.patch`), the Training texture loader
patches, the Phase 0 hardware verdicts and citro3d at the pinned commit
`9f21cf7` (`tools/ctru/COMMITS.txt`).

## Bottom line

Geyser Rock is GPU-bound, not CPU-bound. The GPU spends about 189 ms on
each frame. The CPU (GOAL threads, audio, world prep, command building)
needs only about 20 ms and already overlaps the GPU. Shaving CPU work,
reordering the queue or pipelining submission cannot raise the frame rate
until the GPU's own work per frame falls.

The most likely cause of the 189 ms is texture sampling: the Training
terrain textures are full-size RGBA8 (or RGB8) with **no mipmaps**, stored in
FCRAM, and sampled with linear filtering across roughly seven layers of
overdraw. The first build to try is mipmapped terrain textures.

## How the 195 ms splits

From the 64945 handheld numbers quoted in the handoff (720 moving Geyser
Rock frames) and the meaning of the trace fields in patch 31:

| Field | Mean | What it is |
|---|---:|---|
| cadence | 194.954 ms | one loop iteration (5.129 FPS) |
| `vblank_us` | 8.245 ms | `C3D_FrameSync()` before the queue wait |
| `fence_us` ("residual Begin") | 167.708 ms | `C3D_FrameBegin(0)` = `C3Di_WaitAndClearQueue(-1)`: the CPU idles until the previous frame's P3D and display transfer finish |
| `prev_queue_us` | 189.346 ms | `C3D_GetDrawingTime()`: GPU time of the previous queue |
| remainder | ~19 ms | everything the CPU does per frame |

`fence_us` is the CPU waiting on the GPU. The GPU queue time (189 ms) is
almost the whole cadence; the CPU's ~19 ms hides inside it.

## Why geometry alone does not explain it

Phase 0 Build 2 (Dec 3, real hardware) used the **same** 32-byte all-float
vertex format (`position[3] texcoord[2] color[3]`), the same FCRAM vertex
and index buffers and the same 400x240 RGBA8 + D24S8 target. Its one
texture was a 64x64 RGBA8 checker (16 KiB, always in the texture cache).

| Hardware run | Triangles/frame | Draws | Frame time |
|---|---:|---:|---:|
| Phase 0 repeat=3 | 193,212 | 306 | 22.85 ms |
| Phase 0 repeat=6 | 386,424 | 612 | 44.48 ms |
| 64945 Geyser Rock | ~317,000 terrain + heroes, water, sky | ~630 | 189 ms GPU |

Repeat=6 also drew every triangle six times over the same pixels, so it
already carried heavy overdraw and rasterization. Scaled from that ladder,
Geyser Rock's terrain geometry should cost roughly 35-45 ms of GPU time.
Something else costs about 140-150 ms.

## What differs: the textures

`source_world_atlas_load` (Training atlas `training-full-tfrag.j3dl`):

- requires `mip==0` and loads each texture with `C3D_TexInit` (one level,
  `linearAlloc`, so FCRAM, not VRAM);
- accepts sizes up to 1024x1024 and up to 10 MiB in total, RGBA8 (4 bytes
  per texel) or RGB8 after patch 35 (3 bytes);
- sets `GPU_LINEAR` min and mag filter and `GPU_REPEAT`.

Astra's frame-120 coverage model counts 665,985 terrain pixel samples on a
96,000-pixel screen (about 7x overdraw), 318,785 of them from texture 12
alone (73 draws). Distant, tiled ground is heavily minified. Without mip
levels, each minified bilinear sample reads texels far apart in a large
texture, so nearly every sample misses the PICA texture cache and goes to
FCRAM. Hundreds of thousands of uncached reads per frame at FCRAM latency
lands in the observed range. The PS2 original draws tfrag with mip levels;
the extracted J3DL dropped them.

This is the leading hypothesis, not a measurement: there is no per-stage
GPU timer in the log. One build settles it either way (see below).

## Dot's three patches

| Patch | What it saves | Verdict |
|---|---|---|
| `geyser-endpoint-normal` | 3-4% of terrain triangles in motion (8.8k-13.9k of ~317k), for ~1 ms of CPU planning (emulated) | Correct and careful, but too small to see. Astra's own upper bound is 7-12 ms if terrain triangles were the whole cost, and they are not. Hold. |
| `journal-bottom-only` | one 288,000-byte cache flush and IPC, only on frames that repaint the Journal | Harmless, but it does not touch the steady Geyser Rock frame. Fine to keep; no FPS effect. |
| `native-opaque-fps` (opt-in) | alpha test off on proven-opaque RGB8 terrain | Unknown whether PICA rejects depth earlier without it. Requires no mip levels, so it would switch itself off once terrain is mipmapped. Hold until after the mipmap test. |

## Astra's prototypes

- **Graphics-queue lifecycle / display owner, hot-pending, cold publication:**
  reorganise who submits and when. With the GPU busy 189 ms and the CPU
  ~19 ms, the CPU is already fully hidden, so these cannot raise FPS now.
  Keep off.
- **Fetch locality / vertex remap:** models 44% fewer vertex cache touches,
  but Phase 0 shows vertex fetch from FCRAM at this volume costs ~40 ms,
  not 189. Worth revisiting after textures, alongside a smaller vertex format
  (the old `packed-uv.experimental.patch`).
- **Early depth / inner occlusion / coverage analysis:** the overdraw finding
  (50% of terrain samples hidden behind earlier depth) is real and useful.
  Drawing near terrain first would cut texture work further. It is the best
  second step.
- **The full/masked/full scissor experiment (PHASE-DECISION.md):** the right
  question, but its acceptance gates are so strict that it never ran on
  hardware. A simpler, visible version is below.

## Recommended order (one variable per build)

1. **Mipmapped Training terrain textures** (`JAK_TERRAIN_MIPS=1`). After each
   level-0 texture loads (and after the RGB8 conversion), copy it into a
   `C3D_TexInitMipmap` texture, run citro3d's `C3D_TexGenerateMipmap` (CPU
   box filter on the tiled data, supported for RGBA8 and RGB8 at the pinned
   commit), set `C3D_TexSetFilterMipmap(t, GPU_LINEAR)`, flush, delete the
   original. Falls back to the original texture on any failure. Visible:
   distant ground stops shimmering and looks softer, as on PS2. Measured by
   the existing `TRAINQUEUE prev_queue_us`. Cost: +33% texture memory
   (up to ~3.3 MiB more linear heap), one-off load time. Draft helper:
   `native-terrain-mips.h` (not compiled; the 64945 tree is not in this repo).
2. **If 1 helps but not enough:** move the hottest textures (texture 12
   first) to VRAM with `C3D_TexInitWithParams(..., onVram=true)`, generating
   mips in FCRAM and copying them across, then consider ETC1 for opaque
   terrain (8x smaller than RGBA8).
3. **If 1 does not move `prev_queue_us`:** one probe build that cycles,
   every 10 seconds with an on-screen label, between normal, every terrain
   draw bound to one 8x8 texture, scissor to the centre 16x16, and terrain
   off, logging `prev_queue_us` for each. That splits texture, fill and
   geometry cost in one hardware run.
4. Then: near-to-far terrain order (overdraw), compact vertex format, and
   only after those, the endpoint trim.

## What could not be reproduced here

The 64945 source tree is owner-local. This repo holds patch checkpoints
but no `source/main.c`, `.inc` files, shaders or Makefile for 64945, and the
handoff says the patches alone do not rebuild it. So nothing was compiled,
run under qemu or tried in Azahar for this review. The raw handheld log
lines were not in the repo either; the numbers above are the ones quoted
in the handoff.

## Needed from Dot

1. The exact 64945 source tree (code only: `source/`, shaders, generated
   headers, Makefile, build flags), pushed to a branch, so Claude can build
   and gate candidates directly.
2. The raw `TRAINPERF` and `TRAINQUEUE` lines from the 64945 handheld log.
3. Per-texture width, height and format for the Training atlas, and how
   many draws use each (metadata only, no texels).
4. Linear heap free space after Geyser Rock loads, to size the mip and
   VRAM budget.
