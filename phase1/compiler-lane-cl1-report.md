# Compiler Lane CL1 — the IR family (39 root forms) — REPORT (AI-assisted)

Date: Dec 8, 2026. Lane: teach the frozen compiler's ARMv6 backend the two
unsupported-IR families behind 39 of the 87 B71 gap roots (27× Int128Math3Asm,
12× 64-bit shift ≥32). No CIA built in this lane, per brief. No pushes, no
merges.

## Verdict

**All 39 root forms closed. Gaps 87 → 44. Record: 5,814 → 5,857 forms,
1,654 → 1,674 defuns.** Every survivor is outside the IR family (missing
globals / missing methods / type errors — the B72 method-slot family's
territory). All proof-ladder rungs pass, including byte-for-byte identity
against the frozen B68 binary on every previously-accepted form.

## CRITICAL FINDING — two jak-project trees exist; only one is real

The lane first worked against `~/workspace/jak-toolchain/jak-project`
(the Drive-archive unpack). That tree is a **stale snapshot**: a compiler
built from it aborts in register allocation (`try_spill_coloring`,
Allocator.cpp) on the plain B71 corpus, and its `IR_armv6.cpp` (46.5 KB)
lacks the Build 65 wide-mode machinery the frozen binary contains
(symbol diff: `wide_load_hi`/`wide_temp` present in the frozen
libcompiler.so, absent in a build from the stale tree).

The **live tree is `~/jak-toolchain/jak-project`** (WSL home, where
AGENTS.md and the ladder defaults point), with its build dir
`~/jak-toolchain/goalc-build`. Proof: its prebuilt binary (Dec 8 01:27)
compiles the B71 corpus with .s/.h output **byte-identical to the frozen
B68 binary**. All CL1 work was redone against the live tree. The stale
copy also holds debris from this lane's detour (`goalc-build-cl1/`,
`jak-project/armv6-bin-cl1/`) — ignore it; the diagnostic edits made
there were reverted (verified clean). **B72 must work in
`~/jak-toolchain` only, and the exported patch file
`tools/opengoal/armv6-goalc-target.patch` corresponds to the stale tree
— it needs regeneration from the live tree before it can be trusted.**

## What was wrong, per family

### Int128Math3Asm (27 forms)
The ARMv6 backend implemented 6 of 20 Math3 kinds. First-throw census
(diagnostic build, per form): pcgtw ×9, pxor ×7, pand ×5, pextlh ×3,
pextlb ×1, + 2 forms whose first throw was pcgtw/pand in sibling
functions. All 14 missing kinds are now implemented:
PEXTUB, PEXTUH, PEXTLB, PEXTLH, PCEQB, PCEQH, PCGTB, PCGTH, PCGTW, POR,
PXOR, PAND, PACKUSWB, PADDB — scalarised in the file's existing style
(s-reg lanes via vmov, or a stack image in the PEXTLW layout
[sp+0]=src2, [sp+16]=src1, result at [sp+32]). Operand order follows
IR.cpp's x86 reference exactly (pext*/pcpyld swapped; pcgt* NOT swapped,
src1 > src2 signed; packuswb src1 low / src2 high, saturating to
unsigned bytes).

### 64-bit shifts ≥32 (12 forms)
Every one of the 12 forms fails on the **same IR: `sar x, 32`** (one
`sar x, 48`) — the `(/ x 4294967296)` idiom. Diagnosis (CL1_WIDE_TRACE
instrumentation): the failing functions DO enter Build 65 wide mode
(wide=1), but the SAR's dest variable carries **no high-word shadow**:
SAR_64 is not a wide-taint seed, and the value was never touched by a
seed op, so IR_IntegerMath's wide branch is skipped and the non-wide
path throws. Fix (codegen only, in IR_IntegerMath): when wide mode is
on but the dest has no shadow, the variable's high word is by the taint
discipline the type extension of its low word, so a pair shift ≥32 is
decided by that high word alone — emitted via the existing
`wide_load_hi` helper (SAR≥32 → the high word itself; SHR 32 → high
word, 33–63 → lsr of it, >63 → 0). SHL≥32 in this state is unreachable
(SHL dests are always taint-seeded) and still throws, as do all ≥32
shifts in non-wide functions (unchanged). No analysis changes, so no
frame-layout changes anywhere.

## Proof ladder (in brief order)

1. **W64/A8 gate corpora**: gate corpus (B71 corpus + w64-tests.gc +
   a8-tests.gc) compiled with CL1 = **byte-identical** .s/.h to the
   frozen binary's output (4,289 functions). Assembled, linked and run
   under qemu-arm in a scratch copy of the B71 tree (hostgate.sh itself
   writes into shipped trees, so its steps were replicated, not run):
   **verdict=ALL-PASS, fails=0**.
