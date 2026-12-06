# JAK AND DAXTER — Build 28 test

**Your turn.** One install, one launch, four levels. Build 28
takes Build 27's two convicted costs head-on and changes
nothing else:

1. **Vrun coalescing.** B27's VIS gate drew 41% fewer
   triangles on lavatube — and the frame got *slower*
   (32.19 → 39.86 ms), because the gate submits thousands of
   small runs per frame (2,622 on lavatube, ~6,650 in its
   opening windows; a predicted ~6,252 on citadel). B28 merges
   adjacent runs that share texture+state into single
   submissions at frame build. The drawn triangle set is
   *identical* to B27's vis=1 set — host-proven, run by run,
   on all four levels — only the submission granularity
   changes. Host merge ratios: village1 6.08×, village2 4.30×,
   citadel 12.48×, lavatube 6.71×.
2. **The stats-print fix.** The periodic ~50 ms spikes (and
   the two ~750 ms monsters in B27's log) were the stats
   printer's own SD write landing in the next frame. Flight
   log writes now run on a writer thread on the loader's
   core; the render thread never touches the SD card for
   logging. The SPIKE lines keep their phase tags — they are
   the proof: `ph_stats_prev` should now read ~0.

Everything proven flies unchanged: VIS defaults
(vis=1 + cull=1/cell=100), affinity (loader on core 2),
prefetch v2, the command-buffer raise, TEXPROBE-in-level,
spike phase tags. The four geometry bundles are
byte-identical to Build 27's.

## The package

Extract `jakp0-build28-sdcard.zip` to the SD root (CIA at
the root, .3dsx under `3ds/`, the whole `jak3ds/` tree —
only the CIA, the .3dsx and `config.txt`'s header differ
from Build 27's package). Install `JakP0-Build28.cia` with
FBI — same title (0x4A4D0 / CTR-P-JAK1), version 28.0.0, it
overwrites. Launch **JakP0**. No config edits: the shipped
config carries neither knob, so the level defaults rule.

## 1. Lavatube — the verdict flight (full 90 s)

This is the arithmetic flight. B27's hardware FINALs are
the baseline; B28 is judged against them and against
Build 26's cell-only frame time:

| read (FINAL line) | B26 cell-only | B27 vis=1 | B28 must read |
|---|---|---|---|
| total_AVG | 32.19 ms | 39.86 ms | **below 32.19** |
| drawn_tris_avg | 281,504 | 168,784 | **≈169k (unchanged set)** |
| drawn_draws_avg | 536 | 2,622 | **the hundreds** |
| cmdbuf peak | 66,102 | 361,904 | back toward B26's |

Plus, in the same log:

- The **COALESCE** lines (STAT + FINAL): `vruns_in` is what
  B27 would have submitted one-by-one; `submissions` is
  what B28 issued; `merge=` is the ratio. The FINAL's
  submissions ÷ frames should agree with drawn_draws_avg.
- **GEOMISS** non-regression: B27 read 10.05% of frames;
  the final window should read 0/0 as before.
- **SPIKE** lines, if any frame still tops 100 ms: the
  stats tag is the fix's report card (see above).
- Boot carries a **LOGWRITER on core=2** line — the writer
  thread's placement receipt.

**The probe photo (still owed):** the 16 TEXPROBE panels
ride lavatube's opening ~10 seconds, same as B26/B27 —
**one photo of the top screen while they're up.** Three
runs have executed the instrument without the reading;
this photo is the colour investigation's separator
(black = not sampling, rainbow = sampled noise, judged
panel by panel against known-good colours).

## 2. Village1 / Village2 / Citadel — first VIS flights

B27's run never visited these three, so their VIS pairs
don't exist. One flight each at defaults (~30 s is fine;
START returns to the selector between levels). Host
predictions for the vis=1 arm (prototype cameras — the
villages' and citadel's harness orbits differ in detail,
so judge the *shape*: tris in the predicted band, draws
in the hundreds, not thousands):

| level | drawn_tris_avg | submissions/frame (host) |
|---|---|---|
| village1 (tour) | ≈ 231k | 2,147 → ≈ 353 |
| village2 | ≈ 350k | 2,260 → ≈ 526 |
| citadel | ≈ 508k | 6,252 → ≈ 501 |

Each level's FINAL + COALESCE lines are the read.
**Citadel is the design case**: coalescing was built
against its ~6,252 predicted submissions, not lavatube's.

In passing, as always: **CAST counts** (Citadel 14/14,
Village2 9/9 should hold; Village1's cast gives the
skinning timers their long-owed second data set), and
the **foliage sentence** — do village1's trees/bushes
read as foliage or as flat colour?

## Exit

However you like — START back to the selector between
levels, HOME or the selector's exit at the end (the
parked-exit path is still untested by design; no special
trip).

## Send back

The log: `sdmc:/jak3ds/jakp0-s2-log.txt` (it overwrites
each launch, so send it after this visit). Plus the one
probe photo. That's the whole card.
