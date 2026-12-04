# Build 23 worklog — B22 + lavatube residency, plus class-44/59 fold-ins

Dec 4, 2026. Tree: `phase1/spike2-b23/` (copied from `spike2-b22/`
source + Makefile + patch_linear_heap.py; BUILD_NUM 22 → 23, the
one-line define all three banner sites consume).

## Merge

The lavatube delta (`phase1/lavatube-implementation-status.md` §7)
is confined to `source/main.c` (verified: `diff -rq` of
spike2-b21 vs spike2-lavatube shows main.c as the only differing
runtime file; its texcache.c/h are byte-identical to b21's, so
B22's texcache — budget trim, CAST_RESERVE preload reserve,
TC_REMAP_FAILED negative cache — carries over untouched).

Three-way merge (base b21, ours b22, theirs lavatube) of main.c:
**one conflict**, at the flight-loop frame top, where B22's I-5
FRAME brackets and lavatube's `geoWindowUpdate(t)` call insert at
the same anchor. Resolution keeps both, brackets first, then the
window update, both before `C3D_FrameBegin`. Everything else
auto-merged. Semantic checks on the merged file:

- `loadRealData()` dispatches to `geoWindowLoad()` only when
  `cfg_window_active`; the standard path (incl. the TEXBUDGET
  trim block and cast-reserve preload in `loadLevelData`) is
  B22-verbatim for village1/village2/citadel.
- `unloadLevel()` carries B22's class-38 anim-state resets AND
  lavatube's `geoWindowClose()` (arena freed once, `fr_far`
  restored to 900).
- Level table: lavatube row `window=1, farclamp=600`; all other
  rows `window=0`. MAX_CHUNKS 128. GEOMISS counters and the
  window STAT/FINAL line present.
- Marker census (merged vs each parent): every B22 feature
  string (TEXBUDGET, CAST_RESERVE_BYTES, log-crash retention,
  INITSTEP ×6, FBCK, FRAME brackets, lmax) and every lavatube
  feature (geoWindowUpdate ×2, geomiss ×7, fr_far ×9, farclamp)
  present at the parent's count or better.

## Fold-ins landed in B23 (beyond the original brief)

1. **Class 44 — exit-path teardown** (programme-support/
   audit-class44.md §3.3). `EXIT clean` was written at the old
   main tail BEFORE `appExit()`/`C3D_Fini()`/`gfxExit()`, each
   an unbounded `gxCmdQueueWait(-1)`/VBlank wait — a teardown
   hang would have been classified clean by B22's retention
   scan and its log destroyed. Now: the tail computes
   `parked = !aptMainLoop()`; parked exits skip all three steps
   with flushed `TEARDOWN SKIPPED … (parked)` lines, then write
   the marker; voluntary exits run the full teardown bracketed
   by flushed `TEARDOWN begin / appExit done / C3D_Fini done /
   gfxExit done` lines, and `EXIT clean` is written only after
   `gfxExit()` returns, log closed last.
2. **Class 59 — config-default drift** (programme-support/
   audit-class59.md §4.1/4.3/4.4). `cfg_bench_seconds` compiled
   default 0 → **90** (0 remains the explicit config opt-out);
   the loadConfig header comment now enumerates all 18 keys and
   the selector-override split; the shipped config.txt header
   was rewritten for Build 23 (lists cull/window/farclamp,
   drops the stale "Build 17" title). The audit's window/
   farclamp doc drift is closed by the merge itself — both keys
   are mainline in B23.

## Hardware budget check (B22 verdict flag)

B22 hardware proved the effective linear pool is **31,660,032 B
free at level entry** — the 48 MiB header never materialises.
Lavatube's B23 residency priced against that, not Azahar's pool:

| Term | Bytes |
|---|---:|
| Window slot arena (one linearAlloc at window open) | 20,971,520 |
| Lavatube texcache payload (≈ its .j3dt, 1,379,336 B; village2's payload/file ratio was 3,108,544 / 3,164,584) | ~1,370,000 |
| Lavatube cast, 5 members (merc sbuf + anim state) | ≤ ~1,000,000 |
| **Total** | **~23,350,000** |
| **Headroom vs 31,660,032** | **~8,300,000** |

The arena's own peak residency in the lavatube lane's Azahar
run 5 was 19,773 KiB of the 20,480 KiB arena. **No arena resize
needed for the real pool.** (Azahar granted the window its
larger pool; the fit above is the hardware arithmetic.)

## Verification (from the shipped binary)

- Clean rebuild, exit 0; only the known pre-existing warnings
  (strncpy-truncation, GNU-stack note). Heap patch fired.
- BUILD_NUM 23 at all three banner sites (objdump, B22 method):
  printStats printf `mov r1, #23` → `bl printf`; log-header
  snprintf `mov r1, #320` + `mov r3, #23` → `bl snprintf`;
  LEVEL SELECT printf `mov r1, #23` after `bl consoleClear`.
  Remaining `#23`/`#22` immediates are libc internals.
- .3dsx header words re-read: `__heap_size` = 25,165,824,
  `__linear_heap_size` = 50,331,648 (unchanged from B22).
- `cfg_bench_seconds` initial value in .data = 90.
- All 7 TEARDOWN strings present in the ELF.
- Final binary: `spike2-b23.3dsx` 277,904 B, SHA-256
  fd7c204b… (staged copy in the sdcard package is identical).

## Azahar smoke

See the report summary: the VM's Azahar instances are heavily
contended this shift (multiple crews); outcome recorded in
phase1/spike2-b23/azahar-run/. The window code itself carries
the lavatube lane's own Azahar proof (run 5: load + flight,
zero GEOMISS) from its tree; B23's hardware run is the verdict
for the merged binary.

## Package

`builds/jakp0-build23-sdcard.zip` = Build 22's package with
exactly three deltas: `3ds/JakP0-Build23.3dsx` (replaces
Build22), `jakp0/lavatube-full-shrub-geo0.bin` (re-tiled
bundle, 41,715,096 B, replaces the 50,787,096 B whole-level
bundle), and `jakp0/config.txt` header text (class-59 doc fix;
the values — repeat=1, bench_seconds=90 — are unchanged).
Card: `builds/TEST-CARD-BUILD23.md`. Push paths staged at
`~/workspace/repo-push/jak-build23.paths-nul` (not pushed).

## Addendum — CIA packaging + pool experiment (later directive)

After the merge/fold-in build above, Nate directed the CIA
switch (Jak was the only port still on .3dsx — historical
Phase 0 tooling, no technical reason; the FBI-alignment audit
had already recommended the wrap). It landed IN Build 23:

- **Frozen identity: UniqueId 0x4A4D0, ProductCode CTR-P-JAK1,
  TitleId 0x0004000004A4D000 — chosen once, never moves again.**
  Version 23.0.0 via `-ver 23552` (23 << 10; the makerom major
  field). Parsed back from the shipped CIA's TMD: title ID and
  version 23.0.0 both exact; product code present in the NCCH
  exheader. CIA: 224,704 B, SHA-256 b3475c63…
- **Exheader spec** (`phase1/spike2-b23/jak-178.rsf`, the
  shared Sam/JK template verbatim except identity): MemoryType
  Application, SystemMode 80MB, **SystemModeExt 178MB**,
  CpuSpeed 804MHz, EnableL2Cache, CanAccessCore2. The CIA ELF
  carries the same 48 MiB linear-heap request as the .3dsx
  (crt0 words patched under the same guards), so the only
  changed variable is the grantor: title exheader vs Homebrew
  Launcher. **The experiment: B23's INITSTEP / level-entry
  lfree vs Build 22's 31,660,032.** Budgets (texcache trim,
  cast reserve) are deliberately unchanged in this build; if
  the CIA reads materially higher, the re-statement rides the
  next build with the evidence.
- **Data root:** all 84 `sdmc:/jakp0/` references →
  `sdmc:/jak3ds/` (config, bundles, cast; verified 0 stale in
  the shipped ELF). Logs moved with filenames kept:
  `sdmc:/jak3ds/jakp0-s2-log.txt` (+ `-crash`). Selector
  unchanged (it scans the new root). Build recipe recorded in
  `phase1/spike2-b23/build-cia.sh` (Sam Build 0 pattern:
  smdhtool icon, makerom, no banner).
- **Revised package:** `builds/jakp0-build23-sdcard.zip`
  (59,130,569 B) = `JakP0-Build23.cia` at root + `3ds/
  JakP0-Build23.3dsx` fallback (final binary SHA-256
  20691d79…, re-verified after the path change: three banner
  sites at #23, heap headers OK) + `jak3ds/` data tree.
  CRC diff vs Build 22's zip (per basename): only-in-B23 =
  the .cia + Build23 .3dsx; changed = config.txt (header text
  only) + lavatube bundle (re-tiled); **39 data files
  byte-identical**.
- **Azahar outcome, stated plainly:** two B23 smoke attempts
  (pre- and post-fold-in binaries) produced no harness log —
  Azahar's front-end started but the app never ran within the
  wall budget under this VM's multi-crew contention. Packaged
  anyway per the brief; hardware is the verdict.
