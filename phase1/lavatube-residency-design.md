# Lavatube residency design — chunk-streaming window (Lane 2)

Dec 4, 2026. Opens from `build21-lane.md` ("Open design problem —
lavatube residency") and the Build 20 hardware verdict
(`hardware-verdict-build5.md`, Build 20 section). Companion host
prototype: `phase1/lavatube/host_window_sim.py` (+
`host_window_sim_output.txt`) — every residency number below marked
HOST was measured by that prototype over the real shipped bundle
(`phase1/lavatube/lavatube-full-shrub-geo0.bin`, 50,787,096 B).

**Headline:** lavatube cannot be windowed at the bundle's own chunk
granularity — the 34 chunks are converter buckets, not spatial
units (§2). The design therefore re-tiles geometry into 100 m
spatial tiles **at the converter** (the J3DL v3 format itself does
not change — §5), and the loader keeps a budgeted window of tiles
resident: **20 MiB geometry cap, D_load 200 m / D_evict 300 m for
an in-level camera (HOST peak 19.64 MiB), and a visibility-driven
window with the far plane clamped to 600 m for the harness orbit
(HOST peak 21.49 MiB)**. Streaming demand is ≤ ~1.3 MiB/s worst-case
average (orbit), ~0.15 MiB/s in-level — inside a conservative
2 MiB/s SD planning figure with a per-frame install cap, and the
miss behaviour is a draw-distance clamp, never a mid-frame stall
(§4).

---

## 1. The measured problem (real bundle census)

Parsed from the shipped bundle header + chunk records (J3DL v3:
per chunk `vcount, icount, dcount`, verts 32 B, indices 2 B, draws
16 B — `spike2-b21/source/main.c` `loadRealData`):

| figure | value |
|---|---|
| chunks | 34 |
| verts / indices / tris | 1,383,066 / 3,263,088 / 1,087,696 |
| geometry linear total | **48.43 MiB** (verts×32 + indices×2) |
| per-chunk linear size | min **0.155 MiB**, median **1.755 MiB**, max **2.148 MiB**, mean 1.424 MiB |
| cumulative at Build 20's death (chunk 21, 0-based 19) | 29.91 MiB — matches the hardware log exactly |

The bundle is innocent (verdict, Build 20 section); residency is
the wall. Village2 is the proven-demand yardstick: 27.84 MiB of
geometry *does* load and fly (with its cast defect), so any
lavatube window must live comfortably **below** village2's
footprint, not merely below the heap header.

## 2. Why the window cannot use the bundle's chunks

The converter splits chunks at 65,536-vert boundaries across the
tfrag/tie/shrub streams — file order is stream order, not space.
Measured per-chunk XZ spans and centroids (HOST, prototype census
pass): **30 of 34 chunks span >800 m on at least one XZ axis**
(worst 1,561 × 1,237 m — the world-baked tie/shrub instancing
inflation already convicted in `lavatube/culling.md` §2), and every
chunk centroid sits within 163–625 m of the level centre. A
camera-distance window over file chunks, simulated on the harness
orbit (HOST): D=400 m peaks at 31.65 MiB resident, D=600 m at
36.32 MiB, D≥800 m degenerates to the full 48.43 MiB. **Chunk
streaming over the existing chunking is dead on arithmetic** — the
residency unit has to be spatial, which the chunks are not.

## 3. The residency unit: 100 m spatial tiles (converter re-tile)

Re-partition every triangle by centroid into a 100 m XZ grid —
exactly the assignment `buildCellPartition` already performs at
load for culling — but done **at the converter**, compacting each
tile's vertex set (unique verts referenced by the tile's
triangles, indices remapped tile-local, draws split per tile
exactly as the cell partition splits them per cell). HOST
measurement over the real bundle:

| tile size | tiles | tiled total | vertex duplication | tile size min / median / max |
|---|---|---|---|---|
| **100 m** | **71** | **48.96 MiB** | **×1.01** | 0.001 / **0.455** / 2.704 MiB |
| 200 m | 28 | 48.72 MiB | ×1.01 | 0.001 / 1.035 / 6.475 MiB |
| 300 m | 16 | 48.63 MiB | ×1.00 | 0.001 / 2.506 / 7.143 MiB |

