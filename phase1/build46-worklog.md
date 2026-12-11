# Build 46 worklog — keep the menu, undo the colour break

Dec 6, 2026. Tree `phase1/spike2-b46` (copy of spike2-b45). AI-assisted.

## B45 hardware
Menu and load bar: good (Nate). Textures: rainbow puke again.
World coverage unchanged (chunks 16/17, geomiss 0). PROPER not
re-run this visit (Walk-only). Log `hw-logs/build45-log.txt`.

## Cause
`bottomUiPresent` called `gfxFlushBuffers` + `gfxScreenSwapBuffers(GFX_BOTTOM)`
while C3D_FrameEnd already dual-swaps. Bottom-only swap desyncs GSP
buffer indices from the top/C3D path; textures live in the same linear
pool the framebuffers ride — class-42-shaped rainbow returns.

## Fix
1. Bottom UI: CPU-write the back buffer only; no flush/swap.
2. After a successful level load, `C3D_TexFlush` every resident
   `bundle_tex` once before `sceneInitFlight`.

## Ship
Version 46.0.0, TID frozen. Gate ALL-PASS. SD unchanged.
`builds/JakP0-Build46.cia` / `.sha1` / `TEST-CARD-BUILD46.md`.
