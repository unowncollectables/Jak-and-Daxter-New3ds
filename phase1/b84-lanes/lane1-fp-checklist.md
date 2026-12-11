# JAK BUILD 84 — LANE 1: VFP FLOATING-POINT CHECKLIST AUDIT

Research lane, read-only on the tree. Tree audited:
`~/workspace/jak-proper-work/phase1/spike2-b83/` (harness C in `source/`,
goalc slice in `source/gkslice.s`, build in `Makefile` +
`~/workspace/jak-proper-work/scripts/`). Checklist source: §2.9 of
`~/workspace/jak-3ds-port/research/zero3ds-comparison.md`. zero3ds used as
design learning only; no zero3ds code is copied or proposed for copying —
all patches below are written in this tree's own terms.

## Headline verdicts

| # | Dossier item | Verdict |
|---|---|---|
| 1 | FPSCR mode (RunFast + round-toward-zero, per thread) | **LIVE ISSUE (half of it)** — RunFast is already set, by libctru, on every libctru thread; round-toward-zero is set **nowhere**, and the compiled game code contains a concrete consumer that is wrong under the current round-to-nearest mode (`gkfn_truncate`). |
| 2 | FP contraction (`-ffp-contract=off`) | **NOT PRESENT as a fused-FMA hazard** on this target (proof below); the flag is unset, so this is a one-line defensive pin, not a bug fix. MAC *order* is already preserved everywhere it was designed to matter. |
| 3 | Signed zero (VFP11 flush-to-zero loses sign of zero) | **NOT PRESENT** in any audited harness path (every zero-sensitive site found is sign-insensitive, itemised below); **latent/unverified** inside the goalc-compiled game code, with named hotspots and a cheap gate-case remedy — do **not** blanket-patch. |

---

## Item 1 — FPSCR mode

### What the dossier requires
FPSCR = RunFast (FZ bit 24 + DN bit 25) + round-toward-zero (RMode
bits 23:22 = 0b11), i.e. the constant `0x03C00000`, set on **every** thread
that runs game maths, because FPSCR is per-thread and leaving RunFast even
briefly risks a bounce to support code the 3DS kernel does not provide.

### Evidence — our code sets nothing; libctru sets half of it

- No FPSCR write, `vmsr`, `fesetround`, or FPU-mode code exists anywhere in
  the harness: searching `source/*.c`, `source/*.h`, `gensrc/`, the
  `Makefile` and `scripts/` for `FPSCR|RunFast|fesetround|vmsr` returns
  **zero hits in our code**. `int main()` at `source/main.c:12360` goes
  straight to `osSetSpeedupEnable(true)` and `gfxInitDefault()` with no FP
  environment setup.
- The B83 ELF itself contains exactly **two** `vmsr fpscr, r1` instructions,
  both in libctru, both loading the same constant `0x03000000`
  (`mov r1, #50331648`):
  - `initThreadVars` (ELF `0x4711e4–0x4711f8`) — libctru's per-thread
    initialisation, run for threads created through libctru;
  - `__system_initSyscalls` (ELF `0x471210–0x471240`) — the main thread's
    startup path.
  `0x03000000` = DN (bit 25) | FZ (bit 24), RMode bits 23:22 = `00`.
  **That is RunFast with round-to-nearest, not round-toward-zero.** The
  dossier's desired value is `0x03C00000`; ours differs in exactly the two
  RMode bits (`0x00C00000`).

So the catastrophic half of the dossier warning (process killed by a
support-code bounce on a subnormal/NaN/tiny result) is **already handled,
by accident of libctru, not by our code** — and it stays handled only as
long as nothing in our code or a future libctru change clears FZ/DN, and
only on threads that pass through libctru thread initialisation. The
rounding half is a live, present-tense divergence from EE/VU0 semantics
(EE FPU and VU0 round toward zero; the dossier §2.9 and the zero3ds
`fpenv` commentary agree on this).

