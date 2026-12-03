# Test Card — JakP0 Build 4: Sandover Village, Terrain + Buildings (tfrag + tie)

**Your turn to test** (whenever suits — no rush, it keeps).
Time needed: ~2 minutes. One file copy, one launch, watch it fly.

## What this is

Build 2 flew over Sandover's **terrain only**. Build 4 adds the
**buildings/props layer (tie)**: the converter now deinstances all
3,774 placed instances of the village's structures into world-baked
geometry (upstream's own method), so this build renders the real
village — terrain + buildings — with real per-vertex midday colours
and each draw's real render state (blending / depth / alpha test).

The numbers in the bundle: **504,276 vertices, 407,276 triangles,
243 draw calls** per frame at `repeat=1` (was 102 draws / 64,404 tris
in Build 2). This is the first build whose load resembles a real
Sandover frame — the census says a typical culled view is ~114k tris,
and this build draws *everything* with no culling, so treat its frame
rate as a floor, not a prediction.

## Honest limits, up front — read this part

- **Textures are STILL the checkerboard stand-in.** Real textures are
  a separate lane's job (their converter + bundle format are in
  flight); this build's renderer has the wiring point ready — every
  draw already carries its real texture id — but until that bundle
  lands, everything wears the checker pattern over its real colours.
  You'll see the village's shapes and colours, patterned.
- **Not in yet:** bushes (shrub), characters/objects (merc), the
  swaying-vegetation wind draws, and the sky shell (a far-away tie
  tree the converter deliberately leaves out of the flight volume).
- **The periodic hitch from Build 2 is FIXED in this build** (separate
  diagnosis lane): the old log code flushed to SD mid-run, and every
  flush that crossed a 512-byte sector boundary cost exactly one
  dropped frame. The log now buffers in RAM and writes at exit. Side
  effect: **if the build hard-crashes, the log file will be empty** —
  the bottom screen still shows live stats, so a photo of the bottom
  screen is the backup evidence.
- Draw order/blending is first-pass: transparent tie pieces (water,
  alpha-tested foliage) use their real blend/alpha-test settings but
  there is no bucket sorting yet, so some see-through pieces may look
  slightly off. This build measures speed and shape, not beauty.

## Install (2 minutes)

Copy the contents of the `sdcard-b4/` folder to the root of your 3DS
SD card. You end up with:

```
sdmc:/3ds/JakP0-Build4.3dsx            <- the build (Homebrew Launcher)
sdmc:/jakp0/config.txt                  <- settings
sdmc:/jakp0/village1-full-geo0.bin      <- Sandover tfrag+tie, near LOD (18 MB)
```

Then: Homebrew Launcher → **JakP0-Build4** → run it.

## What you'll see

- Top screen: Sandover from the same slow circular flight (~75 s per
  loop) — now with buildings standing on the terrain.
- Bottom screen: live FPS / average ms / worst ms, draw count
  (should say `REAL village1-full-geo0.bin`, 243 draws × repeat 1).
- It **auto-exits after 90 seconds** and writes its log. Or press
  START any time to finish early — the log is written either way.

## What I need back

Just the log file: **`sdmc:/jakp0-s2-log.txt`** — drop it in chat,
no caption needed. Line 1 is the build number; the STAT lines carry
per-30-frame FPS/AVG/MAX. Two things it answers: what the full static
scene costs unculled, and whether the 33.4 ms hitch is gone (MAX
should stay in the teens at repeat=1 — if a ~33 ms MAX still shows
up, that's news too).

## If you feel like a second run (optional, 1 minute)

Edit `sdmc:/jakp0/config.txt`: `repeat=2` doubles the submission load.
D-Pad Up/Down also changes repeat live while it runs.

## If it misbehaves

- Bottom screen says `synthetic` → the data file wasn't found; check
  the `jakp0` folder is at the SD root (not nested).
- Black screen / crash → tell me roughly when, and send a photo of
  the bottom screen if you can (the SD log may be empty after a
  crash — see the hitch note above).
