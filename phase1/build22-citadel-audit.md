# Build 22 — Citadel audit (Lane B, host-side)

Dec 4, 2026. Source audited: `phase1/spike2-b21/source/` (`main.c`,
`texcache.c/.h`). Evidence: Nate's Build 21 log
`jakp0-s2-log-07a42407.txt` + his hardware photo of the bottom screen.

## 0. Evidence reconciliation (log vs screen)

- The log file is exactly 458,752 B = 14 × 32,768. `main()` sets a
  32 KB stdio buffer (`main.c:3582`, `setvbuf(logFile, NULL, _IOFBF,
  32768)`) and `logLine()` never flushes (Build 4 hitch fix,
  `main.c:408ff`). The file therefore ends exactly on a flush
  boundary, mid-line, at `LOADPROGRESS Textures 1104/1` (of 1216).
- The screen ran ahead of the file. The unflushed window (≤32 KB,
  in practice the tail of the buffer) covers: textures 1104→1216,
  all 14 character-load attempts, the per-level config/merc log
  lines, and the death. Nothing in that window can be recovered
  from the log; the photo is the only record of it.
- Photo (verified by reading the image): top screen dark; bottom
  screen is full rainbow static with vertical banding EXCEPT one
  clean black line at console row 21 reading
  `Characters 14/14 (100%)`. That line is `loadProgress()`'s
  `printf("\x1b[21;0H…")` (`main.c:535`), rewritten on every
  progress present — so the console framebuffer base address is
  intact and the row-21 writer still worked at 14/14; everything
  the console does NOT repaint was already garbage by then.
- Correction to the brief: the bottom framebuffer does **not**
  live in VRAM in this build. `gfxInitDefault()` is
  `gfxInit(GSP_BGR8_OES, GSP_BGR8_OES, false)` (libctru `gfx.h`;
  confirmed in the installed `gfx.o`: `vrambuffers=false`), so
  both LCD framebuffers are allocated from the **linear (FCRAM)
  pool** — the same pool as geometry, textures and cast. VRAM is
  6 MiB (`OS_VRAM_SIZE 0x600000`) and in this harness holds the
  C3D render target only. This correction matters: it puts the
  framebuffer in the pool that citadel exhausts (§1).

## 1. The shared linear pool — the arithmetic that convicts

Everything below draws on ONE pool, whose free space at every
level entry in this log is `lfree=31,660,032`
(`HEAP level=citadel`, log line 2569; identical at village2 entry):

| consumer | mechanism | bytes |
|---|---|---|
| Citadel geometry, 17 chunks | `linearAlloc` verts + indices, `loadRealData()` `main.c:788-789` | 832,704 verts × 32 B = 26,646,528; 666,996 tris × 3 idx × 2 B = 4,001,976; **total 30,648,504** |
| Citadel textures, 1,216 | `C3D_TexInit{,Mipmap}` via `texcache.c:entry_load()` — in this citro3d, `C3D_TexInit` passes `onVram=false` (`c3d/texture.h:94-105`) and `C3D_TexInitWithParams` allocates with `linearAlloc` (verified in the installed `libcitro3d.a` `texture.o`, branch at +0x248) | payload **8,798,944** (conversion.md §3; C3D-allocation estimate from the manifest: 8,788,992) |
| Citadel cast, 14 rows | per char `linearAlloc` idx + pos (12 B/v) + sbuf (20 B/v), `loadMercFor()` | ≈1.3–2 MB (babak alone: 3,545 v → ~113 KB + indices; 14 rows of that class) |

- Geometry alone leaves 31,660,032 − 30,648,504 = **1,011,528 B**.
  Cumulative citadel payload (manifest.csv, in FR3/load order)
  crosses 1,011,528 B at **texture index 81** (`citadel-vis-tfrag`,
  cum. 1,055,968 B) — earlier in practice, since `linearAlloc`
  rounds to 0x80 and C3D mip totals differ slightly. From roughly
  texture ~80 onward, every `C3D_TexInit` in the preload fails.
- Geometry + textures alone = 39,447,448 B > 31,660,032 B pool:
  **over by 7,787,416 B before the cast allocates a byte.** Full
  citadel residency is impossible in the current design, at any
  budget setting.