### Evidence — the rounding mode is not academic: `truncate` is wrong today

`source/gkslice.s:8706` `gkfn_truncate:` lowers GOAL float→int truncation
to a bare

```
8713:  vcvt.s32.f32 s12, s12
```

with no rounding-mode operand. On VFPv2, `vcvt.s32.f32` rounds **according
to FPSCR RMode**. Under the current round-to-nearest mode, the game's
`truncate` of e.g. 1.9 yields 2, not 1; under round-toward-zero it yields
1, matching both the EE (`cvt.w.s` truncates) and the project's own x86
reference, which explicitly models `cvttss2si` **truncation**
(`gmath/gmath_ref.c` header). The same bare `vcvt.s32.f32` pattern recurs
throughout the slice (e.g. `gkslice.s:8736`, `:9474`, and the goalc
emitter emits exactly this form — `tools/opengoal/armv6-goalc-target.patch`
lines ~3284/3475). Every GOAL `(int <float>)` / `ftoi`-family path in the
compiled game shares this exposure, not just `truncate`.

Why the existing gates have not caught this: the gmath cases that pass
through float→int (`deg-`, `deg-diff`, `vector-deg-diff`,
`vector-rad<-vector-deg!` in `source/gmath_cases.h`) use integral-valued
inputs, where RN and RZ agree. No case carries a fractional value with a
fraction ≥ 0.5 through a conversion. This is a coverage hole, not evidence
of correctness.

### Thread inventory (who runs FP, and what FPSCR they get)

| Thread | Created where | Runs FP? | FPSCR today |
|---|---|---|---|
| Main thread (game + harness + GS interpretation) | process entry; `main()` `source/main.c:12360` | **Yes — all of it.** The GOAL kernel's "threads" are cooperative contexts switched by `gk_switch`/setjmp on this one host thread (`source/gklite.c:1494+`, "each GOAL cpu-thread gets its own host stack and a gk_ctx" — host stacks, **not** OS threads), so every GOAL process/thread inherits the main thread's FPSCR. | `0x03000000` via libctru `__system_initSyscalls` (RunFast, RN) |
| Log-writer thread | `threadCreate(logWriterThreadFn, …)` `source/main.c:1690` | No game maths. Byte ring-buffer copy + `fwrite`; the only float-adjacent code is a `%llu` format. | libctru per-thread init (`0x03000000`) |
| Window/loader thread (`winLoaderThreadFn`) | `threadCreate(…)` `source/main.c:2559`/`:2565` | One double division per read for a timing stat: `source/main.c:2122` `(svcGetSystemTick() - r0) / 268123.480`. Timing only; mode-insensitive in practice. | libctru per-thread init (`0x03000000`) |
| Witness sampler thread | `threadCreate(jakw_sampler, …)` `source/witness_jak.c:874` (function at `:539`) | No FP arithmetic found in the sampler: integer timestamps, `memcpy` snapshots, `snprintf`. | libctru per-thread init (`0x03000000`) |
| Affinity probe threads (×2 mechanisms) | raw `svcCreateThread` `source/main.c:1565` (`affinityProbeThreadFn`, `:1549`) and `source/witness_jak.c:826` (`jakw_probe_fn`, `:814`) | **No — and this is the one place the dossier's "raw thread" trap could have bitten.** Both probe bodies are literally `(void)arg; svcExitThread();` — no FP instruction executes, so their never-initialised FPSCR is never used. | **None** (raw `svcCreateThread` bypasses libctru's `initThreadVars`) — harmless today, fragile if a probe body ever gains FP |
| libctru/citro3d internal threads (GSP etc., created inside `gfxInitDefault`/`C3D_Init`) | library-internal | Unknown internals; they are created via libctru's own thread path, so the same `initThreadVars` constant is expected. | Presumed `0x03000000` — **not verified** (see "Could not verify") |

No other `threadCreate`/`svcCreateThread` call sites exist in `source/`.

