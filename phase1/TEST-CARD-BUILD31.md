# JAK AND DAXTER — Build 31 test

**Your turn.** One install, one launch. Build 31 is
Build 30 whole (walk mode + swept landing, VIS,
coalescing, core-2 loader/writer, lavatube texture
streaming, SELFLOG — all hardware-proven) plus your
trio, in your order: **proper colours, more
textures, more culling.**

1. **Proper colours — the discriminator build.**
   B30 proved the converter bytes and the upload are
   clean on-device; the garble is made between the
   uploaded texture and the screen (sampling/TEV),
   and it gets worse the further away a surface is —
   the mip chain is the prime suspect. B31 carries
   the A/B that convicts it: `texmip=` clamps every
   texture to its base level, and **Y toggles it
   live, in-session, in walk and flight** — no
   relaunch, no file edits. The TEXPROBE got teeth
   to match: the panels now carry real 3-level mip
   chains (B30's were single-level — the clamp would
   have been a no-op on them), the probe visit runs
   in **any level, walk included**, and it presents
   each panel at three scales (1:1, 0.5x, 0.25x)
   under **both arms in one visit**, logging
   `TEXPROBE-FB` numbers for every arm/scale. One
   visit answers the colour question with certainty.
2. **More textures — Sandover streams now.** The
   B30 walk test preloaded all 1,013 village
   textures and all 17 geometry chunks before you
   existed ("almost fell asleep" — fair). B31
   spawns you on **entry demand only**: the chunks
   within 90 m of spawn, the textures those chunks
   plus the cast actually draw. Everything else
   streams in behind you on the lavatube discipline
   (sliced installs, never a stall, misses counted
   not hidden). And the load now has a number:
   `LOADTIME` logs the wall-clock entry total with
   the geometry/textures/cast split, on every level.
   A/B arm retained: `vstream=0` in config.txt is
   B30's full preload, bit-for-bit.
3. **More culling — per-tree LOD.** VIS+coalescing
   are spent; what was left is visible geometry at
   full density. B31 swaps each converter tree
   between geo0/geo1/geo2 by distance (bands 55 m /
   130 m, 12 m hysteresis, no pop-fighting), on
   village1 and citadel. Host-modelled bound for
   village1: drawn tris ~201k → ~88k on the tour.
   A/B arm: `lod=0` is B30 behaviour.

## The package

Extract `jakp0-build31-sdcard.zip` to the SD root.
Install `JakP0-Build31.cia` with FBI — same title
(0x4A4D0 / CTR-P-JAK1), version **31.0.0**, it
overwrites. Launch **JakP0**. No config edits.

What changed on the card vs B30: the CIA, the .3dsx,
`config.txt`, `probe.j3dt` (the mip-chain probe,
above), and six new files — `village1-lod1.bin`,
`village1-lod2.bin`, `village1-trees.bin`,
`citadel-lod1.bin`, `citadel-lod2.bin`,
`citadel-trees.bin`. Every other data bundle is
byte-identical to B30's.

## 1. WALK — Sandover on foot (first)

Pick **Sandover Village — WALK** in the selector.

1. **The spawn.** Feel it first: you should be
   standing in the south fields almost immediately
   instead of after the B30 wait. The log's
   `LOADTIME level=village1 total_s=` line is the
   number; `VSTREAM level=village1 ... entry=` says
   how little installed up front. If the spawn view
   itself looks wrong (missing ground under you,
   holes), that's a defect — say so; the entry set
   is sized to cover it.
2. **The colour A/B — the one run that answers it.**
   Stand somewhere with the garbled ground in view
   (the same Sandover ground from the B30 video).
   **Press Y.** The log writes `TEXMIP arm=lvl0`;
   every texture in the world clamps to its base
   level, live. Look at the ground: if the rainbow
   confetti **clears**, the mip chain is convicted
   and the fix follows there. If it **stays**, the
   fault is base-level/TEV and the probe's numbers
   (next step) point the layer. **Press Y again**
   to go back (`TEXMIP arm=ship`). Your eyes on this
   toggle are half the verdict; the probe is the
   other half.