- Why village2 survived (log lines 1703, 1757, 2536): geometry
  759,371×32 + 590,437×3×2 = 27,842,494; textures resident
  3,108,544; total 30,951,038 < 31,660,032, leaving 708,994 B —
  and even then its cast ran the pool to `lfree=91776` and three
  characters failed gracefully (`merc LOADFAIL … alloc-sbuf`,
  lines 1749-1754). Village2 is the same failure, 7.8 MB short of
  the cliff. Citadel is the first level over it — not because of
  the pool-entry cap: `TEXCACHE_MAX_ENTRIES` is 3072
  (`texcache.h:42`), citadel needs 1,216, and the legacy loader's
  1024 cap (`MAX_TEXTURES`, `main.c:861`) is not on the citadel
  path at all (citadel uses texcache, level table `main.c:3219`).
- The 16 MiB texcache budget never binds: it is accounting over
  `data_bytes` of *successful* installs (`texcache.c:enforce_budget`
  runs only after a successful install). Physical exhaustion
  arrives at ~1.0 MB resident, ~15 MB before the budget would
  purge anything. The streaming design's own verdict
  (conversion.md §3) assumed the texture cache would live in
  linear memory *with purge/streaming*; the integrated texcache
  instead preloads everything (`texcache_activate` →
  `texcache_preload(slot, false)`) on top of fully-resident
  geometry, which is the one combination the design's numbers
  do not support.

## 2. Symptom 1 — the rainbow static

**Disposition: pool exhaustion convicted; the exact byte-writer
that paints the framebuffer is NOT convictable host-side.**

What is convicted:

- The bottom framebuffer is a linear-pool allocation (§0), made
  at `gfxInitDefault()` (`main.c:3556`) before `consoleInit
  (GFX_BOTTOM, NULL)` (`main.c:3557`). Citadel's load is the
  first load in the session that drives that pool to zero
  (§1) — village1 (legacy path, smaller), village2 (709 KB
  spare) and the failed lavatube load in the same session all
  left the bottom screen clean, and static is present by the
  Characters stage of citadel. The onset tracks pool exhaustion,
  not a code path village2 doesn't also run.
- The photo's structure supports "framebuffer memory content
  replaced, console writer intact": row 21 (the only row
  `loadProgress` repaints, every ~120 ms) is clean black with
  correct text; all other rows — which the console last wrote
  at selector time and never repaints during a load — are
  tiled-texture-like garbage. A wrong FB base or a broken
  console would garble row 21 too.

What was checked and cleared host-side:

- No harness code writes the bottom framebuffer except libctru
  console output (`printf`/`consoleClear`). `uiPresent()`
  (`main.c:458`) renders only to `boot_target`, bound to
  `GFX_TOP` (`main.c:580`); it never touches the bottom screen
  directly — the brief's "progress path writes the console FB"
  suspect is cleared as a *direct* writer (its `C3D_FrameEnd`
  does present/swap, which is how the corrupted FB kept being
  displayed, not how it was written).
- `linearAlloc` itself fails cleanly: libctru's MemPool
  `Allocate` returns NULL on exhaustion (verified in the
  installed `linear.o`); it does not wrap or alias live blocks.
- Every load-path `linearAlloc` in the harness is NULL-checked
  (`loadRealData`, `loadMercFor`, `buildCellPartition`), and
  `entry_load()` checks `C3D_TexInit`'s return before touching
  `tex->data` (`texcache.c:138-141`).
- The one userspace memcpy into a texture allocation,
  `entry_load()`'s level-0 copy, is sized by texcache's
  stored-dims math while the allocation is sized by citro3d's
  pad-dims math — a real formula-split worth fearing — but a
  full manifest sweep shows **zero** level-0 size mismatches
  across all 1,216 citadel records (and all 737 village2
  records), and the mip copies are guarded by an equality check
  against `C3D_TexCalcLevelSize` (`texcache.c:165`). Cleared
  for this bundle.