### Patch set — Item 1

**P1.1 — NEEDS-CARE — Set FPSCR = `0x03C00000` (RunFast + RZ) explicitly,
once, as the first FP-relevant statement of `main()`, and re-assert it in
each of our own thread entry points.**
- Files/functions: new small function (e.g. `jak_fp_init(void)`) in
  `source/main.c`, called (a) at the top of `main()` (`source/main.c:12360`,
  before `gfxInitDefault()`), (b) as the first statement of
  `logWriterThreadFn` (`source/main.c:1625`), `winLoaderThreadFn`
  (`source/main.c:2090`), and — in `source/witness_jak.c` — `jakw_sampler`
  (`:539`). Implementation in our terms: one inline-asm `vmsr fpscr` of the
  full constant `0x03C00000` (write the whole register, do not
  read-modify-write, so no inherited exception-enable/flag bits survive).
  Do **not** add it to the two raw probe threads — they execute no FP and
  must stay exactly as small as they are.
- Why NEEDS-CARE, three named risks:
  1. **Gate-oracle divergence.** `source/gmath_expect.h` was generated by
     `gmath/gmath_ref.c` on x86 SSE under round-to-nearest. After this
     change, device results for borderline cases can differ in the last
     bit from those expectations while being *more* EE-correct. The build
     lane must either (i) regenerate the expectations under RZ semantics,
     or (ii) run the gmath gate first and adjudicate every new mismatch
     case-by-case before shipping. Do not ship P1.1 in the same build as
     an unrelated change, or a gmath regression will be un-attributable
     (one-variable-per-build rule).
  2. **Harness C was tuned under RN.** `cosf`/`sinf`-driven harness math
     (`mRotX/Y/Z`, `source/main.c:5687+`) and the software rasteriser will
     shift by ≤1 ulp in places. Visual impact expected nil; log-line
     numeric comparisons across builds will move in the last digits.
  3. **Hostgate parity (do together, same patch):** the qemu host gate
     (`gensrc/hostgate.c`, `main` at `:982`) runs the same slice under
     qemu-arm, whose default FPSCR is not the device's. Add the identical
     FPSCR write at the top of the hostgate `main` so gate and device
     execute the slice under the same mode; otherwise the gate stops being
     evidence about device FP behaviour the moment P1.1 lands.
- What P1.1 must **not** do: never clear FZ/DN anywhere, and no code path
  (tests included) may write FPSCR with anything other than this constant.
  That invariant is the whole point of writing it ourselves instead of
  continuing to inherit libctru's.

**P1.2 — SAFE — Add two gmath gate cases that expose the conversion bug
before/after P1.1:** a `truncate`-family case with a fractional input
≥ x.5 (e.g. 1.9 and −1.9) in `source/gmath_cases.h` + regenerated/added
expectations in `source/gmath_expect.h` (expectations computed by hand
from truncation semantics: 1 and −1), bumping the case count in
`source/gmath.h`/`gmath.c`'s `_Static_assert` in step. Before P1.1 these
cases are predicted FAIL on device (RN) and PASS after it — that
before/after pair is the proof the patch did something. (Prediction, not
a measured result — see "Could not verify".)

---

## Item 2 — FP contraction

### What the dossier requires
zero3ds compiles its VU0 library with `fp-contract=off` so a C mul+add
stays two truncations, matching the VU0 MAC chain order.

### Evidence — three different code populations, three different answers

**(a) The compiled game code (gkslice.s) — contraction does not exist
here, by construction.** The game image is not C compiled by GCC: goalc
emits ARM assembly directly (`source/gkslice.s`, header `.fpu vfpv2`).
Searching the full 28 MB slice for fused multiply-add instructions
(`vfma|vfms|vfnma|vfnms`) returns **0 hits**; multiply-accumulate patterns
are emitted as separate `vmul.f32` / `vadd.f32` pairs in the source's own
accumulation order (the `vector-dot` / polynomial sequences at the top of
the slice are representative). There is no compiler between the GOAL
source's MAC order and the device, so there is nothing for a contraction
flag to change. The goalc emitter's own design already encodes EE
division semantics in IR (div-by-zero guard emitted by the frontend, so
the slice's plain `vdiv.f32` is correct —
`tools/opengoal/armv6-goalc-target.patch` ~line 3021 comment).

