# JAK AND DAXTER — Build 24 test card

**Your turn.** One install, one launch, four stops in one sitting —
Lavatube is the headline, the other three are in passing.

Package: `builds/jakp0-build24-sdcard.zip` — extract to the SD root
(it carries `JakP0-Build24.cia` + the whole `jak3ds/` tree + the
fallback `3ds/JakP0-Build24.3dsx`). Install the CIA with FBI as
usual (same title as Build 23 — it overwrites; version reads
24.0.0). The old `sdmc:/jakp0/` folder is still safe to delete;
Build 24 keeps using `sdmc:/jak3ds/`. New HOME-menu icon this
build (orange JAK in a teal ring) — if it still shows the plain
devkitPro glyph after install, say so.

## What Build 24 is

The pool-era build. Build 23 proved the CIA grant gives ~82.7 MB
at level entry (the .3dsx launcher was the clamp all along), so
B24 re-prices everything that was rationed against 31.66 MB:

1. **Lavatube prefetch v2** (the headline fix): B23 hardware read
   9,434 missed tiles over 35% of frames — the streaming policy
   was tuned to emulator timing. B24: the geometry arena doubles
   to 40 MB (the whole tiled level is 39.7 MB), the loader thread
   moves off the frame thread's core, two staging slots overlap
   reads with installs, the lookahead horizon and per-frame
   install cap widen automatically while misses accrue, and the
   miss counters now count real on-screen holes (visible but not
   yet resident — B23's counters excused tiles that were reserved
   but still loading, so B24's numbers are the honest ones; if
   they come in far below B23's anyway, that's the verdict).
   Any frame over 100 ms now logs a SPIKE line naming what the
   streaming window was doing on that exact frame (B23 had one
   unexplained 826 ms frame).
2. **Budget re-statement**: the texture budget is now each
   bundle's full residency (village2 2,059,968 → 3,108,544;
   citadel 7,750,368 → 8,798,944) and the cast-reserve latch is
   retired (TEXBUDGET prints `reserve=0`). The LRU/negative-cache
   safety net is untouched.
3. **Skinning round 3**: bone-sorted run-loop skinning + affine
   walk fast paths, host-gated bit-exact. Should show up as lower
   `sub_bucket` / `sub_walk` on cast-heavy screens; poses must
   look *identical* — this is a pure speed change.

## The run (one launch, ~6–8 minutes)

1. **Lavatube — full flight** (pick it in the selector, let the
   whole 90 s ride run):
   - **Eyes:** watch for missing/holey geometry — stretches of
     tube or scenery that pop in late or never appear. B23's
     misses clustered in the fast sustained-motion legs; that's
     where to look. Note roughly where (early/mid/late ride) if
     you see any.
   - The log carries the GEOMISS count + a SPIKE line if the
     826 ms hitch (or any >100 ms frame) recurs.
2. **Sandover (village1)** — in passing:
   - **Skin timers** land in the log (`sub_bucket`/`sub_walk` vs
     the B19/20 bands) — no action needed.
   - **Foliage eyes (still open from B22/B23):** the shrubbery —
     does it look right (solid, textured) or wrong (see-through,
     sparkly, missing)? One sentence is plenty.
   - Cast poses should look exactly as before.
3. **Citadel** — in passing: confirm it still loads the full cast
   (log should read CAST 14/14 again) and flies.
4. **Village2** — in passing: CAST 9/9 regression check, flies.

**Parked-exit check (optional, folds into any stop):** the
class-44 fix's parked branch is still untested — if you happen to
press HOME mid-flight and close the game from there instead of
START-exiting, that covers it; don't make a special trip.

Then drop the log (`sdmc:/jak3ds/jakp0-s2-log.txt`) in chat as
usual. Verdicts I'm reading from it: lavatube
`geomiss_tiles/geomiss_frames` (FINAL line) vs B23's 9,434/1,063,
any SPIKE lines, `reads_win/read_avg` (the loader thread's new
pace), village1 `sub_bucket`/`sub_walk`, citadel/village2 CAST
counts, TEXBUDGET lines with `reserve=0`.
