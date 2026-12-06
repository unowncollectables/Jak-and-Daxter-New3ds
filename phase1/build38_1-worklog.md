# Build 38.1 worklog — B38.0 launch crash: toolchain drift in libctru's heap setup

Tree: `phase1/spike2-b38_1/` (copy of spike2-b38; the B38 instrument —
GXCAP/GXCAL/GXAB/GXEYE — is untouched). Stamp **38.1.0** (same title
0x0004000004A4D000; major 38 = the B38 line, minor 1 = this fix).
Package `builds/jakp0-build38_1-sdcard.zip`, card
`builds/TEST-CARD-BUILD38_1.md`. B38.0's tree/zip stay as records;
the 38.0 zip must not be used.

## The crash

Nate installed B38.0's CIA; launch crashed before the first log line.
Luma dump (`f55de193…dmp`, exception type 2, svcBreak): pc 0x127634 =
`svcBreak`, lr 0x1271bc, which in B38.0's own ELF is the instruction after
`bl svcBreak` at 0x1271b8 — the failure branch of the **first
`svcControlMemory` in `__system_allocateHeaps`** (the application-heap
commit, at 0x1270c4), i.e. before `main()`.

## Root cause — CONFIRMED (but not the one first guessed)

The dump's registers carry the proof: r3 = **0x09089000** (≈144.5 MiB),
the app-heap size at the failing commit, and the resource-limit commit limit
read from the dump is 0x0B200000 (178 MB). Arithmetic: `remaining = grant − already committed` =
0x0B089000; libctru 2.7.0's auto split (both sizes 0, which they are — see
below) gives linear = 32 MiB, heap = remaining − 32 MiB = 0x09089000. **The
kernel's application-heap window is 0x08000000..0x0E000000 = 96 MiB**; a
144.5 MiB commit is refused → svcBreak.

Why B36 survived: the 2.7.0 *release* (pacman `libctru-2.7.0-1`, what this box
links) has no clamp to the heap window. Upstream added it after the release
— libctru commit **5290d64 (2026-10-23) "allocateHeaps: clamp app heap to
heap VMA area size"**: heap capped at 96 MiB with the excess moved to the
linear heap. B36's ELF embeds `/home/hatch/workspace/toolchain/src/libctru`
and `.../src/citro3d` (source-built on Muse's machine) and its
`__system_allocateHeaps` disassembly contains the `0x6000000` clamp; B38's
embeds `libctru-2.7.0` / `citro3d-1.7.1` and has none. The first-draft
hypothesis (a resource-limit-logic change; `cmp r0,#0` → `cmp r0,r4`) was
disassembly noise: r4 is 0 there; the real difference is the missing clamp
branch (147 vs 120 instructions).

Two corollaries worth recording:
1. **B36's real heap split on hardware was heap 96 MiB / linear ≈ 80.5 MiB**
   (auto mode + clamp), consistent with B23's measured 82.7 MB level-entry
   linear free. The "48 MiB linear heap" crt0-word patch (`patch_linear_heap.py`,
   build-cia.sh's ELF edit) **has never applied to CIAs**: the crt0 words at
   .text+0x10/0x14 are never read (`ClearMem` zeroes bss; `__ctru_heap_size` /
   `__ctru_linear_heap_size` are bss weak symbols, zero at allocateHeaps).
   The patch is dead for the CIA (and the .3dsx path uses the loader, not
   this code); it is left in place, unchanged.
2. **The emulator could not have caught it.** Azahar's grant is its own
   (`HEAPGRANT remaining=128,729,088` in the smoke below, not 178 MB) and it
   does not enforce the 96 MiB window; in the B38.0 smokes the linear heap
   was 32 MiB (`lfree=27.7 MB`) — a second, silent behaviour change
   (hardware B36 ≈ 80 MB) that would have starved lavatube/citadel had the
   launch not crashed first.

## Fix (two layers, both byte-checked)

1. **Same libctru/citro3d as B36.** Built from upstream into a private prefix
   (the shared `/workspace/devkitpro` is untouched): libctru master
   `0347d0d` (contains 5290d64) and citro3d master `9f21cf7` →
   `tools/ctru-b36-prefix/{include,lib}` (+ `COMMITS.txt`; sources cloned at
   `tools/ctru-src/`, rebuilt with `make` there). Build with
   `make CTRULIB=/workspace/jak-3ds-port/tools/ctru-b36-prefix`.
   **Verification:** `nm -S --defined-only` over the CIA ELFs, B36 vs B38.1:
   of the symbols present in both, **no libctru/citro3d symbol differs in size**
   (B38.0 vs B36: ~60 library symbols differed — e.g. `C3D_FrameEnd`,
   `C3D_RenderTargetCreate`, `C3Di_RenderQueueInit`, `aptInit`, `hidInit`,
   `gxCmdQueueWait`, `linearMemAlign`, `vramMemAlignAt`, `threadCreate`,
   `__system_allocateHeaps`, `archive_*`, `sdmc_statvfs`, `con_write`,
   `LightLock_Lock`, `Mtx_PerspTilt`). What still differs (18 user functions:
   `main sceneRender flightLoop loadLevelData loadRealData printStats
   probeSetArm probeVisitBegin fbcalQuad geoWindowUpdate texmipApply
   sceneInitFlight cellVisible walkRespawn walkGridAddChunk` ...) is the code
   B37/B38 edited plus layout-shift. Library symbols new in the link, from
   the same B36-matching library, because the instrument calls them:
   `C3D_SyncDisplayTransfer`, `C3D_SyncTextureCopy`, `GX_TextureCopy`
   (and `C3D_TexInit` no longer emitted as an out-of-line copy).
   Same gcc 16.1.0 / newlib 4.6.0.20260123 in both.
2. **Pin the split regardless of library.** `main.c` gains
   `__wrap___system_allocateHeaps` (Makefile `-Wl,--wrap=__system_allocateHeaps`):
   it queries the same resource limit, computes B36's split (auto split,
   heap clamped to 96 MiB with the excess to linear), pins
   `__ctru_heap_size` / `__ctru_linear_heap_size`, then calls libctru's real
   routine, which takes its explicit-size path. Disassembly check:
   `initSystem` now calls the wrapper (0x1276b8 → 0x116fb8) and the wrapper
   calls the real function. Host check (`heappin_test.c`): the wrapper's
   arithmetic equals upstream master's `allocateHeaps.c` for **every** 4 KiB
   `remaining` up to 512 MiB (131,072 values, 0 mismatches), and for
   `remaining = 0x0B089000` yields heap 0x06000000 / linear 0x05089000
   (80.5 MiB) where 2.7.0 (unclamped) yields 0x09089000 — the dump's value exactly.
   The log gains a 2nd line, `HEAPGRANT remaining= heap= linear=`, and a
   banner `JakP0-Build 38.1 (heap pin…)`.

## Other drift checked (B36 ELF vs B38.0 ELF vs B38.1 ELF)

- **Compiler/libc:** devkitARM gcc 16.1.0 + newlib 4.6.0.20260123 identical.
- **libctru/citro3d:** B38.0 differed in ~60 library symbols (names above and) — GPU init
  (`C3D_BindProgram`, `C3D_FrameBufClear`, `C3D_FrameBegin/End/DrawOn`,
  `C3D_RenderTargetCreate/Delete/SetOutput`, `C3D_TexInitWithParams`,
  `C3Di_RenderQueueInit`, `C3Di_FrameBufBind`), apt (`aptInit`,
  `aptWaitForWakeUp`, `C3Di_AptEventHook`), gfx (`gfxSetScreenFormat`), heap
  (`__system_allocateHeaps`, `linearMemAlign`, `vramMemAlignAt`,
  `mappableFindAddressWithin`), threads (`threadCreate/threadExit`), sdmc/fs
  (`archive_*`, `sdmc_statvfs`), console (`con_write`, …), locks. All are
  gone in B38.1 (no size diff vs B36). Only the allocateHeaps difference is
  proven to crash; the rest were unproven risks now removed by matching.
- **Exheader/CIA:** `ctrtool --info` of B36's CIA vs B38.1's: identical
  except keys/ticket IDs/content IDs/hashes/segment sizes — title ID, product
  code, system mode 80 MB + New3DS 178 MB, 804 MHz, core-2 access, kernel
  caps all the same. makerom differs by machine (Muse's vs
  `/workspace/devkitpro/cia-tools`); output structure matches.
- **Not available to compare:** B36's exact libctru commit (only that it
  contains 5290d64 and matches master `0347d0d` symbol-for-symbol); Muse's
  makerom build.

