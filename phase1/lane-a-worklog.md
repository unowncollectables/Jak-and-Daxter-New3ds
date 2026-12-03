# Lane A (Spike 1 — compiler) worklog

## Dec 3, 2026 — JakP0 Build 3 + ARMv6 backend first code

**Directive:** catch Spike 1 up to Spike 2 (which has hardware numbers
from Build 2). Build numbering is shared; this lane's build is **3**.

### Build 3 — on-device math soak (DONE, awaiting Nate's hardware run)

- Source: `phase1/spike1-bench/` — the Round 2 bench harness
  (`bench.c` + `jak_math_scalar.c` + `jak_math_ref.c` + `device_main.c`)
  built with the Spike 2 Makefile pattern: devkitARM
  `-march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft -O2`,
  `-DJAK_ON_3DS`, `osSetSpeedupEnable(true)` (804 MHz + L2),
  BUILD_NUM bumped 1 → 3.
- Log additions vs the Round 2 original: log header now prints the
  harness's ROLE (hand-written C baseline, scope 1.2.9 — the ratio
  denominator), the **NaN policy** (canonicalize-on-compare; see
  armv6-backend/COVERAGE.md), and a BANDS line spelling out the
  §1.5 thresholds (PASS median ≤3×, no family >6×, soak ≤4.0 ms;
  this run is the baseline so its ratios are 1.00× by construction).
- **Bonus folded in:** the ARMv6-backend generated objects are linked
  into the same build; after the soak, a check section executes 9 of
  them on device and appends `ARMV6 ... verdict=` lines to the same
  log (`jakp0-s1-log.txt`).
- Verified here: builds clean (one pass, no warnings shown), ELF
  carries all 9 `goal_*` symbols, objdump of `goal_vector_dot` is the
  exact intended GOAL-convention sequence (r10/sl offset base,
  vldmia quads, vmla chain). Host run of the modified harness prints
  the new header lines and completes (host timing is NOT evidence —
  Round 2 §3 warning stands).
- Deliverables: `builds/JakP0-Build3.3dsx` (162,616 B),
  `builds/TEST-CARD-BUILD3.md`. .3dsx not .cia: spike stage, same
  reasoning as Spike 2's early builds.

### ARMv6 backend — first code (DONE for this pass)

- `phase1/armv6-backend/`: register-file definition
  (`armv6_regfile.h`: r9=process, r11=symbol table, r10=offset base;
  r0–r8 allocatable; VFP s0–s31 as 8 vf quads), emitter
  (`IGenARMv6.{h,cpp}`) with lowerings for **40/42 IR ops**, driver
  (`gen_math_slice.cpp`) generating 9 math-slice functions.
- Both generated .s files **assemble clean** with devkitARM's
  `arm-none-eabi-as` (`out/math_slice_armv6.o`, `out/op_snippets.o`).
- **Wall hit + fixed:** `movw`/`movt` don't exist in ARM-state
  ARMv6K (ARMv6T2/Thumb-2 only) — the assembler rejected the first
  `IR_LoadConstant64`. Backend now uses literal-pool loads, like
  devkitARM gcc at armv6k. Documented in COVERAGE.md.
- **Stubbed (2/42):** `IR_Int128Math3Asm`, `IR_Int128Math2Asm` —
  128-bit integer ops; the math slice uses none; pair-based lowering
  is the named next increment.
- **Named TODO:** GOAL's explicit div-by-zero NaN construction in the
  FloatMath DIV lowering (normalize implements it inline for now).
- **Integration blocker (named, not hidden):** goalc's object writer
  has only x86/ARM64 link kinds, and IR codegen is a 2-target pure
  virtual. Full integration = add the third target across the 42 IR
  classes + allocator plumbing + link kinds — OR take the Citadel
  static-link route using this backend's .s output directly (what
  Build 3 does by hand). Recommended: static-link route. Full detail
  in `armv6-backend/COVERAGE.md`.

### NaN policy (set this pass, printed in Build 3's log)

Canonicalize-on-compare: NaNs compare equal regardless of sign/payload
(x86 gives −nan, ARM gives +nan/0x7fc00000 for normalize(0-vector) —
same GOAL source); all non-NaN results must match bit-exact. Generated
code produces the ARM default NaN; nothing is canonicalised at runtime
in computed values. Rationale + revisit condition in COVERAGE.md.

### Open / next

- Nate's Build 3 hardware run → first real Spike 1 numbers (soak vs
  4 ms; ARMv6 check PASS/FAIL).
- Int128 pair lowerings; FloatMath div-by-zero construction;
  goalc integration decision (object-writer vs static-link).
