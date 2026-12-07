# Build 68 worklog: 8-argument calls + ladder through all of game.gd

Dec 7, 2026 (batch; qemu-gated). Tree `phase1/spike2-b68`.
CIA `JakP0-Build68.cia`, version 63.5.0, SHA1 `3a53bd1bedf99fa848202b4ff83d9678cecbe652` (1,524,672 B).

## 8-argument calls (goalc, ARMv6 only)
- **Cause.** An 8-arg call puts its args in r0-r7. That leaves one allocatable GPR (r8) for
  the function value plus every spill reload, so v2 and then v1 regalloc failed.
- **Fix.** `compile_real_function_call` handles ARMv6 calls with exactly 8 args differently:
  - It stores the function value to a dedicated stack-var slot (new `IR_StoreStackSlot`)
    before the args are set.
  - `IR_FunctionCall` (`set_func_stack_slot`) then leaves the function out of its regalloc
    reads, and at the call does `ldr r12, [sp, #off]; add r12, r10, r12; blx r12`.
  - Only the 8 args need registers at the call.
- Calls with fewer args, and x86/arm64, are unchanged.
- **Gate.** New `tools/rung3/a8-tests.gc` runs `gk-a8-call`: three 8-arg calls with values
  live across them. The B66/B67 goalc fails it with "Cannot satisfy constraints".
  hostgate checks P[0..2] and the return value against C for x=7 and x=-1234:
  `A8 summary 8-arg-calls=1 PASS`.
- **Recovered:** the 12 old `_M_range_check` forms, plus credits, projectiles, progress-draw (6),
  progress-normal, hud-classes (4), gui-query get-response, `draw-string-xy` and
  `draw-string-xy-scaled` (font).
- **Compiler.** It is frozen as `armv6-bin/goalc-frozen-b68` with its libs in
  `$JAK_TOOLCHAIN/goalc-frozen/b68`; the ladder ran on that copy.

## Ladder: gd 292 -> 326 (end of game.gd)
- The full walk with the frozen b68 goalc took 21 min; ocean-mid took 72 s.
  `LADDER_OBJ_TIMEOUT=600` is new (it caps one object's bisection) and did not fire.
- The second pass re-ran the record with retries for font, hud-classes and progress-pc.
- **Totals: all 327 objects, 5,590 forms (+749 over B67), 1,523 defuns, 311 gaps.**
  - Deferred defines: 25/35 new.
  - Record `gklite/ladder-b68-stop326.json`; replay is byte-identical.
- **Retry dedupe.** progress-draw and progress-pc both define `draw-progress` and
  `draw-notice-screen`, which gave duplicate asm labels. RETRY now keeps the later
  (PC) defmethod and turns the earlier one into a gap ("superseded").

## Gate
hostgate ALL-PASS: W64 PASS, A8 PASS, and the whole game.gd top-level runs in qemu.
`GK init syms=4570 funcs=3999 types=509 statics=563004 fixups=11496`.
Statics fit the B67 region (0x94000 = 606,208 B); types 509 of 744.
build.sh: TMD 63.5.0. clean-guard OK.
Drift vs B67: only the gk_* data tables changed (fixups, names, type tables).

## Remaining blockers (311 gaps)
- 255 legacy gaps (B61-era errors; most predate today's fixes, so a RETRY=1 sweep is worth a batch).
- progress-pc options (8): `game-option` lacks `option-disabled-func`, because the base
  progress-h is the non-PC deftype.
- `*atx*` / `*ATX-settings*` (11): PC-only globals that are never defined.
- Int128Math3Asm (6) and 64-bit shift >= 32 IntegerMath (2): unsupported IR.
- Global defines still denied (B67): texture-pool, sparticle systems, matrix-engine and
  backup-load-state, because their constructors call gap methods.
- Misc. missing names: sphere-cull-for-ocean, load-level-subtitle-files,
  *mood-override-table*, *hud-parts-pc*, dma-add-process-drawable-hud-with-hud-lights.
