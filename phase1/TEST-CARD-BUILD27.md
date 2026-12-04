# JAK AND DAXTER — Build 27 test

**Your turn.** VIS is in: the visgroup tables from the retail
data (the ones the converter used to throw away) now gate
geometry alongside the spatial cells. This card is an A/B:
every level flown twice, once with the group gate ON (the new
default) and once with it OFF (the cell-only path you already
know), so one visit convicts or clears the whole lane —
including its named risk, submission count (the gate submits
thousands of small runs per frame instead of ~200 whole draws;
if that eats the win, `total_AVG` says so in the same flight).

Nothing proven is touched: Build 25's command-buffer raise and
prefetch v2, Build 26's affinity probe/placement, probe-in-
level and spike phase tags all fly unchanged.

## The package

Extract `jakp0-build27-sdcard.zip` to the SD root (CIA at the
root, .3dsx under `3ds/`, the whole `jak3ds/` tree). The four
geometry bundles are NEW (same filenames): each carries a
small appended visibility trailer (+0.4–1.1%); everything else
is byte-identical to Build 26's package. Install
`JakP0-Build27.cia` with FBI — same title (0x4A4D0 /
CTR-P-JAK1), version 27.0.0, it overwrites. Launch **JakP0**.

**Citadel note:** its bundle changed for a second reason. The
VIS lane proved the citadel bundle shipped since before
Build 16 has a draw whose indices wrap at 65,536 verts (the
exact defect Build 16 fixed for the villages; citadel was
never re-issued). Build 27 ships the fixed split conversion —
same 666,996 triangles. If citadel looks *different* from
Build 25 in one region, that is the wrap being fixed, not a
VIS regression.

## Launch 1 — vis=1 (shipped defaults, no config edits)

The shipped config carries neither knob, so the level defaults
rule: vis=1 + cull=1 everywhere. Fly each level ~30 seconds
(START returns to the selector between levels):

1. **Village1** — first time this tour can cull at all (its
   camera never armed the cull frustum before B27).
2. **Village2**
3. **Citadel** — the submission-risk level (~6,250 small
   submissions/frame predicted): `total_AVG` vs its own vis=0
   flight below is the whole verdict.
4. **Lavatube** — GEOMISS must not regress (Build 25's strict
   counters read 11.6% of frames; the window lines are the
   read, same as before).

Then exit (HOME or selector exit) and **send the log**
(`sdmc:/jak3ds/jakp0-s2-log.txt`) — it is overwritten per
launch, so it has to leave the card before Launch 2.

Per level the log reads: the **VIS line** (spheres / segments
/ vruns / RAM — lavatube is the worst at ~0.72 MB), the **CULL
partition** line (now with `partition_ms=`, the load cost of
the partition+vrun build), and each flight's **FINAL** line
with `vis=1`, `total_AVG`, `drawn_tris_avg`, `drawn_draws_avg`.

## Launch 2 — vis=0 (one config line)

Add ONE line to `sdmc:/jak3ds/config.txt`:

```
vis=0
```

(This is the harness's bench A/B knob, same as `cull=` has
always been — level choice still happens in the selector,
never by file swapping.) Relaunch and fly the same four
levels ~30 s each, same order. These FINAL lines read
`vis=0`: the cell-only arm, Build 25's submission pattern
(~150–290 draws/frame) with the group gate off.

Send the log again after this launch.

## What the pairs are judged against (host prototype)

| level | drawn_tris_avg, vis=1 | vis=0 arm | submissions/frame (vis=1) |
|---|---|---|---|
| village1 | ≈ 231k (45% of soup) | ≈ 304k | ≈ 2,147 |
| village2 | ≈ 350k (59%) | ≈ 441k | ≈ 2,260 |
| citadel | ≈ 508k (76%) | ≈ 551k | ≈ 6,252 |
| lavatube | ≈ 237k (22%) | B25 window flight | ≈ 3,804 |

`drawn_draws_avg` is the submission count made visible; the
pair (drawn_draws + total_AVG) is the conviction: drawn tris
down AND total_AVG down = the lane pays. Drawn down but
total_AVG flat/up on a level = submissions ate it there, and
the named fallback (frame-time coalescing of adjacent runs)
is the next build's work on that evidence.

## In passing (no extra trips)

- **Eyes:** any NEW holes/popping that weren't in B25/B26 —
  the spheres are conservative (a group is culled only when
  its whole bounding sphere is off-frustum), so visible
  pop-in of whole groups would be a defect, not a tuning
  note. Lavatube holes should stay at the GEOMISS rate, no
  worse.
- Citadel CAST 14/14 and Village2 CAST 9/9 ride along as
  before; the foliage sentence is still open whenever a
  village flight gives you the chance.

## Send back

Two logs (one per launch), nothing else required. Photos only
if something looks wrong.
