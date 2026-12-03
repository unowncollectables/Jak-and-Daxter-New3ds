# Stream 2 — Vector Math Reality: VFPv2 Scalar vs the VU/NEON World

**Dossier:** Porting Jak 1 (OpenGOAL decomp) to New 3DS
**Target CPU:** ARM11 MPCore (ARMv6K, VFPv2 / VFP11 coprocessor, **no NEON**) @ 804 MHz,
4 cores (realistically: 1 main app core + partial syscore + 1 spare New-3DS core)
**Question set:** (1) How much of Jak 1's hot math is 128-bit VU-style work, and how do
upstream (AVX) and the ARM64 forks (NEON) implement it? (2) Real VFPv2 throughput
evidence. (3) Pricing the NEON-vs-VFP gap. (4) Multi-core reality. (5) Bottom-line
FLOP/s estimate, per-frame translation, and a verdict on the Phase 0 scope's bands
(PASS median ≤3× vs C baseline, STOP 3–6×, FAIL >6×; soak ≤4 ms of engine math/frame)
from `~/workspace/jak-phase0-scope.md` §1.3–§1.5.

**Labelling:** **[VERIFIED]** = grounded in a cited source read during this research.
**[ESTIMATE]** = my arithmetic/judgement built on verified inputs — the inputs are
cited, the conclusion is mine. **What I could not verify** is collected in §7.

**Local-clone note:** the task pointed at a local clone at
`~/workspace/research_notes/jak-deep/downloads/jak-project`. That directory contains
only a `.git` stub (no checked-out working tree), so no code was read from it. All
jak-project evidence below comes from the project's public GitHub repo, its generated
source documentation on opengoal.dev, and the OpenGOAL porting docs — paths are given
so the same files can be checked in a real checkout.

---

## 0. TL;DR

- Jak 1's engine math library is *structurally* 128-bit: `vector`, `quaternion` and
  `matrix` are all built on a `quad: uint128` field, and the hot operations are exactly
  the expected ones — vector×matrix, 4×4 matrix multiply/compose, quaternion
  multiply/slerp, dot/cross/normalize, and 4-wide Taylor-series trig. On x86 goalc
  lowers these to AVX; the ARM64 forks lower them to NEON. **[VERIFIED, §1]**
- **Correction to the scope's §1.3.2 premise:** VFP11 (the ARM11's VFPv2 unit) is *not*
  a naive scalar FPU. It has a dedicated FMAC pipeline that accepts one
  single-precision multiply-accumulate **per cycle** (latency 8), one FADD/FMUL per
  cycle, and a short-vector mode. Peak SP throughput is therefore **2 FLOP/cycle =
  1.61 GFLOP/s @ 804 MHz** — but the 8-cycle latency on an in-order core means real
  code lands far below peak. **[VERIFIED timings, §2]**
- Real ARM1176 (Raspberry Pi) measurements cluster at **42–58 MFLOPS** for naive
  compiled Linpack and **~170–180 MFLOPS** for tuned BLAS-class code at 700 MHz —
  i.e. **0.06–0.25 FLOP/cycle** in the wild, vs the 2.0 FLOP/cycle FMAC peak.
  **[VERIFIED, §2.3]**
- My sustained estimate for matrix/quaternion-shaped SP code on one ARM11 core
  @ 804 MHz: **0.25–0.45 GFLOP/s** (central ≈0.35), hand-tuned FMAC-rich kernels up to
  ~0.8. In a 4 ms soak budget that buys roughly **25k–35k 4×4 matrix multiplies, or
  ~90k vector×matrix transforms, or ~65k CPU-skinned vertices**. **[ESTIMATE, §5]**
- The NEON gap the forks enjoy is ~**4× per vector op at the ISA level** (one 128-bit
  NEON/AVX op vs 4 scalar VFP ops / 4 FMAC-pipe cycles), and **~20–40× in wall-clock
  per core** once clock rate (2.4–3.5 GHz vs 0.804) and out-of-order latency-hiding are
  included. Published same-benchmark comparisons (Linpack SP, per-MHz) put
  NEON-on-Cortex-A9 at ~**3.9×** VFP-on-ARM1176. **[VERIFIED data + ESTIMATE, §3]**
- Multi-core does **not** rescue game logic: OpenGOAL runs *all* GOAL code on a single
  EE thread by design. Cores 2/3 can absorb IOP/streaming, audio, renderer command
  building and decompression — not the math slice itself. **[VERIFIED, §4]**
- **Verdict on the scope's bands:** the ≤3×/6× ratio bands are **realistic** (they are
  measured against a C baseline on the *same* VFP hardware, so the ISA gap mostly
  cancels; what they really measure is codegen/scheduling quality). The 4 ms soak
  budget is **tight but plausible — not fantasy** — *conditional* on the per-frame
  call counts that Spike 1's own work item 1.2.7 is supposed to measure on PC. If the
  true busy-scene math load exceeds ~1.2–1.5 MFLOP/frame, 4 ms fails and the budget,
  not the hardware, was mis-set. **[ESTIMATE, §5.4]**

---

## 1. Q1 — How much of Jak 1's hot math is 128-bit VU-style work?

### 1.1 The math library's shape **[VERIFIED]**

The primary-slice files (`goal_src/jak1/engine/math/`: `math.gc`, `vector.gc`,
`matrix.gc`, `quaternion.gc`, `trigonometry.gc`, `geometry.gc`, `bounding-box.gc` plus
`-h` files) define types whose storage is a single 128-bit quadword:

- `vector`: fields `x y z w: float`, `data: float`, **`quad: uint128`**
- `quaternion`: same layout (`x y z w`, `data`, `vec: vector`, `quad: uint128`)
- `matrix`: 4 × `vector` rows, with `quad: uint128` / `data: float` views; `matrix3`
  and `matrix4h` follow the same pattern.