2. **Trust record**: plain B71 corpus (5,814 forms) compiled with CL1 =
   **byte-identical** .s and .h to the frozen binary. No previously
   accepted form's output moved by a single byte.
3. **Ladder addendum** over the B71 87-gap record (record-chained, 6
   batches, scratch tree): **87 → 44 gaps; 5,857 forms / 1,674 defuns.**
   Closures: 27/27 Math3 roots, 12/12 shift roots, +4 cascades (2 forms
   unblocked by ocean closures; 2 defmethod supersede reclassifications).
   Final record: `ladder-cl1-record.json` (this dir) and
   `~/workspace/jak-toolchain/out/compiler-lane-cl1/ladder/batch6/ladder.json`;
   new corpus: `~/workspace/jak-toolchain/out/compiler-lane-cl1/tree-cl1/gklite/corpus-b61.gc`.
4. **Assembly check**: the full new corpus slice assembles with
   arm-none-eabi-gcc with exactly **two errors, both the same known
   non-compiler issue** (next section). Every new instruction sequence
   from this lane assembles clean.

## One flag for B72 — duplicate method pair (NOT a compiler defect)

progress-draw's retried `draw` and `draw-notice-screen` (for type
progress) duplicate progress-pc's definitions of the same method keys,
which landed in an earlier retry (B71 record) and sit in the corpus.
game.gd order: progress-draw.o loads 4th, progress-pc.o 6th — at load
time progress-pc's win, so progress-draw's pair is the superseded one
(the ladder's Build-68 rule), but the ladder only detects supersede
among same-run retries, not across the replay boundary. The addendum
corpus therefore has 2 duplicate `gkfn_` symbols and won't link as-is.
B72 fix options: mark the pair superseded in the record (net 5,855
forms / 46 gap entries) or teach game_ladder.py's retry to check
replayed method keys. The 44-gap census below already counts both forms
as closed; with the supersede applied they become 2 superseded-gaps.

## Survivor census (44, by root — none are IR)

- Missing globals (define/addendum family): *atx* ×9 (incl. atx-start
  forms), *transform-regs* ×6, *music-flava-name-list* ×2,
  *pc-cpp-temp-string* ×2, subtitle heap/process globals ×6,
  *debug-temp-string*, *display-bones*, *language-remap-info-pc*,
  *hub1-cell-list*, *carousell-frame-rate-150fps*, *fallback-text*(heap) ×2
- get_size_in_memory on NullType ×5
- Missing methods: set-sky-vf27 ×3, load-level-subtitle-files ×2,
  __pc-upload-collide-frag ×1
- game-option type drift: option-disabled-func ×2, bind-info ×1,
  inconsistent redefinition ×1

These are the un-deny / method-slot / global-define family — B72's
other half, untouched by this lane as briefed.

## Deliverables

- **Compiler**: CL1 sources built and installed at
  `~/jak-toolchain/jak-project/armv6-bin/goalc-armv6-slice` (build dir
  `~/jak-toolchain/goalc-build` holds the objects). One file changed:
  `goalc/compiler/IR_armv6.cpp` (+~140 lines, all new code labelled
  "Compiler lane CL1 (AI-assisted)"). CodeGenerator_armv6.cpp is
  pristine (diagnostics fully reverted).
- **Patch**: `cl1-ir-armv6.patch` (this dir) — unified diff of that one
  file against the live tree's pre-CL1 state (baseline snapshot kept in
  the lane evidence dir).
- **Measured record**: `ladder-cl1-record.json` (this dir).
- **Evidence**: `~/workspace/jak-toolchain/out/compiler-lane-cl1/`
  (baseline-home/, diag2/ per-form diagnostics, ladder/ batch records,
  gate/ hostgate replication with ALL-PASS output, closed-forms.json).

## Conclusions spent / held (knowledge-spend rule)

Spent: frozen-binary-as-control discipline; record-chained batch
pattern for long compiles; error-writeback records (fresh errors on all
44 survivors); hostgate replication instead of editing shipped trees;
evidence under the workspace tree. Held: none for this lane. Named for
B72: (1) regenerate the exported goalc patch from the live tree;
(2) resolve the progress-draw/progress-pc supersede pair; (3) the
44 survivors are the method-slot/global family — the B72 brief's other
half, including the 5 denied globals' method-slot registration
mechanism convicted in the B71 lane.
