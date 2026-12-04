# Lavatube culling — Build 18 (Lane B): design, implementation, measurements

Dec 4, 2026. The frame-cost road for the geometry-heaviest level
(34 chunks / 1,087,696 tris, drawn whole every frame by the
Build 17 harness; conversion.md §7 estimated ~13–14 fps unculled
by linear scale from village1's hardware numbers — an estimate,
not a measurement).

**Evidence classes in this doc, kept separate:** HOST = Python
simulation over the real bundle (`host_culling_bench.py`,
`host_culling_cells.py`); AZAHAR = the Build 18 harness running
in Azahar 2127.0.1 on this VM (emulated ticks, llvmpipe GL — an
A/B instrument, not a hardware proxy); HARDWARE = Nate's New 3DS,
the only verdict that counts, not yet run for Build 18.

## 1. Does the bundle carry visgroups? No.

The census carries tfrag 492 / tie 12,010 visgroups upstream
(conversion.md §7), but the J3DL v3 bundle format has no visgroup
section — the converter emits static draws only, and
`validate_lavatube.py` accounts for every byte of the file as
header + chunks. There is nothing in the shipped bundle to
"turn on": real visgroup culling means a converter + format
change (a future lane, and the biggest single lever — a tube is
the best case in the game for it). What this lane implements is
the strongest culling the bundle's own data supports.

## 2. Why plain chunk/draw frustum culling fails here (HOST)

The converter world-bakes tie/shrub instancing, so AABBs are
inflated to the whole tube: chunk spans reach 1,560 × 1,237 m
(chunk 4), and most draws span hundreds of metres. Flying the
exact Build 17 lavatube orbit (centre (2075, −3928), r = 619 m,
eyeY 10, lookY −6, period 75 s; 60° FOV, aspect 400/240, near
0.5, far 900) with a conservative AABB-vs-frustum test (a unit is
culled only when fully outside one plane):

| granularity | drawn tris (mean of 750 frames) | % of unculled |
|---|---|---|
| none | 1,087,696 | 100% |
| per-chunk AABB (34) | 1,081,216 | 99.4% |
| per-draw AABB (149) | 1,064,207 | 97.8% |

Frustum culling at the bundle's native granularity is a dead
end on this camera: the orbit looks at the level centre from
619 m with a 900 m far plane, and every inflated box intersects
the frustum. (The bench's first run also caught a real bug —
near/far inequalities that culled boxes straddling the eye;
fixed and re-run, numbers above are the corrected ones.)

## 3. What works: load-time spatial-cell partition (HOST)

Partition each draw's triangles by centroid into XZ grid cells
at load; frustum-test per cell with tight per-cell AABBs
(150-frame orbit simulation, same camera):

| cell size | cells | drawn tris mean (min..max) | % of unculled | cells drawn / frame |
|---|---|---|---|---|
| 200 m | 1,223 | 678,883 (427,876..935,778) | 62.4% | 574 |
| **100 m** | **2,351** | **588,286 (387,621..821,621)** | **54.1%** | **990** |
| 50 m | 4,821 | 527,924 (360,632..701,082) | 48.5% | 1,903 |

100 m is the shipped size: it halves the vertex load for ~990
draw submissions/frame (the harness's own synthetic probe flies
2,000 draws; submission is not free, and 50 m buys only 5.6 more
points for ~2× the draws). The trade is stated, not hidden: if
hardware shows submission-bound behaviour, 150–200 m cells are a
one-constant change in the level table.

## 4. Implementation (spike2-b18-lavatube, Build 18)

- **Level table**: lavatube row gains `cull=1, cell=100.0`;
  other rows `cull=0` (no partition built, behaviour byte-for-
  byte the Build 17 path). `applyLevel()` resolves
  `cfg_cull_active` (config `cull=0/1` overrides the table —
  the A/B knob, same status as `repeat=`).
- **Load** (`buildCellPartition`, called from `loadRealData`
  when active): per chunk, triangles are sorted by (draw, cell)
  and the index buffer is rebuilt as that permutation — each
  draw's indices stay contiguous in cell order, so the cull-OFF
  path renders identical geometry through updated
  `draws[].index_start` values. Per-cell records (`j3d_cell`:
  parent draw, index range, tight AABB) live in regular memory;
  a failed allocation leaves the chunk unpartitioned and
  unculled, never a failed load. The load log prints
  `CULL partition cell=100m chunks=34/34 cells=…`.
