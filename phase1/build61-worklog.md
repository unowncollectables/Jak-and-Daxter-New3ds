# Build 61 worklog: execute-process-tree fix + GAME.CGO ladder

Dec 6, 2026. Tree `phase1/spike2-b61`. Follows the B60 hardware PASS
(funcs=632, dma have, identity(42)=42, dropped=0, EXIT clean).

## B60 log items
- `BOOTARM have execute-process-tree func=0 sym=159` was a real bug.
  mkcorpus_boot.py treated gkernel-h's `define-extern` as a definition
  and skipped the real `defun` (iterate-/search-process-tree had the same
  problem). Fixed: a declaration no longer blocks the defun. On-device
  report: `func=0` now counts as `miss (declared only)`, not have.
- The BOOT ladder running twice was the menu: launch auto-runs it,
  then "Start game" (A on the first menu entry) runs it again. Now logged
  as `BOOT run=N trigger=auto-launch|menu-start-game`. No loop.
- The hostgate now has a `GATE bootarm` check: 8 landmarks must carry a real
  function (identity, kernel-dispatcher, execute/iterate/search-process-tree,
  dma-sync-fast/initialize/buffer-length). All 8 PASS.

## GAME ladder (tools/rung3/game_ladder.py)
- It walks `goal_src/jak1/dgos/game.gd` in load order. These are
  OpenGOAL open-source files, nothing from the disc. Each whole object is
  tried first; on failure it bisects to single forms.
- Note: OpenGOAL's game.gd index differs from the retail CGO. main.o is
  at gd index 262 (retail 249), level.o (`play`) at 215.
- **Compile reach (run 1, gd 0..236):** 198 new objects, 2,576 forms
  OK, 259 form gaps, 698 defuns/behaviors, including **`play`**
  (level.o, 49/49 forms OK). Stopped at cam-layout (236) on the
  usage time-box, so main.o (262) was not reached. Saved in
  `~/jak-toolchain/out/ladder/ladder-b61-run1.json`. Replay with
  `LADDER_REPLAY=... game_ladder.py N` takes seconds.
- Most common gap: `IntegerMath shift >= 32 (64-bit int)` (e.g.
  game-info methods). Next: `vector::_M_range_check` in codegen.
- **Linking/assembly blockers found and fixed:**
  1. Duplicate defmethod labels (vector-h bit-array). Fixed with
     defmethod dedupe.
  2. The emitter writes out-of-range immediates: ldrh/strh offset >255
     (pc-settings), ldr/str >4095, add immediates that can't be encoded.
     Fixed with `tools/opengoal/legalize_slice.py`, which bumps and
     restores r12 and splits adds. All 173 cases fixed at gd 236; 0 not handled.
  3. Some manifest comments contain `*/` in static strings. hostgate now
     escapes them.
- **First hard blocker, at runtime:** gd 50 `text-h`. With it in,
  the host gate gets 17 FAILs: PROPER statics record at 0xc000 reads
  hdr=0, and format returns len=0. So text-h's top-level init clobbers
  the PROPER statics/format bridge. The full gd 0..236 corpus segfaults
  in qemu after method-set BADTYPE lines. Bisect: 49 passes, 50 fails.
- **Shipped at gd 49 (connect.o).** Slice: syms=852, funcs=652,
  fixups=363 (B60: 814/632/305). New code includes pckernel-h/impl,
  pc-debug, decomp-h. `play`/display-loop are not linked on device.

## Deliverable
- CIA `builds/JakP0-Build61.cia`, SHA1 `38f048fb8609cda4a04c045a6f04bf1e561f6a51`, size 394688,
  TMD 61.0.0, TID 0004000004A4D000 (parse-back).
- Host gate ALL-PASS (qemu-arm 7.2). Drift vs B40 elf shows harness/kernel symbols only,
  no libctru/citro3d. clean-guard OK. SD unchanged: CIA only.

## Next (B62)
Find what text-h's top-level does to the statics/format bridge
(probably a static or type that overlaps PROPER's fixed 0xc000 records).
Then re-bisect up to 236 (replay is fast), and continue the ladder to main.o (262).
