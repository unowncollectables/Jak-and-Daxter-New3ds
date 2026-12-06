# JAK AND DAXTER — Build 29 test

**Your turn.** One install, one launch — and for the
first time, the main event is not a flight. Build 29 is
Build 28 whole (VIS + coalescing + the stats writer
thread, none of it hardware-tested yet — Nate skipped
B28 by design, so its reads ride this log) **plus walk
mode**: you spawn in Sandover on foot and play the level
with the pad. The flyover benches are untouched and
still there; walk numbers are labelled `runmode=walk`
in every STAT/FINAL line so they never mix with bench
numbers (`runmode=fly`).

## The package

Extract `jakp0-build29-sdcard.zip` to the SD root (CIA
at the root, .3dsx under `3ds/`, the whole `jak3ds/`
tree — only the CIA, the .3dsx and `config.txt`'s
header differ from Build 28's package; every data
bundle is byte-identical). Install `JakP0-Build29.cia`
with FBI — same title (0x4A4D0 / CTR-P-JAK1), version
29.0.0, it overwrites. Launch **JakP0**. No config
edits.

## 1. WALK — Sandover on foot (the main event)

In the selector, pick **Sandover Village — WALK** (it
sits next to the village1 flight). You spawn on the
south path with the fields ahead and the village
behind you; Daxter rides your shoulder; the cast is
placed and playing around you.

Controls — the PS2 layout: **circle pad** moves
(gentle tilt walks, full tilt runs), **C-stick** orbits
the camera, **L/R** yaw the camera as a fallback,
**A** jumps, **START** returns to the selector. A walk
is not on the bench clock — it ends when you say so.

The run, in order:

1. **Run the fields loop.** From the spawn, run north
   into the fields — past the farmer, around the
   yakows, and back to the spawn. The ground gate
   walked this exact loop against the shipped bundle
   with zero blocked steps; on hardware it should just
   feel like running around the village fields.
2. **C-stick orbit.** Push the nub and swing the
   camera. The log's `WALK CSTICK first=` line is the
   proof the nub is being read on your unit (it logs
   the first real deflection, with the boot line
   `WALK CSTICK irrstInit=... n3ds=1` above it). If the
   nub does nothing, that pair of lines is the whole
   report.
3. **A jump.** A anywhere on flat ground — a simple
   gravity arc (~0.8 s), land, keep running.
4. **Wade into the sea.** Run down to the shore and
   keep going. The water gets deep, Jak dunks, and the
   game respawns you at the spawn point (the log's
   `WALK RESPAWN reason=deep-water` line is the
   receipt). You cannot fall through the world — the
   grounded rule never leaves support.
5. **Eyes, two things:**
   - **Foot-slide.** When Jak runs, do his feet roughly
     match the ground speed, or does he ice-skate? The
     run cycle is phase-locked to distance with an
     estimated stride length — if it slides, say which
     way (feet too fast / too slow); it's a one-constant
     tune (`WALK_RUN_CYCLE_DIST`), and your eyes are the
     only instrument that can set it.
   - **Steering sign.** Push the stick/camera and check
     nothing is mirrored: stick left should turn/move
     him left, nub left should swing the camera left.
     Left/right sign conventions have bitten this
     engine before; if steering *is* mirrored, that's
     the known one-line flip (`WALK_RIGHT_SIGN`), not a
     mystery — report it plainly and it's fixed next
     build.

**Named v1 limits (known, not bugs to discover):**

- **The west stream channel doesn't cross.** The
  stream west of the village is carved deeper in the
  render mesh than in the retail collision, and its
  banks exceed the step rule — the explorer-house and
  hill legs west are effectively fenced off in v1
  (you can jump in, and may have to walk the channel
  to a shallow exit). The fields, the village core and
  the shore are the v1 playground.
- **Houses are walls, not doors.** The village houses'
  meshes aren't in the geometry bundle (they're entity
  data), so their footprints behave as solid blocks —
  you can't enter them, and the ground under them
  doesn't exist. Walking into one just stops you, like
  a wall.
- No wall collision generally, no swimming, no ledge
  drops while grounded (drops are entered from a jump
  only). Roofs and bush tops within step range can
  read as ground. None of it can lose you: worst case
  is a respawn at the spawn point.

The log reads for the walk: `WALK POS` lines at 1 Hz
(your movement trace), and a `WALK FINAL` at exit
(distance, jumps, respawns by reason, blocked steps).

## 2. Lavatube — flyover in passing (the B28 arithmetic)

Back in the selector, fly **Lavatube** at defaults
(the full 90 s bench). B28 was never hardware-tested,
so this flight carries its verdict too. Judged against
B27's hardware FINALs:

| read (FINAL line) | B26 cell-only | B27 vis=1 | must read |
|---|---|---|---|
| total_AVG | 32.19 ms | 39.86 ms | **below 32.19** |
| drawn_tris_avg | 281,504 | 168,784 | **≈169k (unchanged set)** |
| drawn_draws_avg | 536 | 2,622 | **the hundreds** |

Plus: the **COALESCE** lines (vruns_in → submissions,
`merge=` — the FINAL's submissions ÷ frames should
agree with drawn_draws_avg), **GEOMISS** non-regression
(B27: 10.05% of frames, final window 0/0), any **SPIKE**
lines' `ph_stats_prev` (should now read ~0 — the stats
fix's report card), and the boot's **LOGWRITER on
core=2** receipt.

**The probe photo (still owed):** the 16 TEXPROBE
panels ride lavatube's opening ~10 seconds — **one
photo of the top screen while they're up.** This photo
is the colour investigation's separator (black = not
sampling, rainbow = sampled noise, judged panel by
panel against known-good colours).

## Exit

START back to the selector between the walk and the
flight; HOME or the selector's exit at the end (the
parked-exit path is still untested by design; no
special trip).

## Send back

The log: `sdmc:/jak3ds/jakp0-s2-log.txt` (it overwrites
each launch, so send it after this visit). Plus the
one probe photo, and your two walk sentences
(foot-slide, steering). That's the whole card.