- **Flight** (`sceneRender`): the generic-orbit branch computes
  the camera basis in plain math (eye / forward / right / up —
  the bench's formulas verbatim) and arms `frustum_valid`;
  `cellVisible()` runs the bench's extent test (near 0.5, far
  900, 60°/aspect-derived half-angles). Culled cells are simply
  not submitted. The village1 tour branch never arms the
  frustum, so culling is inert for tour levels even if a
  partition existed.
- **Scoreboard**: every STAT/FINAL log line now carries
  `cull=on|off drawn_tris_avg=… drawn_draws_avg=…` — submitted
  work counted in both modes (the OFF flight's drawn average is
  the baseline 1,087,696 + cast). Two flights over the same
  deterministic orbit (bench_seconds-bounded) compare directly:
  FINAL `total_AVG` is the frame time, `drawn_tris_avg` proves
  the culling did what the bench said.

## 5. LOD — not implemented, and why (honest wall)

The bundle is geo0 only. Upstream LOD geometry exists
(conversion.md §1: tie geo2 = −20% tris, geo3 = −72%; tfrag
geo1/geo2 similar) but was never converted, and no honest LOD
can be synthesized from geo0 at runtime: triangle-stride
dropping punches holes in closed surfaces, and there is no
per-vertex error metric in the bundle to simplify against.
Measured potential, for the future LOD-bundle lane: applying
geo3 to the far half of the tube would stack multiplicatively
on §3's 54.1% (the far tube is most of what the cells keep).
**Not shipped, not faked.**

## 6. Measurements

### HOST (bundle simulation, §2/§3 tables above)

Unculled 1,087,696 tris → 100 m cells draw a mean of 588,286
(54.1%) over the orbit. This is submitted-work reduction only;
it makes no frame-time claim.

### AZAHAR (Build 18, this VM) — the level cannot load there

Azahar 2127.0.1 was driven headless (Xvfb + XTest via the
toolchain's `xctl`; the selector was operated, not bypassed).
Build 18 booted, scanned the card, listed lavatube, and the
loading bar advanced through geometry chunks — then
`LOAD FAILED` at chunk 20/34 (`azahar-b18-loadfail-log.txt`).
**Control run: the unmodified Build 17 .3dsx on the identical
staged card fails at exactly the same chunk.** The wall is
Azahar's homebrew linear heap: lavatube needs 48.4 MiB of
linear allocations (conversion.md §7) and the emulator's 3dsx
linear heap exhausts ~30 MiB in, around chunk 20. It is an
emulator environment limit, not a Build 18 regression — the
partition code runs after the load loop and was never reached,
and culling OFF/ON frame deltas are therefore **not obtainable
in Azahar for this level**. Hardware (178 MB profile) is where
lavatube loads and where the A/B must be measured.

### HARDWARE

Not run. What Nate's run must confirm: (1) the FINAL `total_AVG`
delta between `cull=0` and `cull=1` flights at `repeat=1` —
the bench predicts the culled flight submits ~46% fewer tris
but ~6.6× more draws, so the hardware delta is the real test of
the 100 m choice; (2) no visible holes at cell boundaries
(culling is conservative — a cell is dropped only when its
whole AABB is outside the frustum — so holes would mean a bug
in the basis math, and the cast flight is the check); (3) the
cast (§cast-integration.md) standing where the spec puts them.

## 7. Walls

- **Azahar cannot hold lavatube** (§6): the emulator's linear
  heap exhausts at chunk 20/34 for Build 17 and Build 18 alike.
  The selector WAS driven headless (Xvfb + `xctl` XTest keys:
  A selected the level, the bar ran, START exited and flushed
  the log), so the input wall Lane A reported is solved — the
  heap wall behind it is not, and no Azahar frame numbers for
  this level exist. Do not quote any.
- **Visgroups** (§1) remain the big unbuilt lever.
- The orbit camera itself is the worst case for culling (it
  orbits the centre and looks at it); an in-tube first-person
  camera would cull far harder with the same cells. The cells
  are camera-agnostic — nothing here is orbit-specific except
  the measurements.