**(b) Harness C (device build) — flag unset, but the target has no fused
FMA to contract into.** `Makefile:51–57`: `ARCH := -march=armv6k
-mtune=mpcore -mfloat-abi=hard -mtp=soft`, `CFLAGS := -g -Wall -O2
-mword-relocations -ffunction-sections $(ARCH)` — no `-ffp-contract`
anywhere in the `Makefile`, in `scripts/build.sh`, or in the hostgate
command line (`scripts/hostgate.sh:86`, `-O1`, likewise no flag). GCC's
default for this language mode is `fast`, and GCC **does** contract: a
test compile of `a*b+c` with the exact Makefile flags produces a single
`vmla.f32`. The saving fact, verified against ARM documentation and
corroborated inside our own tree, is that **`vmla.f32` on VFPv2 is not
fused**: it is a rounded multiply followed by a rounded add (the fused
form, `vfma`, requires VFPv4, which the ARM11 MPCore does not have).
Our own hand-written skinning assembly states this in its header and
relies on it for bit-exactness with the C version:
`source/skin_asm.s:21` — "vmla on VFPv2 is a rounded multiply followed by
a rounded add (the fused VFMA does not exist on this core), so asm and C
agree bit for bit". Shipped-object census agrees: `build/main.o` contains
155 `vmla/vmls` and `build/gs_raster.o` 16, and **zero** `vfma` anywhere
in the B83 ELF. So today's contraction changes instruction selection
only, not rounding: two truncations in, two truncations out — exactly
the property the dossier wants, obtained from the hardware rather than
the flag.

**(c) Where MAC order genuinely matters, it is already hand-preserved.**
- `source/main.c:5639` `mMul` — strict `s += a[…] * b[…]` k-order
  accumulation; `:5661` `mMul_affine_aL` header states rows 0–2 use "the
  SAME 4-term accumulation order as mMul" and the host gate memcmp-verifies
  the fast paths against `mMul`.
- `source/main.c:5759` `mAffineInverse` — determinant and cofactors written
  as explicit mul/sub expression trees in a fixed order.
- `source/skin_opt.h:398+` `skinopt_palette` / bucket loops and
  `source/skin_asm.s` — expression trees reproduced instruction-for-
  instruction (see header quoted above).
- `gmath/gmath_ref.c` — the reference generator is the one place in the
  tree that already pins the flag, in its build instructions:
  `gcc -O0 … -ffp-contract=off` (file header), because on x86 FMA
  contraction would be real. This confirms the project already treats
  contraction as an oracle-side concern, which is where it actually bites.

Residual risk is **future, not present**: if `-mfpu` is ever raised, if a
NEON path is introduced, or if the harness is ever compiled by a
different compiler, `fast` contraction silently becomes a real fused
FMA. That is worth one defensive line, not a bug verdict.

### Patch set — Item 2

**P2.1 — SAFE — Pin the flag.** Add `-ffp-contract=off` to `CFLAGS` in
`Makefile` (line 53 block) and to the hostgate compile line in
`scripts/hostgate.sh:86`. Expected effect on today's code generation:
none to rounding (VMLA may still be emitted — GCC emits it under `off`
on this target too, verified in a test compile — it is a non-fused
instruction); the pin exists so a future toolchain/FPU change cannot
silently fuse. Risk: negligible; if any object changes at all, it is
instruction scheduling, not numerics. Mark the Makefile line with a
one-line comment naming this lane report so a future editor does not
"clean it up".