3. **The probe visit.** A few seconds into the
   walk the TEXPROBE panels take over the top
   screen on their own: first the shipped arm
   (~4 s), then the level-0 arm (~4 s), each at
   three scales (big grid on top, half-size and
   quarter-size grids below). It dismisses itself;
   **B** cuts it short. No photo needed — the
   `TEXPROBE-FB arm=... scale=...` lines are read
   against `phase1/texprobe-b31-reference.md`. If
   you DO look: the solids should be clean red /
   green / blue / magenta in every grid, and the
   checker panel should read black-centre/white-
   edges in the small grids under the first arm,
   flat mid-grey under the second.
4. **Walk north to the hut cluster.** ~265 m.
   Geometry and textures stream in as you approach
   (`VSINSTALL` lines, `WALK GRIDREBUILD` as new
   ground becomes walkable). Watch for: pop-in
   distance feeling too close, checker-textured
   surfaces that never resolve (the log counts them
   as TEXMISS — a few early frames are the design,
   permanent checkers are a defect), and any stall
   or hitch as installs land. The cast should be
   standing at the hut when you arrive.
5. Passing checks, as always — never a retest:
   foliage alpha on the trees, steering feel
   (mirrored or not), foot-slide. Say what you see
   if anything looks off; silence reads as fine.
6. START exits. `EXIT clean` is the receipt.

Reads the verdict takes from this leg:
`LOADTIME` (vs your B30 wait), `VSTREAM` residency
+ geomiss/texmiss counts, FINAL `drawn_tris_avg` +
`total_AVG` vs B30's walk (134,243 tris / 28.99 ms
session average), the `LOD` line (tree histogram +
swap count), `TEXMIP` toggles, `TEXPROBE-FB` all
arms/scales, `TEXPROBE-SELF` vs the B31 reference
(expect column — the upload stays exonerated or
doesn't).

## 2. FLIGHT — Lavatube (the owed reads)

Pick **Lavatube — FLY** in the selector.

B30 never flew it, so this leg carries three
builds of owed reads:

1. **TEXSTREAM coverage.** Entry preload is the
   entry demand + cast only; the rest streams.
   `TEXMISS` should spike early and settle to ~0 in
   steady state — that settle IS the completeness
   test. Permanent checkers mid-flight = defect.
2. **The coalescing flight table** (owed since
   B28): FINAL `total_AVG` vs B27's 39.86 ms,
   draws/frame vs B27's 2,622 — expect hundreds.
   GEOMISS non-regression vs B27's 10.05% of frames.
3. **The probe visit flies here too** — same
   dual-arm presentation in the opening seconds
   (A dismisses in flight). Its `TEXPROBE-FB` lines
   are the third leg of the colour evidence.
4. Y toggles texmip here as well, if the walk leg
   left any doubt.

## 3. FLIGHT — Citadel (in passing)

Pick **Citadel — FLY** if you have a minute. LOD
is on here too (its far pairing is the strongest
case on paper, −76% tris): the `LOD` line's swap
count and FINAL `drawn_tris_avg` vs B30's citadel
flight are the reads. CAST 14/14 should hold.

## What would change my mind

- Spawn view has holes or missing ground → the
  entry-demand set is wrong, not the streaming
  idea; the VSINSTALL/VSMISS lines say which chunk
  was late.
- Y-toggle changes nothing anywhere AND the probe
  FB garbles identically in both arms → base-level
  ETC1 interpretation/TEV is the layer; next build
  goes there (the probe's ETC1-vs-ETC1A4 split and
  the greyramp say which half).
- LOD swaps visibly pop → hysteresis/band tuning,
  numbers first (the swap log timestamps them).
