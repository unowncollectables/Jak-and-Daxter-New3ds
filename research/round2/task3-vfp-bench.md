# Task 3 — VFP Math Micro-Benchmarks (Jak 1 Phase 0, Spike 1)

**Round 2, Task 3 of the Jak 1 (OpenGOAL) New 3DS port investigation.**
Built and run 2026-12-03 on this VM. Inputs read first:
`../stream2-vector-math.md` (Round 1 Stream 2) and the Spike 1 section of
`~/workspace/jak-phase0-scope.md` (§1, esp. §1.4 test slice, §1.5 pass bands,
work item 1.2.9 hand-written C baseline).

**Deliverables:** harness source in [`bench/`](bench/) (see
[`bench/README.md`](bench/README.md)); captured outputs in
[`bench/results/`](bench/results/) (`host-run.txt`, `qemu-run.txt`,
`vfp-counts.txt`). On-device protocol in §6 below.

**Labelling:** **[MEASURED]** = a run on this VM produced the number.
**[COUNTED]** = objdump census of the compiled ARM object.
**[ESTIMATE]** = arithmetic on VFP11 documentation timings (ARM DDI 0274
Table 4.17, via Stream 2 §2.2). **No number in this document is a
measurement on real ARM11 hardware** — the only such measurement is the
on-device protocol in §6, which is Nate's run to make.

---

## 0. TL;DR

- The harness exists, builds three ways (x86-64 host, ARMv6 Linux ELF,
  ARMv6 hard-float object with the exact devkitARM-class flags from
  scope §0.4), and runs end-to-end in all three. 19 op families from the
  GOAL math slice, each implemented twice: a scalar f32 version mirroring
  the GOAL source's arithmetic order and its own Taylor-polynomial trig,
  and an independent double-precision/libm reference.
- **Correctness [MEASURED]:** every algebraic op matches the reference to
  ≤9.6e-07 abs (f32 rounding level); GOAL's own trig polynomials are the
  only larger deviations, and they are *GOAL's* error, faithfully
  reproduced: sin-rad ≤8.8e-05, cos-rad ≤3.7e-04, GOAL-algorithm slerp
  ≤1.7e-06 vs textbook slerp. The full correctness table is **bit-for-bit
  identical between the x86-64 host run and the ARMv6 run under qemu**
  (same max errors, same exact-match counts, line for line) — the scalar
  C arithmetic reproduces exactly across ISAs. One exception found:
  `normalize(0-vector)` yields `-nan` on x86, `nan` on ARM — NaN sign is
  a real bit-exactness-gate hazard (§2.3).
- **Analytic ARM11 pricing [COUNTED + ESTIMATE]:** gcc -O2's ARMv6/VFP
  code for this C is FMAC-rich (dot = 3 vmla; quaternion*! = 12 vmla +
  4 vmul; matrix*! = 64 FMAC-pipe ops per call) but issue-bound:
  ~61 instructions per `vector-matrix*!`, ~215 per `matrix*!` once
  loads/stores, loop overhead and the aliasing-safe result temp are
  counted. Priced soak mix (§5): **≈2.6 ms** at Stream 2's pipe-model
  costs, **≈4.7 ms** at this compiled C's instruction-count costs —
  i.e. the illustrative busy-frame mix straddles the scope's 4 ms
  budget, and which side it lands on is a codegen-quality question,
  exactly what Spike 1 exists to measure on hardware.
- **qemu [MEASURED, with the loud caveat in §4]:** the ARMv6 ELF runs
  under `qemu-arm -cpu arm11mpcore` and its correctness output matches
  the host exactly. Its *timing* output is emulator wall-clock and
  contains physically impossible orderings (chain slerp "faster" than
  stream slerp) — it supports "the code executes and is correct on
  ARMv6/VFP", and nothing about cycles.
- **Host timing [MEASURED, host-only]:** soak mix 1.37 ms in the
  quietest run, up to 10.5 ms under this shared VM's contention
  (load avg 3–4.6 on 1.5 shared vCPUs). Reported for sanity only;
  x86 OoO numbers say nothing about the ARM11 either way.

---

## 1. What was built

### 1.1 The implementations

