# Jak 1 New 3DS — Texture Streaming Design (Lane B, Phase 1)

Status: design + first implementation (`texcache.h` / `texcache.c` in this
directory, host-validated against the real `village1.j3dt`, `game.j3dt`
and `combined.j3dt` bundles — see §7 and `test_texcache.c`).

Everything below is forced by the measured numbers in §1–§3. Where the
lane brief's numbers disagreed with the census files, the census files
win and the correction is flagged (§1.1).

---

## 1. The measured problem

### 1.1 Correction to the brief's census numbers

The brief's per-level texture counts (citadel 1023, lavatube 205) are
the **`blerc` column** of `phase0/extracted/level-census.csv`, not
texture counts. The authoritative per-level texture counts/bytes are
the `textures=… bytes=…` headers in `phase0/extracted/census/*.txt`:

- **citadel: 1216 textures, 35,426,560 B source** (brief said 1023 —
  the problem is *worse* than briefed: citadel alone exceeds the
  harness's 1024-entry texture array, §2.3)
- **lavatube: 268 textures, 6,158,784 B source** (brief said 205)
- village1: 667 textures, 10,994,048 B source — matches the brief.
- village2: 737 textures, 12,087,296 B source — matches the brief.
- GAME (shared character/UI set): 346 textures, 4,669,120 B source.

### 1.2 Per-level ETC payload estimates — method

Only two bundles have actually been converted so far, and they are the
calibration points:

| bundle | source RGBA8 bytes | actual J3DT payload (full mip chains) | ratio |
|---|---|---|---|
| village1 (environment: tfrag/tie/shrub) | 10,994,048 | **2,633,920** (measured, TEXTURE-SPEC.md) | 0.2396 |
| GAME (merc characters/UI) | 4,669,120 | **1,614,400** (measured, game-manifest.csv) | 0.3458 |

Estimation method for unconverted levels:

- **Point estimate** = source bytes × **0.2396** (village1 ratio).
  Village1 is the right calibrator for level bundles because a level's
  texture set is environment-dominated like village1's, whereas GAME's
  set is character textures (65% ETC1A4 by count — alpha-heavy, hence
  its higher ratio).
- **Range** = source bytes × **[0.1669, 0.3458]**. The low end is
  village1's all-ETC1 hypothetical computed texture-by-texture from
  its real dimensions using the TEXTURE-SPEC mip-chain size formulas
  (1,835,040 B — every texture opaque ETC1). The high end is GAME's
  measured ratio (the most alpha/fallback-heavy real bundle; it even
  exceeds village1's all-ETC1A4 hypothetical of 0.3338 because of its
  16/32-bit RMSE fallbacks).

Validation of the method:

- village1: estimate = 2,633,920 B = actual, by construction (it is the
  calibrator — stated, not hidden).
- GAME (independent cross-check): the village1 ratio predicts
  1,118,613 B vs the actual 1,614,400 B — **−31% error**, and the
  actual sits exactly at the top of the stated range. Conclusion: the
  point estimate is trustworthy for environment levels; any single
  level could land up to ~1.44× the point estimate if its texture mix
  is alpha-heavy. Budgets in §3 are sized against the *range*, not the
  point estimate, wherever a hard guarantee is needed.

### 1.3 Per-level payload table (all levels)

Source bytes/counts from `phase0/extracted/census/*.txt` headers.
Est. = point estimate (×0.2396); range = ×[0.1669, 0.3458]. MiB = 2²⁰ B.

| level | textures | source (MiB) | est. payload (MiB) | range (MiB) |
|---|---|---|---|---|
| GAME | 346 | 4.45 | 1.54 *(actual)* | — |
| beach | 670 | 14.16 | 3.39 | 2.36–4.90 |
| citadel | 1216 | 33.79 | 8.09 | 5.64–11.68 |
| darkcave | 220 | 5.90 | 1.41 | 0.98–2.04 |
| demo | 46 | 10.55 | 2.53 | 1.76–3.65 |
| finalboss | 344 | 7.00 | 1.68 | 1.17–2.42 |
| firecanyon | 229 | 4.96 | 1.19 | 0.83–1.71 |
| intro | 102 | 1.77 | 0.42 | 0.30–0.61 |
| jungle | 640 | 14.07 | 3.37 | 2.35–4.86 |
| jungleb | 143 | 3.42 | 0.82 | 0.57–1.18 |
| lavatube | 268 | 5.87 | 1.41 | 0.98–2.03 |
| maincave | 381 | 6.99 | 1.68 | 1.17–2.42 |
| misty | 627 | 15.38 | 3.68 | 2.57–5.32 |
| ogre | 404 | 13.06 | 3.13 | 2.18–4.52 |
| rolling | 333 | 6.42 | 1.54 | 1.07–2.22 |
| snow | 552 | 11.47 | 2.75 | 1.91–3.97 |
| sunken | 544 | 11.34 | 2.72 | 1.89–3.92 |
| sunkenb | 237 | 6.72 | 1.61 | 1.12–2.32 |
| swamp | 413 | 8.73 | 2.09 | 1.46–3.02 |
| title | 49 | 1.80 | 0.43 | 0.30–0.62 |
| training | 334 | 8.88 | 2.13 | 1.48–3.07 |
| village1 | 667 | 10.48 | 2.51 *(actual)* | — |
| village2 | 737 | 11.53 | 2.76 | 1.92–3.99 |
| village3 | 497 | 6.56 | 1.57 | 1.10–2.27 |
| **all levels + GAME** | **10,416** | **≈235** | **≈56.3 total** | — |

Notes:

- `demo` is an outlier: 46 textures but 10.55 MiB source (a few huge
  textures). Count-based reasoning fails there; byte-based budgeting
  (this design) does not.
- The whole game's texture payload is ≈56 MiB estimated — it lives on
  SD and streams; nothing about the design tries to hold it all.

### 1.4 The residency arithmetic that decides the design

Two-level residency is how the real game presents (current level fully
resident + the level you're walking toward pre-loaded — Jak 1's own
level system crossfades between neighbours). Priced pairings, point
estimates, GAME (1.54 MiB, always resident — characters/UI) included:

| residency set | est. payload |
|---|---|
| village1 + GAME (today's harness, actual) | 4.25 MB file / 4.05 MiB |
| village1 + village2 + GAME | 6.81 MiB |
| misty + beach + GAME | 8.62 MiB |
| citadel + village3 + GAME | 11.21 MiB |
| citadel + beach + GAME (worst plausible pair) | 13.03 MiB |
| citadel + beach + GAME at range tops | 18.12 MiB |

---

## 2. Platform facts relied on

Verified against the local libctru headers
(`/opt/devkitpro/libctru/include/3ds/os.h`) and citro3d source, not
from memory:

1. **VRAM is 6 MiB total** (`OS_VRAM_SIZE 0x600000`), on New 3DS too.
   The "10 MB VRAM" figure in New 3DS spec tables is 6 MiB VRAM +
   4 MiB QTM RAM (`OS_QTMRAM_SIZE 0x400000`, face-tracking, not a
   texture pool). Render targets live in VRAM: the harness's stereo
   top-screen target + depth + bottom-screen target consume roughly
   2–3 MiB of the 6. **Citadel's estimated payload alone (8.09 MiB)
   exceeds all of VRAM.** VRAM-resident streamed textures are
   therefore impossible for whole levels — full stop.
2. **citro3d's default texture allocation is linear memory (FCRAM),
   not VRAM.** `C3D_TexInit` → `C3D_TexInitWithParams` with
   `onVram=false` → `linearAlloc`. Only `C3D_TexInitVRAM` /
   `onVram=true` uses `vramAlloc`. The Build 5–14 harness already
   keeps all 1013 textures in linear memory and the PICA samples them
   from there — proven on Nate's hardware. This design keeps that:
   **the texture cache lives in linear memory; VRAM stays reserved
   for render targets.**
3. **FCRAM is 256 MiB** on New 3DS (`OS_FCRAM_SIZE 0x10000000`),
   64 MiB of it OS-reserved. Linear memory is not the scarce resource;
   the cache budget (§3) is a *policy* cap we set to leave room for
   geometry VBOs, merc buffers and the game itself — not a hardware
   wall.
4. **The 1024 cap is the harness's, not the format's.** J3DT v1's
   header carries `tex_count` as u32; nothing in the format caps at
   1024. The cap is `MAX_TEXTURES 1024` + the static
   `C3D_Tex bundle_tex[1024]` array in `spike2-b14/source/main.c`.
   Citadel (1216) breaks it *by itself*, before any two-level
   residency. Any fix must replace the fixed array with a pooled
   cache — which is what §4 does.
5. Texture dims are pow2, 8…1024 (citro3d `checkTexSize`); J3DT
   records already guarantee this (pad_w/pad_h).

---

## 3. Budget

**Texture cache budget: 16 MiB of payload in linear memory**
(configurable at init; the module enforces it by LRU purge).

- Every *single* level at its range top + GAME fits: worst is
  citadel 11.68 + GAME 1.54 = 13.22 MiB < 16 MiB. **A current level is
  never partially resident for budget reasons.**
- Every plausible *pair* fits at point estimates (worst 13.03 MiB).
- A pair at both range tops (18.12 MiB) does not fit — by design the
  neighbour is the purge victim (§4.3), never the current level.
- For comparison, mip-0-only residency is **not** a meaningful lever:
  level 0 is 75.0% of village1's full chain (1,975,360 of 2,633,920 B)
  and 75.2% of GAME's. Dropping mip tails saves only ~25% while
  visibly shimmering at 400×240. Rejected as the primary mechanism
  (§5); retained only as the neighbour pre-load's *first stage*.

---

## 4. The chosen scheme

### 4.1 Per-level J3DT v1 bundles, opened on demand — format unchanged

J3DT v1 bundles are already per-level (village1.j3dt, game.j3dt exist;
the converter emits one per FR3). **No v2 format, no sidecar index.**
The header + 76-byte records *are* the index: the cache reads the
24-byte header and the record array at bundle open (citadel: 1216 ×
76 B = 92 KB of records — trivial), keeps the file open, and reads
each texture's payload from SD **on demand** at its `data_offset`.
The harness's whole-file `malloc` + load-everything-at-boot goes away.

The one producer-side change: **stop merging bundles.** `combined.j3dt`
(village1+GAME merged, GAME tex_ids offset +667 at conversion) was a
harness convenience that created the index-space collision in the
first place. Per-level bundles with per-bundle local ids are the
native state of the data; GAME ships as its own bundle, pinned (§4.3).

### 4.2 Remap: (bundle slot, local tex_id) → cache pool entry

Geometry draws carry FR3-local tex_ids (J3DL draws; merc draws
likewise, minus the +667 hack which conversion no longer applies).
Two bundles therefore never share an index space, and no merged index
space is ever built. Instead:

- The renderer keeps, per loaded geometry set, the **bundle slot** it
  belongs to (one integer next to the chunk/char, set at load time —
  geometry bundles already load per-level, so this is bookkeeping the
  renderer already has implicitly).
- `bindDrawTexture` becomes `texcache_bind(slot, tex_id)`:
  the cache's per-bundle **remap table** (`int32 local_id → pool
  index`, one array per open bundle, sized `tex_count`) resolves the
  local id to a pool entry; a miss loads that one texture from SD
  (synchronously in this first implementation) and installs it.
- The pool is a fixed array of **3072 entries** (`C3D_Tex` + metadata)
  — sized for the worst resident set: citadel 1216 + beach 670 +
  GAME 346 = 2232, with headroom. Pool entries are the only texture
  storage; there is no per-bundle texture array anywhere, so the 1024
  wall is gone structurally, not raised.

Why not rewrite the geometry's tex_ids to global ids at load time:
merc/J3DL geometry is shared, re-loaded, and (for merc) skinned from
buffers whose draws interleave GAME and level textures; mutating draw
records couples geometry lifetime to texture lifetime and breaks the
moment a texture is purged and reloaded into a different pool slot.
The remap table makes purge/reload invisible to geometry. (Rejected
alternatives in §5.)

### 4.3 Residency policy

Bundle slots (max 4 open at once): **GAME (pinned), current level,
neighbour level**, one spare.

- **GAME: pinned.** Loaded at boot, never purged. 1.54 MiB actual.
- **Current level: full residency.** On activation, every texture of
  the level is loaded with its full mip chain. Guaranteed to fit (§3).
  During the level, current-level entries are purge-protected except
  as the absolute last resort (budget exceeded by current+GAME alone —
  arithmetically impossible per §3, but the code path exists and
  counts it rather than crashing).
- **Neighbour level: staged pre-load.** When the game logic names a
  neighbour (door/trigger proximity — the real game's level loader
  already knows its neighbour graph; the harness has no such graph,
  see §6): stage 1 loads mip-0-only entries (~75% of the neighbour's
  payload — honest number, §3); stage 2 (on activation) upgrades each
  entry to the full chain on first bind. A neighbour that is never
  entered costs its mip-0 bytes until purged.
- **Purge: LRU over unprotected entries**, victim order: neighbour
  entries first (LRU within), then stale previous-level entries, then
  (never in practice) current. Purging frees the `C3D_Tex` and clears
  the bundle's remap slot, so a later bind transparently reloads.
- **Level switch** = `texcache_activate(slot)`: the old current is
  demoted (loses protection, becomes purge fodder), the new current
  is promoted and fully pre-loaded. No textures are freed eagerly at
  the switch — the budget + LRU reclaims them as the new level and
  its neighbour load. This is what makes a crossfade window possible:
  during the transition both levels' textures coexist (priced in §1.4).

### 4.4 Load/purge triggers (real game)

| trigger | action |
|---|---|
| boot | open GAME bundle, pin, full pre-load |
| level activate (load screen / warp) | open level bundle if needed, activate, full pre-load |
| neighbour named by level logic | open neighbour bundle, mip-0 pre-load |
| draw binds unresident (slot, id) | synchronous load on miss (first impl.); counted as a miss — a rising miss rate in a level means the pre-load policy, not the cache, is wrong |
| bytes_resident > budget | LRU purge per §4.3 until under budget |
| level deactivated + not neighbour | bundle stays open (records are cheap); its entries age out via LRU; bundle closed only when a slot is needed for another level |

### 4.5 What changes / what stays

- **J3DT: unchanged.** v1 header, v1 records, v1 payloads. No v2, no
  sidecar. (If a future need appears — e.g. a per-texture residency
  class — record `flags` has 29 spare bits and `reserved` in the
  header is untouched; that is a v1-compatible producer change, not a
  format break.)
- **Converter: one change** — emit per-level bundles only; drop the
  merge step (`merge_j3dt.py` retires) and the +667 GAME tex_id offset
  in merc conversion.
- **Harness/renderer: three changes** — (a) delete
  `loadTextureBundle()`'s whole-file load and the `bundle_tex[1024]`
  array; (b) geometry/char setup records its bundle slot;
  (c) `bindDrawTexture(tex_id)` → `texcache_bind(slot, tex_id)`.

---

## 5. Rejected alternatives

| alternative | why rejected |
|---|---|
| One merged global bundle, bigger MAX_TEXTURES | Citadel+anything re-breaks any fixed cap; the merged file for all levels is ≈56 MiB payload that must be indexed whole; merging is what created the tex_id collision. |
| Raise MAX_TEXTURES to e.g. 4096 and keep load-all-at-boot | Citadel+beach+GAME at range tops = 18.12 MiB and load-all means *every* resident set pays full price at boot; still no purge story; the array isn't the real problem, residency is. |
| VRAM-resident textures (`C3D_TexInitVRAM`) | Citadel alone (est. 8.09 MiB) > all VRAM (6 MiB, §2.1). Dead on arithmetic. |
| Mip-level residency as the main mechanism (resident L0, stream tails) | Saves only ~25% (§3) — L0 dominates. Doesn't fix citadel+neighbour. Retained as neighbour stage-1 only. |
| Rewrite geometry tex_ids to global ids at load | Couples geometry to pool placement; purge/reload breaks baked ids; merc draws interleave two bundles' textures. Remap table does the same job without mutating geometry. |
| Texture atlases per level | FR3 UVs are pre-scaled tpage space (spec rule B3) and textures use REPEAT wrap — atlasing breaks wrap semantics and requires UV rewriting per draw. |
| J3DT v2 with a global index / sidecar manifest | Solves a problem the remap table already solves; invalidates the two existing bundles and the verified converter for zero measured gain. |

---

## 6. Honest scope line

**Implemented today** (`texcache.h/.c`, host-validated, §7):

- Per-level J3DT v1 bundle open (header+records parsed, file kept
  open, payloads read on demand from the file — never whole-file).
- Remap tables: up to 4 bundles open simultaneously, each with its
  own local index space; pool of 3072 entries shared across bundles.
- On-demand per-texture load (full mip chain, using the harness's
  proven level-copy logic on 3DS; byte-exact payload read + checksum
  on host), mip-0-only partial load + upgrade-on-bind for neighbour
  pre-load.
- Residency sets: pin / activate (current) / demote, purge of a whole
  bundle, LRU purge under a configurable byte budget with the §4.3
  victim order.
- Counters: hits, misses, loads, partial loads, upgrades, purges,
  bytes resident, peak bytes resident.

**Not implemented — remains for the real game:**

- **Async loading / DMA.** Loads are synchronous `fread`s. On 3DS a
  miss mid-frame costs SD latency in the frame; the real game needs
  the load queue + GX DMA path (and the harness's miss counter is the
  instrument that will prove whether pre-load hides it).
- **Crossfade.** The cache *permits* two levels co-resident during a
  transition (that's the point of the budget), but no crossfade
  rendering or dual-geometry residency exists yet — geometry streaming
  is a separate lane's problem with the same shape.
- **Neighbour prediction.** No level-adjacency graph exists in the
  harness; `texcache_preload()` is called explicitly. The real game's
  level loader must supply the neighbour (Jak 1's own loader knows
  it; porting that knowledge is game-logic work, not cache work).
- **Per-texture residency classes** (e.g. sky/UI textures that must
  never purge within a level) — the J3DT `load_to_pool` flag (record
  bit0) is the obvious carrier; not wired.
- The module's 3DS path **syntax-compiles cleanly under devkitARM**
  (`arm-none-eabi-gcc -D__3DS__ -fsyntax-only`, verified in this lane;
  the level-copy code is Build 14's proven loader logic). It has not
  been linked into a harness build or run on hardware — the parent
  integrates it into the Build 15 harness for that.

---

## 7. Host validation (what the test proves)

`test_texcache.c` (build: `gcc -DTEXCACHE_HOST texcache.c
test_texcache.c -o test_texcache`) runs against the real bundles in
`phase1/textures/` and asserts:

1. village1 (667), game (346) and combined (1013) bundles open
   simultaneously in separate slots with independent index spaces.
2. **Remap correctness against ground truth:** for every k in
   0..345, the payload checksum of combined record 667+k equals game
   record k; for every k in 0..666, combined record k equals village1
   record k — i.e. the same texture reached through two different
   (slot, local_id) pairs is byte-identical, and different pairs are
   different pool entries.
3. Every village1 texture loads through the cache and its checksum
   matches an independent direct file read computed by the test.
4. Under a 1 MiB budget, streaming 200 village1 textures keeps
   `bytes_resident ≤ budget` at all times, purges occur, and a
   purged texture reloads byte-identically.
5. Pinned GAME entries survive activation switches and purges of the
   current level.

Results are printed by the test run and summarised in the lane report.