100 m is the choice: it is the shipped culling cell size (§6), the
median tile (0.455 MiB) is a sane streaming quantum, and vertex
duplication costs only +0.53 MiB (+1.1%) on disk and in the worst
case resident set. Converter rule addition: any tile over 1.5 MiB
(the 100 m max is 2.704 MiB) is split along its longer XZ axis by
centroid median until under the cap, so no single load quantum
exceeds ~1.5 MiB. The split rule is also a *correctness*
requirement, not just a quantum nicety: the largest unsplit tile
carries 77,035 unique verts (HOST), over the 65,536-vert 16-bit
index cap that defines v3 chunking in the first place;
tiles are emitted in Morton (Z-order) order over the grid so
spatial neighbours are near-sequential on SD.

## 4. Budget — sized against the *effective* ceiling, not the header

Build 20's lesson is that the 48 MiB header figure is unproven
(§7); both observed failures sit under a ~30–32 MiB effective
ceiling. The design therefore budgets against **30 MiB of usable
linear memory** and must still fit if Build 21's telemetry later
proves the full 48 MiB (it then simply has slack):

| consumer | budget | basis |
|---|---|---|
| geometry window cap | **20.00 MiB** | §5 peaks: 19.64 in-level, 21.49 orbit-clamped (orbit exceeds the cap by design — see §5.2; the cap is enforced as LRU pressure, the orbit's visible set is the floor) |
| synthetic batch VBO | 0.85 MiB | `MAX_BATCHES 2000 × 14 verts × 32 B` = 896,000 B, allocated at boot in all modes (`buildBatches`) |
| UI VBO + framebuffers-in-linear | ~0.10 MiB | `ui_vbo` (`UI_MAX_VERTS` verts) |
| lavatube cast (merc pos/sbuf/idx) | 1.00 MiB reserve | 5 cast entries; village2's 9-char cast ran ~0.1 MiB/char of linear buffers (`village2/fallback-investigation.md`) |
| cell-partition transient | 0.50 MiB | one split tile's duplicate index buffer during `buildCellPartition` (index portion of a ≤1.5 MiB tile; typical tiles ~0.1 MiB) |
| **total** | **≈22.5 MiB** | **< 30 MiB pessimistic ceiling, < village2's proven 27.84 MiB geometry + cast working set** |

Textures are **not** in this budget: the Build 20 verdict
corrects the earlier accounting — the texcache payload is
VRAM-backed (C3D_Tex pool), not linear residency. (One tension on
record: `texcache.c`'s 3DS path calls `C3D_TexInit`, whose default
allocation in citro3d is linear unless the pool is VRAM-configured;
the verdict's correction stands as the parent record, and Build
21's `lfree=` lines at the texture-load stage will settle which is
true on hardware. If textures *do* draw on linear, lavatube's
texcache resident was 3.11 MiB in the village2 FINAL — the window
cap would drop to 17 MiB and D_load to ~175 m; the policy is
parameterised for exactly this adjustment.)

## 5. Window policy

### 5.1 In-level camera (the real game's regime — primary design)

- Resident set = tiles whose centroid is within **D_load = 200 m**
  of the camera; a resident tile is evicted only beyond
  **D_evict = 300 m** (100 m hysteresis band — at 15 m/s that is
  ≥6.7 s between a tile's load and its earliest eviction).
- The streaming far plane **is** D_evict (300 m): nothing beyond
  the window is ever drawable, so a non-resident tile can never be
  a *visible* miss — the window and the frustum agree by
  construction.
- HOST (prototype scenario B, camera touring all 71 tile centroids
  at 15 m/s, 6,449 m path): **peak resident 19.64 MiB, mean
  7.55 MiB, streamed 0.15 MiB/s average**. D=250/350 peaks at
  23.09 MiB and D=300/400 at 25.75 MiB — both bust the 20 MiB cap,
  which is why 200/300 is the shipped setting, not a rounder one.

### 5.2 Harness orbit (the A/B's regime — soak configuration)

The selector's orbit (centre (2075, −3928), r = 619 m, period
75 s, from the `spike2-b21` level table) is a pathological camera:
it sits *outside* the level and looks at its centre, so a distance
window around the camera is meaningless (every tile is 0–1,244 m
away and most are in frame). Orbit mode therefore uses the other
window the data supports:

- Resident set = tiles intersecting the frustum (the §6 cell
  test, aggregated per tile), **far plane clamped 900 → 600 m**,
  no lookahead (lookahead is pure cost here: +5 s raises the peak
  from 30.40 to 35.99 MiB at far 900, HOST scenario A).
- HOST peaks for the visible set: far 900 → 30.40 MiB; far 700 →
  25.08 MiB; **far 600 → 21.49 MiB (mean 9.11 MiB)**. Far 600 is
  the A/B configuration: total working set ≈ 21.5 + ~2.2 non-geo
  ≈ **23.7 MiB**, under even the pessimistic ceiling.
- The clamp is *orbit-mode only* (a config flag beside `cull=`);
  it changes what the soak flight frames, identically for the
  cull=0 and cull=1 legs, so the A/B delta stays clean (§6).

### 5.3 Prefetch

- In-level: prefetch is the hysteresis band itself plus a velocity
  term — tiles within D_load of the *predicted* camera position
  2 s ahead (camera velocity × 2 s, capped at +100 m) join the
  load queue before they enter D_load of the actual camera. At
  15 m/s that is a 30 m early trigger; the band, not the
  prediction, carries the guarantee.
- Orbit: the path is deterministic (period 75 s, closed form in
  `sceneRender`'s generic-orbit branch) — the loader pre-queues
  tiles entering the frustum within the next 2 s of orbit phase.
  This is a harness convenience, not a game mechanism, and is
  labelled as such in code when it lands.
- Load queue order: nearest-to-camera first; installs are capped
  per frame (§5.4); eviction is LRU over tiles outside D_evict
  (in-level) / outside the frustum+lookahead (orbit), never
  evicting a tile drawn in the current frame.

### 5.4 Streaming cost against the frame budget

Frame budget reference: the harness flies full-scene at
**total_AVG ≈ 50 ms/frame** on hardware (Build 19/20 FINALs).

- **Assumed SD throughput: 2 MiB/s sustained sequential read**
  through libctru's sdmc/fatfs path. This is a *planning figure,
  not a measurement*: no on-disk source in this project measures
  it, card ratings say nothing about the console's SDIO bus, and
  the bundle's own 50.8 MB level-load has never been timed in a
  log. It is deliberately conservative (an order below any modern
  card's rating); §8 names the telemetry that replaces it with a
  measured number. Every conclusion below survives at 1 MiB/s
  except the orbit's worst-case average, noted there.
- **Demand (HOST):** in-level 0.15 MiB/s average (≈8 KiB/frame at
  50 ms); orbit 1.24 MiB/s average at far 900, less under the
  far-600 clamp (churn scales with the visible set, ≈0.9 MiB/s
  estimated from the mean-set ratio). At 2 MiB/s the orbit still
  only consumes ~45–62% of the bus *on average* — but averages
  hide bursts: the prototype's worst single-frame load demand on
  the in-level path is **2,983 KiB** (a dense tile cluster
  crossing D_load together). Bursts are exactly what the lookahead
  + install cap exist to spread.
- **Per-frame allowance:** installs (linearAlloc + memcpy from the
  staging buffer) capped at **256 KiB/frame** (~2–3 ms of memcpy
  at FCRAM speeds — inside the 50 ms frame with the render work);
  SD reads themselves run **off the frame thread** (a loader
  thread filling a malloc staging ring, the texcache's
  synchronous-fread first implementation being the known-simpler
  fallback). If the loader thread is cut for a first landing, the
  fallback is synchronous reads at *level-load and prefetch
  points only*, never on a draw path.
- **Window miss behaviour — clamp, never stall:** a tile that is
  drawable but not yet resident is simply not drawn (its cells
  fail the residency check before the frustum check), and a
  `GEOMISS` counter + line in the FINAL log records it. In-level
  this is unreachable by construction (§5.1: far = D_evict); on
  the orbit it presents as geometry popping at the 600 m clamp
  ring during the first seconds of flight, which the prefetch
  (§5.3) is sized to make transient. No fade (the harness has no
  fade machinery; inventing one for a soak camera is scope creep)
  and no mid-frame synchronous load (a stall is the one outcome
  worse than a pop at 50 ms/frame).

## 6. Interaction with the spatial-cell culling partition (Build 19)

The two mechanisms operate on the **same 100 m XZ grid** and
compose in one direction only:

- **Cells are a sub-tile structure.** `buildCellPartition` already
  partitions a chunk's indices into 100 m cells at load. Under
  re-tiling, the converter emits tiles on that grid, and the
  loader runs the *unchanged* partition builder per resident tile
  (cells = the tile's own triangles grouped by the same key —
  mostly a no-op regrouping, since a tile is already one or a few
  cells). Cull data structures, `cellVisible()`, and the
  STAT/FINAL `drawn_tris_avg` accounting are untouched.
- **Residency gates culling, never the reverse.** Per frame:
  tile resident? → its cells frustum-tested (existing path) →
  visible cells submitted. A non-resident tile contributes zero
  cells and zero draws; `cull=0` mode still draws every resident
  tile whole. The cull A/B therefore compares identical resident
  sets in both legs — *provided both legs fly the same window
  configuration* (orbit far-600 clamp, §5.2), which the test card
  must state as a condition of the A/B.
- **The blocked A/B unblocks as follows:** lavatube loads (window)
  → fly `cull=0` and `cull=1` at far 600, repeat=1 → FINAL
  `total_AVG` delta + `drawn_tris_avg` ratio vs the HOST bench's
  54.1% prediction (`lavatube/culling.md` §3 — which was computed
  at far 900; the bench should be re-run at far 600 before the
  flight so the prediction matches the configuration, a host-side
  one-line change to `host_culling_bench.py`).
- One honest caveat: culling's measured benefit will read
  *smaller* under the window than the far-900 bench promised,
  because the window+clamp already removes the far tube the cells
  would have culled. That is the mechanisms composing correctly,
  not culling failing — the doc and the card should say so before
  Nate flies it, not after.

## 7. The village2 ceiling — what the toolchain on disk actually says

**libctru source is NOT on disk.** `/opt/devkitpro/libctru/`
contains only `include/` (headers) and `lib/` (prebuilt
`libctru.a`). What follows is from disassembling the prebuilt
archive's `allocateHeaps.o` (`__system_allocateHeaps`,
arm-none-eabi-objdump), cross-checked against the headers — the
strongest evidence available in this environment:

1. The function reads the resource limit via
   `svcGetResourceLimit` + `svcGetResourceLimitLimitValues` /
   `…CurrentValues` and computes
   **available = (limit − current), page-rounded down**
   (disasm +0x68…+0x8c: the two values are subtracted and masked
   with `bic 0xff0 / 0xf`).
2. It loads `__ctru_heap_size` and `__ctru_linear_heap_size`
   (relocations at literal-pool +0x234/+0x238 — the same globals
   whose initial values the `.3dsx` header words patched by
   `patch_linear_heap.py` carry: 24 MiB / 32→48 MiB).
3. **If both are nonzero and their sum ≤ available, they are
   honoured as-is.** The both-set path (+0x140 → +0x16c → +0x218)
   applies exactly one cap: `__ctru_heap_size` ≤ 96 MiB
   (`cmp r3, #0x6000000`; if exceeded, heap is set to 96 MiB and
   linear gets the remainder). **There is no 32 MiB cap, clamp,
   or rounding on the linear size anywhere in the function.**
   The caps that do exist (24 MiB heap at +0x18c, 32 MiB linear
   at +0x1a4) live only in the *both-zero defaults* branch and
   in the one-size-zero remainder branches — none of which a
   binary with both words set ever executes.
4. If sum > available, the path is `svcBreak` (+0x1d8) — a boot
   panic, not a silent clamp. **Build 20 booted and flew two
   levels, so under Nate's loader available ≥ 72 MiB** (24 + 48),
   and crt0 then committed both heaps via `svcControlMemory`
   (failure there is likewise a `svcBreak`, +0x200/+0x20c).
5. `linearSpaceFree()` (linear.o) is
   `MemPool::GetFreeSpace()` over the linear pool — **total free
   bytes, not largest contiguous block**. Build 21's `lfree=`
   telemetry therefore cannot by itself separate "pool too small"
   from "pool fragmented": a large lfree beside a failing 85 KB
   request *is* the fragmentation signature, but proving it needs
   a largest-block probe Build 21 doesn't carry (§8).

**Conclusion:** the header patch *is* honoured by crt0 — the
48 MiB linear region is committed at boot or the app would have
panicked. The ~30–32 MiB effective ceiling is therefore **not a
loader grant cap**; the remaining explanation is the one
`build21-lane.md` already lists second: **in-session pool state**
— fragmentation and/or residue from the first level's load/unload
cycle (village2 flew second in Build 20's session; its three
failures are 78–92 KB requests late in a 27.84 MiB, 17-chunk load,
while a 140 B and a 43 KB request later in the same load succeed —
a largest-block under ~78 KB beside a nominally ~18 MiB-free pool
is a fragmentation fingerprint, and the pre-21 fail-path leak had
already demonstrated this pool does not forgive leaks). This
makes Build 21's cold-boot village2-first test *more* decisive,
not less: 9/9 cold convicts session residue outright, since the
grant theory is now dead. It also feeds back into §4: a streaming
window that allocs/frees ~0.5 MiB tiles continuously is a
fragmentation *generator* — the loader must therefore allocate
tiles from a **fixed slot arena** (a small set of pre-sized linear
slots, e.g. 16 × 1.5 MiB, tiles never sharing a slot, a tile
larger than a slot taking two adjacent slots or the dedicated
2.75 MiB big slot) rather than raw `linearAlloc`/`linearFree`
churn. Slot arenas are how the texcache's pool already thinks;
geometry should copy it.

## 8. What settles the remaining unknowns

- **Build 21 (already designed, `build21-lane.md`):** cold-boot
  village2-first `HEAP`/`lfree=` lines — now read as:
  9/9 cold = session residue confirmed (grant theory dead per
  §7); same three failing cold with large lfree = fragmentation
  *inside* village2's own load; small lfree = something outside
  this analysis (escalate, don't re-theorise).
- **Recommended Build 22 telemetry (new, cheap):** (a) a
  largest-block probe at level entry — attempt `linearAlloc` of
  halving sizes from 8 MiB down, free immediately, log the largest
  success beside `lfree=`; (b) an SD bandwidth line — time the
  geometry `fread`s in `loadRealData` (bytes + ms → MiB/s) to
  replace §5.4's assumed 2 MiB/s with Nate's card's real number;
  (c) `GEOMISS` + window peak-resident lines in the FINAL block
  when the window lands.
- **Azahar note:** the emulator died at the same chunk 20/34 for
  Builds 17/18 (`lavatube/culling.md` §6) — its homebrew linear
  heap is its own environment limit; the window should make
  lavatube loadable in Azahar too (peak 21.5 MiB < its ~30 MiB
  wall), giving the lane a host-side integration check before
  hardware. Worth one Azahar run when the window lands; not a
  verdict, a smoke test.

## 9. Format vs loader — the verdict

**J3DL v3 format: UNCHANGED.** Header, chunk records, draw
records, vertex layout — every byte of the v3 spec survives. A
tile *is* a v3 chunk once the §3 split rule has run (the largest
unsplit tile's 77,035 unique verts would break the 65,536-vert
cap; split tiles sit comfortably under both caps), so `loadRealData`'s
parser, `MAX_CHUNKS` (raised 40 → 128 for 71+ tiles — a loader
constant, not a format field), and every existing level bundle
keep working; non-streamed levels ship exactly as today.

What changes, and where:

| change | where | nature |
|---|---|---|
| re-tile lavatube into 100 m spatial tiles, Morton order, >1.5 MiB split rule | **converter** (`fr3_to_j3d` pipeline) | producer-side content change; format-neutral |
| per-tile file offsets table | **loader** | built by one sequential scan at level open (71 × 12 B records in the file — the loader already reads every chunk header; it just records offsets instead of loading payloads). No index section is added to the bundle. |
| tile slot arena + window policy + prefetch queue + `GEOMISS` counters | **loader** (`loadRealData` → `geoWindow*`, beside texcache) | the substance of the lane |
| far-plane clamp flag for orbit mode | **loader** (level table / config, beside `cull=`) | one field |
| `buildCellPartition` per resident tile instead of per chunk | **loader** | call-site move only |

Loader-only was preferred and *almost* achieved: the one
producer change (re-tiling) is forced by §2 — no loader policy
can manufacture spatial units out of stream-order chunks without
holding a whole chunk's verts while using a fraction of them,
which is the residency problem restated. But it is a *content*
re-emission through the existing converter, not a format
revision: old bundles stay valid, the validator's byte-accounting
(`validate_lavatube.py`) is unchanged in kind, and village1/2 /
citadel bundles are untouched until their own residency lanes
want tiles.

## 10. Prototype status

**Done, host-side** (`phase1/lavatube/host_window_sim.py`,
output in `host_window_sim_output.txt`): parses the real bundle,
reproduces the census (§1) and the chunk-span conviction (§2),
re-tiles at 100 m (§3), and simulates both window regimes (§5.1,
§5.2) reporting peak/mean residency, streamed MiB/s, per-frame
load bursts, and miss frames (0 in both regimes under their
policies). It is a *policy* simulation: it does not model SD
latency, allocator behaviour, or render cost, and says so in its
docstring.

**Next step (not in this lane):** the loader implementation in a
spike2 tree (slot arena + window + prefetch), the converter
re-tile of lavatube, the far-600 bench re-run, and one Azahar
smoke run — in that order, as the first build of the residency
lane proper. This lane deliberately did not touch any spike2
tree: the Build 21 packaging lane owns those files today.