So the writer is below the harness: a citro3d/libctru/GSP
allocation or transfer behaving badly at/after pool exhaustion
(e.g. an allocation that lands adjacent to/over the FB region
once the MemPool is fully consumed, or a display/GPU transfer
programmed from a failed allocation). Source alone cannot
separate those. **Discriminator for Build 22:** log the bottom
FB address (`gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, …)`) and a
checksum of a console-owned FB region (e.g. rows 0–5) at boot
and after every load stage, plus `linearSpaceFree()` at the
same points and the index of the first failed `C3D_TexInit`.
If the checksum first changes in the same stage where TexInit
starts failing (~texture 80) while the FB address is unchanged,
the writer is a pool-adjacent overwrite at exhaustion; if the
address changes, it is a GSP/FB reconfiguration. A capped
preload A/B (§4, I-4) confirms pool-causation in one run.

## 3. Symptom 2 — death after Characters 14/14

**Disposition: the precondition is convicted (nothing left to
load the cast with, and every failure is silent); the hang
itself is NOT convictable host-side — but two of the brief's
three candidates can be ruled down, and "14/14" does not mean
what it appears to mean.**

- **"14/14" is attempts, not successes.** `texcache_preload`'s
  progress counts entries *processed* (resident, skipped or
  failed — `texcache.h` documents this), and
  `setupCharsCitadel()` calls `loadProgress("Characters", …)`
  after each row regardless of `loadMercFor`'s return
  (`main.c:2461ff`). Likewise `loadLevelData()` discards
  `texcache_activate()`'s return and sets
  `textures_loaded = true` unconditionally (`main.c:3349ff`).
  On the §1 arithmetic, the expected on-device reality behind
  the photo is: ~80 textures resident, ~1,136 failed; cast rows
  failing at `alloc-src-idx-draws`/`alloc-pos` with `lfree≈0`
  (the village2 pattern, lines 1749-1754, but from the first
  row). The corresponding `merc LOADFAIL` lines were written —
  into the unflushed 32 KB that was lost (§0).
- **Cast skinning/animation as the killer: ruled down.** All
  citadel rows already carry `apply_mtx=false`,
  `fold_invmain=false` in source (`main.c:2360-2361`) — the
  green-sage 1.5× trap (cast-integration.md §3) is disarmed in
  Build 21, not live. And every consumer of a character
  (`drawAllChars`, `printStats`, `unloadLevel`) guards on
  `ch->loaded`; characters that failed to load are skipped,
  exactly as village2's three failed rows were skipped for
  1,791 frames. A failed citadel cast, by itself, flies.
- **Linear-pool collapse as the *direct* killer: ruled down as
  a sufficient cause, by the village2 counterexample.** Village2
  ended its cast load at `lfree=91776` with failed rows and
  flew. Citadel differs in degree (pool at ~0 from texture ~80,
  not from cast row 5), not in kind — *unless* the first flight
  frame needs a linear allocation village2's didn't. Candidates
  in that class are inside citro3d (command-buffer growth under
  `C3D_FRAME_SYNCDRAW`, first bind of a resident texture), not
  in harness source.
- **First-frame texcache miss-storm: a real, priced contributor,
  not proven to be the hang.** Geometry draws reference 82
  distinct tex_ids (9–279, conversion.md §1); most are
  non-resident. `texcache_bind` → `texcache_get` →
  `entry_install` has **no negative caching**: every bind of a
  missing texture, every frame, re-runs `entry_load` — a
  `malloc` + SD `fread` of the full payload + a failing
  `C3D_TexInit`. At 288 draws/frame that is up to ~200 SD reads
  per frame before the frame can complete. That can look like
  a hang for a long time; whether it is a *permanent* hang
  (GPU sync wait in `C3D_FrameEnd` on a frame that never
  completes cleanly, vs merely seconds-per-frame) cannot be
  decided from source or from the surviving log.
- What the first frame would have shown, had it completed:
  geometry with checker/texture mix, no cast — i.e. the death
  is at the load→flight transition or in frame 0's submission,
  after the last `loadProgress` present. The top screen's
  darkness is consistent with "no flight frame ever presented"
  (the last presented top frame was the 100% loading bar panel;
  the photo's top screen is dark, not the bar panel — which
  itself hints at least one swap/clear happened, or the panel
  was cleared by a `C3D_RenderTargetClear` whose frame never
  finished presenting).