No change to goalc, the slice, `gmath.c` (it contains no game maths — it
is the checker that calls slice functions and bit-compares outputs), or
`skin_asm.s`.

---

## Item 3 — Signed zero

### What the dossier requires
VFP11 flush-to-zero returns +0 for underflow and reads subnormal inputs
as +0, losing signs the EE keeps; zero3ds re-signs zero results from
operand bits behind an `r == 0` compare. Audit our vector/cross/clip
paths for sign-of-zero-sensitive code.

Note first: because libctru already puts us in RunFast (Item 1), **the
flush-to-zero half of this hazard is already active on device today** —
subnormal inputs are already read as zero and tiny results already flush.
The question is only whether any live code path's *behaviour* depends on
the sign of such a zero (or on a −0 produced by ordinary arithmetic,
which RN/RZ arithmetic can also produce, e.g. `(−1) * (+0)`, `0.0 / −x`,
`(−0) + (−0)`).

### Evidence — harness paths: every candidate site is sign-insensitive

- `source/gs_raster.c:109–116` — triangle area
  `area = (X[1]-X[0])*(Y[2]-Y[0]) - (X[2]-X[0])*(Y[1]-Y[0])`, tested with
  `if (area == 0.0f) continue;` and inverted as `inv = 1.0f / area`.
  `==` cannot distinguish +0 from −0, and the degenerate case is discarded
  before the division. The barycentric weights (`:121–123`) and colour
  MAC chains (`:126–129`) feed `(uint8_t)` casts and `w < 0.0f` tests
  (`:124`); a −0 weight or colour casts/compares identically to +0.
  **Not sensitive.**
- Frustum/plane clip tests, `source/main.c:2710–2713` and the duplicated
  set at `:7507–7510` — four expressions of the form
  `±v·cos ± v·sin + e·… < 0.0f) return false`. A zero result of either
  sign compares false identically. **Not sensitive.**
- `source/gs_ps2.c:137` — perspective divisor guard in `emit_vert`:
  `float q = v->q != 0.0f ? v->q : 1.0f;` then `s / q`, `t / q`. `!=`
  treats −0 as 0, so a −0 q is replaced by 1.0 exactly like +0; a genuine
  negative q keeps its sign because it is non-zero. **Not sensitive.**
- `source/main.c:5759+` `mAffineInverse`: `det != 0.0f ? 1.0f/det : 0.0f`
  (line ~5765) — same reasoning; the sign of a zero determinant is never
  observed. **Not sensitive.**
- Quaternion hemisphere correction, `source/main.c:6192–6196`:
  `dot = qa·qb…; s = dot < 0.0f ? -1.0f : 1.0f;` then renormalise by
  `sqrtf`. A dot of −0 takes the +1 branch, identically to +0 — which is
  also the correct branch, since −0 and +0 are the same hemisphere
  boundary. **Not sensitive.**
- Skinning (`source/skin_opt.h`, `source/skin_asm.s`): weighted position
  MAC chains whose outputs go to the vertex stream. A −0 coordinate
  renders at the same place as +0; no branch in either implementation
  tests a float's sign bit or divides by a skinned value. **Not
  sensitive.**
- `source/gmath.c`: pure bit-compare checker (`got[i] != gmath_expect[i]`
  on `uint32_t`) — it is in fact the one place that *would* catch a
  signed-zero divergence, since it compares bits, but no current case
  produces a zero result from non-zero-signed operands (the
  `vector-negate!` case, `gmath_cases.h`, maps +0.0 → `0.0f - 0.0f` = +0
  under both RN and RZ).

### Evidence — goalc-compiled game code: plausible hotspots, no proof of a live bug

At the level the evidence allows (GOAL sources in
`gklite/corpus-b58.gc`, which is the corpus the slice is built from):

