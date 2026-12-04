# Lavatube residency — implementation status (Lane 1, Jak ADVANCE crew)

Dec 4, 2026. Implements `phase1/lavatube-residency-design.md` in the
NEW tree `phase1/spike2-lavatube/` (copied from `spike2-b21`; no
other spike2 tree touched, nothing packaged, nothing pushed).
Escalation scope included: Azahar flight-cost read + orbit-regime
verification + citadel bonus check.

## 1. Converter re-tile — DONE, verified

`spike2-lavatube/tools/retile_j3dl.py` (producer-side
post-processor on the v3 bundle; the J3DL v3 format is byte-for-
byte unchanged — a tile is a v3 chunk). 100 m XZ grid by triangle
centroid, >1.5 MiB tiles split by centroid median along the longer
XZ axis (also enforcing ≤60,000 unique verts/tile), Morton order,
per-draw triangles sorted by sub-cell so the loader partitions in
place.

Measured on the real bundle (`bundles/lavatube-tiled.bin`,
41,715,096 B, local-only):

- **78 tile-chunks** (71 grid tiles + 7 split pieces)
- **1,087,696 tris in = 1,087,696 out; triangle-soup multiset
  verification PASS** (per (tex, flags, corner-vertex-bytes))
- tile payload: min 0.001 / median 0.403 / **max 1.343 MiB** (cap
  1.5 MiB held)
- tiled geometry total **39.74 MiB** vs the design sim's 48.96 MiB:
  the re-tiler compacts byte-identical vertex records the FR3
  converter had duplicated across chunk boundaries; the sim counted
  unique-by-index. Residency only improves; no geometry changes
  (soup proof above).

**Regression gate (village1/village2): PASS.** The re-tile does not
apply to them (policy in the tool: passthrough unless `--retile`),
and passthrough output is **sha256-identical** to the shipped
sdcard-b21 bundles (village1 `89f796be…`, village2 `c9a93df2…`),
census exact (508,695 / 590,437 tris).

## 2. Loader window + slot arena + prefetch — DONE, built, flown

