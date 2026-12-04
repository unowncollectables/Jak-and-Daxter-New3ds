# Build 24 worklog — the pool-era build: lavatube prefetch v2, budget re-statement, skinning round 3, new icon

Dec 4, 2026. Tree: `phase1/spike2-b24/` (copied from `spike2-b23/`
source + Makefile + patch_linear_heap.py + build-cia.sh +
jak-178.rsf; BUILD_NUM 23 → 24 at the one-line define all banner
sites consume). Frozen identity carries: UniqueId 0x4A4D0 /
CTR-P-JAK1, title 0x0004000004A4D000, version 24.0.0 (TMD
parse-back verified), data root `sdmc:/jak3ds/`.

Ground: the Build 23 hardware verdict (hardware-verdict-build5.md,
Build 23 section) — the CIA exheader gives level-entry
lfree = 82,741,248 vs the .3dsx era's 31,660,032 (the launcher
grant was the clamp, convicted). All four levels fly; citadel
14/14; village2 9/9 holds. B23's one defect: lavatube GEOMISS
9,434 tiles / 1,063 of 3,031 frames (35.1%), plus one unexplained
826.40 ms frame at ~frame 480.

## 1. Lavatube prefetch v2 (headline)

Miss pattern from B23's log (per-window deltas of the STAT
lines): zero through ~frame 90; from ~frame 75 to ~frame 690
essentially every frame misses (~30 miss-frames per 30-frame
window, ~160–440 tiles/window ≈ 9/frame); a ~330-frame zero-miss
plateau (sparse leg, resident drains 19 MB → 3 MB); sporadic
singles; a second sustained leg from ~frame 2100 to the end.
Misses cluster in SUSTAINED-MOTION legs into unstreamed
territory, not corners or direction changes. Through both legs
the loader completed ~26 loads in ~690 frames (~0.85 s/tile)
while the initial drain had moved 18.8 MiB quickly, and the
resident set sat pinned at 17–19.7 MB of the 20 MiB arena
(peak 19,773 KiB = 96.6%).

Three structural causes, all addressed:

1. **Capacity.** The wanted set (600 m far-plane visibility +
   D_load) in dense stretches exceeds the 20 MiB arena, so
   wanted tiles could not even reserve a block. The tiled level
   totals 39.74 MiB; at the convicted 82.7 MB pool the arena is
   now **40 MiB** (WIN_ARENA_BYTES 20 → 40 MiB). Priced:
   82,757,632 entry lfree − 41,943,040 arena − 2×1.6 MB staging
   − 1.36 MB textures − ≤1.6 MB cast ≈ 37 MB still free.
   Capacity misses become impossible once a tile has streamed
   in once; LRU/distance eviction remains as the safety net.
2. **Serial pipeline.** B23: one staging slot, one tile in
   flight, queue depth one. B24: **two staging slots** with a
   per-slot state machine (idle/queued/reading/ready/failed);
   the loader reads tile B while the frame thread installs
   tile A; the service queues into any idle slot, choosing the
   tile nearest to the nearer of the current and lookahead
   eyes. Install completion extracted to `winFinishInstall`
   (shared by both slots; cell-partition build timed separately
   into `win_frame_cell_ms`).
3. **Read starvation.** The loader thread shared core 0 with
   the frame thread, which never yields in flight (the drain
   yields 1 ms per iteration — why the drain was fast and
   flight reads crawled). The loader now runs on **core 1**
   (`threadCreate(..., 0x30, 1, ...)`), falling back to the old
   placement if refused; the WINDOW open line logs
   `thread_core=` so the log proves which it got.

Plus:
- **Lookahead**: horizon 2 s fixed → **adaptive 4 s base**
  (+2 s per missed 30-frame window, ceiling 8 s; −1 s per clean
  window, floor 4 s). D_load 200 → 300 m (= D_evict), tested
  against both the current and the lookahead eye.
- **Install cap**: 256 KiB fixed → adaptive tiers (256 KiB base,
  1 MiB once the horizon has widened, 2 MiB at the ceiling).
- **Honest GEOMISS**: counts visible && !resident (B23 counted
  !has_block, excusing reserved-but-still-loading tiles — holes
  the counters never saw). B24's counters are the true hole
  count and are NOT directly comparable to B23's; a B24 number
  far below 9,434/1,063 under the stricter definition is the
  strong form of the verdict.
