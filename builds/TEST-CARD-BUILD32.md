# JAK AND DAXTER — Build 32 test

**Your turn.** One install, one launch. Build 32 is
Build 31 whole (the trio machinery: vstream, LOD,
texmip, SELFLOG) with the taxes removed. B31's own
log convicted the headline: of your ~2-hour session,
~39.4 minutes were load screens, and almost all of
that was a **1.000-second-per-line log tax** — every
texture install logged one line, and every load line
waited a full second on a counter that could never
be reached. The loads were never the data. B32 is
the fix build, and its headline is a stopwatch.

## The headline: LOADTIME vs the budgets

Every level logs `LOADTIME` with the
geometry/textures/cast split. The budgets, from the
B31 verdict's own recovery arithmetic:

- **Sandover (village1) entry ≤ 20 s** (B31: 617 s)
- **Lavatube entry ≤ 30 s** (B31: 284 s)
- **Citadel entry ≤ 45 s** (B31: 1,464 s — the
  "in passing" leg that charged 24 minutes)

And the regression counter: the log's `LOGWRITER
stop` line must read **sync_timeouts=0** (B31: 2534).

## What else changed

1. **The walk got its frame back.** B31 rebuilt the
   whole ground grid (~458k tris) on every install —
   49 rebuilds, 65 s of the walk, ~+6 ms/frame, which
   spent LOD's win. The grid is incremental now
   (installs link their chunk in, frees unlink it;
   host-proven set-equal to the old build). Watch:
   walk `total_AVG` should be back at or under
   B30's 28.99 ms with LOD's drawn-tris cut kept
   (B31 drew 117,207).
2. **Citadel swaps slice + dwell.** B31's citadel
   LOD swaps installed synchronously (2,867 ms of
   stalls in a 90 s flight); B32 slices them like
   village's installs, and every tree now holds its
   geo for at least 10 s (plus a 256-tri floor — the
   tiny fluttering trees never swap at all).
3. **The world arrives in front of you.** Installs
   are ordered by where you're LOOKING (view-biased
   centroid distance), and the wanted radius went
   90 → 110 m — the one chunk that never arrived in
   B31 (the hole in the background) sat at 97 m and
   costs 3.5 KB to include. Target: chunks 17/17.
4. **The probe runs itself now.** The TEXPROBE
   visit is frame-counted (B31's died at 2 frames in
   slow flight), the framebuffer capture accepts the
   walk screen's geometry, and the visit flips the
   WORLD texmip arm itself: ship-arm sample, then
   lvl0 sample, then your arm restored. **You don't
   have to press anything.** Y still toggles the arm
   by hand if you want a longer look either way.
5. **Brightness: checked, and it's the stand-in.**
   Host-side, the vertex colours are byte-clean on
   every path (preload, streamed, LOD geos — zero
   unbaked/white verts in 1.48 M). What's missing is
   real lighting: the world is texture × a baked
   midday colour, a Build 2 stand-in. The real
   lighting step is scoped as the next item — judge
   B32's brightness as "the noon stand-in", not as a
   regression or a fix.

## The package

Extract `jakp0-build32-sdcard.zip` to the SD root.
Install `JakP0-Build32.cia` with FBI — same title
(0x4A4D0 / CTR-P-JAK1), version **32.0.0**, it
overwrites. Launch **JakP0**. No config edits.

What changed on the card vs B31: only the CIA, the
.3dsx, and `config.txt`. Every data bundle is
byte-identical to B31's.

## The run

1. **Sandover Village — WALK** (the headline leg).
   Time the entry load against the 20 s budget (the
   log's LOADTIME is the receipt; your stopwatch is
   the verdict). Then walk a few minutes: through
   the village, out toward the far side, look around
   as you go. Reads: does the world complete AHEAD
   of you (17/17 is the target — no sky holes in the
   background), does it feel smooth (no ~1.3 s
   rebuild hitches), and the probe visit fires on
   its own early in the walk — panels over the
   scene, two arms, let it finish (it restores
   everything itself; B dismisses early). Eyes in
   passing: brightness (the noon stand-in, above),
   LOD swap pop if you catch one.
2. **Lavatube — FLY.** Entry against the 30 s
   budget, then a normal flight. Reads: TEXSTREAM
   steady state (texmiss ≈ 0), the coalescing table
   vs B27's 39.86 ms on a flight that survives its
   opening, GEOMISS non-regression. The probe visit
   arms here too — in B31 this is where it died at
   2 frames; it should now complete on frame count.
3. **Citadel — FLY.** Entry against the 45 s
   budget (this is the leg B31 charged 24 minutes
   for — it should now be the shortest wait of the
   three relative to its size). In flight: LOD
   swaps should arrive sliced — brief holes in a
   swapped tree for a few frames instead of a
   multi-second freeze.

Send the log (`sdmc:/jak3ds/jakp0-s2-log.txt`) when
you're done, as usual.
