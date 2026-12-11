# Build 40 worklog — PROPER-2 fixes + PROPER-3 rung 3, step 1 (engine/math)

Dec 5, 2026 (America/Toronto). Tree `phase1/spike2-b40` (a copy of
`spike2-b37`; the shipped B39 tree is untouched). AI-assisted.

## 1. B39 verdict fixes

The full verdict is in `hardware-verdict-build5.md` ("Build 39
(PROPER-2) hardware verdict"). The fixes that follow from it:

| Finding | Root cause | Fix (where) |
|---|---|---|
| False ALL-PASS | 64 KiB ring dropped 170 KB, including every soak verdict line; the summary counted only fails | lossless log during PROPER, soak quiet mode, expected-evidence table (missing = FAIL), ring drops = FAIL (`source/main.c`) |
| Every soak line says `soak-wN-7` | `gk_proc.name` pointed at the caller's reused buffer | name copied into `char name[24]` (`source/gklite.[ch]`) |
| HEAPGRANT linear −32 MiB | the 32 MiB EE array was in `.bss` | EE block `memalign`ed from the app heap in `gk_init`; `gk_asm.s` loads the base through the pointer (2 sites) |
| `GK spawn FAIL` at line 772 | the designed ninth spawn | none (expected) |
| qemu passed | gate had no ring, no missing-line count, no name check | `gensrc/hostgate.c`: evidence table, pool-owner name check, 64 KiB ring model, + negative tests |

## 2. Rung 3, step 1: engine/math through the ARMv6 goalc

Tools (`work-b40/rung3/`):
- `perform.py` compiles every top-level form of `math`, `vector-h`,
  `matrix-h`, `quaternion-h`, `trigonometry-h`, `vector`, `matrix`,
  `quaternion`, `trigonometry` (from `goal_src/jak1/engine/math`, in
  that order) one at a time. Each form goes on top of a prelude of
  everything earlier that compiled, and the first error is recorded in
  `inventory.json`. The prelude is four forms taken verbatim from the
  OpenGOAL tree: `PC_PORT #t` from `kernel/gcommon.gc`, and
  `TICKS_PER_SECOND`, `seconds` and `fsec` from
  `engine/util/types-h.gc`.
- `mkcorpus.py` writes `gklite/corpus-b40.gc`, which is the PROPER
  corpus plus the real sources. It leaves out the gap forms and the
  names the PROPER corpus already defines (vector-dot, vector+!,
  vector+*!, vector-cross!, vector-length, vector-normalize!,
  vector-matrix*!, quaternion*!, matrix*!), and marks each skip with a
  `;; SKIP` note.

### Result

**238 function forms; 226 compile (212 defun + 14 defmethod), 12 do
not.** The slice links 231 functions (28 PROPER + 203 engine), 278
symbols, 1,744 statics bytes and 17 fixups.

| File | compile OK | gap |
|---|---|---|
| math | 16 | 1 |
| vector-h | 9 + 10 methods | 0 |
| matrix-h | 1 | 0 |
| quaternion-h | — | 0 |
| trigonometry-h | — | 0 |
| vector | 63 | 5 |
| matrix | 38 + 3 methods | 2 |
| quaternion | 51 + 1 method | 1 |
| trigonometry | 34 | 3 |

### Gap inventory

- **G1. 128-bit integer ops: `Int128Math2Asm`/`Int128Math3Asm` have
  no ARMv6 lowering (7 functions).** Affected: vector-degi,
  vector-degf, vector-degmod, vector-deg-diff, matrix-transpose!,
  vector-rad<-vector-deg!, vector-rad<-vector-deg/2!. These use
  `.pw.sll`/`.pw.sra`, `.pcpyud`, `.ppach` and similar. Next step:
  per-lane lowering through GPR pairs (like the VF XOR path).
- **G2. 64-bit integer semantics (4 functions).** Affected:
  rand-uint31-gen (needs the imul64 high word), vector= (a 0xffff<<48
  mask into 128-bit ops), matrix-axis-sin-cos! (same) and deg-seek
  (`abs` of a high-word value). They now fail with a named error
  instead of emitting `lsl #48` (which the assembler rejected) or
  silently wrong code. New in B40, the **high-word rule**: a 64-bit
  value with a zero low word (x << 32+n) is held as its high word.
  Shifts by 32+n then become 32-bit shifts by n. A per-function
  dataflow check allows this only where the value flows
  shl → add/sub/move/compare → sar|shr; anything else (a store, call,
  mul or `abs`) falls back to the named error. Under this rule sin,
  sincos!, deg-, deg-diff and deg-lerp-clamp compile, and sin, cos,
  tan, deg- and deg-diff are bit-exact (below). Still a risk: `imul64`
  lowers as a 32-bit `mul` with no error. The only engine/math user
  (rand-uint31-gen) is caught by its `shr 32`.
- **G3. `pp` (process pointer) as a global (1).**
  quaternion-validate is defun-debug and calls `(-> pp ...)`.
- **G4. Method tables (14 defmethods compile but are not linked).**
  The top-level `method-set!` needs engine type objects and a kernel
  `method-set!`. The slice emits type objects only for the six
  PROPER types. So this is linker/runtime work, not codegen.
- **G5. Top-level forms that need engine type objects at run time
  (6 skipped).** These are `(new 'global 'random-generator)`,
  `(new 'global 'matrix)` for `*identity-matrix*` and its
  `matrix-identity!`, the `*random-generator*` seed set!, and
  `(set! (-> vector-array heap-base) ..)` / box8s-array. The
  boxed-array statics (`binary-table`, `sincos-table`, `exp-slead`,
  `exp-strail`) link, but their type word is 0 because there is no
  `array` type object. Data access is unaffected.
- **G6. Calls into skipped functions.** A compiled function that calls
  a G1–G4 function (for example vector-sincos! →
  vector-rad<-vector-deg!) would jump through an unbound symbol. None
  of these is in the checked set.

### Compiler fixes this step (ARMv6 target, `tools/opengoal/armv6-goalc-target.patch`)

- Symbol mangling for `< > / ? =` and any other byte (`_xHH`). Before
  this, `matrix->quaternion` and similar names broke the assembler.
- VF max/min: VFPv2 has no `vmax`/`vmin` (they are NEON only), so they
  are now built from vcmp + conditional vmov with x86 `maxps`/`minps`
  semantics. Scalar `maxss`/`minss` now also return the second
  operand on equal or unordered inputs, as on x86.
- Literal-pool islands every 600 instructions inside long functions
  (`ldr =` reach is 4 KiB).
- Large frames: a frame that is not an immediate (e.g. 1048) uses
  `ldr r12,=N`. Spill slots past the vldr/vstr reach (1020) and stack
  addresses that are not immediates go through r12.
- Callee-saved quads are deduplicated. `m_saved_simds` lists q4–q7
  twice, so prologues pushed d8/d9 twice. That was balanced but
  wasteful.
- Constant shifts ≥ 32: named error, plus the high-word rule (G2).
- GPR → 128-bit move zero-fills lanes 1–3, as x86 `movq` zero-extends.
  It used to set lane 0 only, so `(set! (-> m vector 0 quad)
  (the-as uint128 0))` stored three stale lanes. The matrix-rotate-y!
  check caught this: 24/25 checks passed before the fix and 25/25
  after it.

### Bit-exact checks (PROPER-3, on the device path and in the host gate)

There are 25 checks (`source/gmath_cases.h`, runner `source/gmath.c`,
shared by `main.c` and `gensrc/hostgate.c`). Each calls the
goalc-compiled real function and compares every output word against
`source/gmath_expect.h`:

sin ×2 (one wraps), cos, tan, sin-rad, cos-rad, radmod, deg-,
deg-diff, seek-with-smooth (5 args, new `gk_call5`), vector+float!,
vector*!, vector-*!, vector/! (the VU split: x by the FPU, y/z by
reciprocal), vector-float/!, vector-average!, vector-negate!,
vector-lerp!, vector-length-squared, vector-xz-length,
vector-vector-distance, quaternion-dot, quaternion-normalize!
(isqrt), matrix-3x3-determinant, and matrix-rotate-y! (16 words;
GOAL→GOAL calls into sin/cos plus quad zero stores).

**What "PC OpenGOAL reference" means here, stated plainly.** The
expected words come from `gmath/gmath_ref.c`, a line-by-line C
transliteration of each GOAL body in the same operation order. It is
built for x86-64 with SSE single precision, no FMA, cvttss2si
truncation, and float literals read as double and then narrowed,
which are the semantics PC OpenGOAL compiles these forms to. It is not
the PC OpenGOAL binary. The stronger check is to build gk and the x86
goalc and run the same 25 calls through the REPL. That is follow-up
work: it is a heavy build and needs no ISO for these functions.

Host gate (qemu-arm 7.2): **ALL-PASS, 64 PASS lines**, 25/25 rung 3,
0 missing evidence, 3,461 name-checked lines, ring model 10,218 /
65,536 bytes (`gensrc/hostgate-proper3.out`).

One device-specific risk: the 3DS FPSCR mode (flush-to-zero /
default-NaN). The inputs are all normal numbers, so these checks do
not exercise it.

## 3. Ship

- Identity: BUILD_NUM 40, banner, selector "PROPER-3: GOAL kernel +
  game math (rung 3)", SMDH "Build 40 (PROPER-3 rung 3)",
  `build-cia.sh BUILD_NUM=40`. Title ID and the rsf are unchanged.
- Built with `make CTRULIB=tools/ctru-b36-prefix` (heap-pin wrap
  present: `__wrap___system_allocateHeaps`). size: text 437,520,
  data 15,456, bss 932,024.
- `nm -S` drift (`work-b40/drift/`): against B35 and B39 the only
  changed symbols are harness/kernel ones. The non-harness entries are
  artefacts: renumbered `CSWTCH.*` tables, duplicate local `get_arg`,
  the `vshader_shbin_end` label, and `__aeabi_uldivmod`, a sizeless
  asm label whose nm size is the gap to the next symbol (B35 and B40
  agree; `__udivmoddi4` is 0x130 in all three). So there is no library
  drift.
- CIA parse-back: ticket and TMD TID 0004000004A4D000, version
  40.0.0 (raw 40960).
- SD data: the SD paths in main.c are identical to B39's, and
  config.txt and the level files are unchanged. So **CIA-only
  delivery** (`builds/JakP0-Build40.cia` + `.sha1`).
