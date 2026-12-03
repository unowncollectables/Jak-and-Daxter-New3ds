# Test Card — JakP0 Build 2: Sandover Village, Real Data

**Your turn to test** (whenever suits — no rush, it keeps).
Time needed: ~2 minutes. One file copy, one launch, watch it fly.

## What this is

The Spike 2 skeleton, fed with **real Sandover Village geometry** pulled
from your own Jak 1 disc: 79,278 vertices / 64,404 triangles of the
village's terrain (the tfrag layer), with the game's real per-vertex
colours baked at midday. The camera flies a slow 75-second circle
around the village so the frame rate gets measured over a real route.

Honest limits, up front: **textures are still a checkerboard stand-in**
(you'll see the terrain shapes in their real colours, patterned with a
checker texture), and the buildings/props layer (tie), bushes (shrub)
and characters (merc) are **not in yet** — this build is the terrain
layer only. It's a frame-rate measurement that happens to look like
Sandover, not a playable Jak.

## Install (2 minutes)

Copy the contents of the `sdcard/` folder in this package to the root
of your 3DS SD card. You end up with:

```
sdmc:/3ds/jakp0-spike2.3dsx          <- the build (Homebrew Launcher)
sdmc:/jakp0/config.txt               <- settings
sdmc:/jakp0/village1-tfrag-geo0.bin  <- Sandover terrain, near LOD (3 MB)
sdmc:/jakp0/village1-tfrag-geo2.bin  <- Sandover terrain, far LOD (0.8 MB)
```

Then: Homebrew Launcher → **jakp0-spike2** → run it.

## What you'll see

- Top screen: the Sandover terrain from a slow circular flight
  (~75 s per loop), real shapes and real colours under a checker
  texture. It may look mirrored or oddly lit — this pass measures
  speed, not looks.
- Bottom screen: live FPS / average ms / worst ms, the draw count,
  and the mode line (should say `REAL village1-tfrag-geo0.bin`).
- It **auto-exits after 90 seconds** and writes its log. Or press
  START any time to finish early — the log is written either way.

## What I need back

Just the log file: **`sdmc:/jakp0-s2-log.txt`** — drop it in chat,
no caption needed. It carries the build number, the config, and
per-30-frame FPS/AVG/MAX lines plus a FINAL summary line. That's the
number that prices the whole port: what 102 real draw calls of real
Sandover geometry cost on your hardware.

## If you feel like a second run (optional, 1 minute)

Edit `sdmc:/jakp0/config.txt` and change `repeat=1` to `repeat=3`,
run it again. That redraws the scene 3× per frame — standing in for
the full scene (terrain + buildings + bushes) once those layers are
converted. `repeat=6` is the worst-case probe. D-Pad Up/Down also
changes repeat live while it runs. And swapping `data=` to
`village1-tfrag-geo2.bin` shows the far-LOD version (lighter:
21,894 verts / 13,922 tris).

## If it misbehaves

- Bottom screen says `synthetic` → the data file wasn't found;
  check the `jakp0` folder is at the SD root (not nested).
- Black screen / crash → tell me roughly when (at launch? mid-flight?)
  and still send the log if one exists — it flushes as it goes.
