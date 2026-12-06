# Build 33 — PROPER-0 worklog

PROPER-0: the first rung of the proper programme
(phase1/proper-programme-scope.md §4), on Nate's steer
(Dec 5, 2026): Jak goes the real-user-path way — the
actual game programme starting now, the harness as
foundation. Base tree: spike2-b32 (Build 32's tree,
the log-tax fix included). Frozen identity 0x4A4D0 /
CTR-P-JAK1, version 33.0.0 (major field).

## What shipped

1. **goalc integration (rung 0).** The proven ARMv6
   emitter is now a third goalc target
   (`InstructionSet::ARMV6`), emitting GNU assembly
   text instead of a v3 object — the
   assemble-and-static-link route COVERAGE.md
   recommended. New/changed in the OpenGOAL clone
   (local only, nothing pushed; the clone's AGENTS.md
   rules observed — no issues, no PRs, `(AI-assisted)`
   markers in new files):
   - `goalc/emitter/IGenARMv6Text.{h,cpp}` — name
     mapping + text sink helpers.
   - `goalc/emitter/Register.{h,cpp}` — ARMV6_REG +
     `make_register_info_armv6()` (r9=process,
     r11=symbol-table EE offset, r10=EE base host;
     GPR args r0–r7, simd args Q1–Q7 then Q0, simd
     return Q0; saved GPRs r4–r8, saved quads q4–q7).
   - `goalc/compiler/IR.{h,cpp}` — `do_codegen_armv6`
     for all 42 IR classes (default throws; the Int128
     pair throws named, as in the standalone backend's
     coverage; StaticFloat and record-free
     StaticStructure are supported — see Results).
   - `goalc/compiler/CodeGenerator.{h,cpp}` —
     `do_goal_function_armv6` (text prologue/epilogue,
     spill discipline mirroring the ARM64 function's);
     run() returns the asm text for ARMV6 and emits
     statics data blocks (StaticFloat and record-free
     StaticStructure supported; statics carrying
     symbol/pointer/function/type records throw by
     name).
   - `goalc/regalloc/Allocator_v2.cpp` — dedicated
     ARMV6 assignment-order lists (an early version
     reused the ARM64 lists and handed out
     ARM64-numbered registers — the bring-up's worst
     bug, convicted by bisection on quaternion*! /
     matrix*!) + spill-slot full-width reuse
     conditions extended to ARMV6.
   - `goalc/compiler/Compiler.{h,cpp}` — "armv6"
     INSTRUCTION_SET intern; last-codegen symbol list
     exposed for the driver.
   - `goalc/armv6_slice_main.cpp` — the driver
     (`goalc-armv6-slice`): compiles jak1 all-types
     (allow_emit=true — false is rejected because
     all-types carries real function bodies; the env
     is never coloured/codegen'd, only its types and
     externs are consumed) + the corpus, emits the .s,
     the symbol-offsets .s, and the kernel manifest.
     Symbol slots are 8 bytes, table-relative; slots
     0/1 are reserved so #f/#t keep jak1's fixed
     offsets (0 and 8) and no user symbol aliases them.
2. **gk-lite (rung 1)** — `source/gklite.{c,h}`,
   `source/gk_asm.s`, `source/gk_trampoline.s`:
   32 MiB EE block (`gk_ee_base`), symbol table with
   function + bridge bindings, common kmalloc heap +
   per-process pools, format→log, and the synthetic
   process model (fabricated contexts, cooperative
   switch; throw's catch frame is the scheduler —
   the synthetic-scale form, rung-2 fidelity named
   below). Bridges are plain C: r9/r10/r11 + d8–d15
   are AAPCS callee-saved, so the kernel environment
   survives every bridge call by construction.
3. **The proof section** — selector entry
   `PROPER-0: GOAL kernel proof` (always offered) +
   `autoproper=1` smoke hook. Build 7's ten math
   checks, bit-exact, but the functions are goalc's
   output from plain GOAL (`gklite/corpus.gc`),
   resolved by name through the kernel table and
   called through the kernel call path; the three
   process checks (suspend/resume, throw code 77,
   pool-alloc + exit); heap census printed bare and
   again with village1 resident.

## Results

**Host gate (qemu-arm semihosting, Dec 5, 2026):
ALL-PASS.** The gate (gensrc/hostgate.c) runs the
goalc-generated slice under gk-lite with no harness
involved:

- Math: **10/10 PASS**, bit-exact against Build 7's
  expectations — with one deliberate exception. The
  zero-vector normalize check expects +0 lanes, not
  the ARM default NaN: goalc's frontend implements
  GOAL `/` semantics (x/0 saturates to ±FLT_MAX,
  0x7f7fffff, sign = xor of operand signs; the guard
  is emitted by the frontend as IR), so the lanes are
  0 × FLT_MAX = +0. Build 7's standalone backend
  chose the ARM default-NaN policy instead. The
  game's own semantics win; this rung-0 finding
  retires the standalone policy.
- Process model: **3/3 PASS** — suspend/resume
  (state RETURNED, retval 222, cell 222, exactly 1
  suspend), throw/catch (state THREW, code 77, cell
  333, the post-throw write never ran), pool+exit
  (state EXITED, cell = the process' pool base
  0x280000, pool_used = 64).
- Census (hostgate): EE 33,554,432 B; symtab 18
  slots / 144 B; common heap used 784 B of
  1,048,576; per-process pools 262,144 B each
  (pool-test used 64); stacks region 524,288 B; EE
  headroom 28,835,840 B.

Two convention findings from bring-up, load-bearing
for every later rung: **(a)** goalc passes scalar
float arguments as bit patterns in GPR argument
registers and returns scalar results in the GPR
return register (compilation/Function.cpp: only
16-byte results use the simd return register) — the
first trampoline design (simd arg/return) read
stale s0 values one call late, which is how this was
convicted; the shipped trampolines are pure-GPR
(gk_call1/2/3/4). **(b)** Statics: StaticFloat and
record-free StaticStructure are supported by the
ARMv6 codegen (the corpus' float constants need
them); statics carrying records throw by name.

Device build: harness compiles clean on the B32
tree (make exit 0); CIA built and **TMD parse-back
verified** — title 0x0004000004A4D000, version
33792 = **33.0.0** (calibrated offsets, same method
as B32's verification; ticket TID == TMD TID).
Package: builds/jakp0-build33-sdcard.zip (data
bundles byte-identical to B32's; only the CIA, the
.3dsx and config.txt differ). Card:
builds/TEST-CARD-PROPER0.md.

Azahar smoke: attempted once (azahar-run/
azahar-b33.sh, 240 s wall, autofirst=1 +
autoproper=1) — **no result: the emulator produced
only Qt startup output and the harness never wrote
a log** (evidence-walk-20261205-172400). The known
VM starve pattern from the B31/B32 smokes; stated
plainly, not retried. The qemu-arm host gate above
is the pre-hardware evidence; the hardware run is
the verdict.

Hardware verdict: pending Nate's run.

## What rung 1 needs (named by this build)

- Per-process catch frames as GOAL objects (gk-lite's
  throw lands on the scheduler; real `throw` targets
  a frame object on the process' own stack).
- A GOAL-visible `format` (gk-lite's format service
  is the log sink only).
- The kernel's own heap discipline under game load:
  the census here is bump allocators; the real
  kmalloc free lists + the global/dead pools are
  rung-1 work, priced by the census numbers above.
- `new` / type construction: the corpus defines
  functions only; constructors are the next
  compiler-consumer step. (Statics are partially
  there: float and record-free structure statics
  emit today; record-carrying statics — the common
  game case — still throw by name.)
