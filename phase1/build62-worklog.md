# Build 62 worklog: EE layout v2, kernel bridges, GAME ladder reaches main.o

Dec 6, 2026. Tree `phase1/spike2-b62`. Follows the B61 hardware PASS
(syms=852 funcs=652, execute-process-tree linked, the expected six
misses, dropped=0, EXIT clean).

## B61 "duplicate top lines"
The B61 log file on the box shows banner, HEAPGRANT and selector once each
(`HEAPGRANT` appears once in the file). I couldn't reproduce it, so there is
no code change. The banner text is updated for B62.

## text-h (gd 50) root cause
`text-id->string` (defun-debug) adds hundreds of string statics. That pushed
the statics image past the 16 KiB `GK_STATIC_REGION` (B61 was already at
14,784 B). `statics_build` refuses an oversized image, so no static was
copied: the PROPER record at 0xC000 read hdr=0 and format strings came back empty.

The type region was also nearly full: 0x8000..0xC000 holds 113 types at
144 B each, B61 had 81, and GAME needs 300+. The 32-entry method tables
also overflowed (the BADTYPE spam).

**Fix: EE layout v2** (gklite.h):
- symtab 0x1000..0xC000, up to 5,630 symbols
- statics at 0xC000 (goalc bakes this base), now 256 KiB
- types moved to 0x80000, 512 KiB, 128 methods each
- common heap moved to 0x100000

`_Static_assert` guards now fail the build, not the device, on any overflow.

## Further blockers fixed (gk-lite bridges for C-kernel externs)
- gd 67 generic-h: `(kmalloc global 9216 align-64)` called a null
  define-extern. New bridge `kmalloc`, served from the global heap,
  64-byte aligned and zeroed.
- gd 92 res: `(malloc 'global 128)`. New bridge `malloc`.
- gd 173 font: `__pc-get-mips2c`, the PC port's C++ replacements for
  VU/asm. The bridge returns a stub that logs and returns 0. Calling a
  stub is logged, never silent.

## Ladder result
- Saved run-1 replay for 0..236, then a fresh compile for 237..262.
  `tools/rung3/game_ladder.py` now mixes replay and compile.
- **Reached main.o (gd 262).** 224 objects, 3,023 forms OK, 513 form gaps,
  959 defuns/behaviors.
- **Gate ALL-PASS with the full 0..262 corpus**, plus bootarm 8/8 and
  zero BADTYPE/BADID.
- Slice: syms=2896, funcs=2319, types=318, statics=129,872, fixups=3,499.
- Now linked: `play`, `on`, `lookup-level-info`, `level-update-after-load`.
- Still missing:
  - `display-loop`: needs `*entity-debug-inspect*` from entity.o, gd 266,
    after main in OpenGOAL order.
  - `main-cheats`: a true 64-bit constant.
  - `title-start`: in TITLE.DGO.
- Device verdict text: `PLAY-LINKED (not called)`. play is not called
  yet because the level/DGO loader and display-loop are missing.
- Biggest gap classes: 64-bit int (shift >= 32, LoadConstant64), and
  symbols defined later in load order (forward references).

## Repo note
`source/gkslice.s` is 9.5 MB at gd 262, over the clean-guard 3 MB limit,
so it is now untracked (.gitignore). scripts/hostgate.sh regenerates it,
and build.sh refuses to run without it. The corpus (2.6 MB, open-source
goal_src only) and the manifest stay tracked.

## Deliverable
- CIA `builds/JakP0-Build62.cia`, SHA1 `ff52477da7e7a403dd311175571dabdbed7c0e81`,
  size 861,632, TMD 62.0.0, TID 0004000004A4D000.
- Drift vs the B40 elf: harness/kernel symbols only, no libctru/citro3d.
  clean-guard OK. SD unchanged.

## Next (B63)
- Continue the ladder past main: entity (266) then the rest of game.gd,
  so display-loop links.
- Add 64-bit constant/shift support in the ARMv6 emitter (the largest gap class).
- Then a guarded first call into GOAL init (behind a toggle, default OFF).