- **Evidence**: the STAT/FINAL window line gains per-window
  deltas (geomiss_win_tiles/frames, loads_win, evicts_win,
  reads_win, read_avg — the loader thread's own pace, the
  core-1 move's measurable effect) plus cap=/horizon=. A
  **SPIKE line** fires (flushed) on any frame > 100 ms: frame
  index, ms, that frame's window loads/evicts/install bytes,
  cell-partition ms, both slot states, resident bytes, and the
  texcache miss-retry delta — the B23 826 ms frame's owner will
  be named or the window acquitted.

## 2. Budget re-statement (no silent changes)

| Budget | B23 (before) | B24 (after) | Evidence |
|---|---|---|---|
| Texcache budget, village2 | 2,059,968 | **3,108,544** (= total) | residented 737/737 despite the trim |
| Texcache budget, citadel | 7,750,368 | **8,798,944** (= total) | residented 1216/1216 despite the trim |
| Texcache budget, lavatube | 310,368 | **1,358,944** (= total) | residented 268/268 despite a 310 KB budget |
| CAST_RESERVE latch | 2,073,952 | **0 (retired)** | priced worst case (citadel geo 30,648,504 + tex 8,798,944 + cast 1,549,664 = 40,997,112) leaves 41,744,136 free at the 82,741,248 pool — 27× the cast demand; the latch never bound in B23 |
| Window arena (item 1) | 20 MiB | **40 MiB** | peak resident 19,773 KiB = 96.6% of arena through both miss legs |

The −1 MiB trim is gone (budget = the bundle's own total);
`texcache_set_budget` still bounds the cache, the LRU still
enforces it, the TC_REMAP_FAILED negative cache is untouched,
and the preload-reserve hook stays wired with value 0
(re-arming is one line). TEXBUDGET format unchanged:
`TEXBUDGET total=%lu budget=%lu reserve=%lu` — B24 prints
`reserve=0`.

## 3. Skinning round 3 (INTEGRATION.md stages 1+2; flush OUT)

- **Bucket**: `skinopt_layout` extended with run tables
  (fields appended after `b1_unit`; 32-bit offset asserts
  extended — nruns1=52 … has_runs=100). `skinopt_layout_sort_runs`
  (adapted from skin_r3.h's skinr3_build sort path) stable-radix-
  sorts each segment by bone key and builds the run tables;
  called from `loadMercFor` immediately after layout build,
  BEFORE the perm consumers (sbuf placement, index remap).
  `skinr3_b1_unit_asm` / `skinr3_b2_asm` appended to skin_asm.s,
  adapted from the lane prototype to the (L, pal, out) struct
  ABI. Dispatch in `skinChar`: b1_unit && has_runs → run loops;
  else the round-2 paths, untouched. Bucket 3 stays the C loop
  on the sorted layout. Sort/table allocation failure degrades
  to source order / has_runs=0 — never a failed load.
- **Walk**: Char gains `pal_flags` (per-palette-bone compose
  class 0/1/2/3), `pal_referenced` (from loadMercFor's layout
  bone arrays), `walk_inv_affine`, `walk_fm_affine` (classified
  in loadAnimFor with exact float equality). composeBonesFor
  combines them with apply_mtx per call (apply_mtx is
  setup-owned, so the proof must not bake at load): hierarchy
  multiply → mMul_affine_aL when affine; palette compose
  dispatches per flag (3 → identity, 2 → memcpy, 1+affine →
  mMul_affine_full, else mMul). Class-38 hygiene: all four
  fields reset in unloadLevel's every-slot anim block. Attach
  reads world[], never pal[], so flag-3 skips are unobserved.
- **Verification (host-side)**: `hostgate_r3.c` (in the tree)
  gates the INTEGRATED skin_opt.h: sort+runs reproduce the
  unsorted C reference bit-exactly per source vertex (memcmp
  through perm) on 7 synthetic models incl. sage's 4,156 verts
  and bucket-only edge shapes; run tables sum and key-match;
  the affine multiplies memcmp-match mMul over 20,000 random
  affine pairs. GATE: PASS. The asm's per-vertex VFP sequences
  are instruction-identical to the lane's gated prototype
  (bucket 2: 34/34; bucket 1: 16/16 modulo the out-cursor
  register name from the ABI adaptation). The lane's own
  28-model bit-exact gate stands behind the design. What
  hardware must arbitrate: sub_bucket / sub_walk timers vs the
  B19/20 bands (modelled village1 total_AVG 48.4–49.2 vs 50.02)
  and b1_unit=1 rows — no host run can price VFP timing.

## 4. Icon fold-in (programme-support/icons/HANDOFF.md)

B23's CIA shipped the stock devkitPro default icon (the audit
extracted it from the shipped CIA, byte-identical to Sam's).
B24 carries the icon pass's original Jak SMDH
(`icons/smdh/jak.icn`, md5 16e1c36b34ea75f5aee79b2bff5612d7)
as the tree's `jak.icn`; build-cia.sh no longer runs smdhtool
over the default PNG — the .icn goes straight to
`makerom -icon`. The fallback .3dsx gets the art via the
Makefile's `ICON := jak-icon.png` (48px source; its 24px is
smdhtool's downscale — the CIA carries the dedicated design).
**Verified**: the shipped CIA's ExeFS icon extracted and
byte-compared — identical to the drop-in (14,016 B).

## 5. Package + verification

- Build clean (devkitARM; only pre-existing strncpy warnings).
  BUILD_NUM sites ride the one define; CIA ELF heap words
  25,165,824 / 50,331,648 verified; TMD parse-back: title
  0x0004000004A4D000, version 24.0.0.
- `builds/jakp0-build24-sdcard.zip` (59,144,286 B; B23:
  59,130,569): CRC-diff vs B23 — **42 data files byte-identical**
  (geometry bundles unchanged, incl. the re-tiled lavatube),
  only `jak3ds/config.txt` differs (Build 24 header line), CIA
  and .3dsx renamed to Build 24.
- Azahar smoke attempted once (lavatube, 30 s bench, 420 s
  wall): the emulator produced no harness log on this starved
  VM — the same outcome as B23's two attempts. Not retried;
  hardware is the verdict (card: builds/TEST-CARD-BUILD24.md,
  mirrored at phase1/TEST-CARD-BUILD24.md).
- Push staged, NOT pushed: repo-push/jak-build24.paths-nul.

**Open after B24**: Nate's hardware verdict (GEOMISS under the
honest counters, SPIKE lines if any, skin timers, CAST counts,
foliage eyes — still open), the class-44 parked-exit branch
(untested; the card folds it into any stop), VIS (the scoped
next big lever), and Nate's Phase 0 gate decision (still owed,
no clock).
