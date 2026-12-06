# JAK AND DAXTER — Build 36 test

**Your turn.** One install, one launch. (Numbering
note: 35 on this title is PROPER-1, the GOAL-kernel
rung — separate card, separate run. This build is
stamped **36.0.0** so the two never collide in FBI.)

Build 36 is Build 34 whole — loads stay fixed, the
texture flush stays in — with the B34 verdict's two
items worked:

- **The "missing terrain" is fixed at the root.**
  B34's log proved the terrain was never missing:
  it vanished only while a tree swapped detail
  levels (GEOMISS was 0 until the first swap, then
  716 tiles over 195 frames, all of it swap-window).
  B32's rule skipped a tree's chunks until the new
  detail finished installing — a hole for the whole
  install. **Now the old detail keeps drawing until
  the new one is fully installed, then swaps in one
  step.** A tree at yesterday's detail for a few
  frames beats a hole in the ground. The log's LOD
  line gains `stale_commits=` / `stale_frames=`
  beside `swaps=` as the receipt: swaps unchanged,
  GEOMISS should stay ~0 through them. Lavatube's
  version of the same thing — terrain arriving
  behind you in flight (final window still missing
  1/1 in B34) — gets its lookahead floor raised
  4 → 6 s so tiles land earlier.
- **The probe finally finds its own framebuffer.**
  B34's calibration failed deeper than B32's: all 8
  mappings tied AND six reads at six different known
  colours returned one identical value — the memory
  being sampled doesn't contain the presented
  picture at all, in any orientation. The sampler
  was reading the wrong buffer. Each visit now runs
  **FBSIG**: a signature dump across every candidate
  store (both top framebuffers, the bottom
  framebuffer, and the render target's own colour
  buffer), each cache-invalidated first and scored
  against the calibration pattern's known
  signature. The sampler then reads the store that
  actually holds the picture, and `FBMAP proven=`
  stays honest until one does. If no store holds it,
  the log says so with the scores and the FB leg
  retires — either way this run settles where the
  presented frame lives, and the mip-vs-base-level
  question gets its first trustworthy read if the
  store is found.

## The package

Extract `jakp0-build36-sdcard.zip` to the SD root.
Install `JakP0-Build36.cia` with FBI — same title
(0x4A4D0 / CTR-P-JAK1), version **36.0.0**, it
overwrites. Launch **JakP0**. No config edits.

What changed on the card vs B34: only the CIA, the
.3dsx, and `config.txt`. Every data bundle is
byte-identical to B34's.

## The run

1. **Sandover Village — WALK** (the headline leg).
   Walk a few minutes and cross detail country:
   through the village, out toward the far side and
   back, so trees swap detail around you.
   **Eyes: holes in the ground while trees swap —
   or the trees just briefly yesterday's detail,
   then whole?** (Stale is the pass; a hole is the
   fail.) The probe visit fires on its own early in
   the walk — let it finish (pattern flash first,
   then panels, two arms; it restores everything
   itself; B dismisses early). The FBSIG/FBMAP lines
   in the log are this leg's second receipt.
2. **Lavatube — FLY.** A complete flight — entry,
   a full run of the tube, exit with START so the
   log closes with its FINAL and `LOGWRITER stop`
   lines. **Eyes: terrain popping in behind the
   flight path — less of it than B34?** Budgets:
   village entry ≤ 20 s, lavatube ≤ 30 s,
   citadel ≤ 45 s; `sync_timeouts=0` expected.
3. **Citadel — FLY.** Entry against the ≤ 45 s
   budget, and the sliced detail swaps in flight —
   under the new rule a swapped tree holds its old
   detail until the new one lands, no freeze, no
   hole.

Eyes in passing, only if they cross you: foliage
alpha (an old open question), walk steering feel,
and the colours — B34's flush was still settling
in; say if the icy blue is still receding.

Send the log (`sdmc:/jak3ds/jakp0-s2-log.txt`) when
you're done, as usual.
