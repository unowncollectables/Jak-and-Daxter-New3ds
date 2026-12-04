# Build 22 — worklog (recovery-completed)

Tree: `phase1/spike2-b22/` (from `spike2-b21`, `BUILD_NUM 21 → 22`).
Evidence dossier: `build22-village2-drain.md`,
`build22-village2-census.md`, `build22-citadel-audit.md`,
`build22-citadel-cast-audit.md`, `build22-flush-spec.md`,
`build22-logretention-spec.md`, `build22-tree-ready.md`.

**Recovery note:** the implementation lane errored on infrastructure
after landing items 1–6 and 8–10 in full and item 7 in part, before
writing this worklog, the test card, or the push staging. This worklog
was written by the recovery lane after a line-by-line audit of the
landed source against the dossier; the two gaps found (item 7) and
item 11 (added by the coordinator mid-recovery) were implemented by
the recovery lane and are marked as such below.

## Audit table (all line numbers are the final tree)

| # | Item | State | Evidence |
|---|------|-------|----------|
| 1 | Fix A — texcache budget trim ~1 MiB below residency | LANDED (lane) | `main.c:3513-3523`: per-bundle `tc_budget = texcache_bundle_total_bytes(1) − 1,048,576` via new `texcache_set_budget()` (`texcache.c:570`); `TEXBUDGET total/budget/reserve` log line. Village2: 3,108,544 − 1,048,576 = **2,059,968 B**. (`TEXCACHE_DEFAULT_BUDGET` stays 16 MiB in `texcache.h:42` — the trim is at the call site, by design.) |
| 2 | F-1 preload reserve | LANDED (lane) | `CAST_RESERVE_BYTES 2073952` (`main.c:3451`) = worst cast 1,549,664 (citadel, cast audit §4) + 524,288 (512 KiB margin); registered at `main.c:3495` via `texcache_set_preload_reserve(…, linearSpaceFree)`; preload latches `reserve_stop` when `free_fn() < reserve` (`texcache.c:506-507`). |
| 3 | F-3 negative cache + miss-retry counter | LANDED (lane) | `TC_REMAP_FAILED (-2)` (`texcache.c:55`); set on pool-alloc and load failure (`texcache.c:278, 291, 459`); `texcache_get` serves the miss from the marker and counts `fail_binds` (`texcache.c:436-441`); bypass attempts count `miss_retries` (`texcache.c:272-274`); counters exposed via `texcache_miss_retries()/texcache_fail_binds()` and the `TexCacheStats` fields (`texcache.h:84-88`). |
| 4 | F-2 success counting | LANDED (lane) | `CAST loaded=n/N` (`main.c:3562`), `TEX resident=r/N` (`main.c:3531`), `textures_loaded = (act > 0)` from `texcache_activate()`'s return (`main.c:3528`; was unconditional), open-failure path also clears it (`main.c:3503`). Characters progress counts successes via `castLoadedSoFar()` in `loadProgress()` (declared `main.c:447`, defined `main.c:1321`). |
| 5 | Flush gating (Lane C option c) | LANDED (lane) | `log_flush_load` flag + conditional `fflush` in `logLine()` (`main.c:415, 437-438`); toggles around the `loadLevelData()` call (`main.c:3960-3962`) and in `printStats(final=true)` with save/restore (`main.c:2735-2737, 2848`); boot-header `fflush` (`main.c:3921`); flight regime byte-identical to Build 21's buffered discipline. Exactly flush-spec §4. |
| 6 | Log retention (registry class 67) | LANDED (lane) | `EXIT clean` + `fflush` before `fclose` (`main.c:3978-3980`); preserve-on-next-launch: chunked marker scan (`scanFileForMarker`, `main.c:3796`), rename to `sdmc:/jakp0-s2-log-crash.txt` before the truncating `fopen` (`main.c:3862-3876`), header note (`main.c:3895`). Per `build22-logretention-spec.md`. |
| 7 | Fix C — INITSTEP series | **PARTIAL (lane) → completed by recovery** | Lane landed 4 captures: gfx (`main.c:3902`), c3d (`main.c:3905`), scan (`main.c:3908`), texcache (inside `loadLevelData`, `main.c:3490`). Missing per the drain spec (§4/§5: capture "as the first statement of main()" and at each init step): the pre-init baseline and the post-`bootGfxInit` step. Recovery added `initstep_pre` as the first statement of `main()` (`main.c:3821`, emitted `main.c:3899`) and `initstep_bootgfx` after `bootGfxInit()` (`main.c:3854`, emitted `main.c:3911`). Series is now pre/gfx/c3d/scan/bootgfx/texcache. |
| 8 | I-2 — lmax probe + stage heap probes | LANDED (lane) | `linearLargestBlock()` halving probe (`main.c:455-468`); `lmax=` on the `merc LOADFAIL` line (`main.c:1406`); `stageProbe()` logs `lfree`+`vfree` at Geometry/Textures/Characters boundaries (`main.c:3476, 3545, 3566`). |
| 9 | I-3 — FB canary | LANDED (lane) | `FB bottom=0x…` at boot (`main.c:3917`, address captured `main.c:3832`); `fbChecksumBottom()` rows 0–5 (`main.c:478-491`); `FBCK <stage> sum=…` emitted by `stageProbe()` at each load stage. |
| 10 | I-5 — first-frame brackets | LANDED (lane) | `flightLoop()` frame counter; flushed `FRAME{n} begin/rendered/end mretry=… fbinds=…` at frames 0, 1, 2, 5, 10 around `C3D_FrameBegin`/`sceneRender`/`C3D_FrameEnd` (`main.c:3650-3690`). |
| 11 | Registry class 38 — stale Char anim state across levels | **MISSING (not in lane's brief) → implemented by recovery** | See below. Registry: `~/workspace/programme-support/bug-class-registry.md` §38; audit: `~/workspace/programme-support/audit-class38.md` §2.2/§2.3. |

## Item 11 — class 38 fix (recovery-implemented)

`unloadLevel()` freed `ch->tq` without NULLing it and never reset
`anim_loaded`/`K`/`frames`; `fm_frame[]` was never freed or reset
anywhere. On a second level, a char whose merc loaded but whose
`.j3da` failed would skin from its predecessor's freed, likely-reused
`tq` block (`composeBonesFor` gates on `anim_loaded` alone), and a
fixed-matrix clip could be posed by the previous char's `fm_frame`
matrices. First level was safe (boot-zeroed statics); no log proves
it ever fired — a loaded gun on the level-transition path.

Fix (`unloadLevel`, `main.c` char loop, now ~3398-3445): for **every**
char slot (no longer gated on `ch->loaded` for the anim block) —
`free(ch->tq); ch->tq = NULL; free(ch->fm_frame[0/1]);
ch->fm_frame[0/1] = NULL; ch->fm_have_fixed[0/1] = false;
ch->anim_loaded = false; ch->K = 0; ch->frames = 0;`. The merc-buffer
frees keep their existing `loaded` gate (safe: overwritten before use,
per the audit). A failed anim load on a later level now lands on the
identity/bind-pose path.

## Constants + arithmetic

- Fix A budget (village2): 3,108,544 (resident, drain §1) −
  1,048,576 (1 MiB) = **2,059,968 B** → 1,140,352 B free at warrior,
  773,076 B headroom after all 9 chars (drain §4).
- F-1 reserve: 1,549,664 (citadel full cast: 5×131,908 babak +
  155,096 assistant + 4×31,312 cages + 129,010 bluesage + 157,626
  redsage + 159,174 yellowsage + 163,970 green sage) + 524,288
  (512 KiB) = **2,073,952 B**.
- Flush cost (flush-spec §2): ~122 flushes / ~15 physical sector
  writes per citadel load; flight cost unchanged.

## Build + binary verification (recovery, from the built artifacts)

- Clean rebuild after the recovery edits: `make clean && make`,
  **exit 0**, only the pre-existing warnings (strncpy truncation,
  unused `mRotPivot`, linker GNU-stack note); Makefile heap patch
  fired (`33554432 -> 50331648`).
- **BUILD_NUM = 22 at all three banner sites**, from
  `arm-none-eabi-objdump -d spike2-b22.elf` with format strings
  resolved through the literal pools into `.rodata`:
  - printStats printf: `mov r1, #22` @0x104078 → `bl printf`
    @0x104080; pool @0x10443c → 0x135774
    `"\x1b[1;0HJakP0-Build %d  spike2\n"`
  - log-header snprintf: `mov r1, #320` + `mov r3, #22` @0x106ab8;
    pool @0x106e28 → 0x135e08 `"JakP0-Build %d\n"`
  - LEVEL SELECT printf: `mov r1, #22` @0x106d8c (right after
    `bl consoleClear`) → `bl printf` @0x106d94; pool @0x106e50 →
    0x135f10 `"JakP0-Build %d -- LEVEL SELECT\n"`
  - No stale banner: the only `#21`-family mov in the disassembly is
    `#211` inside libc `__s2b`, unrelated.
- **.3dsx header words** re-read from the shipped binary:
  `__heap_size` = **25,165,824** (24 MiB) ✓,
  `__linear_heap_size` = **50,331,648** (48 MiB) ✓.
- Final binary: `spike2-b22.3dsx` 269,608 B.

## Azahar verification — BLOCKED on infrastructure

Staged the packaged build into Azahar's SDMC
(`3ds/JakP0-Build22.3dsx` + `jakp0/` data + `autofirst=1`,
`bench_seconds=20` test config) and attempted one launch. The
emulator binary itself fails to start on this VM:
`azahar: error while loading shared libraries: libOpenGL.so.0:
cannot open shared object file` — the library is absent from the
system paths and from the AppImage bundle (checked directly).
**No Azahar step ran**: boot/selector smoke, Lane C kill-test
(mid-load kill → `\n`-terminated, non-32768-multiple log), and the
retention pair are all **hardware-only** for this build (they are
covered on the test card: the Citadel hang protocol + the
crash-log preservation note). Not retried — the failure is a missing
system library, not a build defect.

## Package audit

- Pre-recovery zip vs Build 21 zip: data entries byte-identical
  (CRC), only the `.3dsx` differed — but the zip predated the
  recovery source fixes, so it was **repackaged** from
  `builds/sdcard-b22/` with the rebuilt binary.
- Post-repackage CRC comparison vs `jakp0-build21-sdcard.zip`:
  **every data entry byte-identical; the only differing entry is
  `3ds/JakP0-Build22.3dsx`** (CRC 1121538984, 269,608 B), and the
  zipped `.3dsx` is SHA-256-identical to the verified tree binary.

## Docs / staging

- Test card: `builds/TEST-CARD-BUILD22.md` (Rock Village first —
  `CAST loaded=9/9` is Fix A's verdict; Sandover eyes checks;
  Lavatube GEOFAIL still expected; Citadel last with the hang
  protocol + preserved-crash-log note).
- `phase1/hardware-verdict-build5.md`: **left alone** — its Build 22
  references (budget trim, init-step trace, FB canary, F-1 reserve
  subsuming the I-4 capped preload) all match the audited final
  state; nothing contradicts them.
- Push staging: `~/workspace/repo-push/jak-build22.paths-nul`
  (snapshot method, not pushed).