- `vector-cross!` (`corpus-b58.gc:55`) — three mul−mul differences; a
  cross of parallel/anti-parallel vectors is exactly where a lane can be
  a signed zero whose sign the EE would keep. Its consumers in the same
  corpus are the basis-construction paths at `:8849–8867` and
  `:8886–8995`: cross → `vector-normalize!` → cross → normalize. In
  `vector-normalize!` (`:63`) the scale factor is
  `inv = scale / length`, and lanes are multiplied by it. Multiplying
  preserves a zero's sign (`−0 * positive = −0`), and dividing a signed
  zero elsewhere (`x / −0`, `−0 / x`) is where a lost sign would flip a
  result's sign or a saturate direction. The goalc division-by-zero guard
  (frontend IR, Item 2a) saturates `x/0` — **whether that guard derives
  its sign from the operand bits or from comparisons was not verified**
  (see below); if from comparisons, `x / −0` and `x / +0` saturate the
  same way, which is precisely the zero3ds bug shape, one level down.
- `sign` (`corpus-b58.gc:4632`) and `atan2-rad` (`:4640` area) — both are
  written with `<` / `=` comparisons only, so −0 inputs behave as +0;
  whether the *original EE code* distinguished them cannot be settled
  from the decompilation, and the decompiled form is the game's own
  semantics as shipped on PC. **Not sensitive as written.**
- The zero-vector normalize case is already a named, tested behaviour in
  the harness: `source/main.c:11729+` asserts the lanes come out `+0`
  ("goalc div semantics: +0 expected") and checks the first lane's bits
  are exactly `0`. The project has, in effect, already accepted +0 as
  the game's semantics for the most obvious signed-zero case.
- VU0-macro-mode math in the wider game (the commented `rlet` VU0 bodies
  visible e.g. under `vector-normalize!` in the upstream
  `goal_src/jak1/engine/math/vector.gc`) is **not** what our slice
  executes: the corpus defines the scalar GOAL forms, and the slice
  compiles those. Claims about VU0 MAC accumulator sign behaviour
  therefore do not transfer to this build — the exposure, if any, is
  through the scalar forms above.

**Verdict reasoning:** zero3ds's signed-zero class was his *biggest* FP
bug class, but his port reimplemented EE/VU0 library maths in C, where
every operation was his to re-sign. Our maths is the game's own compiled
code plus a harness whose every zero-test is a comparison, not a sign-bit
read. No site was found where a wrong-signed zero changes a branch, a
pixel, or a saturated value in code we control. Patching re-signing into
the harness would be treating a symptom we cannot point at; patching it
into the slice is not available (the slice is generated). The correct
response is gate coverage at the two named hotspots, so a future
divergence becomes a failing case with a name instead of a mystery.

### Patch set — Item 3

**P3.1 — SAFE — Gate cases, no runtime change.** Add to
`source/gmath_cases.h` (+ count/assert updates as in P1.2): (i) a
`vector-cross!`-style case — note `vector-cross!` is in the PROPER test
set in `main.c` but not in the 28 gmath cases — with anti-parallel
inputs (e.g. a = (1,2,3), b = (−2,−4,−6)) whose expected output lanes
are all zero, with expectations recorded **as bit patterns**, so the
sign each lane actually carries on device is printed by the existing
checker; (ii) a `vector-normalize!` case on a vector with one −0 lane
and non-zero length. These cases document current behaviour; if a lane
ever flips sign across a build, the gate names it. Do not pre-judge the
expected sign in the case file — record the EE/PC-oracle expectation and
let the first device run adjudicate; a FAIL here opens a targeted fix,
it is not itself a fix.

**P3.2 — NEEDS-CARE (only if P3.1 or a future bug report convicts a
site) — Re-sign at the convicted site only**, in the harness/GOAL-corpus
layer where the site lives, using the dossier's technique in our terms:
after the operation, if the result compares equal to zero, rebuild its
sign from the operand sign bits (XOR of operand signs for mul/div;
for add/sub of exact opposites, the sign of the larger-magnitude
operand, both-zero case = AND of the signs). Never apply this as a
blanket wrapper over slice functions: the slice is generated, wrappers
would sit in `gklite.c`'s call path for every game function, and
re-signing a zero the game *expects* to be +0 (see the normalize-zero
test above) would create the divergence it claims to fix.

