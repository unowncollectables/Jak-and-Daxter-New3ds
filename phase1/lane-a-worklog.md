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

---

## Build 3 crash-sentinel investigation (post-verdict, Dec 3, 2026)

**Artefacts Nate returned:** a COMPLETE `jakp0-s1-log.txt` (all 19
correctness families PASS, soak 14.972 ms, ends in bench.c's own `END`
line), the sentinel `jakp0-s1-crash.txt` still present ("build 3
started, did not finish"), and `crash_dump_00000016.dmp` (312 B,
process name `3dsx_app`). The parent verdict guessed "a crashed
attempt plus a complete run". Source-level analysis says otherwise.

### What the source does (device_main.c, Build 3 as shipped)

1. Sentinel written first thing in `main()`.
2. Log opened `"w"`, build number written + flushed, then the log is
   `freopen`ed over **stdout** and `bench_main` runs entirely through
   stdout. `device_main` explicitly `fflush(stdout)` after
   `bench_main` returns.
3. Only then does `armv6_check()` run, appending through a *second*
   FILE* (`log2`, default fully-buffered stdio, ~1 KB buffer on
   newlib/devkitPro). Its entire output — section header + 10 check
   lines + summary, ≈0.9 KB — fits inside that one buffer; the only
   flush is the `fflush(log)` at the function's very end.
4. Sentinel is `remove()`d only after `armv6_check` returns.

### The finding

**The uploaded log contains NO armv6 section at all** — not the
header, not one check line. Combined with the surviving sentinel and
the crash dump, exactly one sequence explains all three artefacts
with a single run:

- bench ran to completion and was flushed (log complete through
  `END` — bench.c prints `END` itself, bench.c:573);
- the process then died **inside `armv6_check`**, while executing (or
  immediately after returning from) one of the nine generated-code
  calls — before the final `fflush`, so the section's buffered output
  never reached the card;
- `remove()` of the sentinel never executed → sentinel survived;
- the fault produced the `3dsx_app` crash dump.

The two-run story does not fit: a second run rewrites the sentinel
and truncates the log (`"w"`) before bench starts, so a crashed
second run leaves a *partial* log, and a successful second run
removes the sentinel and appends the armv6 section. Neither matches.
A crash inside bench is excluded (its output is complete AND the
post-bench fflush in device_main is what put the tail on disk).
A crash in the START-wait loop or at exit is excluded (the sentinel
is removed before that loop).

**Consequence that matters:** the ARMv6 backend's on-device check
verdicts were never actually reported — they died in the buffer.
Spike 1's "generated code runs on hardware" evidence is still
outstanding; the 40/42 lowering claim rests on assembly/host checks
only until a re-run reports.

**Which function faulted is unknowable from these artefacts** — the
breadcrumbs died with the buffer. Prime suspect mechanism: the call
wrappers declared only d0–d7 clobbered, but the IGenARMv6 allocator
treats the whole VFP file (s0–s31) as scratch; if generated code
trashes a callee-saved VFP register (d8–d15), the surrounding C/libc
state corrupts and the fault can surface inside stdio after the call
"returns". A wild EE-offset write from one of the larger functions
(matrix*!) is the runner-up.

### Fix (in source now, verified compiling + linking)

- `armv6_check`'s log stream is now **unbuffered** (`setvbuf
  _IONBF`) and every generated-code call is preceded by a flushed
  `ARMV6 calling <fn>` breadcrumb — a future fault names the exact
  function on disk.
- All five asm call sites now declare **d8–d15 clobbered** as well,
  neutralising the prime-suspect ABI mechanism at zero cost here.
- The sentinel is **rewritten at the phase boundary** ("bench
  complete, armv6 check in progress") so any future sentinel says
  where the run died, not just that it died.
- Patched source rebuilt locally (`spike1-bench.3dsx` links clean)
  as a compile check only — NOT numbered or shipped; the fix rides
  the next Spike 1 device build, whose log will either show all 10
  ARMV6 verdicts (case closed) or stop at a named breadcrumb.

---

## Build 6 — Spike 1 rerun shipped (Dec 3, 2026)

The fix described above is now numbered and shipped as **JakP0 Build 6**
(`builds/JakP0-Build6.3dsx`, card `builds/TEST-CARD-BUILD6.md`).
`BUILD_NUM` 3 → 6 in `device_main.c` (numbering shared with Spike 2;
Builds 4/5 were Spike 2's).

**Fix verified in the compiled artefact** (not just in source):
- `armv6_check` inlines into `main` at -O2; its disassembly shows the
  exact sequence after the append-mode fopen of the log: EE buffer
  memset, then `mov r2, #2` (_IONBF), `mov r1, #0`, `mov r0, <log2>` →
  `bl setvbuf`. Unbuffered stream confirmed in the binary.