**Discriminator for Build 22:** flush-per-stage markers (§4)
bracketing: end of texture preload (with true loaded count),
each character row (loaded flag + `lfree`), end of
`loadLevelData`, `sceneInitFlight` exit, and frames 0, 1, 2, 5,
10 with markers around `C3D_FrameBegin` / `sceneRender` /
`C3D_FrameEnd` on frame 0 only, plus a per-frame texcache
miss-retry counter. The last marker standing names the hanging
call; the miss counter separates "permanent hang" from
"seconds-per-frame miss-storm".

## 4. Build 22 list

### CONVICTED-FIX

- F-1 **Stop preloading citadel textures into the linear pool on
  top of resident geometry** — geometry 30,648,504 B + textures
  8,798,944 B exceeds the 31,660,032 B pool by 7,787,416 B
  before the cast (§1). Preload must become budget-by-`linearSpaceFree`
  (purge-on-alloc-failure / bind-on-demand), or geometry
  residency must shrink (geo2/geo3 LOD: −34%/−76% of tie tris,
  conversion.md §1) — pick one in Build 22; the current
  combination cannot work at any texcache budget.
- F-2 **Make load failures loud and counted** —
  `texcache_preload`/`entry_install` failures are swallowed,
  `loadLevelData` discards `texcache_activate()`'s return and
  sets `textures_loaded=true` unconditionally (`main.c:3349ff`),
  and both progress bars count attempts, not successes
  (`texcache.h` progress contract; `main.c:2461ff`). Log and
  show *loaded* counts; a stage that loaded <100% must say so
  on screen and in the log.
- F-3 **Negative-cache failed textures in texcache** — a failed
  `entry_install` leaves `remap=-1`, so `texcache_bind`
  re-attempts a malloc + SD fread + `C3D_TexInit` on every bind
  of that id, every frame (§3). Mark the entry failed-resident
  (checker) until its bundle is purged/reloaded.

### INSTRUMENT

- I-1 **Flush-per-stage logging during loads** — `fflush(logFile)`
  (or `setvbuf(…, _IONBF)` scoped to the load) at each stage
  boundary: geometry done, texture preload done, each character
  row, `loadLevelData` exit, frames 0/1/2/5/10. Cost, honestly:
  a full session log is ~2,600 lines (~110 per level load);
  flush-per-*line* during loads only is ~110 small SD writes
  per load, ≈1–5 ms each on this card — under half a second
  per load, and zero cost in the flight loop if load-scoped.
  This single change would have kept the entire citadel death
  window (§0).
- I-2 **Stage-boundary heap probes** — log `linearSpaceFree()`
  and `vramSpaceFree()` after geometry, after texture preload,
  after the cast, and a largest-contiguous-block probe
  (descending trial `linearAlloc`+`linearFree`, stage
  boundaries only) to separate total exhaustion from
  fragmentation. Evidence: §1 arithmetic predicts lfree≈0
  after textures; Build 21 only logged it at level entry.
- I-3 **Framebuffer canary** — log bottom-FB address
  (`gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, …)`) at boot and a
  checksum of console rows 0–5 after every load stage (§2
  discriminator: first stage where the checksum moves, vs the
  first failed TexInit index, names the static's writer class).
- I-4 **Capped-preload A/B switch** — a config/selector variant
  that preloads only the first N=64 citadel textures (all
  allocatable: cum. payload < 1,011,528 B) and skips the rest:
  if the static and the death both vanish, pool exhaustion is
  confirmed as the single root cause in one hardware run.
- I-5 **First-frame brackets + miss counter** — flushed markers
  around frame 0's `C3D_FrameBegin`/`sceneRender`/`C3D_FrameEnd`
  and a per-frame count of texcache miss-retries (§3
  discriminator: permanent GPU-sync hang vs miss-storm crawl).

## 5. Bottom line

One root cause is convicted for the *conditions* of both
symptoms: citadel is the first level whose geometry + textures
do not fit the single linear pool everything — framebuffers
included — lives in, and the loader's failure handling hides
that completely (progress bars at 100%, `textures_loaded=true`,
cast "14/14") while the pool sits at zero. The static's exact
writer and the hang's exact call are below the harness's source
surface; I-1…I-5 are designed so Build 22's log names both in
a single flight, and F-1…F-3 are worth landing regardless of
what the instrumentation returns.