`bench/jak_math_scalar.c` — the code being priced. Every function mirrors
the GOAL original in the local clone
(`downloads/jak-project/goal_src/jak1/engine/math/*.gc`,
`engine/geometry/bounding-box.gc`), read directly for this task:

- **Layout/conventions:** `vector`/`quaternion` = 4×f32, quaternion stored
  (x, y, z, w) scalar-last as in GOAL; `matrix` = 4 row vectors;
  `vector-matrix*!` is the row-vector form `dst[j] = Σᵢ vec[i]·mat.row[i][j]`
  (the VU original's broadcast-accumulate order, accumulation in the same
  sequence).
- **Accumulation order** follows the sources: `vector-dot` accumulates
  sequentially from 0.0f over xyz only (vector-h.gc); `vector4-dot` adds w.
- **`quaternion-slerp!` is GOAL's real algorithm**, not the textbook one:
  dot → sign flip → near-parallel branch (lerp + normalize) → otherwise
  θ recovered via `atan-series-rad((sinθ−cosθ)/(sinθ+cosθ))`, weights from
  the `vector-sin-rad!` polynomial, scaled by 1/sinθ (quaternion.gc
  lines 487–531, read for this task).
- **Trig is GOAL's own polynomials with the exact bit-pattern
  coefficients** from trigonometry.gc: sin-rad (5 terms, c₀ = bits
  0x3f7fffde …), cos-rad (4 terms), atan-series-rad (8 terms +
  π/4 constant). No libm trig anywhere in the scalar TU.
- `vector-cross!` writes w = 0 (GOAL leaves w as junk; the harness
  excludes w from its error check and says so).
- Bounding-box: `box-vector-inside?` (edge counts), `box-vector-enside?`
  (edge does not count), `add-point!`, plus a closest-point
  sphere-vs-AABB overlap as the representative branchy geometry test.

`bench/jak_math_ref.c` — the oracle: same formulas independently coded
with double accumulation and libm (`sin`/`cos`/`acos` textbook slerp).
Deliberately *not* the same code, so scalar-side bugs surface as error
instead of being duplicated.

`bench/bench.c` — deterministic corpus (LCG, seed fixed: identical
inputs on every platform, 2048 cases/op + edge cases), correctness
section, stream timing (independent array elements — latency-hidden),
chain timing (result feeds next input — latency-exposed), and the soak
mix. `bench/bench_platform.h` is the only platform file
(`clock_gettime` on POSIX; `svcGetSystemTick()` under `-DJAK_ON_3DS`).
`bench/device_main.c` is the libctru entry point for the device build.

### 1.2 Build rules that are part of the experiment

- `-O2`, **no `-ffast-math`** anywhere (scope §1.2.9 baseline discipline).
- Scalar TU compiled `-fno-tree-vectorize`: without it, host gcc
  auto-vectorizes the "scalar" code into SSE — a thing the ARM11 cannot
  do — and the host numbers would be pricing a different program.
- ARM pricing object: `arm-none-eabi-gcc -march=armv6k -mfpu=vfpv2
  -mfloat-abi=hard -mtune=mpcore -mtp=soft` (scope §0.4 flags).
- qemu ELF: `arm-linux-gnueabi-gcc`, same march/mfpu, `-mfloat-abi=softfp
  -static` (that toolchain's ABI; floats cross calls in core registers —
  a small extra tax vs the hard-float device build, noted where relevant).

### 1.3 Two build traps found while writing it (both Spike-1-relevant)

1. **`memcpy`-based float bit-casts do not constant-fold under
   `-ffreestanding`** [MEASURED]: the first ARM build of sin-rad
   contained a real `bl memcpy` *per polynomial coefficient* (59
   instructions, 5 calls). A union type-pun folds cleanly (23
   instructions, 0 calls). A transpiler that materializes GOAL's
   `(the-as float #x…)` constants naively will hit the same class of
   trap; constants must be emitted as immediates/literal-pool floats.
2. **`atan-rad`'s series has a hard domain wall** [MEASURED]: GOAL's
   `atan-series-rad((x−1)/(x+1))` only converges for x ≥ 0; at x ≈ −1
   the ratio explodes and x¹⁵ overflows to `inf` in f32. GOAL's own
   callers keep it in range via atan2-style wrappers. The harness
   restricts its atan corpus to [0.05, 2.05] and documents why — a
   bit-exact corpus generator (work item 1.2.7) must do the same or it
   will "discover" this repeatedly.

