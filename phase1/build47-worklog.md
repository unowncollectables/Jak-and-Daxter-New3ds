# Build 47 worklog — menu visible again (every-frame bottom present)

Dec 6, 2026. Tree `phase1/spike2-b47`. AI-assisted.

## B46 hardware
21-line log, EXIT clean from the selector — Nate: nothing on screen.
Cause: B46 removed the private bottom swap (correct for colour) but
kept a dirty-only paint. C3D_FrameEnd dual-swaps; the alternate
bottom buffer stayed blank after frame 1.

## Fix
1. `bottomUiPresent` always repaints the current back buffer.
2. Selector / walk / flight: paint bottom, then FrameEnd.
3. Still no `gfxScreenSwapBuffers(BOTTOM)` (B45 rainbow lesson).

## Ship
46.0.0 → 47.0.0. Gate ALL-PASS. SD unchanged.
`builds/JakP0-Build47.cia` SHA1 in sibling `.sha1` file.