- All **10** `ARMV6 calling …` breadcrumb strings and the
  `ARMV6 summary fails=%d` line are present in the .elf.
- All **9** `goal_*` generated functions are linked as text symbols
  (goal_vector_dot/length/cross/add/madd/normalize/matrix,
  goal_quaternion_mul, goal_matrix_mul).
- `mov r2, #6` precedes both the crash-sentinel fprintf and the log's
  first-line fprintf — line 1 of `jakp0-s1-log.txt` will read `6`.
- Host build of the same sources runs clean end-to-end (x86 numbers
  meaningless; it proves the new code path executes and prints).

**SOAK-REAL added to the harness.** Build 6's bench runs, in the same
log, a second soak with the re-derived village1 mix from
`soak-rederived.md` — the harness had no mix switch (the invented mix
was hard-coded in `soak()`), so a `soak_real()` was added rather than
replacing the original (the original stays as the Round 2 reference
point and Build 3 comparability anchor).

*Finding while doing this:* `soak-rederived.md`'s §4 mix table does not
exist — the file on disk (and the copy pushed to GitHub) ends mid-§3
with a literal truncation marker at 11,954 bytes; §§4–6 were lost in
the original write. The SOAK-REAL counts were therefore reconstructed
from the surviving §§1–3 derivations, typical case (~370 joints):
825 matrix*! (740 joint compose+skinning + 85 Tier B root composes),
382 quaternion-normalize!, 467 quaternion->matrix, 1100 vector+*!
(decompression blending ≈3/joint), 72 quaternion*!, 545 vector+!,
110 sphere-box + 100 box-inside? (collide, §3 midpoints), 300 dot,
100 cross, 100 vector-normalize!, 100 vector-length, 1 slerp (the
camera). vector-matrix*! and transform-vectors! are carried at 0 on
purpose (§1.3: renderer/GPU work). Linear pricing off Build 3's stream
rates gives ≈1.13 ms; the doc's headline range is 0.9/1.8/3.3 ms —
Build 6's hardware SOAK-REAL line settles which. If §§4–6 are ever
recovered or rewritten, the counts in `bench.c:soak_real()` should be
reconciled against them.

**Awaiting Nate:** Build 6 run → `jakp0-s1-log.txt` either ends with
the 10 ARMV6 verdicts + summary (case closed) or stops at the
breadcrumb naming the faulting function.

---

## Build 7 — vector-cross fault root-caused; wrapper mechanism replaced (Dec 3, 2026)

**Nate's Build 6 result** (filed in `hardware-verdict-build5.md`): SOAK-REAL
**1.103 ms/frame, INSIDE budget — closed, no action.** The ARMv6 check died
inside `goal_vector_cross` as Outcome B: last log line the breadcrumb
`ARMV6 calling vector-cross`, sentinel at the phase boundary, dump
`crash_dump_00000020.dmp` received. This pass is the fix.

### Diagnosis — the generated code is innocent; the wrapper killed it

Dump 00000020 parsed (Luma header v1.3: 40 B header + 92 B regs + 96 B code
+ 116 B stack + 16 B additional = 360 B, sums exact):

- **DFSR = 0x00000005** — data abort, translation fault, section.
- **PC = 0x00100178 = `goal_vector_cross`+0xC** — the *second* `vldmia`
  (operand b), confirmed against the Build 6 map (cross @ 0x0010016c).