## Gates

- CIA parse-back (`cia_parseback.py`, calibrated on B36's CIA: 36.0.0, offsets
  11292/12108, icon 243456): B38.1 re-extracted from the SD zip — ticket TID
  == TMD TID == 0x0004000004A4D000, TMD + ticket version **38928 = 38.1.0**,
  jak.icn verbatim at 250624. ctrtool: TitleVersion 38.1.0, CTR-P-JAK1.
- GXCAP host gate: ALL-PASS. Statedump (`--fixed`) byte-identical to B36's.
  Heap-pin test: 0 mismatches. (Grid/coalescing/skinning gates not re-run:
  no code they cover changed since B38.0's pass; main.c diff vs B38.0 is the
  wrapper + two log lines.)
- Azahar: one smoke on the exact shipped .3dsx (smoke4): boots, HEAPGRANT
  line present, GXCAL adopted (presented, 6/6, 60/60), GXAB + eyes leg run,
  visit done. Emulator-only; says nothing about hardware's grant.

## Package

`builds/jakp0-build38_1-sdcard.zip` (79,364,803 B, 52 entries, SHA1
`1bc25b44efe2c864e91d2a9d992a7345d587ab47`): B36's data (byte-identical;
only `config.txt` differs) + `JakP0-Build38_1.cia` (SHA1
`0af82e42cdcf1c77496b04490eb31ac5d9ee8777`, 280,000 B) + 3ds/`JakP0-Build38_1.3dsx`
(SHA1 `8e6f1e13245862f19234306a73395033baa950c9`). Push paths staged at
`repo-push/jak-build38_1.paths` — NOT pushed. Registered as bug class 80
(`programme-support/bug-class-registry.md`).

## Standing rule added

Before shipping any build from a new machine/toolchain: `nm -S` both CIA
ELFs against the last hardware-proven one and explain every non-user symbol
difference; run `strings` for embedded libctru/citro3d paths. Emulator
smokes do not count as evidence about startup/heap behaviour.