---

## What could NOT be verified

1. **No hardware or emulator run was performed by this lane** (read-only
   audit). The prediction in P1.2 — that a fractional `truncate` case
   fails on device today under RN — is derived from the slice
   disassembly + VFP `vcvt` semantics, not from a measured device result.
   B83's hardware logs were not re-read for FP anomalies.
2. **libctru's internal thread creation** (GSP/citro3d threads inside
   `gfxInitDefault`/`C3D_Init`) was not audited at source level; the
   claim that they receive `initThreadVars`' FPSCR is an inference from
   libctru's architecture plus the ELF evidence that exactly two FPSCR
   writes exist in the binary and both are libctru's. The B36-pinned
   libctru (`scripts/build.sh` uses `CTRULIB=$TC/ctru-b36-prefix`) was
   identified in the ELF of the shipped B83 binary, not re-checked
   against the pinned source tree.
3. **The goalc div-by-zero guard's sign derivation** (bit-based vs
   comparison-based) was not traced through the emitter patch; this is
   the one place a signed-zero divergence could already be baked into
   every game division. It is checkable by reading the guard's IR
   lowering in `tools/opengoal/armv6-goalc-target.patch` or by a
   targeted slice test (`x / −0` vs `x / +0` saturation sign) — P3.1's
   cases do not cover it; a division case should be added if the build
   lane wants this closed.
4. **The full game image beyond the corpus** — levels/DGO-loaded GOAL
   code that is not in `corpus-b58.gc` was not audited for
   sign-of-zero or conversion-rounding sensitivity; the audit covers
   the harness, the gmath corpus, and the engine/math corpus the slice
   is built from.
5. **Whether qemu's FPSCR default in the hostgate matches any of this**
   was not measured; P1.1's hostgate-parity step exists precisely
   because the gate's current FP environment is uncharacterised.
6. **Subnormal *magnitudes* (not just signs)** — RunFast flushing also
   changes results where the EE would keep a subnormal's magnitude
   (EE itself flushes on VU0 but the EE FPU keeps subnormals). No site
   was audited for magnitude-sensitivity to flushing; the dossier treats
   RunFast as mandatory for survival on this kernel, so this is an
   accepted platform divergence, recorded here rather than investigated.

## Consolidated minimal patch set for the build lane

| Patch | Files | Change | Mark |
|---|---|---|---|
| P1.1 | `source/main.c` (new `jak_fp_init`, call in `main` + 2 thread fns), `source/witness_jak.c` (sampler entry), `gensrc/hostgate.c` (parity call) | Write FPSCR = `0x03C00000` whole-register at thread start | **NEEDS-CARE** (gate-oracle + one-variable-per-build; see risks) |
| P1.2 | `source/gmath_cases.h`, `source/gmath_expect.h`, `source/gmath.h`, `source/gmath.c` (count) | Two fractional `truncate` cases (1.9, −1.9) | SAFE |
| P2.1 | `Makefile` CFLAGS, `scripts/hostgate.sh` compile line | Add `-ffp-contract=off` + explanatory comment | SAFE |
| P3.1 | `source/gmath_cases.h` (+ counts as P1.2) | Bit-pattern cross/normalize signed-zero probe cases | SAFE |
| P3.2 | convicted site only, if ever | Re-sign zero results from operand bits | NEEDS-CARE, conditional — do not apply pre-emptively |

Suggested sequencing under one-variable-per-build: P1.2 + P3.1 first
(they only add gate cases and will characterise current behaviour),
then P2.1 (no expected numeric change), then P1.1 alone in its own
build with the gmath gate adjudicated per P1.1 risk 1.
