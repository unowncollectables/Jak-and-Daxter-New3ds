# Build 27 worklog — VIS integration (visgroup frustum culling)

Base: the Build 26 tree, copied whole to `phase1/spike2-b27/`.
Spec: `phase1/vis-integration-spec.md` (the VIS lane's
deliverable; followed including its named risks and controls).
Frozen identity carries (0x0004000004A4D000 / CTR-P-JAK1,
version 27.0.0, data root `sdmc:/jak3ds/`). B26's proven set is
untouched: the command-buffer raise, prefetch v2, the affinity
probe + loader placement, TEXPROBE-in-level, spike phase tags.
B26's hardware run was still in flight when B27 branched — VIS
integration is structural and depends on none of its verdicts.

## What shipped

The retail FR3 visgroup tables, extracted by the VIS lane into
J3DV trailers on the four geometry bundles (v3 bodies
byte-identical to B25's; citadel on the split conversion, see
below), are now consumed by the harness:

- **Loader, plain path** (`loadRealData`): after the chunk
  loop, `visParseTrailer` reads the trailer at the file's
  current position. Magic/version/count asserts; ANY mismatch
  logs `VIS absent/bad, continuing unculled-by-group` and the
  load proceeds with zero segments — never a failed load.
  Per chunk: segments adopted, per-draw segment index built
  (`visIndexChunkSegs`), and the partition loop now builds a
  transient per-chunk `tri_sphere[]` (file order, from the
  segments) and passes it into `buildCellPartition`, which
  emits the chunk's vruns in the same pass (the sort's `src[]`
  permutation is the only place submission order can still be
  mapped back to file-order groups). `tri_sphere` is freed per
  chunk right after its partition — transient by design.
- **Loader, window path** (`geoWindowLoad`): the trailer is
  read at window OPEN, after the tile scan (its file offset is
  known once the v3 body is scanned; one extra sequential pass
  over the trailer region only). Per-tile segment lists live
  in `win_tile.segs` — regular RAM alongside the tile table,
  NOT the arena. At install (`winFinishInstall`) the chunk
  aliases the tile's array, the per-draw index is built, and
  the in-place partition + vrun build rides the existing
  cell-build timing account (`win_frame_cell_ms`). Eviction
  frees the install-time tables (vruns/cell_vis/segment index)
  and drops the alias; the tile keeps its segments for
  reinstall. GEOMISS semantics unchanged: a non-resident tile
  is skipped before any VIS work.
- **Vrun build** (`visBuildVruns`): one pass over the
  partitioned tri sequence emitting maximal runs constant in
  (cell, group); 16 B records `{cell, sphere, index_start,
  index_count}` — draw looked up via `cells[cell].draw`, per
  spec §2. Also allocates the chunk's hoisted-verdict array
  (`cell_vis`).
- **Render loop** (`sceneRender`): when VIS is live (knob on +
  trailer present + frustum armed), every sphere is tested
  once and every cell is tested once (cellVisible verbatim,
  verdicts banked) BEFORE the repeat loop; the submission
  loops only read verdicts. Three gated branches, in order:
  (1) composition — vrun loop with the draw-state hoist:
  `bindDrawTexture` per run (it caches by tex_id),
  `applyDrawState` only when the run's draw changes (vruns
  are draw-major, so most runs are state-free) — the spec's
  named control for the 2,147–6,252 submissions/frame;
  (2) VIS-only (cull=0) — per-segment submission in file
  order (no partition exists in that arm, so segment ranges
  address the draws directly); shrub draws submit whole;
  (3) the legacy cell loop and whole-draw loop, byte-for-byte
  the B25 code paths, for vis=0 / no-trailer / partition-failed
  chunks. Frame-time coalescing of adjacent runs is NOT built
  — it stays the spec's named fallback, convicted or cleared
  by the card's (drawn_draws_avg, total_AVG) pairs.
- **Tour frustum arming** (spec §3.1): sceneRender's village1
  tour branch never armed the CPU frustum (only the generic
  orbit branch did), so village1 could not cull at all. The
  basis computation is now a shared `frustumArm()` (identical
  formulas, orbit branch refactored onto it) and the tour
  branch calls it on the post-blend camera. `sphereVisible()`
  is the prototype's distance-form plane test verbatim;
  `cellVisible`'s lazy constant init was factored into
  `frustumConstsInit()` (math untouched).
- **Config / A-B** (spec §4): new `vis=` knob on the `cull=`
  pattern (-1 = level default). Level table: all four levels
  now default **vis=1 + cull=1/cell=100** (before B27 only
  lavatube culled), so the partition+vrun build is part of
  every level's load; `cull=0` in config still disables the
  partition. Four arms, all reachable by config knobs alone:
  (0,0) B25 behaviour, (1,0) cell-only, (0,1) VIS-only,
  (1,1) the B27 composition. The FINAL/STAT line gains
  `vis=<0|1>` (resolved arm: knob on + trailer present +
  frustum armed — same convention as the `cull=` field).
  The shipped config.txt carries NEITHER knob (defaults rule)
  and documents the one-line A/B in comments.

## RAM accounting vs spec §2 (verified from the shipped trailers)

Spec's three resident tables reproduce exactly. The one
addition beyond the spec's list is the per-draw segment index
(`seg_first` + `seg_nseg`, 8 B/draw) that the VIS-only arm
needs — priced here, not hidden:

| level | spheres ×16 | segments ×16 | vruns ×16 | index ×8/draw | total |
|---|---|---|---|---|---|
| village1 | 67,616 | 67,632 | 88,192 | 2,120 | 225,560 B |
| village2 | 52,496 | 52,528 | 69,456 | 2,176 | 176,656 B |
| citadel | 102,464 | 102,496 | 136,224 | 2,320 | 343,504 B |
| lavatube | 200,032 | 258,944 | 260,944 | 20,944 | **740,864 B** |

Worst level (lavatube): the spec's three tables sum to
719,920 B (its ~0.72 MB); all-in with the index, 740,864 B
(0.707 MiB) of regular heap. No VRAM, no arena — against the
~51 MB of pool headroom Build 23 proved, and the harness logs
its own figure per level (`VIS ... ram=` / `VIS window ...
ram=` lines) so the hardware log carries the same accounting.
Segments are KEPT resident (not freed after the vrun build)
because the VIS-only arm submits from them — the spec's
accounting already counts them resident-or-transient at the
same 16 B/record either way. Load-time cost: the partition
loop is now timed (`partition_ms=` on the CULL line); the
window path folds the vrun build into the install timing it
already reports.

## Host re-verification (this build, the shipped bundles)

`phase1/vis/vis_proto` re-run against the four B27 bundles in
their harness configurations reproduces spec §6 **exactly**:

| level / camera | VIS | CELL | BOTH | vruns | submissions/frame |
|---|---|---|---|---|---|
| village1 tour f900 | 53.4% | 59.8% | **45.4%** | 5,512 | 2,147 |
| village2 orbit f900 | 70.3% | 74.7% | **59.2%** | 4,341 | 2,260 |
| citadel orbit f900 | 78.2% | 82.6% | **76.2%** | 8,514 | 6,252 |
| lavatube tiled f600 | 26.6% | 30.1% | **21.8%** | 16,309 | 3,804 |

Vrun counts match spec §2 per level (5,512 / 4,341 / 8,514 /
16,309). Bundle sizes match spec §1 (23,998,842 / 27,952,190
/ 30,858,504 / 42,174,400 B). The lane's independent audit
(exact partition of every covered draw, geometric containment
of all 38,100 segment triangles, trailer ends at EOF) stands
as the bundles' proof; B27 changes no bundle bytes.

## Citadel bundle (the lane's in-passing fix)

The shipped B25 citadel bundle is a pre-Build-16 conversion
whose largest draw (143,048 verts / 350,940 indices) wraps u16
indices — proven byte-exactly by the lane (the shipped file is
reproduced bit-for-bit by the current converter with
`--no-split-big-draws`). B27 ships the split conversion (same
666,996-tri soup, base 30,653,452 B) + trailer (30,858,504 B).
The card names this explicitly so a visual difference in the
wrapped draw's region reads as the fix, not a VIS regression.

## Deltas vs spec (complete list)

1. Per-draw segment index added (8 B/draw, priced above) —
   the VIS-only arm's lookup; spec §3.4 describes the
   behaviour, not the index structure.
2. Segments kept resident rather than freed after the vrun
   build (same bytes in the spec's accounting; required by
   the VIS-only arm and by window-tile reinstall).
3. The orbit branch's inline frustum basis was refactored
   into the shared `frustumArm()` the tour branch needed —
   formulas identical, verified against the prototype's
   verbatim copy by the host numbers above.
4. The CULL partition log line gains `partition_ms=` (the
   spec's "report the level-load timer on the card" — the
   harness has no separate level-load timer; stage probes
   carry lfree, this carries the partition+vrun time).
   No existing log line's format changed; the FINAL line's
   only change is the added `vis=` field.
5. Shipped defaults are as spec'd (vis=1 + cull=1/cell=100,
   all four levels).

## Package + verification

- `make` clean (only the pre-existing strncpy/GNU-stack
  warnings; no new warnings from the VIS code);
  `patch_linear_heap` applied (32→48 MiB).
- CIA parse: TMD title 0x0004000004A4D000, version 27648 =
  **27.0.0**; ExeFS icon byte-identical to `jak.icn`; new log
  strings present in the ELF (`VIS spheres=`, `VIS window
  vruns_at_drain=`, `vis=%d` in the FINAL format).
- SD package: `builds/jakp0-build27-sdcard.zip`
  (59,711,611 B). CRC diff vs the B26 zip: 46 entries each;
  the ONLY changes are the CIA, the .3dsx, the four geometry
  bundles (the VIS conversions under their level filenames),
  and `jak3ds/config.txt` (header + the vis= A/B comment).
  Every texture bundle, merc, clip and `probe.j3dt` is
  byte-identical to B26's package.
- Azahar smoke: see the status file (the VM has starved the
  recent smokes; hardware is the verdict either way).

## Carried open

- The submission-explosion question is the card's to settle:
  per level, vis=0 vs vis=1 FINAL pairs (total_AVG +
  drawn_tris_avg + drawn_draws_avg). If submissions eat the
  win on a level, frame-time coalescing is the named next
  step — deliberately not pre-built.
- Citadel gains least from VIS by design (76.2% — its orbit
  sits inside a mostly-visible bowl); the LOD lane is the
  scoped follow-on (vis-lod-scope.md), not part of B27.
- B26's own card items (affinity verdict line, probe photo,
  spike attribution, skinning's village1 data set, foliage
  eyes) ride B26's run, still in flight — B27's card does not
  duplicate them; its lavatube flight will nonetheless print
  the B26 WINDOW/AFFINITY lines under the VIS defaults.
- Class 42 (texture colour): the probe photo remains the
  separator (B26 card).
- The Jak Phase 0 gate decision remains Nate's, no clock.
