# JakP0 Build 15 — test card

**What this is:** the SECOND level. Rock Village (village2) flying in
the harness — full static scene (tfrag + tie + shrub, 269 draws /
590,437 tris, census-exact) with its own 737-texture bundle loaded
through the new streaming texture cache (per-level residency: the
level's bundle is opened on its own, textures load on demand under a
16 MiB budget — no merged bundle, no village1 data involved). No
characters this build: village2's cast is converted and its
placements are measured, but its animation clips aren't extracted
yet (named, not hidden).

## Install (~2 min)

1. Unzip `jakp0-build15-sdcard.zip` to the SD card root (it carries
   `3ds/JakP0-Build15.3dsx` and the `jakp0/` data folder; it does not
   touch earlier builds' files except `jakp0/config.txt`, which it
   replaces — Build 15's config selects village2).
2. Launch **JakP0-Build15**.
3. It auto-runs 90 s and exits, or press START to end early.
4. Send back `sdmc:/jakp0-s2-log.txt`.

## What you should see

A slow 75 s orbit flight around Rock Village — the second village:
stone huts, the blue hut, wooden structures, fields and vegetation,
all textured. Frame rate will be in the Sandover full-scene class
(the whole level is drawn unculled, ~590k tris); the log prices it.

## Eyes asks

- Does it read as **Rock Village** (right place, right colours,
  buildings where they should be)?
- Any checkerboard patches (a checker = a texture that failed to
  load — the log's texcache line will say which)?
- The eternal foliage question, village2 edition: shrub/leaf
  textures — smooth/feathery edges (correct) or blocky 4×4 speckle
  (byte-swapped alpha)?

## Log verdict lines (Ghost checks these)

- Banner `JakP0-Build 15`
- `build15 level cfg ... texcache=1 ...`
- `FINAL texcache hits=... loads=... resident=...` — loads should be
  ~737 (the whole village2 set, activated at boot), resident
  ~3.1 MB, purges 0 at this budget.
- FINAL frame total vs Sandover's ~28.5–39.6 ms class.