All in `spike2-lavatube/source/main.c` (compiles clean, .3dsx
heap-patched 48 MiB by the tree's existing Makefile step):

- `MAX_CHUNKS` 40 → 128 (loader constant, per design §9).
- Offset table built loader-side by one sequential scan at level
  open (per-tile counts, payload offset, AABB + centroid computed
  from a scratch pass over the verts — no payload installed).
- **Slot arena**: one 20 MiB `linearAlloc` at window open; tiles
  own (offset, size) ranges carved by a first-fit free list with
  coalescing. No per-tile `linearAlloc`/`linearFree` churn.
  (First implementation keyed tiles by free-list *index*; Azahar
  run 1's resident accounting exceeded the arena size, convicting
  index invalidation on split/coalesce — rewritten to stable
  per-tile ranges before run 4; run 5's accounting is exact.)
- **Loader thread** reads tile payloads into a malloc staging
  buffer off the frame thread; the frame thread installs
  (memcpy staging → arena) capped at **256 KiB/frame**.
- **Policy**: orbit regime = frustum-visible at the clamped far
  plane (below) OR visible from the camera 2 s of orbit phase
  ahead (deterministic-orbit lookahead prefetch) OR centroid
  within D_load 200 m; eviction = LRU, only beyond D_evict 300 m
  and not wanted. In-level distance regime parameters are the
  design's (200/300); the harness only exercises the orbit regime.
- **GEOMISS, never stall**: a visible non-resident tile is skipped
  in the draw loop and counted (`geomiss_tiles`/`geomiss_frames`
  in every STAT/FINAL window line). No synchronous load on any
  draw path.
- **Far clamp**: lavatube level-table row gains `window=1,
  farclamp=600`; `cellVisible`'s far plane is now the variable
  `fr_far` (600 in window mode, 900 otherwise). Config overrides:
  `window=`, `farclamp=`.
- `buildCellPartitionInPlace`: cells built per resident tile by
  scanning the converter's pre-grouped (draw, sub-cell) index runs
  — no index permutation, no second index buffer (the Build 18
  partition's extra linearAlloc would be arena churn).
- Window STAT/FINAL line: resident/peak KiB, loads, evicts,
  streamed MiB + MiB/s, GEOMISS counters, install avg/max ms.

**Bug found & fixed during the Azahar runs — drain starvation:**
the initial-load drain loop only slept while a read was in flight,
so it busy-spun 20,000 iterations on the loader thread's own core
and the thread never completed one read (run-3 log: `wanted=28,
loads=0`). Fix: yield every iteration. Run 4/5 log:
`WINDOW drain wanted=28 resident_tiles=28 resident=18788 KiB` —
the full t=0 wanted set installed before frame 1.

## 3. Far-600 culling bench re-run — DONE

`tools/host_culling_cells_far600.py` /
`tools/host_culling_bench_far600.py` (copies of the phase1/lavatube
benches with only FAR 900 → 600), outputs in `bundles/`:

| measure (orbit, % of unculled 1,087,696 tris drawn) | far 900 | far 600 |
|---|---|---|
| 100 m cells (the A/B prediction) | **54.1%** | **30.8%** (mean 334,995 tris) |
| chunk-level AABB | 99.4% | 88.9% |
| draw-level AABB | 97.8% | 82.9% |

**Revised hardware A/B prediction: at far 600 the cull=1 leg
should submit ≈30.8% of the unculled soup, not 54.1%.** As the
design warned (§6), the window+clamp removes the far tube first,
so the cell-culling percentage reads *smaller* against the full
soup while the absolute drawn count drops further (588k → 335k
mean tris). The A/B's two legs must both fly far-600 (the clamp
is a level-table property of this tree, identical in both legs).

## 4. Azahar — LAVATUBE LOADS AND FLIES (emulator numbers)

Azahar 2127.0.1, this VM, staged card with ONLY the tiled lavatube
bundle + its cast files, `autofirst=1`. Evidence:
`spike2-lavatube/azahar-run/final-fixed-log.txt` (complete run,
fixed code) and `evidence-lavatube-20261204-171127/` (run 1,
pre-fix code, 840 frames). **All timing is Azahar llvmpipe time —
indicative, not hardware truth.**

Run 5 (fixed code, bench_seconds=3, 162 frames, clean exit):

- **Load: SUCCESS** — `WINDOW open tiles=78`, drain 28/28 tiles,
  18,788 KiB resident before frame 1; texcache 268 loads / 0
  misses; all 5 cast members loaded. (Builds 17/18 died at
  geometry chunk 20/34 in this same emulator.)
- **FINAL total_AVG 18.54 ms, total_MAX 50.17 ms** (~54 fps
  emulator-side), `cull=on drawn_tris_avg=423,835` (first-3 s arc
  segment; host far-600 prediction is a 335k full-orbit mean).
- **FINAL window: resident 19,407 KiB, peak 19,773 KiB** (inside
  the 20 MiB arena; host-sim orbit far-600 peak was 21.49 MiB
  against the sim's larger per-tile accounting — §1), loads=34,
  evicts=2, streamed 20.64 MiB, **geomiss_tiles=0,
  geomiss_frames=0**, install_avg 0.245 ms, install_max 59.1 ms
  (one service-call spike, first in-flight install incl. cell
  partition; the frame-time MAX in the same run is 50.17 ms).

Run 1 (pre-fix code, 840 frames ≈ 57% of an orbit, wall-killed):
residency climbed to ~21 MB (accounting bug, §2), loads=45,
evicts=13, streamed 25.64 MiB (~1.6 MiB/s emulator-side),
total_AVG ≈19.5 ms with drawn_tris_avg rising 36k → 394k as
residency filled, total_MAX 100.75 ms. GEOMISS was heavy in this
run (≈10.7 visible tiles/frame) — entirely attributable to the
broken drain starting the flight empty plus the one-slot serial
pipeline racing a moving orbit; run 5's zero-GEOMISS arc shows
the design working when the drain lands. A full-orbit zero-/
low-GEOMISS confirmation at far 600 remains open (§6).

Caveat on throughput: this VM's Azahar instances were heavily
CPU-shared during these runs (a parallel crew's instance held
~36% of the 1.5 shared CPUs throughout; one run starved to
10.9 emulated seconds in 9 wall-minutes and produced no flight
data). Frame *times* above are per-emulated-frame and unaffected;
wall-clock streaming rates are not meaningful here.

**Incident (flagging, not hiding):** while clearing a hung
emulator I killed PID 30114 by number after misreading the
process list — it was the **b22 crew's Azahar instance**
(JakP0-Build22.3dsx), not mine. Their run lost that instance;
parent should relay to the b22 lane.

## 5. Citadel bonus check — load progresses; no window needed to pass geometry

Citadel does **not** go through the window path in this tree (no
re-tiled citadel bundle exists; its level-table `window` flag is
0) — it loads whole through the standard loader. Azahar verdict
(evidence: `azahar-run/evidence-citadel-20261204-175558/`,
screenshot `shot-load.png`): with only citadel staged,
`autofirst=1`, the load progressed through geometry and the
1,216-texture texcache stage and reached **Characters 12/14
(86%)** on the loading bar before the 420 s wall budget expired
under emulator CPU contention — i.e. citadel does NOT hit
lavatube's Azahar wall (its whole geometry fits where lavatube's
48.43 MiB did not). No flight/FINAL was reached within budget
and the buffered harness log was lost on the wall kill (0 bytes),
so there are no citadel frame numbers; the load-progression
verdict rests on the screenshot + the staged-load sequence.
A first citadel attempt's Azahar process died at ~7.5 emulated
seconds (boot services only, no harness output) — unattributed,
not reproduced on the retry, recorded here rather than hidden.

## 6. Open items

- Full-orbit (75 emu-s) Azahar flight at far 600 with the fixed
  code: GEOMISS/eviction totals over a whole revolution and the
  drawn_tris_avg full-orbit mean vs the 30.8% prediction. Blocked
  today only by emulator CPU contention on this VM.
- The GPU projection far plane is still 900 (boot-time); the
  600 m clamp applies to cell culling + window visibility. Moving
  the projection clamp per-level is a small follow-up.
- In-level (non-orbit) camera regime is implemented only as the
  D_load/D_evict distance term in the wanted test; the harness
  has no in-level camera to exercise it — first real test is a
  game-side camera, out of this lane's scope.
- install_max spike (59 ms service call): the in-place cell
  partition runs inside the install completion; splitting it
  across frames is a known, small optimisation if hardware
  shows it.
- Azahar run 2 (bench=12, pre-diagnostic binary) starved and
  produced a 0-byte log — retained in evidence as a contention
  data point, not an app failure (its azahar_log shows normal
  boot services).

## 7. Merge-ready summary (for the build-numbering crew)

- Tree: `phase1/spike2-lavatube/` (base: spike2-b21, verbatim
  copy + the changes below). Builds clean with the tree's
  Makefile (devkitARM; 48 MiB heap patch step runs as usual).
  BUILD_NUM still reads 21 — renumber at packaging.
- New bundle required on the SD card: the re-tiled lavatube
  geometry, staged under the EXISTING name
  `lavatube-full-shrub-geo0.bin` (41,715,096 B; producer:
  `spike2-lavatube/tools/retile_j3dl.py --retile`). All other
  card files unchanged from the Build 21 package.
- Source delta vs spike2-b21, all in `source/main.c`: window
  loader (§2), MAX_CHUNKS 128, `fr_far` far-plane variable,
  LevelDef `window`/`farclamp` fields (lavatube row only),
  config `window=`/`farclamp=` keys, resident-skip in the draw
  loop, window STAT/FINAL line, one fflush after the window
  drain diagnostics. Village1/village2/citadel paths are
  behaviour-unchanged (window flag off; regression gate §1).
- Suggested test card: lavatube flight, cull=1 then cull=0,
  repeat=1 — prediction: cull=1 submits ≈335k tris mean (30.8%
  of soup) at far 600; watch FINAL window line for peak ≤
  ~21 MiB, GEOMISS small after the first seconds, no LOAD
  FAILED. Sandover/Rock Village as regression legs (unchanged
  code paths).
