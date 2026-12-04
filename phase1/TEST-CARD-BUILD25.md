# JAK AND DAXTER — Build 25 test card

**Your turn.** One install, one launch. Two headline items this
time: Lavatube must simply *survive* (Build 24 died there), and
there's a new test-card screen at boot that needs one photo.

Package: `builds/jakp0-build25-sdcard.zip` — extract to the SD root
(it carries `JakP0-Build25.cia` + the whole `jak3ds/` tree + the
fallback `3ds/JakP0-Build25.3dsx`). Install the CIA with FBI as
usual (same title as Builds 23/24 — it overwrites; version reads
25.0.0). One new file rides the tree: `jak3ds/probe.j3dt` (the
test-card textures — harmless, ~26 KB).

## What Build 25 is

The fix-forward build from Build 24's crash. B24's run lasted
under 30 frames of lavatube flight and died in a libctru panic:
the GPU command buffer filled up mid-frame (the enlarged
resident set produces more commands per frame than the stock
buffer holds — the same panic class that killed Sam Build 17).
Three fixes, nothing else changed — B24's prefetch v2, skinning
r3 and budget re-statements all fly again as-is (prefetch was
never verdicted, not failed):

1. **Command buffer**: raised from the stock 65,536 words to
   1,048,576 words (4 MB), plus a per-frame high-water gauge in
   every STAT line (`cmdbuf_hw`) and Sam's mid-frame split as a
   guard (`cmdbuf_splits` counts it if it ever fires). Surviving
   past frame ~30 of lavatube flight is the crash verdict; the
   gauge numbers prove the margin instead of assuming it.
2. **Loader thread affinity**: B24's core-1 loader placement
   silently never happened — the title's affinity mask confined
   the process to core 0, so the thread creation was refused and
   B24 flew with the old placement. The mask is widened
   (cores 0+1); the WINDOW line's `thread_core=` should now
   read 1. That's prefetch v2 running as designed for the
   first time.
3. **TEXPROBE** (the texture-colour investigation): your
   standing report — textures "rainbowy or dark or not right"
   across two builds — gets its discriminator. See below.

## The run (one launch)

1. **TEXPROBE — first thing, one photo.** On launch, before the
   level selector, a test-card screen appears: 16 coloured
   panels (solids, a hue ramp, a grey ramp, a checkerboard,
   colour bars fading out) in two formats side by side, on a
   magenta background. The bottom screen names every panel.
   **Take one photo of the top screen**, then press A to go on
   to the selector. (It also continues on its own after ~3
   minutes if you walk away.) The photo gets compared against
   the converter's own software decode of the same data —
   that comparison says whether the colour error lives in the
   texture encoding, the hardware's decoding, or the upload
   path.
2. **Lavatube — full flight** (the headline):
   - **Pass = it flies.** B24 died inside the first second;
     any full 90 s ride closes the crash. 
   - **Eyes:** the same hole-watch as B24's card (stretches of
     scenery popping in late or missing, mostly in the fast
     legs) — and the texture colours: still rainbowy/dark, or
     changed at all?
   - The log carries GEOMISS under the strict counters for the
     first time, SPIKE lines if any frame exceeds 100 ms, and
     the new cmdbuf gauge.
3. **Sandover (village1)** — in passing: skin timers land in
   the log; foliage eyes still open (one sentence if the
   shrubbery looks right or wrong); cast poses unchanged.
4. **Citadel / Village2** — in passing: CAST 14/14 and 9/9
   regression checks, both fly.

**Parked-exit check (optional, folds into any stop):** the
class-44 parked branch is still untested — a HOME-press exit
instead of START covers it; don't make a special trip.

Then drop the log (`sdmc:/jak3ds/jakp0-s2-log.txt`) in chat as
usual. Verdicts I'm reading from it: lavatube survival +
`geomiss_tiles/geomiss_frames` (FINAL line), `cmdbuf_hw` /
`cmdbuf_splits`, the WINDOW line's `thread_core=`, any SPIKE
lines, the TEXPROBE photo against the reference decode,
village1 `sub_bucket`/`sub_walk`, CAST counts, and your colour
eyes on lavatube itself.