---

## 2. Correctness results [MEASURED]

Corpus 2048 cases/op, scalar vs double/libm reference. Identical results
on x86-64 host and ARMv6-under-qemu (see §4.1).

| Op | max abs err | exact (bit) matches | verdict |
|---|---|---|---|
| vector+! | 0.0 | 8192/8192 | PASS (bit-exact vs double oracle) |
| vector+*! | 2.4e-07 | 6565/8192 | PASS |
| vector-dot | 9.5e-07 | 1154/2048 | PASS |
| vector4-dot | 9.5e-07 | 1059/2048 | PASS |
| vector-cross! | 4.8e-07 | 3975/6144 | PASS |
| vector-length | 2.4e-07 | 1798/2048 | PASS |
| vector-normalize! | 1.2e-07 | 3596/6144 | PASS |
| vector-matrix*! | 4.8e-07 | 4196/8192 | PASS |
| matrix*! | 2.4e-07 | 18536/32768 | PASS |
| quaternion*! | 1.2e-07 | 4150/8192 | PASS |
| quaternion->matrix | 1.2e-07 | 24452/32768 | PASS |
| quaternion-slerp! (GOAL alg.) | 1.6e-06 | 387/8192 | PASS |
| sin-rad (GOAL poly vs libm) | 8.7e-05 | 92/2048 | PASS — this is GOAL's own approx. error |
| cos-rad (GOAL poly vs libm) | 3.7e-04 | 29/2048 | PASS — ditto; worst family |
| atan-rad via series | 2.4e-07 | 847/2048 | PASS |
| box inside?/enside? | — | 0 mismatches / 4096 tests | PASS |

Reading of the table:

- The algebraic ops sit at f32 rounding level (≤ ~4 ulp). Against the
  scope's *actual* gate — bit-exact vs PC OpenGOAL (§1.5) — the relevant
  observation is the exact-match column plus §4.1: where the C
  accumulation order matches GOAL's, results are reproducible
  bit-for-bit across compilers/ISAs in the majority of cases, and the
  residual differences are last-ulp ordering effects, not algorithmic
  drift. Whether PC goalc contracts mul+add into true FMA (Stream 2
  §2.2's open question) remains the one systematic bit-exactness risk
  this harness cannot settle from here.
- **The trig rows are the spike's friend:** sin/cos "errors" of
  8.7e-05 / 3.7e-04 are not bugs — they are the difference between
  GOAL's polynomials and true trig, i.e. *the game itself* is this
  inaccurate on PS2/PC. Any port that substituted libm sin/cos would be
  **less** faithful (and would fail the bit-exact gate). The polynomials
  are cheap (§5) — there is no reason to ever replace them.
- GOAL's slerp algorithm, despite its atan-series detour, is accurate
  to 1.6e-06 vs textbook slerp — the detour costs instructions (§5)
  but not meaningful accuracy.
- Edge cases [MEASURED]: identity quaternion → exact identity matrix;
  slerp(t=0) returns a to 2.8e-07; slerp(q,q) takes the near-parallel
  branch and returns q; sin-rad(0)=0, cos-rad(0)=1,
  atan-series-rad(0)=π/4 exactly (by construction — the π/4 is an
  additive constant in the series, §1.3.2's domain note applies);
  denormal-input dot returns 0 on both platforms/implementations
  (product underflows f32 either way — this corpus does *not* separate
  FTZ from non-FTZ; a discriminating denormal test is a 1.2.7 corpus
  item, still open).

### 2.3 The NaN-sign divergence [MEASURED]

`vector-normalize!` of the zero vector: x86-64 build → `(-nan, -nan,
-nan)`; ARM build → `(nan, nan, nan)`. Both are "a NaN", from the same
source, differing only in the sign bit of the default NaN each FPU
produces for 0/0. GOAL divides by the length too, so the *existence* of
the NaN is faithful; its bit pattern is platform-defined. The spike's
bit-exact gate (§1.5) will trip on exactly this class of difference —
the corpus/oracle (1.2.7) needs an explicit NaN policy (canonicalize
NaNs in the comparison, or enumerate the inputs that produce them)
decided *before* the first device run, or the first FAIL will be this,
not a backend bug.

---

## 3. Host timing [MEASURED — HOST-ONLY, x86-64]

First (quietest) run, ns/op, stream / chain. Full log:
`bench/results/host-run.txt` (a later, contended run — see warning).

| Op | stream | chain | | Op | stream | chain |
|---|---|---|---|---|---|---|
| vector+! | 3.2 | — | | quaternion*! | 7.5 | 41.9¹ |
| vector+*! | 3.5 | — | | quaternion-normalize! | 40.2² | — |
| vector-dot | 7.3 | 15.8 | | quaternion->matrix | 23.4 | — |
| vector4-dot | 7.2 | — | | quaternion-slerp! | 71.0 | 52.1 |
| vector-cross! | 3.6 | — | | sin-rad | 8.9 | — |
| vector-length | 6.7 | — | | vector-sin-rad! | 16.8 | — |
| vector-normalize! | 5.0 | 42.7 | | box-inside? | 5.3 | — |
| vector-matrix*! | 16.9 | 31.7 | | sphere-box-overlap | 47.3 | — |
| matrix*! | 61.5 | — | | transform-vectors! (per vec) | 18.5 | — |

¹ chain row is quaternion*!+normalize combined. ² host glibc `sqrtf`
slow path (errno wrapper) — a host artifact, absent on ARM where
`quaternion-normalize!` compiles to one `vsqrt`/`vdiv`.

**Soak (host): 1.37 ms/frame in the quietest run.**

> ⚠ **Host-timing reliability warning [MEASURED]:** across four runs on
> this shared VM (1.5 shared vCPUs, load average 3.0–4.6 from other
> tenants' work), the soak number ranged **1.37 → 10.5 ms** and
> individual ops swung up to ~15× (matrix*! 61 → 989 ns). Correctness
> output was bit-identical in every run; timing was not. Treat every
> host ns figure as "order of magnitude, on a fast OoO x86, maybe" —
> which is all host timing could ever claim for an ARM11 question
> anyway. The saved `host-run.txt` is a contended run (soak 4.93 ms);
> the table above is the quiet run. Neither is evidence about the 3DS.

---

## 4. ARMv6 run under qemu [MEASURED — with loud caveat]

Setup: `qemu-user` + `gcc-arm-linux-gnueabi` installed via apt on this
VM (first attempt failed on a mirror fetch error; succeeded with
`--fix-missing` after another tenant's apt run released the dpkg lock).
Binary: ELF32 ARM, `-march=armv6k -mfpu=vfpv2 -mfloat-abi=softfp -static`.
Run: `qemu-arm -cpu arm11mpcore ./bench_arm 4` (scale 4 shortens timing
loops; correctness is unscaled). Full log: `bench/results/qemu-run.txt`.

### 4.1 What the qemu run DOES support

- **The ARMv6/VFP build executes correctly end-to-end** — no illegal
  instructions, no ABI surprises, the whole harness (including the
  softfp calling convention) runs to `END`.
- **Correctness portability [the valuable part]:** the entire CORRECT
  section is **identical to the x86-64 host run** — every max_abs_err
  and every exact-match count matches line for line (e.g. vector-dot
  1154/2048 exact on both; slerp max err 1.609e-06 on both). The scalar
  C, compiled by two different gcc targets, produces the same f32
  bit patterns. This is direct evidence that a Route-B-style C slice
  does not drift between the PC oracle environment and ARMv6/VFP —
  the strongest correctness signal available short of hardware.
- The one divergence is the NaN sign of §2.3 (qemu's ARM NaN matches
  the expected ARM behaviour — positive default NaN).

### 4.2 ⚠⚠ What the qemu run CANNOT support — timing is NOT cycle-accurate

**qemu-user translates guest code to host code and runs it at host
speed. Its "ns/op" is host wall-clock per emulated op, including JIT
translation behaviour. It has no model of the ARM11 pipeline, the
VFP11's 8-cycle FMAC latency, the 15-cycle divide throughput, caches,
or the 804 MHz clock.** Proof from the run itself [MEASURED]:

- chain `quaternion-slerp!` = **1083 ns** vs stream slerp = **5367 ns**:
  on any real hardware the dependent-chain form cannot be 5× *faster*
  than the independent form of the same op. (Cause: qemu's TB caching
  rewards the chain loop's single hot block.)
- chain `vector-normalize!` (532 ns) "beats" stream normalize
  (1073 ns); stream `vector-rotate*!` (462 ns) "beats" stream
  `vector-matrix*!` (1449 ns) by 3× for what is ¾ of the same work.
- qemu soak: **169.9 ms/frame** — a number that, if believed, would
  kill the project on the spot, and which means literally nothing:
  it is ~100× the host's own soak for identical arithmetic.

**Permitted uses of the qemu timing column: none, for performance.**
It exists in the log because the harness prints it unconditionally;
the report's pricing (§5) is built from instruction counts and
documentation timings instead, and the verdict-grade timing is the
on-device protocol (§6). Anyone quoting qemu ns/op as ARM11 evidence
has misread this section.

---

## 5. Analytic ARM11 pricing [COUNTED + ESTIMATE]

Method: `arm-none-eabi-objdump -d` census of the hard-float ARM object
(`bench/count_vfp.py`, full table in `bench/results/vfp-counts.txt`),
multiplied out for loop bodies, then priced with VFP11 timings
(DDI 0274 Table 4.17, via Stream 2 §2.2: FMAC/FMUL/FADD throughput 1,
latency 8; FLD throughput 1, latency 4; FDIV/FSQRT throughput 15,
latency 19). The ARM11 is single-issue in-order, so *dynamic total
instruction count* is the practical cycle floor for latency-hidden
code; dependent chains add latency stalls on top.

### 5.1 Per-operation census and cycle estimates

Static counts are per function body; "dyn." multiplies loop bodies
(vector-matrix*! ×4, matrix*! ×16, vector-sin-rad! ×4). LDST = VFP
load/store-pipe instructions. Estimates are per call, interleaved
(latency-hidden) shape.

| Op | FMAC | FMUL | FADD | DIV/√ | LDST | dyn. instrs | est. cycles | Stream 2 §5.2 model |
|---|---|---|---|---|---|---|---|---|
| vector+! | 0 | 0 | 4 | 0 | 12 | 17 | ~17–20 | — |
| vector+*! | 4 | 0 | 0 | 0 | 12 | 17 | ~17–20 | — |
| vector-dot | 3 | 0 | 0 | 0 | 7 | 12 | ~12 stream / ~28 chain | ~10 / ~28 |
| vector4-dot | 4 | 0 | 0 | 0 | 9 | 15 | ~15 / ~35 | ~12 / ~35 |
| vector-cross! | 3 | 3 | 0 | 0 | 9 | 18 | ~18–22 | ~14 / ~40 |
| vector-length | 3 | 0 | 0 | √ (call) | 4 | 9 + sqrt | ~20–30 | (in normalize) |
| vector-normalize! | 3 | 3 | 0 | 1 + √ | 12 | 26 + sqrt | ~45–60 | ~45 / ~70 |
| vector-matrix*! | 16 dyn | — | — | 0 | ~28 dyn | ~61 | ~60–70 | ~25 / ~45 |
| matrix*! | 64 dyn | — | — | 0 | ~96 dyn | ~215 | ~200–220 | ~90 / ~140 |
| quaternion*! | 12 | 4 | 0 | 0 | 12 | 29 | ~29–35 | ~28 / ~50 |
| quaternion-normalize! | 4 | 4 | 0 | 1 | 14 | 29 | ~45–55 | — |
| quaternion->matrix | 0 | 9 | 15 | 0 | 15 | 48 | ~48–55 | ~45 / ~80 |
| sin-rad | 4 | 7 | 0 | 0 | 5 | 23 | ~23–28 | — |
| cos-rad | 4 | 4 | 0 | 0 | 5 | 20 | ~20–25 | — |
| vector-sin-rad! | 44 dyn | — | — | 0 | ~28 dyn | ~81 | ~80–90 | — |
| atan-series-rad | 8 | 9 | 1 | 0 | 9 | 38 | ~38–45 | — |
| quaternion-slerp! | ~13 + called | ~14 + called | 5 | 2 | ~34 + called | ~230–260 | ~230–280 | ~150 / ~250 |
| box-inside? | 0 | 0 | 0 | 0 | 9 (+12 vcmp) | 31 | ~25–31 | — |
| sphere-box-overlap | 1 | 1 | 1 | 0 | 4 (+8 vcmp) | 24 | ~24–40 (branchy) | — |

Findings from the census:

1. **gcc contracts aggressively to FMAC.** vector-dot compiles to
   1 vmul-equivalent + vmla chain (counted: 3 FMAC-class of 3 pipe
   ops); quaternion*! is 12 vmla + 4 vmul for its 16 muls — the
   multiply-accumulate shape GOAL's VU code uses maps 1:1 onto VFP11
   FMAC instructions in C. The "no FMA shortcut" worry in scope
   §1.3.2 does not apply to VFP11 (Stream 2 §2.2 already corrected
   this); the compiled C proves the compiler finds them unaided.
2. **The tax is not arithmetic — it's traffic and issue slots.**
   vector-matrix*! has 16 FMAC-pipe ops but ~61 dynamic instructions:
   4-wide loads per matrix row element group, a stack-resident result
   temp (the function must be aliasing-safe: `dst` may equal `vec`,
   exactly as GOAL permits), and ARM-side loop/address overhead.
   matrix*! is the extreme: 64 pipe ops, ~215 instructions — a
   ~3.4× issue overhead. Stream 2's §5.2 model (25 / 90 cycles)
   prices register-resident ideal code; compiled C from memory-resident
   GOAL-shaped data costs ~2.4× that on these two ops. **This gap —
   not the FPU — is what the ≤3×/6× bands will actually be measuring,**
   and it cuts in favour of the bands being meaningful: there is ~2–3×
   of headroom between "gcc on naive C" and "pipe-bound" for a real
   backend (Route A) or better-shaped C to win back.
3. **Divides/sqrt are where the cliff is, and the slice mostly avoids
   them:** only normalize-family ops pay FDIV/FSQRT (1 each). Slerp's
   cost is not trig accuracy, it's *volume*: ~230–260 instructions
   because GOAL's algorithm calls the full atan series + 4-wide sin
   poly + a dot + a divide. At ~250 cycles it's ~8× a quaternion*! —
   slerp call *rate*, not slerp existence, is the budget question.
4. **Box tests cost zero FMAC-pipe ops** — they're vcmp + branches,
   i.e. pure latency/issue cost (~25–31 cycles for 6 compares). Cheap
   individually, and exactly the "latency-bound chain" family Stream 2
   flagged; at collision call rates they belong in the soak mix's
   "assorted" bucket, which the illustrative mix may underweight.

### 5.2 Soak mix, priced analytically [ESTIMATE]

Stream 2 §5.4's illustrative busy-frame mix (20k vector-matrix*!,
4k matrix*!, 8k quaternion*!, 2k slerp, 30k assorted dot/cross/
normalize), 4 ms budget = 3.216M cycles @ 804 MHz:

| Pricing basis | vec-mat | matrix* | quat* | slerp | assorted | **total cycles** | **ms @804 MHz** | vs 4 ms |
|---|---|---|---|---|---|---|---|---|
| Pipe-model (Stream 2 §5.2 interleaved) | 25 | 90 | 28 | 150 | ~23 avg | ≈2.07M | **≈2.6 ms** | INSIDE |
| This harness's compiled C (instruction-count) | 65 | 210 | 32 | 255 | ~28 avg | ≈3.76M | **≈4.7 ms** | OVER |

The mix straddles the budget, and the deciding variable is codegen
quality on two ops (vector-matrix*! and matrix*! are 1.30M + 0.84M of
the 3.76M). That is a *useful* spike result, not a hedge: it says the
4 ms budget is neither safe nor fantasy for this mix — it is a bet on
achieving better-than-naive-C codegen on the transform ops, which is
precisely the PASS/STOP discrimination §1.5's bands were designed to
make on hardware. (Reminder: the mix itself is illustrative — real
call counts come from work item 1.2.7's PC profiling, and §1.5
re-derives the budget from them.)

### 5.3 Cross-check vs Stream 2's sustained-rate estimate

The instruction-count pricing implies ~0.20–0.30 GFLOP/s for this
compiled-C shape (112 FLOP per matrix*! per ~210 cycles ≈ 0.53
FLOP/cycle on that op in isolation, diluted by the non-FLOP-heavy
families) — consistent with Stream 2 §5.1's "realistic engine-math
average 0.25–0.45 GFLOP/s" band and its ~0.35 planning number. Two
independent methods (Pi-benchmark anchoring there, instruction census
here) land in the same place.

---

## 6. On-device test protocol (Spike 1, for Nate's hardware)

This is the exact procedure that turns this harness into the verdict
the scope asks for. It follows Nate's house style: numbered build,
~2 minutes, log on SD, hardware is the verdict.

### 6.1 What gets built

- One numbered build, `JakP0-Build N` (Phase 0 numbering shared with
  Spike 2, per scope §2.5): the P0 skeleton app with `bench.c` +
  `jak_math_scalar.c` + `jak_math_ref.c` + `device_main.c` compiled
  with devkitARM flags `-march=armv6k -mtune=mpcore -mfloat-abi=hard
  -mtp=soft -DJAK_ON_3DS -O2`, New-3DS RSF profile (804 MHz, L2 on,
  124 MB). Delivered as CIA (3dsx acceptable for the first crashy
  iteration) via the patch-builder/GitHub Actions route. No ISO, no
  game data — the harness is self-contained.
- **Two variants of the same build number's test, run back to back:**
  (a) this harness as-is = the **hand-written C baseline** (scope work
  item 1.2.9 — this C *is* idiomatic C for these algorithms);
  (b) the candidate under test (Route B transpiled GOAL, or Route A
  backend output) compiled into the *same* harness main, replacing
  `jak_math_scalar.c`'s function bodies. Same corpus, same timing
  loops, same log format — the ratio is then apples-to-apples by
  construction.

### 6.2 What Nate runs (target ≤ 2 minutes)

1. Install/boot `JakP0-Build N`. Bottom screen shows the build number
   and "running…".
2. Wait. The harness runs correctness, then stream timing, then chain
   timing, then the soak, at scale 4 (device default in
   `device_main.c`, chosen so the whole run is well under 2 minutes
   including boot). No input needed.
3. "DONE — log written" appears. Press START to exit (or HOME).
4. The log is `sdmc:/jakp0-s1-log.txt`. If the build crashed, the
   partial log plus `sdmc:/jakp0-s1-crash.txt` are on SD instead —
   that is still a result; send both.

### 6.3 What the log contains

- Line 1: build number (house style).
- Line 2: `JAKVFPBENCH platform=new3ds-arm11 (libctru svcGetSystemTick)
  ticks_per_sec=268123480 scale=4`.
- `CORRECT …` lines (§2 format) — on device these compare the build's
  math against the bundled reference implementation.
- `TIME stream …` / `TIME chain …` lines per op (ns/op).
- `SOAK ms_per_frame=…` line.
- `SINK …` checksum + `END` (absence of `END` + presence of the crash
  marker = crashed run, and where it stopped is in the partial log).

Timing on device comes from `svcGetSystemTick()` (268123480 Hz), so
ns/op in the log is real ARM11 wall time for the loop — the first
trustworthy timing this project will have.

### 6.4 How the scope's bands get scored from the log

Per scope §1.5, with the two variants of §6.1 run on the same hardware:

1. **Correctness gate (hard):** the candidate build's log must show
   every `CORRECT` verdict PASS **and** — the real gate — the
   candidate's outputs must be bit-exact vs the PC OpenGOAL oracle
   corpus (work item 1.2.7's data file, compared PC-side after the
   run; the harness's internal reference check is the smoke test, not
   the gate). NaN policy per §2.3 must be settled before scoring.
   Any unexplained mismatch = FAIL until explained.
2. **Per-family ratio:** for each op family, `ratio = candidate
   ns/op ÷ C-baseline ns/op` from the two logs' `TIME stream` lines
   (use stream for throughput families; report chain ratios
   additionally for dot / normalize / slerp, the latency-bound
   families — Stream 2 §6.2: never let a median hide a bad family).
3. **Bands (scope §1.5, verbatim thresholds):**
   - **PASS:** median ratio ≤ 3× across families, no family > 6×,
     **and** soak (step 4) inside budget.
   - **STOP-AND-DECIDE:** median 3–6×, or vector-matrix*!/matrix*!
     (the hot transform family) in 6–10×.
   - **FAIL:** median > 6×, or a whole family incorrect.
4. **Absolute soak:** candidate log's `SOAK ms_per_frame` vs **4.0
   ms** at 804 MHz. INSIDE/OVER is printed by the harness; if work
   item 1.2.7's measured call counts replace the illustrative mix,
   update the mix constants at the top of `bench.c`'s `soak()` (they
   are named constants, one-line change) and re-derive the budget per
   §1.5's method — the log line records the mix used.
5. **FTZ/RunFast check (one extra minute, do it on the first device
   run):** repeat the run once with the VFP in RunFast mode
   (FPSCR flush-to-zero + default-NaN, set by the runner) and diff the
   two logs' CORRECT sections. Any line whose verdict or error changes
   is a denormal-sensitive op — that list is a required input to the
   scope's bit-exactness decision (Stream 2 §2.6), and it's free to
   collect while the build is on the device.

### 6.5 What a completed run decides

A PASS on both variants' logs closes Spike 1 unknown U3 (VFP
throughput on engine-shaped code) with hardware numbers, prices U4
(allocator/codegen quality) as the measured ratio, and either
justifies Route B as the Phase 1 compiler or sends the decision to
Route A with the ratio as its target. A STOP/FAIL is equally a
deliverable: the per-family table names which family killed it.

---

## 7. Caveats and what this task did NOT do

- **No real-hardware numbers exist yet.** Host timing is x86 (and
  contention-noisy, §3); qemu timing is meaningless for cycles (§4.2);
  §5 is instruction counting + documentation timings. The chain of
  evidence is deliberately honest about which rung each number sits
  on. The §6 protocol is the rung that counts.
- The qemu ELF used the **softfp** ABI (arm-linux toolchain), the
  pricing object and the device build use **hard-float**; instruction
  counts come only from the hard-float object. Softfp adds float
  register shuffling at call boundaries — one more reason qemu timing
  was never going to transfer.
- `vector-length`/`vector-normalize!` call libm `sqrtf` in the C
  source; on the device build that resolves to a `vsqrt` sequence in
  practice, but the pricing object shows a call — the ~45–60 cycle
  estimate for normalize carries that uncertainty (±15 cycles).
- The soak mix is Stream 2's *illustrative* mix, not measured Jak 1
  call counts (nobody has them yet — work item 1.2.7). §5.2's
  straddle-the-budget result is a statement about the mix, and the
  method, not about Sandover's real frame.
- GOAL functions *not* covered: matrix inverses (3x3/4x4), matrix
  constructors (rotate/axis-angle), transformq glue, euler — the
  harness covers the families the task named (vector, matrix multiply,
  quaternion, matrix-vector transform, bounding-box, + trig/slerp as
  the latency-bound representatives). Extending the corpus is
  mechanical: one function pair + one CORRECT block + one timing
  kernel each.
- One GOAL source oddity preserved in the report trail: the
  atan-series x⁷ coefficient is written `#xbe0e6c63` (9 hex digits) in
  `trigonometry.gc`; read as 0xbe0e6c63. With that reading the series
  reproduces atan to 2.4e-07 in its domain, which strongly suggests
  the reading is right.

## 8. Sources

- GOAL semantics: local clone `downloads/jak-project/goal_src/jak1/
  engine/math/{vector,vector-h,matrix,quaternion,trigonometry}.gc`,
  `engine/geometry/bounding-box.gc` (read directly, this task).
- VFP11 timings: ARM DDI 0274 Table 4.17, via `../stream2-vector-math.md`
  §2.2 (verified there).
- Bands, budgets, work items: `~/workspace/jak-phase0-scope.md`
  §1.2.9, §1.4, §1.5.
- Runs: `bench/results/host-run.txt`, `bench/results/qemu-run.txt`,
  `bench/results/vfp-counts.txt` (this task, 2026-12-03).