- **FAR = 0x0040bc40 = r12/ip** — the faulting address.
- Registers: r0 = 32 (dst ✓), r1 = 0 (a ✓), **r2 = 0x00205e20 (b ✗ — should
  be 16)**, r10 = 0x00205e20 (EE base ✓), LR = 0x00104734 (return into the
  check). ip = r10 + r2 = ee + ee. One argument arrived as the EE base
  pointer itself; every other register is exactly right.

Build 6 ELF disassembly of the cross call site (0x00104704–0x00104730)
shows why, instruction by instruction:

```
104704: mov  sl, #16          @ GCC materialised b (=16) in sl (r10)
10471c: push {sl}             @ wrapper: push {r10}
104720: mov  sl, r4           @ wrapper: mov r10, %[ee]  -- b DESTROYED
104724: mov  r0, r8           @ mov r0, %[d]   (32, fine)
104728: mov  r1, r9           @ mov r1, %[a]   (0, fine)
10472c: mov  r2, sl           @ mov r2, %[b]   -- reads sl = ee base!
104730: blx  fp               @ -> goal_vector_cross
```

The inline-asm wrappers installed r10 **before** moving the operands, and
nothing constrained GCC from allocating an operand to r10. Ranked-cause
audit of the alternatives: register spill/allocatable-set overflow in the
emitter (cross uses s0–s11, same as passing add-shaped functions — and the
fault is in the *load address*, not the math), a stubbed/128-bit op (none
in cross), stack alignment (cross touches no stack), the d8–d15 clobber
fix's coverage (cross uses only d0–d5; and the fault PC is a load, not
post-call corruption) — all dead ends. The wrapper operand aliasing is
the only cause consistent with every dump field.

**Class audit (uniformity):** all five `call_goal_3` sites in the Build 6
ELF (cross, add, vector-matrix, quaternion-mul, matrix-mul) show the
identical `mov r2, sl` shape, and `call_goal_madd`'s b operand also sat in
sl (`mov r3, fp` for the scale was the only safe one). **Every
multi-operand wrapper site was latently broken identically** — had cross
alone been patched, add would have faulted next, then madd, and so on.
dot survived by construction (immediate args, single input read first);
length by allocation luck (its operands landed in r8/r9). The Build 3
death inside `armv6_check` was in all likelihood this same mechanism at
whichever site GCC's allocation bit first — unprovable now (Build 3's
artefacts are gone), but the class explanation covers it without needing
the d8–d15 theory.

### Fix — replace the mechanism (Build 7)

- New `source/goal_trampoline.s`: four real AAPCS trampolines
  (`goal_call_1f/2f/3/4`) that install r10, shuffle the GOAL-convention
  args, `blx` the generated function, and restore — each also
  `vpush/vpop {d8-d15}`, so the generated code's whole-file VFP scratch
  habit is contained structurally. No inline asm remains anywhere in
  the call path; there is no register allocation left to go wrong.
- `device_main.c`: all 10 checks (incl. dot's hand-rolled asm block)
  now call through the trampolines; BUILD_NUM 6 → 7; comments updated
  to the proven root cause.

### Verification

- **Execution proof before shipping:** `armv6_check` (same source,
  compiled for ARM Linux) + trampoline + generated slice run under
  `qemu-arm -cpu arm11mpcore`: **all 10 checks PASS, summary ALL-PASS**
  — cross included, plus the 7 never-reached checks. (The old code's
  fault is a devkitARM-GCC allocation artefact; the qemu run proves
  the new path, it is not needed to re-prove the old one — the 3DS
  ELF + dump already did.)
- **In the compiled Build 7 artefact:** all 4 trampolines + all 9
  `goal_*` functions linked; all 10 call sites are plain
  `bl goal_call_*`; zero `push {sl}` wrapper sequences remain in main;
  `goal_call_3` disassembly shows `ldr r2, [sp, #80]` (stack-passed b)
  exactly as designed; `mov r1, #7` feeds the banner printf
  (BUILD_NUM 7); 10 breadcrumb strings + summary format present.
- Deliverables: `builds/JakP0-Build7.3dsx` (164,548 B),
  `builds/TEST-CARD-BUILD7.md`.

**Awaiting Nate:** Build 7 run → `jakp0-s1-log.txt` ending in the 10
verdicts + `ARMV6 summary` closes Spike 1's on-device evidence for good.