Source: OpenGOAL generated source docs for the Jak 1 math package
(https://www.Opengoal.dev/docs/source-docs/jak1/packages/engine/math), which link each
type/function back to `goal_src/jak1/engine/math/*.gc` on GitHub
(https://github.com/open-goal/jak-project/blob/master/README.md is the repo root used
throughout).

The function inventory in that package (counted from the same docs page) is dominated
by 4-wide operations:

| Family | Representative functions (verbatim names) | FLOP shape |
|---|---|---|
| Vector core | `vector+!`, `vector-!`, `vector-copy!`, `vector-dot`, `vector-dot-vu`, `vector4-dot`, `vector4-dot-vu`, `vector-matrix*!`, `vector-rotate*!`, `vector3s-matrix*!`, `vector3s-rotate*!`, `matrix` method `transform-vectors!` (bulk array transform) | 3–4-wide add/mul/dot |
| Matrix | `matrix*!` ("moderately efficient implementation"), `matrix+!`, `matrix-!`, `matrix-3x3-inverse!`, `matrix-4x4-inverse!` (homogeneous-transform assumption), `matrix-4x4-determinant` (docs note: "this is wrong"), ~15 `matrix-rotate-*` constructors, `matrix-axis-angle!`, `matrix-axis-sin-cos-vu!`, `matrix-lerp!`, `scale-matrix!`, `column-scale-matrix!` | 4×4 multiply = 64 mul + 48 add |
| Quaternion | `quaternion*!` ("real quaternion multiplication"), `quaternion->matrix`, `matrix->quaternion`, `quaternion-slerp!` ("real quaternion slerp"), `quaternion-pseudo-slerp!`, `quaternion-normalize!`, `quaternion-dot`, `quaternion-norm`, plus ~10 axis-rotate constructors | quat multiply = 16 mul + 12 add/sub |
| Trig | `sin`, `cos`, `sin-rad`, `cos-rad` (Taylor series), `sincos!`, `vector-sin-rad!` ("Taylor series approximation of sine on all 4 elements"), `vector-cos-rad!`, `vector-sincos!`, `vector-sincos-rad!`, `atan`/`atan-series-rad`, `acos`, `asin` | 4-wide polynomial evaluation — pure FMAC chains |
| Transform glue | `transform-matrix-calc!`, `trs-matrix-calc!`, `matrix<-transformq!` and variants, `trsqv` heading/seek methods | quaternion→matrix + compose per actor per frame |

Two provenance details matter for the VFP story:

- The `-vu` suffixed variants (`vector-dot-vu`, `vector4-dot-vu`,
  `matrix-axis-sin-cos-vu!`) are explicitly documented as *"Originally implemented
  using VU macro ops"* — i.e. on PS2 this code ran as VU0 macro-mode instructions
  interleaved with EE code. The non-VU `vector-dot` is documented as *"Originally
  handwritten assembly to space out loads and use FPU accumulator"* — the original
  authors were already hand-scheduling around FPU latency on the EE. That is exactly
  the discipline VFP11 demands (§2.2), and exactly what a naive backend won't do.
- `rand-vu` / `rand-vu-*` in `math.gc` emulate the VU0 random register — a reminder
  that some "math" entry points are VU-semantics emulation, not arithmetic.

### 1.2 Beyond the library: bones/merc and collision **[VERIFIED structure, ESTIMATE weighting]**

- **Bone matrices (the per-frame matrix factory):** `process-drawable`'s
  `do-joint-math` generates a `joint-anim-frame` (list of `transformq`s), then the
  cspace system computes world-space bone matrices; the `bones` system then produces,
  per bone, a 4×4 `t-mtx` (transform) and a 3×3-in-3-vec4s `n-mtx` (normal rotation),
  shared by merc/emerc/gmerc/shadow. This is GOAL code
  (`goal_src/jak1/engine/gfx/foreground/bones.gc`, `cspace` files) — so bone-matrix
  composition lands in the same VFP bucket as the math library, at a rate of
  roughly 2 matrix compositions per bone per animated actor per frame.
  Source: OpenGOAL foreground docs
  (https://opengoal.dev/docs/source-docs/jak1/packages/engine/gfx/foreground/).
- **Merc skinning proper** (vertex × bone-matrix blending) was VU1 work on PS2. In
  upstream OpenGOAL it is done by the C++ renderer's shaders (Merc2), *not* by GOAL
  code — so in a 3DS port it is a renderer decision (PICA vertex shader vs CPU),
  not a Spike-1 math-slice cost. If it ever lands on the ARM11 CPU, price it with
  §5.3's skinned-vertex number. **[ESTIMATE — see §7]**
- **Collision/geometry:** `geometry.gc` (`closest-pt-in-triangle`,
  `curve-evaluate!`, basis-function evaluation) and `bounding-box.gc`
  (`add-spheres!`, box/plane tests) are dot/cross/normalize-shaped: small vectors,
  branchy, latency-bound rather than throughput-bound. These are the functions most
  exposed to VFP11's 8-cycle latency (§2.2), because a sphere test is a short
  dependent chain, not a stream.

### 1.3 How upstream implements vector ops on x86 **[VERIFIED]**

- Upstream OpenGOAL states AVX is **required** because AVX instructions are used
  "for basically all vector math" (OpenGOAL FAQ, https://www.opengoal.dev/docs/faq/ —
  as quoted in the Phase 0 scope §0.2).
- The mechanism is **goalc-emitted AVX**, not a C++ intrinsics library: goalc's IR has
  a vector-float register class mapped onto XMM registers, and the compiler history
  shows this was built deliberately — PR #171 "[Compiler] In-progress support for
  vector float (AVX)", PR #331 "Support `i128` class register variables", PR #336
  "Support 128-bit variables", PR #510 "Support for 128-bit arguments and return
  values" (jak-project release notes,
  https://newreleases.io/project/github/open-goal/jak-project/release/v0.0.1).
  GOAL-level `.add.vf`-style VU macros in game code are likewise compiled to native
  vector ops (OpenGOAL progress report, Jan 2025:
  https://opengoal.dev/blog/progress-report-jan-2025/).
- Consequence for a VFP backend: every IR vector op that is **one instruction** on
  x86 (a 4-wide FADD/FMUL/FMA-class op on an XMM register) becomes **4 scalar VFP
  instructions / 4 FMAC-pipe cycles** on ARM11, plus the load/store traffic to feed
  them, because a GOAL `vector` lives in memory (EE-RAM block), not in a VFP register
  file that maps 1:1 onto `vf` registers. The register-file mismatch is real: VFP11
  has 32 × 32-bit registers (16 usable as vectors-of-4 only via the short-vector bank
  trick, §2.4); GOAL's model has 32 × 128-bit `vf` registers.

### 1.4 How the ARM64 forks do it **[VERIFIED]**

- **Precursor** (Android) added an aarch64 code generator to goalc; its own status
  notes name *"translating custom PS2 Vector Unit (VU1) microprograms and Lisp
  register conventions to ARM64 NEON SIMD instructions"* as the ongoing hard part,
  and it targets Snapdragon 865-class hardware, running Jak 1 around 60 FPS
  (https://droidports.com/games/jak-and-daxter/).
- **Ottsel** (iOS/macOS) adds an ARM64 compiler backend with AOT compilation to
  signed ARM64; runs Jak 1 at full resolution / 60 fps on an iPad Pro (M2)
  (https://github.com/chrissotraidis/ottsel).
- Both forks therefore keep the 1-instruction-per-vector-op property (NEON 128-bit)
  *and* run on out-of-order cores at 2.4–3.5 GHz. Neither property transfers to
  ARMv6/VFP. They are design references for the AOT/linking model only — agreeing
  with the scope's §0.2 judgement.

**Answer to Q1:** essentially *all* of the hot math is 128-bit-shaped at the type
level. The dominant kernels, in expected per-frame volume order **[ESTIMATE]**:
(1) vector×matrix and bulk `transform-vectors!`, (2) matrix compose/multiply from
the bone/cspace pipeline and `transformq` glue, (3) quaternion multiply +
quaternion→matrix, (4) dot/cross/normalize in collision and gameplay, (5) 4-wide
Taylor trig. Scalar control code surrounds them, but the FLOP count lives in the
4-wide kernels.

---

## 2. Q2 — VFPv2 / VFP11 throughput evidence

### 2.1 The unit: VFP11 on ARM11 MPCore **[VERIFIED]**

The 3DS's ARM11 MPCore carries a **VFP11** coprocessor per core ("an optional Vector
Floating Point coprocessor **per processor**" — ARM11 MPCore product description,
https://www.design-reuse.com/article/58623-arm11-mpcore-provides-existing-software-portability-across-single-cpu-and-multi-cpu-designs/).
VFP11 has three independent pipelines — FMAC (multiply/accumulate/add), DS
(divide/sqrt), LS (load/store) — that can operate in parallel
(VFP11 TRM, https://documentation-service.arm.com/static/5e8e21eb88295d1e18d375b0?token= —
contents/pipeline chapter; treat this tokened URL as unstable, the same text is in
ARM DDI 0274).

### 2.2 Instruction timing — the numbers everything else stands on **[VERIFIED]**

VFP11 TRM, Table 4.17 "Throughput and latency cycle counts for VFP11 instructions"
(single-precision columns; throughput = cycles until the next instruction can begin
execution in that pipe; latency = cycles until the result is usable, forwarding
reduces latency by 1):
(https://support.arm.com/documentation/ddi0274/g/instruction-execution/execution-timing?lang=en)

| Instruction | Throughput (SP) | Latency (SP) |
|---|---|---|
| FABS / FNEG / FCVT / FCPY | 1 | 4 |
| FCMP family | 1 | 4 |
| **FADD / FSUB** | **1** | **8** |
| **FMUL / FNMUL** | **1** | **8** |
| **FMAC / FNMAC / FMSC / FNMSC** | **1** | **8** |
| FDIV / FSQRT | 15 | 19 |
| FLD (cached) | 1 | 4 |

Corroborated by the ARM11 MPCore TRM (DS pipe: SP divide/sqrt latency 19,
throughput 15 — https://developer.arm.com/documentation/ddi0360/f/ch16s04s02) and by
ARM's own DS-macrocell paper: *"Launch new FMAC operation every clock cycle… but
takes 8 cycles to return result"* and *"a throughput of one FMAC instruction per
cycle for single-precision data"*
(https://www.lirmm.fr/arith18/papers/burgessn-divider.pdf).

Derived peaks @ 804 MHz **[ESTIMATE — arithmetic on verified inputs]**:

- Pure FMAC stream: 1 FMAC/cycle × 2 FLOP/FMAC = **2.0 FLOP/cycle = 1.608 GFLOP/s**
- Pure FADD or FMUL stream: 1.0 FLOP/cycle = **0.804 GFLOP/s**
- FDIV/FSQRT-bound stream: 1 op / 15 cycles ≈ 0.054 GFLOP/s — divides and sqrts are
  ~15–30× more expensive than FMAC throughput; normalize/slerp code must be priced
  with this, not with the FMAC peak.
- **FMA caveat (corrects scope §1.3.2):** the scope says there is *"no fused
  multiply-add shortcut of the VU/NEON kind."* Half right. VFP11 **does** have FMAC
  instructions with 1/cycle throughput, so a multiply-accumulate costs one pipe slot,
  not two — the 2 FLOP/cycle peak above depends on it. But VFP FMAC is a
  *chained multiply-accumulate*, not an IEEE fused FMA with a single rounding; and
  the scope's bit-exactness gate (§1.5) must therefore check whether PC OpenGOAL's
  AVX codegen ever contracts mul+add into a true FMA — if it does, FMAC results can
  differ in the last ulp. This is a correctness-harness question, not a throughput
  one. **[VERIFIED that FMAC exists with the timings above; the contraction
  behaviour of upstream goalc was not verified — §7.]**

### 2.3 The latency problem **[VERIFIED mechanism, ESTIMATE impact]**

Throughput 1/cycle with latency 8 means the FMAC pipe only saturates if the code
keeps **≥8 independent FMAC-class operations in flight**. An in-order ARM11 cannot
reorder around a stall. Consequences by kernel shape:

- **Streams** (bulk `transform-vectors!`, Taylor trig on 4 lanes, matrix multiply
  with unrolled independent dot products): latency is hideable by interleaving —
  these can approach pipe throughput.
- **Chains** (a single dot product: FMUL then 3 dependent FMACs; normalize; a
  quaternion slerp; one sphere test): each dependent step costs ~7 cycles after
  forwarding. A lone `vector-dot` is ~25–35 cycles of latency, not 4 cycles of
  throughput. Only interleaving *multiple independent dots* recovers throughput.
- This is precisely why the original PS2 code was "handwritten assembly to space
  out loads" (§1.1) — and why *compiler scheduling quality*, not the FPU's peak,
  is what Spike 1's ratio bands will actually measure.

### 2.4 Short-vector mode: real, and mostly a trap **[VERIFIED]**

VFPv2 on ARM11 does have a vector mode, controlled by FPSCR **LEN** (bits 18:16,
vector length 1–8) and **STRIDE** (bits 21:20, stride 1 or 2)
(https://developer.arm.com/documentation/dui0204/j/neon-and-vfp-programming/vfp-vector-mode/vfp-vector-and-scalar-operations;
register-bank rules: https://developer.arm.com/documentation/ddi0274/latest/register-file/about-the-register-file).
Mechanics:

- The 32 single registers form 4 banks of 8. A short-vector instruction iterates
  within one bank, wrapping circularly; length ≤8 SP (≤4 DP, less with stride 2 —
  several LEN/STRIDE combinations are UNPREDICTABLE).
- If the destination is in bank 0 the op is **scalar**; if the second source is in
  bank 0 it is **broadcast** to all lanes ("mixed" mode) — genuinely useful for
  dot-product-shaped code (broadcast one multiplicand across a bank).
- **But the iterations still execute one per cycle through the same FMAC pipe.**
  The VFP11 TRM's own pipeline example shows a short-vector FMULS occupying the
  Execute-1 stage once *per iteration*
  (https://support.arm.com/documentation/ddi0274/h/instruction-execution/data-hazards-in-full-compliance-mode/short-vector-cdp-load-multiple-war-hazard-example).
  ARM's DS paper says the same positively: *"Vector operations provide the
  capability to issue up to 8 single-precision operations in a single instruction"*
  — an **issue-rate / code-density** benefit, not a throughput benefit.

**Verdict: a narrow tool, not a NEON substitute.** It saves instruction fetch/decode
and ARM-side issue slots (which do matter on a 1-issue in-order core when the ARM
pipeline must also do addressing/loop work), and broadcast mode fits dot products.
The traps: (a) LEN/STRIDE are global FPSCR state — setting them requires VMSR,
which *"stalls ARM until all VFP ops complete"* (ARM VFP quick-reference card,
https://sup1a9wrlpyh5li9ro.vcxgames.top/web/20140508124824/http:/infocenter.arm.com/help/topic/com.arm.doc.qrc0007d/QRC0007_VFP.pdf),
so mode-switching inside hot code eats the savings; (b) gcc/devkitARM never emits
short-vector code — it would be hand-asm or a custom-backend feature only;
(c) bank/wrap rules fight a general register allocator (the allocator would have to
reserve bank-shaped register groups); (d) an arithmetic op immediately following a
short-vector op can resource-stall (ARM11 MPCore TRM,
https://developer.arm.com/documentation/ddi0360/f/CIHCFGGH). Realistic gain where
it fits: maybe 10–25% on issue-bound streams **[ESTIMATE]**, zero on
latency-bound chains. It does not change any headline number in §5.

### 2.5 Measured ARM11-class float performance **[VERIFIED]**

Proxy hardware: original Raspberry Pi = ARM1176JZF-S (same ARM11 family, same
VFP11-class VFPv2 unit) @ 700 MHz, single core. Figures found:

| Benchmark | Result | FLOP/cycle | Notes |
|---|---|---|---|
| Linpack 100×100, C, SP (Roy Longbottom suite) | **58 MFLOPS** @ 700 MHz | 0.083 | DP result on same setup: 42 MFLOPS |
| Linpack 100×100, C, DP | 42 MFLOPS @ 700 MHz | 0.060 | |
| HPL (ATLAS-tuned BLAS), DP, N=4000 | **177 MFLOPS** @ 700 MHz | 0.25 | 42.7 GFLOP in 240.78 s; Maine Pi-cluster study, Table 4 |
| Linpack via OpenBLAS, n=1000, 1 core | 167 MFLOPS | 0.24 | Consistent with the ATLAS figure |
| Hand code, Pi Zero @ 1 GHz (VFP) | 73 MFLOPS | 0.073 | Hobbyist bare-metal measurement |

Sources: Longbottom results summary
(https://daily-blog.netlify.app/questions/2174336/); Maine cluster paper
(https://web.eece.maine.edu/~vweaver/projects/pi-cluster/2014_cohpc_cluster_extended.pdf);
OpenBLAS table (https://leoncode.co.uk/articles/raspberry-pi-benchmarks/);
Pi Zero (https://thanhlev.github.io/embedded/boards/pi-zero/).
The ARM1176 TRM itself is ARM DDI 0301H
(https://robotics.ee.uwa.edu.au/rasp/doc/arm-info/arm1176jzfs_r0p7.pdf).

Reading: naive compiled scalar code gets **~0.06–0.08 FLOP/cycle**; expert-tuned
dense linear algebra gets **~0.25 FLOP/cycle** — i.e. even ATLAS only reaches
~12% of the SP FMAC peak (25% of the DP peak of 1 FLOP/cycle, since DP FMAC
throughput is 1 per 2 cycles). Nobody publishes anywhere near 2 FLOP/cycle on
this core. Game math sits between the naive and ATLAS poles: denser and more
regular than Linpack-100, less perfectly blocked than DGEMM.

### 2.6 Two traps the benchmarks don't show **[VERIFIED mechanism]**

- **Denormals / full-compliance mode:** VFP11 was designed with *"software support
  for operations and data types rarely used in an embedded context"* (Burgess et
  al., above) — in full-compliance mode, denormal inputs/results and some edge
  cases bounce to support code at enormous cost. Game code full of near-zero
  vectors is exactly the workload that produces denormals. The fix is RunFast
  mode (flush-to-zero + default NaN) — but that changes bit patterns vs PC
  OpenGOAL, which collides with Spike 1's bit-exact gate. This trade-off must be
  decided explicitly in the spike; it is invisible in every datasheet number.
- **Double precision is a cliff:** DP FMAC throughput is 1/2 cycles and DP
  divide/sqrt throughput is 29 cycles. Any GOAL/C code that accidentally promotes
  to `double` (C literal rules do this silently) halves-to-quarters its speed.
  Jak's math is all f32 by design; the C baseline and transpiler must stay f32.

---

## 3. Q3 — Pricing the NEON-vs-VFP gap

### 3.1 Same-workload published comparisons **[VERIFIED]**

- **Linpack 100 SP, per-MHz:** ARM1176/VFP @ 700 MHz = 58 MFLOPS (0.083/MHz);
  Cortex-A9 with NEON @ 800 MHz = 255.8 MFLOPS (0.320/MHz). Ratio ≈ **3.9×**
  per MHz (https://daily-blog.netlify.app/questions/2174336/). Confounds: A9 is
  out-of-order, ARM1176 is in-order — this prices NEON+OoO together, which is
  honestly the comparison that matters, because every NEON target also has OoO.
- **Cortex-A8 (in-order, the cleanest ISA-only comparison):** its NEON unit
  *"can sustain multiply accumulates at a rate of two per cycle"* (= 2 lanes ×
  2 FLOP = 4 FLOP/cycle peak SP), and well-optimized NEON code does *"two
  single-precision floating point operations per cycle… 2 GFLOPS @ 1 GHz"*
  (Pandora wiki, https://pandorawiki.org/Floating_Point_Optimization; TI E2E,
  https://e2e.ti.com/support/processors-group/processors/f/processors-forum/547311/am335x-fpu-performance-flops-at-1ghz).
  **Warning against a common mis-citation:** the A8's *VFP* is "VFP-lite" —
  deliberately non-pipelined, 18–21 cycles per SP MAC (Pandora wiki, above).
  That number describes a crippled VFP paired with NEON, **not** ARM11's VFP11
  (1/cycle FMAC). Anyone quoting "VFP = 20 cycles per MAC" against the 3DS is
  using the wrong chip's numbers.

### 3.2 ISA-level per-op pricing **[ESTIMATE — arithmetic on §2.2 timings]**

One GOAL 4-wide vector op (e.g. `vector+!`, one lane-step of a dot product):

| Target | Instructions | Pipe cycles | FLOP/cycle for the op |
|---|---|---|---|
| x86 AVX (goalc) | 1 × 128-bit op | ~0.5–1 (dual-issue SIMD pipes) | 4–8 |
| AArch64 NEON (forks) | 1 × 128-bit op (FADD/FMLA .4S) | ~0.5–1 | 4–8 (FMLA: 8 FLOP/instr) |
| ARM11 VFP scalar | 4 × FADD/FMAC | 4 | 1–2 |
| ARM11 VFP short-vector | 1 instruction, 4 iterations | 4 | 1–2 |

So the **per-op gap is ~4×** (up to 8× against FMLA-shaped code), before clocks.
Multiply by clock (SD865 ≈ 2.84 GHz / M2 ≈ 3.5 GHz vs 0.804 GHz ≈ 3.5–4.4×) and
by OoO latency-hiding on dependent chains (dot/slerp-shaped code: plausibly
another 1.5–3×), and the **wall-clock per-core gap for vector-dense GOAL code is
roughly 20–40×**. That is the honest price of "the forks run it at 60 fps easily":
their hardware is not 20% faster at this work, it is an order of magnitude-plus
faster, *and* the work was sized for a 294 MHz EE + VU0 in the first place (§5.4).

---

## 4. Q4 — Multi-core reality

### 4.1 OpenGOAL's threading model **[VERIFIED]**

*"In OpenGOAL the 'EE Thread' runs code that ran on the EE on the PS2. This
includes the C Kernel and all GOAL code. **There is a single EE thread** — GOAL
implements its own threading, but this all runs in the same Linux/Windows
thread."* (https://opengoal.dev/docs/porting-info/porting_to_x86/)

GOAL "processes" are cooperative coroutines scheduled by the gkernel inside that
one thread. The separable pieces in the PC runtime are: the **IOP thread(s)**
(OVERLORD: streaming, audio, file I/O — itself internally multi-threaded but
single-core by design), the graphics system, and the compiler-listener (DECI2)
thread. Game logic, physics, collision, animation and the math library are
**not** parallelized and cannot be split across cores without redesigning the
engine's process model — the processes share one heap and suspend/resume at
arbitrary points.

### 4.2 What the 3DS cores can actually absorb **[VERIFIED availability, ESTIMATE assignment]**

- Core availability: New 3DS has 4 MPCore CPUs; core 0 = application, core 1 =
  syscore. Core 2 is usable by applications **only when the title's exheader flag
  enables it** (evidenced by Xenoblade Chronicles 3D shipping with that flag and
  running threads on core 2; Luma3DS even carries an option to *remove the kernel
  check for creating core2/core3 threads*, implying stock rules restrict them)
  (https://github.com/flipacholas/Architecture-of-consoles/issues/419;
  https://www.gamebrew.org/index.php?title=Luma3DS&diff=cur&oldid=118525).
  Core 3 is not realistically available to an application. This matches the
  task's framing (1 main + partial syscore + 1 spare).
- Sensible offload targets for the spare core, in order of safety:
  1. **IOP/OVERLORD emulation** — streaming, disc/SD I/O, audio decode. Already a
     separate thread upstream; zero interaction with GOAL scheduling semantics.
  2. **Renderer command building / draw-list construction** from the DMA-buffer
     data GOAL produces (the PC runtime's renderer already consumes GOAL output
     from another thread).
  3. **Decompression** of level/texture data during loads.
  4. Bulk, embarrassingly parallel math *only where the engine already batches
     it* (e.g. `transform-vectors!` over an array) — possible in principle,
     invasive in practice; do not budget for it in Phase 0.
- **VFP context per core:** each MPCore CPU has its **own** VFP11 (per-processor
  coprocessor, §2.1) with its own 32-register file and FPSCR — there is no
  cross-core FPU contention and no shared-FPSCR hazard. The cost side is context
  switching: a VFP context is 32 × 32-bit registers (128 B) + FPSCR/FPEXC, small
  in bytes, but if the OS uses lazy FPU switching, a thread that touches VFP on
  two cores pays trap-and-restore per migration. Practical rule: **pin** the EE
  thread to core 0 and any FP-using worker to the spare core; never let FP
  threads float. **[VERIFIED hardware facts; the pinning advice is ESTIMATE.]**

**Answer to Q4:** multi-core buys back the *runtime's* overhead (IOP, audio,
streaming, render submission) — worth perhaps 10–25% of a frame **[ESTIMATE]** —
and buys **nothing** for the GOAL math slice itself. All §5 numbers are therefore
single-core numbers, deliberately.

---

## 5. Q5 — Bottom line: sustained FLOP/s, per-frame translation, band verdict

### 5.1 Sustained scalar FLOP/s on one ARM11 core @ 804 MHz **[ESTIMATE]**

Anchors: peak FMAC 2.0 FLOP/cycle (§2.2); tuned BLAS on ARM1176 achieves
0.24–0.25 FLOP/cycle (§2.5); naive compiled code 0.06–0.08. Engine math is
register-resident, f32, FMAC-friendly (dot products, matrix multiplies, Taylor
polynomials are all MAC-shaped), but interleaved with loads/stores through the
EE-memory pointer model and broken into short functions.

| Scenario | FLOP/cycle | GFLOP/s @ 804 MHz | Who gets this |
|---|---|---|---|
| Datasheet peak (pure FMAC stream) | 2.00 | 1.61 | Nobody, sustained |
| Hand-tuned, interleaved kernels (BLAS-class effort) | 0.8–1.0 | 0.64–0.80 | Individual hot loops, hand-scheduled |
| **Realistic engine-math average** | **0.3–0.55** | **0.25–0.45** | **Good backend/gcc -O2 on the math slice — planning number: ≈0.35 GFLOP/s** |
| Naive codegen (no latency scheduling, spill-heavy) | 0.1–0.2 | 0.08–0.16 | First-cut transpiler output |
| Latency-bound chains only (dots, slerps, sphere tests, un-interleaved) | 0.05–0.15 | 0.04–0.12 | The worst families, unoptimized |

### 5.2 Cost of the canonical operations **[ESTIMATE — cycle model from §2.2]**

Cycle model: FMAC-pipe ops at 1/cycle throughput; dependent FMAC chain steps at
~7 cycles (latency 8 − 1 forwarding); FLD throughput 1, latency 4; FDIV/FSQRT
~15–19. "Interleaved" = the function processes enough independent work to hide
latency (the normal case inside loops); "isolated" = a single call, chain-exposed.

| Operation | FLOPs | Pipe ops (min cycles) | Realistic cycles (interleaved / isolated) |
|---|---|---|---|
| `vector-dot` (3-wide) | 5 | 3 FMAC + 1 FMUL | ~10 / ~28 |
| `vector4-dot` | 7 | 4 | ~12 / ~35 |
| vector cross | 9 | 6 FMUL + 3 FSUB | ~14 / ~40 |
| `vector-normalize!` | ~10 + sqrt + div | — | ~45 / ~70 (FSQRT 19 + FDIV 19 latency) |
| `vector-matrix*!` (vec4 × mat4) | 28 | 16 | ~25 / ~45 |
| `matrix*!` (4×4 × 4×4) | 112 | 64 | ~90 / ~140 |
| `quaternion*!` | 28 | 16 | ~28 / ~50 |
| `quaternion->matrix` | ~35 | ~25 | ~45 / ~80 |
| `quaternion-slerp!` | ~40 + trig + div | — | ~150 / ~250 |
| CPU skinning, 1 vertex, 1 bone (pos+normal) | ~36 | ~24 | ~45 / ~70 |
| CPU skinning, 1 vertex, 2 bones blended | ~60 | ~40 | ~75 / ~120 |

### 5.3 What the budgets buy **[ESTIMATE — arithmetic]**

Cycle budgets: 4 ms @ 804 MHz = **3.216 M cycles**. Full 60 fps frame
(16.67 ms) = **13.40 M cycles**. Using the "interleaved" column of §5.2:

| Workload | Per 4 ms soak budget | Per full 16.67 ms frame (if CPU did nothing else) |
|---|---|---|
| `vector-matrix*!` @ ~25 cyc | **~128,000** transforms | ~536,000 |
| `matrix*!` @ ~90 cyc | **~35,000** multiplies | ~149,000 |
| `quaternion*!` @ ~28 cyc | **~115,000** | ~479,000 |
| `quaternion-slerp!` @ ~150 cyc | **~21,000** | ~89,000 |
| CPU-skinned vertices (1 bone) @ ~45 cyc | **~71,000** vertices | ~298,000 |
| Raw FLOPs @ 0.35 GFLOP/s | **1.40 MFLOP** | 5.84 MFLOP |

(Using isolated-call costs instead roughly halves the transform counts; using the
naive-codegen FLOP/s row of §5.1 quarters the FLOP budget to ~0.35 MFLOP per
4 ms. The spread *is* the finding: codegen quality moves the answer by 4×.)

### 5.4 Verdict on the scope's bands and budget

**The ratio bands (PASS ≤3×, STOP 3–6×, FAIL >6× vs hand-written C): REALISTIC,
arguably well-aimed.** Both sides of the ratio run on the same VFP11, so the
AVX/NEON gap cancels out of the measurement entirely — the ratio prices only
codegen quality: latency scheduling (§2.3), register allocation under GOAL's
3-dedicated-register tax, the offset-pointer tax, and spill behaviour. For dense
math-slice code, a competent backend landing within 3× of gcc -O2 C is a
reasonable PASS bar; the families most likely to blow into the 6–10× STOP zone
are exactly the latency-bound ones (normalize, slerp, dot, sphere tests) *if*
the backend emits them as naive dependent chains while the C baseline gets
hand-interleaved — which is precisely the discrimination the bands were designed
to make. One caution: the C baseline must be *idiomatic* C (scope §1.2.9 says
exactly this), not hand-asm — a hand-scheduled-asm baseline would push every
family a band worse and measure the wrong thing.

**The 4 ms soak budget: TIGHT BUT PLAUSIBLE — conditional, not fantasy.** The
budget buys ~1.4 MFLOP of math at the realistic sustained rate (§5.3). Whether
one busy Sandover frame of Jak 1 math is under or over ~1.4 MFLOP is a *call
count* question, and no public source publishes those counts (§7) — the scope
already knows this: work item 1.2.7 derives the soak mix from profiling PC
OpenGOAL, and §1.5 explicitly re-derives the 4 ms if the measured load differs.
Two sanity anchors say the number is in the right postcode **[ESTIMATE]**:

1. **The original hardware anchor.** Jak 1 ran at 60 fps on a 294 MHz EE whose
   scalar FPU is in the same ~1 FMAC/cycle class, assisted by VU0 in macro mode
   for the `-vu` functions. The ARM11 has 2.73× the EE's clock and a comparable
   per-cycle FMAC rate; it lacks VU0's 4-wide issue but the VU0-assisted share
   of EE-side math was the minority of the frame's math (VU1 did the rendering
   bulk, which on 3DS goes to the PICA, not the CPU). A from-scratch scalar
   port needing ≤25% of a 16.67 ms frame for EE-side math is consistent with
   the original machine's budget split.
2. **A plausible busy-frame mix.** Suppose (purely illustratively) a busy frame
   runs 20k `vector-matrix*!`, 4k `matrix*!`, 8k `quaternion*!`,
   2k slerps and 30k assorted dots/crosses/normalizes: FLOPs ≈
   20k×28 + 4k×112 + 8k×28 + 2k×40 + 30k×8 ≈ 0.56M + 0.45M + 0.22M + 0.08M +
   0.24M ≈ **1.55 MFLOP** → at 0.35 GFLOP/s ≈ **4.4 ms** (just over budget);
   at 0.45 GFLOP/s ≈ 3.4 ms (inside). The budget sits exactly at the edge of
   the plausible mix — which is where a spike budget *should* sit, but it
   means the verdict will be decided by measured call counts and achieved
   scheduling quality, not by the FPU's datasheet.

**Fantasy check, both directions:** claiming the math is free because "VFP does
1 FMAC/cycle" ignores the 8-cycle latency and the measured 0.06–0.25
FLOP/cycle reality of this core family. Claiming it's hopeless because "NEON is
4× wider" ignores that the workload was built for a 294 MHz scalar-ish EE and
that the ratio bands are relative to same-hardware C. Both vibes are wrong; the
numbers say *hard, bounded, and measurable* — a legitimate spike.

---

## 6. Recommendations fed back to Spike 1 (from this stream only)

1. **Baseline discipline:** the hand-written C baseline (work item 1.2.9) should
   be compiled with RunFast-equivalent flags/settings decisions made *first* —
   the denormal/support-code trap (§2.6) can silently poison either side of the
   ratio. Decide flush-to-zero policy before timing anything, and record what
   it does to the bit-exact gate.
2. **Report latency-bound families separately.** Median-across-families will
   hide a 10× slerp/normalize problem behind fast matrix streams. The scope's
   "no family worse than 6×" clause is doing real work — keep it.
3. **Don't spend spike time on short-vector mode.** It's an issue-rate tool
   with allocator-hostile bank rules (§2.4); revisit only if profiling shows
   the ARM issue side, not the FMAC pipe, is the bottleneck.
4. **Keep merc skinning off the CPU** in planning numbers; if a later stream
   forces CPU skinning, §5.3's ~71k vertices per 4 ms is the ceiling to plan
   against — and it would have to share that 4 ms with everything else.
5. **Pin threads.** EE thread on core 0, IOP/render-feed worker on the spare
   core, no FP-thread migration (§4.2).

---

## 7. What I could not verify

- **Per-frame call counts** for the Jak 1 math library in a busy scene (the
  single most decision-relevant missing number). No public source publishes
  them; the scope's work item 1.2.7 (PC profiling during the spike) is the
  right way to get them. All §5.4 mix numbers are illustrative, not measured.
- **The local jak-project clone** named in the task has no checked-out working
  tree (only a `.git` stub), so file-level claims rest on the generated
  opengoal.dev source docs and GitHub PR history rather than direct reads of
  `vector.gc`/`matrix.gc`/`quaternion.gc`. Function *names and docstrings* are
  verified from the docs; individual function *bodies* (e.g. exactly how
  `matrix*!` is scheduled) were not read line-by-line.
- **Whether upstream goalc contracts mul+add into true FMA** on x86 (affects
  the bit-exactness discussion in §2.2), and the exact AVX instruction mix
  goalc emits per IR vector op. The FAQ's "AVX for basically all vector math"
  is verified; instruction-level detail is not.
- **Merc skinning's implementation split in current upstream** (how much is
  shader vs C++ pre-processing in Merc2 today) — stated in §1.2 as renderer-side
  based on the foreground docs' description of bones producing matrices for
  renderers; the per-vertex blend itself was not traced in renderer source.
- **A published quaternion-specific or matrix-multiply-specific benchmark on
  ARM1176/ARM11 MPCore.** None found; §5.2's per-op cycle counts are a model
  built from the verified VFP11 timing table, not measurements. The Pi
  benchmarks in §2.5 are the closest real-hardware anchors.
- **ATLAS/OpenBLAS Pi figures' exact precision/configuration** in the secondary
  sources (the Maine paper's Table 4 labels its HPL run as the FLOPS summary
  without an explicit precision column in the extracted text; the 177 MFLOPS
  figure is consistent with DP HPL and with the independent OpenBLAS n=1000
  result, but treat the DP attribution as probable, not certain).
- **Horizon OS's exact VFP context-switch policy** (lazy vs eager) on New 3DS —
  §4.2's pinning advice is prudent either way, but the trap-cost claim is
  mechanism-level, not measured on 3DS.
- **Citadel's** (third ARM64 fork) vector lowering — Ottsel and Precursor are
  cited; Citadel's internals were not examined in this stream.

---

## 8. Sources

**ARM / VFP11 (primary):**
- VFP11 TRM, execution timing (Table 4.17): https://support.arm.com/documentation/ddi0274/g/instruction-execution/execution-timing?lang=en
- VFP11 TRM, register file / short-vector banks: https://developer.arm.com/documentation/ddi0274/latest/register-file/about-the-register-file
- VFP11 TRM, short-vector WAR hazard pipeline example: https://support.arm.com/documentation/ddi0274/h/instruction-execution/data-hazards-in-full-compliance-mode/short-vector-cdp-load-multiple-war-hazard-example
- ARM11 MPCore TRM, DS pipeline: https://developer.arm.com/documentation/ddi0360/f/ch16s04s02
- ARM11 MPCore TRM, resource hazards: https://developer.arm.com/documentation/ddi0360/f/CIHCFGGH
- ARM Assembler Guide, VFP vector/scalar operations (LEN/STRIDE): https://developer.arm.com/documentation/dui0204/j/neon-and-vfp-programming/vfp-vector-mode/vfp-vector-and-scalar-operations
- ARM Assembler Guide, vectors (banks, wrap, stride): https://developer.arm.com/documentation/dui0204/gk/Bcfgchad
- Burgess & Hinds, *Design of the ARM VFP11 Divide and Square Root Synthesisable Macrocell* (FMAC throughput, support-code design): https://www.lirmm.fr/arith18/papers/burgessn-divider.pdf
- ARM1176JZF-S TRM (DDI 0301H): https://robotics.ee.uwa.edu.au/rasp/doc/arm-info/arm1176jzfs_r0p7.pdf
- ARM11 MPCore product brief (VFP per processor): https://www.design-reuse.com/article/58623-arm11-mpcore-provides-existing-software-portability-across-single-cpu-and-multi-cpu-designs/
- VFP Quick Reference Card (VMSR stall note): https://sup1a9wrlpyh5li9ro.vcxgames.top/web/20140508124824/http:/infocenter.arm.com/help/topic/com.arm.doc.qrc0007d/QRC0007_VFP.pdf

**Benchmarks:**
- Longbottom benchmark summary (Pi ARM1176 Linpack SP 58 / DP 42 MFLOPS; Cortex-A9 NEON SP 255.8 MFLOPS @ 800 MHz): https://daily-blog.netlify.app/questions/2174336/
- Maine Pi-cluster study (ATLAS HPL, Pi Model B: 177 MFLOPS): https://web.eece.maine.edu/~vweaver/projects/pi-cluster/2014_cohpc_cluster_extended.pdf
- Raspberry Pi benchmarks (OpenBLAS Linpack, Pi 1 n=1000: 167 MFLOPS, 1 core): https://leoncode.co.uk/articles/raspberry-pi-benchmarks/
- Pi Zero W notes (VFP ≈73 MFLOPS @ 1 GHz): https://thanhlev.github.io/embedded/boards/pi-zero/
- Pandora wiki, *Floating Point Optimization* (Cortex-A8 NEON 2 MAC/cycle; VFP-lite 18–21 cyc MAC — A8 only, not ARM11): https://pandorawiki.org/Floating_Point_Optimization
- TI E2E, AM335x FPU performance (NEON 2 SP FLOP/cycle on A8): https://e2e.ti.com/support/processors-group/processors/f/processors-forum/547311/am335x-fpu-performance-flops-at-1ghz

**OpenGOAL / jak-project:**
- Jak 1 math package source docs (types, function inventory, `-vu` provenance): https://www.Opengoal.dev/docs/source-docs/jak1/packages/engine/math
- Jak foreground/bones source docs: https://opengoal.dev/docs/source-docs/jak1/packages/engine/gfx/foreground/
- Porting to x86 (single EE thread; runtime structure): https://opengoal.dev/docs/porting-info/porting_to_x86/
- OpenGOAL FAQ (AVX required "for basically all vector math"): https://www.opengoal.dev/docs/faq/
- jak-project README / repo: https://github.com/open-goal/jak-project/blob/master/README.md
- jak-project v0.0.1 release notes (goalc AVX/i128 PR history): https://newreleases.io/project/github/open-goal/jak-project/release/v0.0.1
- OpenGOAL progress report, Jan 2025 (VF macros): https://opengoal.dev/blog/progress-report-jan-2025/

**ARM64 forks:**
- Precursor (Android, aarch64 goalc backend, NEON/VU translation notes): https://droidports.com/games/jak-and-daxter/
- Ottsel (iOS/macOS ARM64 backend): https://github.com/chrissotraidis/ottsel

**3DS platform:**
- Copetti, *Nintendo 3DS Architecture* (MPCore/VFP11 description): https://blink.copetti.org/writings/consoles/nintendo-3ds/cpu/
- Core-2 availability evidence (Xenoblade exheader flag; Luma3DS core2/core3 check removal): https://github.com/flipacholas/Architecture-of-consoles/issues/419 and https://www.gamebrew.org/index.php?title=Luma3DS&diff=cur&oldid=118525

**Scope under test:** `~/workspace/jak-phase0-scope.md` §1.3–§1.5 (local file).
