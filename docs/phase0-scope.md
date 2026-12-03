# Jak 1 — Phase 0 Spike Scope (detailed)

Written Dec 3, 2026, at Nate's request ("Scope the Jak Phase 0 spikes in detail").
This details Section A, Phase 0 of `~/workspace/port-ideas-plan.md`, using the fit
verdicts from `~/workspace/research_notes/jak1-new3ds-fit-deep-dive-20261203-0505/report.md`.
Exploratory scope only — nothing here is started, queued, or committed.

**Phase 0 exists to answer two questions, cheaply, before any "port" is attempted:**

1. **Spike 1 (Compiler):** Can GOAL code become ARM11 code that runs correctly and
   fast enough on a real New 3DS?
2. **Spike 2 (Renderer):** Can Sandover Village render at **60 fps mono, 400×240**,
   on a real New 3DS, with fidelity cuts as the only currency spent?

Either spike can kill the project. That is their job. Both are designed so the
kill happens in the spike, not two years into a port.

**Ground rules inherited from the plan (not re-litigated here):**
- BYO-ISO only. Nate supplies his own PS2 Jak 1 ISO (NTSC-U black label,
  `SCUS-97124`, is the reference disc — it is the one the ARM forks target);
  extraction happens at build time on a PC; no game code-as-data, textures,
  geometry, audio, or text from the disc ever ships or is committed.
- New 3DS only. RSF must set the New-3DS profile Nate's other ports use:
  804 MHz + L2 cache enabled, 124 MB application memory (the 176 MB
  APPMEMTYPE mode is a later decision — it reboots without the HOME menu and
  Phase 0 does not need it; the game's working set was built for 32 MB).
- Nate's gates: flat is acceptable **only** if extra good; **60 fps mono is the
  pass bar**; a solid-30 result is STOP-AND-DECIDE, not a pass.
- Nate's working style: numbered builds, hardware is the verdict, tests are
  ~2 minutes, results land as a log file whose first line self-reports the
  build number, everything is git-revertible, deliver to hardware first —
  no long emulator gates in front of a hardware test.

**Labelling:** statements marked **[verified]** are grounded in a cited public
source (URLs collected at the end). Statements marked **[judgement]** are
engineering judgement for planning — they are the things the spikes exist to
confirm or destroy, not facts.

---

## 0. Verified grounding (the facts both spikes stand on)

### 0.1 goalc's architecture — there is a clean place to cut in a new backend

- goalc's pipeline is: **Reader → IR pass → register allocation → code
  generation → object-file generation → send to runtime → runtime linking →
  run** **[verified]** (OpenGOAL's own compiler walkthrough,
  https://opengoal.dev/docs/developing/compiler_example/).
- The front half is target-independent. GOAL forms become typed `Val`s, then a
  per-function list of IR instructions over an unlimited supply of virtual
  `IRegister`s, split into GPR-class and XMM/vector-class registers
  **[verified]** (same walkthrough). The register allocator ("coloring", in
  `goalc/regalloc/`) maps virtual registers to physical ones, and only then
  does code generation run: colored IR → machine code via the emitter
  (`goalc/emitter/`, interface in `goalc/emitter/IGen.h`), with IR instruction
  implementations in `goalc/compiler/IR.cpp` **[verified]** (DeepWiki goalc
  overview, https://deepwiki.com/open-goal/jak-project/3-goal-compiler).
- **Consequence [judgement]:** a new backend is (a) a new physical register
  file definition for the allocator, (b) a new emitter, and (c) new
  implementations of the IR ops whose semantics are x86-shaped (notably the
  vector ops). The reader, type system, macro system, and IR pass are reused
  untouched. This is the single most important structural fact in Spike 1.
- GOAL's register conventions are a MIPS-shaped contract the backend must
  honour, documented by OpenGOAL at
  https://www.opengoal.dev/docs/porting-info/registers/ **[verified]**:
  MIPS has 32 GPRs (128-bit, lower 64 used), 32 FP registers, 32 vector-float
  (`vf`) registers; x86-64 maps these onto 16 GPRs + 16 XMM, and dedicates
  three physical registers to the memory model: **r13 = process pointer,
  r14 = symbol table, r15 = offset pointer** (the base of the simulated PS2
  main-memory block; GOAL keeps 32-bit pointers, and the compiler adds the
  offset base to memory accesses — cheap on x86 because of base+index
  addressing, not free on ARM — see §1.3).
- GOAL object files are a **completely custom dynamically-linked format**;
  the C++ runtime ("C Kernel", in `game/kernel`) contains the linker that
  loads them, plus the symbol table, type system basics, heap allocation,
  and compiler-listener plumbing **[verified]** (jak-project README,
  Technical Project Overview). The runtime allocates one contiguous block
  simulating EE RAM and runs GOAL code in a single "EE thread"; GOAL
  implements its own cooperative process/thread system on top, including its
  own stacks inside GOAL memory, context save/restore, and dynamic
  throw/catch **[verified]** (OpenGOAL "Porting to x86" notes,
  https://opengoal.dev/docs/porting-info/porting_to_x86/ — which also list
  exactly the CPU-specific kernel details a new target must redo: register
  preservation rules across suspends, stack unwinding, initial-argument
  passing to a process).
- **GOAL has no garbage collector** **[verified]** (language histories and
  the decomp itself agree: memory is fixed heaps — a common heap plus
  per-level heaps, bump-allocated and discarded wholesale — plus process
  pools). This removes an entire category of backend work: there is no GC
  write barrier, no stack scanning, no safe-point machinery to port. What
  *does* exist and must work: `kmalloc`-style heap allocation, the symbol
  interning table, static-object construction (`new 'static`), and the
  linker fixing up cross-object references by symbol.

### 0.2 The ARM64 forks — proof of concept, and exactly what they changed

- **Ottsel** (iPad/iPhone/Mac) "adds the ARM64 compiler backend, the
  signed-code loader that iOS requires, and the app"; GOAL is compiled
  **ahead-of-time on the build machine** to signed ARM64 — no JIT, no
  runtime code generation — because iOS forbids creating executable code at
  runtime. It runs Jak 1 on an iPad Pro (M2) at full resolution/60 fps
  **[verified]** (https://github.com/chrissotraidis/ottsel).
- **Citadel** (iOS) independently did the same shape: "OpenGOAL's ARM64
  compiler and linker run on the Mac at build time; every GOAL code segment
  is linked in advance and emitted into the app binary," with a separate
  writable image holding the initial symbol table, type graph, and heaps,
  validated before the kernel starts. Its renderer is a from-scratch Metal
  port of the same buckets (TFrag, TIE, Shrub, Merc, Generic, sprites,
  ocean, shadows, sky) **[verified]** (https://github.com/soreySr/Citadel).
- **Precursor** (Android) added an aarch64 code generator to goalc and
  ported tfrag/tie/shrub/merc/ocean from OpenGL 4.3 to OpenGL ES 3.2; it
  compiles GOAL **on-device** inside the APK and recommends Snapdragon
  865-class hardware; its own status notes flag VU1-microprogram and
  register-convention translation to NEON as the ongoing hard part
  **[verified]** (https://droidports.com/games/jak-and-daxter/).
- Upstream OpenGOAL still states ARM is not committed and its compiler
  "only supports x86-64 platforms," with AVX required because AVX
  instructions are used "for basically all vector math" **[verified]**
  (https://www.opengoal.dev/docs/faq/).
- **What none of them give us [judgement]:** an ARMv6 target. All three
  assume 64-bit addressing, 31 GPRs, NEON 128-bit vectors, and a modern
  GPU API. ARM11 offers 13 usable GPRs, 32-bit pointers (which GOAL wants
  anyway — the one genuine gift), and VFP. The forks are *design references*
  — especially for the AOT linking model — not code donors for the emitter.

### 0.3 FR3 and the drawable system — the renderer's input is already baked

- OpenGOAL's extractor converts level data from the ISO's DGO/CGO files
  into **FR3** files via per-bucket extractors: `extract_tfrag()`,
  `extract_tie()`, `extract_merc()`, `extract_shrub()`, height-field,
  collision, and texture collection **[verified]**
  (https://deepwiki.com/open-goal/jak-project/5.3-asset-processing-tools).
  The PC runtime loads the baked `.fr3` files; the renderers never touch
  raw PS2 DMA data at runtime **[verified]** (modding knowledge base:
  "a decompiler change is inert until extraction is re-run — the game loads
  baked .fr3 files").
- A level's geometry is a `bsp-header` holding a `drawable-tree-array`
  (typically 5–10 trees, one per renderer/mode). tfrag terrain hangs off a
  tree of `draw-node`s (≤8 children each, depth up to ~6) ending in
  `tfragment`s — thousands per level, each a few KB of vertex data.
  Visibility is ID-based: draw nodes and tfragments share an occlusion/
  visibility numbering with the level's VIS data, so whole subtrees are
  culled by VIS bits before any vertex work **[verified]**
  (https://www.opengoal.dev/docs/porting-info/drawable_and_tfrag/ and
  …/porting_tfrag/). tfrag3 (the PC variant) exists precisely because an
  offline preprocessing step re-bakes tfrag into a modern-GPU-friendly
  layout **[verified]** (same porting page) — a 3DS FR3-derived bake is
  the same move, one step further.
- tfrag's feature set is small and fixed: LOD, time-of-day lighting,
  optional transparency, "no other features" **[verified]** (porting page).
  That smallness is what makes a fixed-function PICA version conceivable.
- Sandover Village's internal level name is **`village1`** (checkpoints
  `village1-hut`, `village1-warp`, `village1-far`; neighbouring levels
  `training` = Geyser Rock, `beach` = Sentinel Beach) **[verified]**
  (OpenGOAL speedrunning autosplitter level table,
  https://raw.githubusercontent.com/open-goal/speedrunning/master/jak1/opengoal-jak1-autosplitter.asl;
  checkpoint randomizer source in jak-project).

### 0.4 The 3DS side — toolchain and GPU facts

- Toolchain is devkitARM (`arm-none-eabi-gcc`) + libctru + citro3d, with
  the standard flags `-march=armv6k -mtune=mpcore -mfloat-abi=hard
  -mtp=soft` (VFPv2 hard-float ABI), and the RSF carrying the New-3DS
  settings (124 MB mode, 804 MHz, L2 cache on) **[verified]**
  (https://deepwiki.com/cylin577/3DSC2/3.2-devkitarm-build-system).
- PICA200 via citro3d: **programmable vertex shaders only; fragment
  processing is fixed-function**, configured through up to 6 texture
  environment (TEV) stages; 3 usable texture units; max texture
  1024×1024; 6 MB VRAM; textures must be power-of-two, in the GPU's
  8×8-tiled (Morton) layout, in formats including RGBA8, RGB565,
  RGBA5551, **ETC1 (4 bpp) and ETC1A4 (8 bpp)** **[verified]**
  (https://deepwiki.com/devkitPro/citro3d/8.1-nintendo-3ds-specifics and
  …/5.1-texture-system). PS2 textures are paletted (CLUT) — the PICA has
  **no colour lookup table**, so indexed textures must be baked through
  their palette into a real colour format at build time **[verified]**
  (PICA backend notes, https://de4th.dev/jazz2/docs/ — describes exactly
  this bake, into RGBA4/RGB565, for another PICA port).
- Fit numbers from the deep dive (do not re-derive): PS2 GS 48 GB/s eDRAM
  vs New 3DS 6.4 GB/s shared FCRAM (~7.5×); PICA200 peak ≈20.5M tri/s and
  ≈1.07 GPixel/s at 268 MHz are **clock-scaled estimates** from DMP's
  200 MHz figures; Jak 1's "~10M polys/s" is a contemporary preview claim,
  order-of-magnitude only; mono 400×240 = 96k pixels/frame ≈ 42% of a PS2
  frame. The binding constraint is bandwidth/overdraw, not triangle count
  and not VRAM capacity (6 MB > PS2's 4 MB).

---

## 1. SPIKE 1 — Compiler: can GOAL become ARM11 code?

**Question, precisely:** can a real, representative slice of Jak 1's GOAL
code be compiled to ARMv6 machine code that (a) runs on Nate's hardware,
(b) produces bit-identical results to the same code under PC OpenGOAL, and
(c) runs fast enough that extrapolating to a full game frame is not
immediately absurd?

### 1.1 The three routes, compared

#### Route A — New ARMv6 backend inside goalc (the Ottsel pattern, one ISA down)
Add a third emitter target to goalc: a physical register definition for the
allocator (ARM GPRs + VFP registers), an ARM emitter behind the existing
`IGen` code-generation interface, and ARM implementations of the IR ops.
Compile **ahead-of-time on the PC** (the Ottsel/Citadel model): goalc emits
GOAL object files containing ARM code; a build-time static link step
(Citadel-style) resolves them into the app binary plus a writable data image
(symbol table, type graph, heaps); the on-device C Kernel is reduced to a
loader/validator instead of a dynamic linker.

- *Exists:* the full front half of goalc; the AOT linking *pattern*, proven
  twice on ARM64; a worked example of every design decision (register
  dedication, memory model) in the x86 backend.
- *Missing:* everything ARMv6: emitter, allocator register file, IR-op
  lowering for vector ops onto VFP, ARM object-file variant, the ARM
  kernel asm (context switch, throw/catch), the static link step.
- *Effort drivers:* the long tail of IR ops (there are dozens; each is
  small, but each must be *right*); VFP codegen quality; the offset-pointer
  tax (§1.3); debugging a compiler with no emulator-first gate — per Nate's
  style, hardware-first, which makes a good on-device crash/log story a
  work item, not a luxury.
- *Risks:* allocator pressure — GOAL's convention wants 3 dedicated
  registers (process, symbol-table, offset) out of ARM's 13 usable GPRs,
  leaving ~7 allocatable GPRs + stack vs x86's already-tight mapping
  **[judgement]**; IR ops that silently assume 64-bit GPRs (GOAL integers
  are 64-bit in OpenGOAL's model — on ARM every 64-bit op is a register
  pair, doubling pressure in integer-heavy code) **[judgement — the spike
  must measure how much of the test slice is affected]**.

#### Route B — GOAL → C transpile
Write a new goalc "backend" that emits C (or C++) instead of machine code:
each GOAL function becomes a C function, GOAL memory accesses become
pointer arithmetic on the EE-memory block, vector types become a small
struct + inline helpers, then devkitARM's gcc does register allocation,
scheduling, and ARM codegen. The runtime's existing C++ parts are reused
almost as-is; the custom GOAL linker is replaced by the ordinary static
linker (functions become C symbols; GOAL symbol-table entries are
generated as data pointing at them).

- *Exists:* gcc's mature ARMv6 codegen and optimizer — the two hardest
  parts of Route A are outsourced to a compiler with decades of testing;
  Nate's entire existing toolchain (devkitARM, makerom, GitHub Actions)
  applies unchanged; the result is debuggable with ordinary tools.
- *Missing:* the C emitter itself (a new code generator, but emitting C
  syntax is far more forgiving than emitting correct ARM); a faithful
  model of GOAL semantics that C doesn't have natively: GOAL function
  objects / method dispatch through the type system, non-local exits
  (`throw`/`catch`, `return-from`), the GOAL process suspend/resume model
  (processes are stackful coroutines — C has no such thing; this is the
  route's deepest problem and likely forces the gkernel's process
  switching to stay as hand-written asm + setjmp-like machinery regardless
  of route) **[judgement]**; tail-call and multiple-value idioms.
- *Effort drivers:* semantic mismatches, not instruction selection.
  Performance is a gamble in the other direction: gcc -O2 on naive
  transpiled C can be surprisingly good (aliasing information is poor —
  everything goes through the EE-memory pointer — so `-fno-strict-aliasing`
  territory and mediocre vectorization should be expected) **[judgement]**.
- *Risks:* death by a thousand semantic cuts; hardest to predict. But the
  *spike* is the cheapest of the three to reach a first measurable result,
  because there is no allocator/emitter to debug before anything runs.

#### Route C — Adapt an ARM64 backend down to ARMv6
Take Ottsel's or Precursor's aarch64 emitter and retarget it.

- *Exists:* a working ARM-family emitter, register conventions already
  translated from x86 once, NEON lowerings for the vector IR ops.
- *Missing / why it's the worst of both worlds [judgement]:* aarch64 is
  not a dialect of ARMv6. 31→13 GPRs invalidates the allocator mapping;
  64-bit GPRs become pairs; NEON's 128-bit ops have no VFP equivalent
  (VFP on ARM11 is fundamentally scalar — see §1.3); A64 instruction
  encoding, literal pools, branch ranges, and the AAPCS64 calling
  convention all differ from ARMv6/Thumb-2-less ARM state. What survives
  the retarget is *knowledge* (which IR ops exist, how GOAL conventions
  were mapped once) — which Route A already gets from reading the same
  code. Precursor's backend has the additional wrinkle that it is built
  around on-device compilation, which the 3DS plan explicitly does not
  want. **Route C is scoped as a reading exercise inside Route A, not a
  route.** (If the audit in work item 1.2.1 finds an ARM64 backend that is
  cleanly table-driven, this judgement gets revisited — that is a spike
  finding, not an assumption.)

**Spike strategy [judgement]:** run **Route B first to a measurable
result** (fastest path to *any* real GOAL code executing on hardware, and
its numbers bound the problem), and **Route A in parallel as a design +
partial-emitter exercise** scoped to the same test slice. The spike's
deliverable is a decision between them backed by measurements on identical
code — not a bet placed in advance. If Route B's numbers are within the
pass band (§1.5), Route A may never need to exist; if B is correct-but-slow
in ways that are clearly codegen-shaped, A becomes the Phase 1 compiler
project with B as its correctness oracle.

### 1.2 Work items

| # | Work item | Size |
|---|---|---|
| 1.2.1 | **Backend audit.** Read goalc's emitter/allocator interface (`IGen.h`, `IR.cpp`, `regalloc/`), the x86 emitter, and both ARM64 backends (Ottsel, Precursor). Produce a table: every IR op × (x86 lowering exists / ARM64 lowering exists / VFP lowering sketch). Count the ops; classify each as trivial / needs-design / unknown. This table sizes everything below and is the spike's first deliverable. | M |
| 1.2.2 | **Memory-model decision (shared with Spike 2, §3).** Decide how GOAL's 32-bit pointers and the offset-pointer register work on ARM (§1.3). Prototype both candidate schemes in a micro-benchmark before committing. | M |
| 1.2.3 | **Route B emitter, minimal.** GOAL→C for the subset the test slice needs: integer/float arithmetic, control flow, function calls (GOAL convention), field access, method dispatch, static objects. Deliberately no attempt at full-language coverage. | L |
| 1.2.4 | **Route A design + partial emitter.** Register-file definition for the allocator (dedicated regs per §1.3, allocatable set, VFP bank), emitter skeleton, and lowering for the same IR-op subset as 1.2.3, so A and B are measured on identical input. Stops at design+subset; a full A backend is Phase 1 work. | L |
| 1.2.5 | **Runtime skeleton ("gk-lite").** The minimum C++ runtime to execute compiled GOAL on device: EE-memory block allocation in the app's heap, symbol table + type graph construction from the build-time data image, heap (`kmalloc`) support, the linker-or-static-link glue for the chosen route, `format`-to-log output (the slice's only I/O), and a crash handler that writes a log to SD before dying (Nate's house style: preserve the failure run). Reuse upstream `game/kernel` code wherever it compiles under devkitARM; stub the listener/socket layer out entirely (no REPL on device). | L |
| 1.2.6 | **Kernel asm set.** ARM implementations of the CPU-specific pieces the x86 port has in NASM (`asm_funcs.asm` and friends): process context save/restore, throw/catch unwind, initial process entry. Needed in full only if the stretch slice (§1.4) is attempted; the primary slice needs entry/exit glue only. | M |
| 1.2.7 | **Correctness harness (PC side).** A PC runner that executes the test slice under stock x86-64 OpenGOAL and dumps every test vector's inputs and expected outputs (bit-exact, including float bit patterns) to a data file the 3DS build consumes. The oracle is upstream's behaviour, not hand-computed answers. | S |
| 1.2.8 | **On-device test runner.** A numbered 3DS build (3dsx first; CIA once it survives) that loads the compiled slice + vectors, runs them, times them, compares bit-exact, and writes `jakp0-s1-log.txt` to SD: build number on line 1, per-test PASS/FAIL, cycle counts, and the C-baseline ratio (§1.5). Runs in under 2 minutes including boot. | M |
| 1.2.9 | **Hand-written C baseline.** The same test-slice algorithms written as idiomatic C, compiled with devkitARM `-O2 -march=armv6k -mtune=mpcore -mfloat-abi=hard`, timed identically on the same hardware. This is the denominator for every perf claim the spike makes — without it, "fast enough" is unfalsifiable. | S |

### 1.3 The three hard technical problems (named, so the spike attacks them directly)

1. **The offset-pointer tax.** GOAL code addresses the simulated PS2 memory
   through a dedicated base register (x86's r15); x86 absorbs this with
   base+index addressing modes at ~zero cost **[verified — registers
   page]**. ARMv6 load/store offers base+immediate and base+register, so
   most accesses can fold the base into the address register *if* the
   allocator keeps GOAL pointers as raw offsets and materializes real
   addresses lazily — or, alternatively, if the EE-memory block is placed
   so GOAL pointers can be used almost directly (e.g. all GOAL pointers
   are offsets from a 4 GB-aligned-ish base held in a dedicated register,
   added by the addressing mode). **[Judgement]** the two candidate
   schemes are: (i) dedicated base register + register-offset addressing
   (simple, costs a register and an occasional extra add), (ii) store
   GOAL pointers *pre-biased* (pointer values in registers are already
   host pointers; only serialized data holds true offsets, fixed up at
   load/link time — Citadel's pre-linked image makes this plausible).
   Work item 1.2.2 benchmarks both on the slice's actual access patterns.
   Getting this wrong is a permanent per-access tax on all game code
   forever, so it is decided by measurement inside the spike, not by taste.
2. **128-bit vector math on a scalar FPU.** GOAL's `vector` type is
   4×f32, and the engine's math code was written against MIPS `vf`
   registers / VU semantics; OpenGOAL lowers these to AVX, the ARM64 forks
   to NEON **[verified — registers page, Precursor notes]**. ARM11's VFP
   is a scalar coprocessor (VFPv2, hard-float per the toolchain flags
   **[verified]**): a 4-wide vector op becomes ~4 scalar ops plus
   load/store traffic, and there is no fused multiply-add shortcut of the
   VU/NEON kind. **[Judgement]** expect vector-heavy GOAL to run at
   roughly scalar speed — the question the spike answers is whether
   "scalar speed at 804 MHz" clears the bar for the math library's actual
   call rates in a frame (see the budget in §1.5). One genuine lever: many
   engine vector ops are memory-bound transforms where the PICA's vertex
   processors can absorb the work in the renderer — but that helps Spike 2,
   not GOAL-side physics/collision math.
3. **The process model.** GOAL processes are stackful, suspendable
   coroutines with their own stacks in GOAL memory; the gkernel's context
   switch and throw/catch are CPU-specific and were re-done for x86
   **[verified — porting notes]**. The primary test slice (§1.4) is chosen
   to *not* need this, deliberately: the spike sequences it as the stretch
   goal, because a backend that can't do plain functions is dead anyway,
   and a backend that can is not much de-risked by also doing coroutines
   early. **[Judgement]** but note the trap: if Route B (transpile) is
   chosen for Phase 1, the process model is where B is weakest — C
   functions can't suspend mid-expression — so the stretch slice exists
   specifically to force that confrontation inside the spike, while it's
   still cheap.

### 1.4 The test slice (exact)

**Primary slice: the Jak 1 engine math library** — the GOAL sources under
`goal_src/jak1/engine/math/`: `math.gc`, `vector.gc`, `matrix.gc`,
`quaternion.gc`, `trigonometry.gc`, `geometry.gc`, `bounding-box.gc`,
plus their `-h.gc` type files (file set per the jak-project tree
**[verified]** — these exact files are the engine's math section, e.g.
the `vector-h`/`matrix-h`/`quaternion-h`/`transform` family listed in
jak-project PR #3319 and the `goal_src/jak1/engine/...` layout).

Why this slice, point by point **[judgement, applying the criteria]**:
- **Self-contained:** pure functions over stack/inline data; no renderer,
  no DMA, no IOP, no level loading, no audio. Its extern surface is tiny
  (allocation for the occasional boxed result, kernel basics) and stubbable
  without lying about what was tested.
- **Representative of the worst case, not the average case:** it is the
  most float- and vector-dense code in the engine — 4×4 matrix composition
  and inversion, quaternion multiply/slerp, vector transforms, trig with
  the game's own lookup/approximation behaviour, bounding-box tests. If
  the VFP story (§1.3.2) is fatal anywhere, it is fatal here, first.
- **Representative of the common case too:** control flow, method dispatch
  (`vector`/`matrix`/`quaternion` are types with methods), inline
  structures with `:inline` vector fields at fixed offsets (the engine's
  data types are full of these — e.g. `control-info`'s inline vectors and
  quaternions **[verified — collide-target-h.gc]**), integer/float mixing,
  and the game's fixed-point-ish conventions (GOAL angles are integer
  degrees×65536/360-style units in this engine — the harness will catch
  any place the backend disagrees).
- **Deterministically testable:** no randomness, no timing, no I/O.
  Thousands of input/output vectors can be generated on PC (including edge
  cases: denormals, ±0, near-parallel quaternions, singular matrices) and
  compared **bit-exact** — float bit patterns included. A backend bug has
  nowhere to hide, and "matches PC OpenGOAL" is a binary, checkable claim.
- **It is load-bearing for everything after:** Spike 2's harness needs
  matrix/vector math to drive its camera before any game code exists;
  Phase 1 needs all of it, always. Nothing in the slice is throwaway.

**Test corpus [judgement — sizing]:** ~200 functions/methods in scope;
a generated corpus of ≥10,000 calls per major function family with
PC-captured expected outputs; plus a soak loop (the full corpus repeated)
for timing. Compile coverage is reported honestly: functions the subset
emitters can't compile yet are listed by name in the log — a slice that
silently skips the hard 20% proves nothing.

**Stretch slice (only if the primary passes): one process-driven gameplay
file** — the smallest engine file that creates a GOAL process, suspends
and resumes it across frames, and uses throw/catch — to force the §1.3.3
confrontation. Candidate: a single self-contained actor behaviour from
`goal_src/jak1/engine/game/` chosen during work item 1.2.1's audit for
minimal extern surface (the audit names it; pre-committing to a filename
here, before the dependency audit exists, would be guessing). Pass bar for
the stretch: it runs, suspends/resumes correctly for 10,000 frames in the
harness, and its state matches the PC oracle at checkpoints.

### 1.5 Pass criteria (measurable, on Nate's hardware)

All criteria are evaluated from the on-device log of a numbered build,
against the PC oracle and the C baseline from work items 1.2.7/1.2.9:

- **Correctness (hard gate):** 100% of the compiled corpus bit-exact vs
  PC OpenGOAL. Any mismatch is a FAIL until explained — float "close
  enough" is not accepted at spike stage, because an unexplained 1-ulp
  drift here becomes an un-debuggable physics difference in Phase 2.
- **Coverage (hard gate):** ≥90% of the primary slice's functions compile
  and run under at least one route. The uncompiled remainder must be
  enumerated and each must be "known-hard feature" (named GOAL feature),
  not "ran out of time."
- **Performance (the decision number):** report, per function family, the
  ratio *GOAL-compiled time ÷ hand-written C time* for identical work on
  identical hardware. **[Judgement — bands:]**
  - **PASS:** median ratio ≤ 3× across families, and no family worse than
    6×, *and* the absolute soak number fits the frame budget below.
  - **STOP-AND-DECIDE:** median 3–6×, or one hot family (matrix/vector
    transforms) in the 6–10× range — the backend works but Phase 1 would
    carry a real optimization programme; Nate decides if that's priced in.
  - **FAIL:** median > 6×, or correctness can't be achieved on a whole
    family (e.g. vector ops) without per-function hand-rewrites — at that
    point the "port" is a rewrite and the premise is gone.
- **Absolute frame-budget sanity check [judgement]:** the soak loop is
  calibrated so its call mix approximates one frame's worth of engine math
  for a busy scene (the calibration constants come from profiling PC
  OpenGOAL in Sandover during work item 1.2.7 — counts of matrix/vector/
  quaternion calls per frame, captured, not guessed). The slice's share
  must come in **≤ 4 ms at 804 MHz** — i.e. math alone may not eat more
  than ~25% of the 16.67 ms frame, leaving room for the rest of the game
  logic that Phase 1 adds on top. If PC profiling shows the true per-frame
  math load is materially different, the 4 ms figure is re-derived from
  the measured call counts and the change is recorded in the exit report —
  the *method* (measured call mix × measured on-device per-call cost) is
  the criterion, not the constant.

### 1.6 Unknowns the spike must answer (priority order)

1. **U1 — Offset-pointer cost.** What does the memory model cost per
   access on ARMv6, for each candidate scheme (§1.3.1)? (Decides the
   backend's most permanent design choice.)
2. **U2 — 64-bit integer tax.** How much of real GOAL code is 64-bit
   integer work that becomes register pairs on ARM, and does the allocator
   survive it in register-starved functions?
3. **U3 — VFP throughput on engine-shaped vector code.** Measured, not
   datasheet: sustained f32 ops/sec on matrix/quaternion workloads from
   the actual slice, vs the C baseline's numbers for the same work.
4. **U4 — Allocator pressure.** With 3 dedicated + ~7 allocatable GPRs,
   how bad is spilling in the slice's worst functions, and does it show
   in the ratio?
5. **U5 — IR-op long tail.** From the 1.2.1 table: how many IR ops does
   the full game need beyond the slice's subset, and are any of them
   design-level problems (not just more of the same)?
6. **U6 — Process model cost (stretch).** Can suspend/resume + throw be
   made correct on both routes, and what does Route B have to give up?
7. **U7 — Static-link feasibility.** Does the Citadel-style pre-linked
   image (code in binary, writable symbol/type/heap image validated at
   boot) map onto the 3DS's static executable model + makerom packaging
   without a dynamic loader? (Expected yes — the 3DS is *more* static
   than iOS — but the GOAL linker's relocation types must be enumerated.)
8. **U8 — Build-time practicality.** Full-game AOT compile time on the
   patch-builder/GitHub Actions path must stay in the same order as
   Nate's current builds; the slice's compile time × the game's function
   count gives the first estimate.

### 1.7 Kill criteria (Spike 1)

- No route achieves bit-exact correctness on the primary slice.
- Best-route median perf ratio > 6× vs C baseline (the game would be a
  rewrite wearing a port's clothes).
- The 1.2.1 audit finds a *load-bearing* GOAL feature used pervasively in
  game code that neither route can express on ARMv6 (the audit must name
  it specifically — "it's hard" is not a kill, a named inexpressible
  feature is).
- AOT compile/link of the *slice* already breaks the 3DS executable model
  (e.g. relocation types the static model can't represent) in a way that
  forces an on-device JIT/dynamic loader — out of scope by Nate's rules
  for this project (and a security/packaging swamp on 3DS homebrew).

---

## 2. SPIKE 2 — Renderer: the Sandover test

**Question, precisely:** with tfrag + tie only, Sandover Village
(`village1`) extracted from Nate's own ISO and converted at build time,
can a from-scratch citro3d renderer hold **60 fps mono at 400×240** on
Nate's hardware along a defined camera route — and when it can't at full
fidelity, which knobs buy the frame rate back, and what is left in the
tank for actors?

**Deliberate non-goals:** no GOAL code (the harness is C++ driving a
scripted camera — Spike 2 does not wait for Spike 1, see §3), no merc/
skinned actors in the scene (their cost is *reserved for*, §2.6, not
rendered), no shrub/ocean/sky/sprites/shadows, no collision, no audio,
no streaming (the level is fully resident — Sandover is one of the game's
small hub levels; streaming is a Phase 2 problem and is not what this
spike is measuring).

### 2.1 Work items

| # | Work item | Size |
|---|---|---|
| 2.1.1 | **Extraction run.** Run OpenGOAL's extractor on Nate's ISO (PC side), Jak 1 only, and isolate the `village1` outputs: the level's FR3, its texture set, and the BSP/drawable data. Record exact file inventory + sizes — these are the conversion pipeline's inputs and the first real data for the "how big is a level on SD" question (deep dive could not verify per-level sizes). Nothing extracted is committed; the repo holds only the converter and its config. | S |
| 2.1.2 | **FR3/tfie format study.** Read `extract_tfrag.cpp`, `extract_tie.cpp`, and `common/custom_data/Tfrag3Data.*` closely enough to write the converter against the *actual* structures: tfragment vertex layout (positions, normals, colours, UVs, strip organization, the near/mid/far LOD groupings inside a tfragment), tie prototype/instance model (prototypes ≤43 per drawable-tree **[verified]**), the draw-node tree and VIS numbering, and what time-of-day does to vertex colours in the PC renderer (it re-lights per time slice — the converter must decide what becomes static vertex colour, what becomes a per-frame uniform/TEV constant, and what is dropped). Deliverable: a format note in the repo, with every field the converter consumes named. | M |
| 2.1.3 | **Conversion pipeline (`jak3ds-convert`, PC-side tool).** FR3 + textures in → 3DS-native level pack out (§2.2, §2.3). Deterministic, scriptable, runnable in the patch-builder/GitHub Actions flow. Emits a manifest (triangles in/out per LOD policy, texture bytes in/out per format policy, draw-node count) that ships with each test build's log so Nate sees what fidelity the build he is holding actually has. | L |
| 2.1.4 | **Minimal PICA renderer.** citro3d app: loads the converted `village1` pack from SD, walks the draw-node tree with VIS culling (§2.4), submits tfrag + tie geometry, one vertex shader (transform + fog + colour), TEV setup for texture×vertex-colour, mono 400×240 top screen, bottom screen shows the live stats readout (house style, §2.5). Scripted camera (§2.5) — no input required during the timed route. New-3DS profile set (804 MHz, L2, 124 MB). | L |
| 2.1.5 | **Knob implementation.** Every tuning knob in §2.4 implemented as a config file on SD read at boot (one build, many configurations — Nate does not burn test cycles installing five builds to test five settings). Knob state is written into the log header. | M |
| 2.1.6 | **Measurement harness.** Frame timing + counters per §2.5, log written to SD on route completion and on HOME exit, log's first line is the build number and knob config hash. | M |
| 2.1.7 | **Worst-case route survey (PC).** Before the hardware route is frozen, fly the same route in PC OpenGOAL with its renderer statistics visible and note where the PC build itself works hardest (most fragments visible, most overdraw — expected: the overlook toward Sentinel Beach and the ocean, and the village-centre pan). The hardware route (§2.5) is then chosen to include the worst *measured* viewpoint, not a guessed one. | S |

### 2.2 Geometry conversion policy

- **Source of truth is FR3, not the raw DGO.** The PC pipeline already
  did the PS2-DMA archaeology; the converter consumes tfrag3-style baked
  data and re-bakes for PICA **[judgement, following the verified tfrag3
  precedent]**.
- **Vertex format (fixed for the spike):** position as 3×f32 (a packed
  3×i16-with-scale variant is a named experiment if bandwidth numbers
  demand it — vertex bytes are a first-class bandwidth cost at 6.4 GB/s),
  normal packed to 3×i8 (PICA vertex shaders take attributes in float;
  the converter emits what citro3d wants with minimum bytes in memory),
  colour RGBA8 (time-of-day resolved per §2.1.2's decision), UV 2×f16.
  Index buffers per tfragment; strips converted to indexed triangles at
  build time (PICA has no strip-restart semantics matching the PS2's —
  conversion is offline so runtime never pays for it) **[judgement]**.
- **Static batching:** tie instances of the same prototype are merged
  into per-prototype buffers with baked world transforms (tie is *static*
  environment — nothing moves; per-instance draw calls are a luxury the
  spike does not buy). tfrag stays per-tfragment (it is the VIS unit).
- **Buffers live in linear memory / VRAM per citro3d norms**, built once
  at load; zero per-frame CPU vertex processing in the base configuration
  — the CPU's per-frame job is tree traversal + VIS + draw submission
  only. (A CPU-transform variant is not scoped: that way lies the PS2
  emulation of VU work, which is Spike 1's problem, not the renderer's.)

### 2.3 Texture conversion policy

- PS2 level textures arrive paletted (4-bit and 8-bit CLUT formats).
  PICA has no CLUT **[verified, §0.4]**, so the converter bakes through
  the palette at build time. Default targets, in preference order
  **[judgement]**:
  1. **ETC1 (4 bpp)** for opaque colour textures — same bytes/texel as
     the 4-bit paletted source, no palette, hardware-decoded.
  2. **ETC1A4 (8 bpp)** where the source has real alpha gradation.
  3. **RGBA5551 / RGB565 (16 bpp)** only for textures ETC1 visibly
     destroys (the converter flags candidates by error metric; the spike
     log reports how many textures needed the expensive formats — that
     count is itself a finding).
- **Downscale policy is a knob, not a decision:** mip chain always
  generated (PICA minification without mips would shimmer *and* waste
  bandwidth — mips are a bandwidth feature here, not just quality);
  base-level scale ∈ {1.0, 0.5} per texture class, default 1.0 for the
  first build so the fidelity cost of 0.5 is measured against a true
  baseline.
- **Swizzle/tiling** into the GPU's 8×8 Morton layout is done by the
  converter (tex3ds-class tooling), never at load time on device; texture
  dimensions padded to power-of-two at bake time **[verified constraint,
  §0.4]**.
- All converted textures for `village1` must fit the spike's residency
  budget: the whole level pack (geometry + textures) resident in the
  124 MB app allocation with the EE-memory block and harness also live —
  expected to be comfortable (the deep dive's RAM verdict) and *verified
  by the load log*, which prints pack size and free memory after load.

### 2.4 VIS / LOD / fidelity knobs (the currency, itemized)

Each knob names what it costs visually and what it buys; all are config,
per §2.1.5:

1. **Drawable-tree traversal depth.** The tfrag tree exists at multiple
   depths (coarse→fine inline arrays) **[verified, §0.3]**. Traversing a
   shallower array = coarser VIS granularity = fewer, bigger draws, less
   CPU culling time, more overdraw inside partially-visible nodes.
   Knob: `vis_depth ∈ {full, -1, -2}`.
2. **tfrag LOD group selection.** tfragments carry distance-grouped
   geometry; the engine's own LOD reduces distant objects aggressively
   **[verified — deep dive]**. Knob: `lod_bias ∈ {0 (PS2), +1, +2}` —
   each step engages the farther LOD group sooner. This is the single
   biggest triangle-count lever and it is engine-native.
3. **Lowres tree substitution.** Levels carry a `lowres-tfrag` tree
   **[verified, §0.3]**. Knob: `lowres_beyond_m ∈ {off, 40, 25}` —
   beyond that distance, draw the lowres tree instead of the full tree.
4. **Fog as a draw-distance cap.** PICA fog is fixed-function and
   effectively free; a fog wall at the VIS limit converts "pop-in" into
   "fade into fog" and lets knobs 2–3 be turned harder than Nate's
   no-worse-pop-in-than-PS2 rule would otherwise allow. Knob:
   `fog_end_m`. (Whether fog *counts* as worse pop-in is Nate's call at
   the exit review — the log + his eyes decide; the spike just makes it
   available and measured.)
5. **Texture base scale** (§2.3): `tex_scale ∈ {1.0, 0.5}` — pure
   bandwidth/VRAM lever, no geometry change.
6. **Time-of-day fixed at midday.** The PC renderer re-lights; the spike
   bakes one lighting state and spends nothing per-frame on it. Not a
   knob in the spike; recorded as a known Phase-1 debt (the day/night
   cycle is part of Jak's identity and the exit report must list what
   restoring it costs — per-frame colour updates to tfrag vertices are a
   bandwidth line item, estimated in the exit report from measured
   vertex bytes).

### 2.5 Test protocol (Nate's hardware, ~2 minutes)

**The build:** `JakP0-Build N` (numbering starts at 1 for Phase 0 and is
shared across both spikes' builds, in Nate's house style). Delivered the
way Nate already works: patch-builder-style package — a CIA (or 3dsx for
the first crashy iterations) plus a `jakp0/` data folder for the SD card
containing the converted `village1` pack and `config.txt` (the knobs).
GitHub Actions builds it from the tag; nothing extracted from the ISO is
in the repo or the release — the data folder is generated on Nate's PC
from his ISO by the converter, exactly like his ROM-based ports.

**The test (target ≤ 2 minutes, no skill required, identical every run):**
1. Boot the build. It loads `village1`, prints pack size / free RAM on
   the bottom screen, and waits at the start pose.
2. Press A once. A **scripted camera route** runs (~75 seconds): spawn at
   the village1-hut overlook → sweep across the village centre → run the
   path down toward the beach side → the worst-case overlook identified
   in work item 2.1.7 (slow 360° pan) → back through the village centre
   at ground level → return to start. The route is a recorded
   position/orientation spline baked into the harness — same route, same
   speed, every build, every knob config.
3. Route ends; the build writes `jakp0-s2-log.txt` to SD and shows
   "DONE — log written" on the bottom screen. Nate exits with HOME.
   If it crashes mid-route, the partial log + a crash marker file are
   already on SD (harness flushes per route segment, not just at the
   end — a crashed run is still a measurement).

**The log contains (house style, distinct-frames accounting):**
- Line 1: build number. Line 2: knob config (all §2.4 values + texture
  policy). Line 3: pack sizes (geometry MB, texture MB by format).
- Per route segment, and for the whole route: **FPS / AVG ms / MAX ms
  counting distinct presented frames only** (a re-shown frame is not a
  frame — Nate's B2W2 rule), frame-time histogram buckets
  (≤16.7 / 16.7–25 / 25–33.3 / >33.3 ms), and the worst single frame with
  its segment ID.
- Frame-time breakdown per segment: CPU traversal+submission ms, GPU
  time ms (citro3d frame timing), present/vsync wait ms — so a miss is
  attributed (CPU-bound vs GPU-bound vs sync) in the log, not guessed.
- **Bandwidth proxies** (the deep dive identified bandwidth as the
  binding constraint, and the 3DS exposes no bandwidth counter — so the
  harness counts what it submits): triangles submitted/frame (avg + max),
  draw calls/frame, vertex bytes submitted/frame, texture bytes resident,
  and texture bytes *uploaded* per frame (must be ~0 in steady state —
  any per-frame texture upload is an automatic finding). Estimated
  bytes/frame crossing the FCRAM bus is computed from these and printed
  as an estimate, labelled as such.
- VIS statistics: tfragments tested / drawn per segment — the
  effectiveness of knobs 1–3 in one pair of numbers.

### 2.6 Pass / fail bands

Frame budget at 60 fps: **16.67 ms**. The scene in this spike has no
actors, no game logic, no audio. Those are coming, so "60.0 average with
nothing else running" is **not** a pass — headroom is the criterion.

**Actor/logic cost allowance [judgement — the reserve]:** Phase 1 adds
merc-skinned Jak + Daxter, a handful of village NPCs/actors, GOAL logic
(Spike 1's ≤4 ms math share is inside this), collision, and audio.
Reserve for all of it: **5.0 ms of the 16.67 ms frame**. The renderer's
pass bar is therefore set against **≤ 11.5 ms** average frame time on the
route (≈ the renderer may use ~70% of the frame), with worst-segment
behaviour bounded as below. The 5.0 ms reserve is a planning figure; the
exit report must sanity-check it against Spike 1's measured logic costs
and PC OpenGOAL's actor counts for `village1` (captured in 2.1.7), and
re-derive it if those say otherwise.

- **PASS — locked 60 mono with headroom:** whole-route distinct-frame
  FPS = 60 (≥99% of frames ≤16.7 ms), AVG frame time ≤ 11.5 ms, worst
  segment AVG ≤ 13 ms, single worst frame ≤ 25 ms, **and** this is
  achieved at a knob configuration whose fidelity Nate accepts at the
  exit review (the route's output is also recorded as a screenshot set —
  Nate's periodic-screenshot habit — so "acceptable fidelity" is judged
  on pictures, not adjectives). *Implication: Phase 1 is justified. The
  renderer architecture (FR3-derived bake + citro3d + VIS knobs) is the
  shipping architecture; remaining buckets are engineering, not research.*
- **STOP-AND-DECIDE — solid 30 only:** the route locks at 30
  (≥99% of frames ≤33.3 ms, AVG ≤ 25 ms leaving the same 5 ms-class
  reserve) but no knob configuration reaches the 60 band without
  fidelity Nate rejects. *Implication: per Nate's stated gate, this does
  NOT pass. The project stops here and Nate decides, with the exit report
  in hand, whether (a) 30 + interpolation (logic at 60 Hz, render 30,
  interpolated presentation — the B2W2 pattern) is an acceptable
  redefinition of "60 somehow," (b) the fidelity price of 60 is actually
  worth paying after seeing the screenshots, or (c) the project parks.
  The spike's job in this band is to make that a fully-informed,
  evidence-on-the-table decision — it does not make it for him.*
- **FAIL — below 30, or bandwidth-bound with all knobs turned:** cannot
  hold 30 even at `lod_bias +2`, lowres tree engaged, textures at 0.5,
  fog at minimum acceptable distance — or the bandwidth proxies show the
  bus saturated in a way no knob relieves (e.g. vertex bytes alone at
  60 fps exceed what 6.4 GB/s shared with the CPU can carry).
  *Implication: mono Jak at any Nate-acceptable fidelity is not on this
  hardware. Project stops; the exit report preserves exactly where the
  wall is, so the question never has to be re-litigated from scratch.*

### 2.7 Unknowns the spike must answer (priority order)

1. **R1 — Where is the wall, actually?** CPU submission, GPU vertex,
   GPU fill, or bus bandwidth — measured per segment, not theorized.
   Every later decision depends on this attribution.
2. **R2 — VIS effectiveness in a hub level.** Sandover is small and open;
   if VIS only culls ~30% from the worst viewpoint, the whole culling
   strategy (and the draw-distance budget for bigger levels like Misty
   Island or the Lost Precursor City) changes.
3. **R3 — ETC1 survivability.** How many of Jak's textures (heavy use of
   gradients and bright saturated colour) survive ETC1 at 1.0 and 0.5
   scale, by the converter's error metric and by Nate's eyes on the
   screenshot set?
4. **R4 — tfrag colour/lighting model on TEVs.** Can time-of-day-baked
   vertex colour × texture on the fixed-function TEV stages reproduce
   the look closely enough that the difference reads as "port," not
   "wrong"? (And what does the *unbaked*, dynamic version cost — the
   Phase 1 debt estimate.)
5. **R5 — Vertex bytes.** Is f32 position + the §2.2 format inside the
   bandwidth budget at 60 fps, or does the packed-position experiment
   become mandatory?
6. **R6 — citro3d submission overhead.** Draw calls/frame at full VIS
   depth — is PICA command-buffer submission from ARM11 a hidden CPU
   cost at thousands of tfragments? (Mitigation if so: the batching in
   §2.2 and knob 1's coarser traversal — both already scoped, so this
   unknown has a planned answer either way.)

---

## 3. Ordering and dependencies

**Shared foundation first (one item, before either spike's main work):**

| # | Work item | Size |
|---|---|---|
| 3.0 | **P0 skeleton.** One repo, one devkitARM/libctru/citro3d app skeleton with: New-3DS RSF profile (804 MHz, L2, 124 MB), SD file I/O, the house log format (build number line 1, flush-per-segment, crash marker), the bottom-screen stats readout, and the EE-memory block allocator (a single large allocation standing in for PS2 RAM) that *both* spikes build on. Plus the repo hygiene rules from Nate's other ports: nothing from the ISO is ever committed; converter and compiler live PC-side; GitHub Actions builds releases from tags. | M |

**Then the spikes run in parallel.** They are deliberately independent:

- Spike 2 needs **no GOAL code at all**: FR3 data is loaded by C++
  (exactly as the PC runtime does it **[verified, §0.3]**) and the camera
  is a C++ spline. The renderer question is answerable in full without
  the compiler question being answered at all.
- Spike 1's primary slice needs **no renderer**: its harness is a test
  runner with a log file. It needs the memory-model decision (1.2.2) and
  the runtime skeleton (1.2.5), both of which sit on the P0 skeleton.
- **The one real cross-dependency** is the memory-model decision (1.2.2):
  Spike 2's converter bakes geometry into host buffers and doesn't care,
  but the EE-memory block layout and the pointer scheme are shared
  infrastructure — deciding them once, up front, in the foundation item
  prevents the two spikes from baking incompatible assumptions into a
  future Phase 1 merge. Spike 2 does not *wait* on the outcome (its data
  doesn't use GOAL pointers); it only needs the decision recorded.
- **Sequencing inside Spike 1:** audit (1.2.1) → memory model (1.2.2) →
  Route B emitter + harness + baseline (1.2.3, 1.2.7–1.2.9) → measured
  Route B result → Route A subset (1.2.4) measured on the same slice →
  stretch slice (1.2.6) only if the primary passes.
- **Sequencing inside Spike 2:** extraction + format study (2.1.1,
  2.1.2) → converter (2.1.3) → renderer + harness (2.1.4–2.1.6) →
  PC route survey (2.1.7, any time before the route is frozen) → first
  hardware build at full fidelity → knob descent (each knob turned one
  step at a time, one log per config, until a band in §2.6 is reached).
  The knob descent is config-only — Nate may run several configs in one
  sitting without a rebuild.

**[Judgement] on parallel value:** the spikes de-risk orthogonally, and
their *combination* is what the exit decision needs: Spike 1 PASS +
Spike 2 PASS = a real project. Either FAIL = no project, regardless of
the other. Running them in parallel means the kill (if it's coming)
arrives at the price of the more expensive spike, not the sum of both.

---

## 4. Phase 0 exit report (what Nate sees to make the go/no-go call)

One document, produced at the end of Phase 0, in Nate's house style —
verdict first, evidence attached, nothing buried:

1. **Page 1 — the two verdicts.** Spike 1: PASS / STOP-AND-DECIDE / FAIL
   with its headline numbers (coverage %, median perf ratio vs C, soak
   ms). Spike 2: band achieved, at what knob configuration, with route
   FPS/AVG/MAX. One line each on what the combination means.
2. **The evidence pack:** both spikes' final hardware logs (from Nate's
   own 3DS, numbered builds), Spike 2's screenshot set at the passing/
   best configuration *and* at full fidelity for comparison, and the
   converter manifests (what fidelity was actually in the build).
3. **The fidelity ledger:** every downgrade currently in force, what it
   cost visually (screenshot), what it bought (ms), and whether it's
   reversible in Phase 1+ (e.g. baked time-of-day = reversible at a
   measured price; ETC1 texture loss = permanent for those textures).
   This is the "extra good" audit — Nate judges the flat tax from this
   page, not from prose.
4. **The Phase 1 price tag, re-estimated from measurements:** remaining
   render buckets sized against Spike 2's per-bucket costs; compiler
   completion sized against the 1.2.1 IR-op table and Spike 1's measured
   ratios; the actor reserve (§2.6) re-derived from both spikes' data.
   T-shirt sizes again — but now calibrated by spike measurements
   instead of analogy.
5. **Open debts and known unknowns carried into Phase 1** (dynamic
   time-of-day, streaming, process model if the stretch slice was
   skipped or failed, audio — untouched by Phase 0 and listed as such).
6. **The decision asked, stated plainly:** GO (Phase 1 as re-scoped) /
   REDEFINE (e.g. accept the 30+interpolation reading of the gate) /
   PARK (with the evidence preserved so it can be resumed or finally
   closed without re-running anything).

---

## 5. Phase 0 risk register (top risks, spike-specific)

| # | Risk | Spike | Likelihood / impact [judgement] | Mitigation inside the scope |
|---|---|---|---|---|
| K1 | VFP scalar throughput makes vector-dense GOAL code miss the perf bands on *both* routes (it's the hardware, not the codegen) | 1 | Medium / fatal | The primary slice *is* the vector-densest code in the engine — this risk is measured first, on purpose, with a C baseline to prove it's the hardware and not the backend. If K1 fires, it fires cheap. |
| K2 | Allocator collapse under ARM register pressure (3 dedicated + 64-bit pairs) produces spill-dominated code in real functions | 1 | Medium / high | U2/U4 are explicit spike unknowns; Route B (gcc's allocator) is the hedge — it exists in the plan precisely so a goalc-allocator failure isn't a project failure. |
| K3 | Route B semantic trap: GOAL process model / non-local exits can't be expressed in transpiled C without a runtime so invasive it eats the perf win | 1 | Medium / high (Phase 1, not spike) | Stretch slice forces the confrontation inside the spike; Route A remains the fallback that handles it natively. |
| K4 | Bandwidth wall is vertex bytes, not fill — fidelity knobs (textures, LOD) don't touch it | 2 | Medium / high | Bandwidth *proxies* are in the log from build 1 (R1/R5); packed-position vertex format is a pre-named experiment, not a surprise project. |
| K5 | VIS culls poorly in open hub levels → draw distance must shrink past Nate's pop-in tolerance to hit 60 | 2 | Medium / fatal-for-60 | R2 measured per segment; fog knob reframes pop-in as fade; if Nate rejects the look at exit review, the band is honestly STOP-AND-DECIDE, not a fudged PASS. |
| K6 | ETC1 destroys Jak's saturated/gradient art style at any scale | 2 | Low–Medium / medium | Error-metric flagging + RGB565/5551 escape hatch with the count reported; Nate judges from screenshots, and the texture-byte cost of the escape hatch is in the manifest. |
| K7 | FR3's baked data embeds PC-renderer assumptions (e.g. lighting model, strip layouts) that make the PICA bake lossier than expected | 2 | Low / medium | Work item 2.1.2 reads the extractors before any converter code; the fallback (convert from the pre-FR3 level data / GLTF export path the tools also support **[verified, §0.3]**) is named in advance. |
| K8 | The two spikes pass individually but their *sum* doesn't fit a frame (renderer 11.5 ms + logic reserve was optimistic) | both | Medium / high | The reserves are explicit numbers in both spikes' criteria (§1.5's 4 ms, §2.6's 5.0 ms), and the exit report must re-derive them from measured data — the sum is checked on paper with real numbers before Phase 1 is approved, not discovered in Phase 2. |
| K9 | Scope creep: "just add merc/just add one actor" turns the spikes into a port | both | High / medium | Non-goals are written down (§2 preamble, §1.4); the stretch slice is the only sanctioned expansion and it has its own gate. Nate's attempt-the-fix energy is an asset in Phase 1; in Phase 0 it is how spikes die of old age. |

---

## 6. Effort summary (t-shirt sizes, relative only)

S ≈ a focused day or two of work · M ≈ several days · L ≈ one-to-two
weeks of focused work · XL ≈ a month-class item. **[Judgement throughout
— these size the *spike work items*, calibrated against Nate's other port
work, and are explicitly not a schedule.]**

| Block | Items | Total shape |
|---|---|---|
| Shared foundation (3.0) | 1 × M | M |
| Spike 1 — audit + memory model | 1.2.1 (M), 1.2.2 (M) | M–L |
| Spike 1 — Route B to a measured result | 1.2.3 (L), 1.2.5 (L), 1.2.7 (S), 1.2.8 (M), 1.2.9 (S) | L–XL |
| Spike 1 — Route A subset (parallel/after B) | 1.2.4 (L) | L |
| Spike 1 — stretch (process model) | 1.2.6 (M) + stretch harness work | M |
| Spike 2 — extraction + format study | 2.1.1 (S), 2.1.2 (M), 2.1.7 (S) | M |
| Spike 2 — converter | 2.1.3 (L) | L |
| Spike 2 — renderer + knobs + harness | 2.1.4 (L), 2.1.5 (M), 2.1.6 (M) | L–XL |
| Exit report | §4 | S |

**Phase 0 as a whole: XL-class** — the size of a small port project in
its own right, which is the honest price of finding out whether a
multi-year one exists. Each spike individually is L–XL; neither requires
the other to finish to deliver its verdict.

---

## Sources (verified facts)

- OpenGOAL compiler walkthrough (pipeline, IR, IRegisters, object files,
  linking): https://opengoal.dev/docs/developing/compiler_example/
- goalc architecture (front end, allocator "coloring", emitter, IR files):
  https://deepwiki.com/open-goal/jak-project/3-goal-compiler
- GOAL register conventions + memory model (r13/r14/r15 dedication,
  32-bit pointers, offset pointer): https://www.opengoal.dev/docs/porting-info/registers/
- Porting-to-x86 notes (C Kernel, EE/IOP threads, gkernel CPU-specifics):
  https://opengoal.dev/docs/porting-info/porting_to_x86/
- OpenGOAL FAQ (x86-64/AVX only, ARM not committed):
  https://www.opengoal.dev/docs/faq/
- Ottsel (ARM64 AOT backend, signed-code loader, M2 60 fps):
  https://github.com/chrissotraidis/ottsel
- Citadel (ARM64 AOT compiler+linker at build time, pre-linked image,
  Metal bucket ports): https://github.com/soreySr/Citadel
- Precursor (aarch64 goalc backend, GLES 3.2 bucket ports, on-device
  compile, Snapdragon 865-class recommendation, VU/NEON caveat):
  https://droidports.com/games/jak-and-daxter/
- Asset processing / FR3 (extractors per bucket, FR3 container, GLTF
  export path): https://deepwiki.com/open-goal/jak-project/5.3-asset-processing-tools
- Drawable/tfrag system (bsp-header, draw-node trees, VIS numbering,
  tfrag3 offline bake, tfrag feature set):
  https://www.opengoal.dev/docs/porting-info/drawable_and_tfrag/ and
  https://www.opengoal.dev/docs/porting-info/drawable_and_tfrag/porting_tfrag/
- Level naming (`village1` = Sandover Village, checkpoints):
  https://raw.githubusercontent.com/open-goal/speedrunning/master/jak1/opengoal-jak1-autosplitter.asl
- citro3d / PICA200 (vertex-shader-only programmability, TEV stages,
  texture formats incl. ETC1/ETC1A4, 1024 max, 6 MB VRAM, tiled layout):
  https://deepwiki.com/devkitPro/citro3d/8.1-nintendo-3ds-specifics and
  https://deepwiki.com/devkitPro/citro3d/5.1-texture-system
- PICA indexed-texture bake (no CLUT on PICA200):
  https://de4th.dev/jazz2/docs/classnCine_1_1RHI_1_1PICA_1_1PicaTexture.html
- devkitARM toolchain flags + New-3DS RSF settings (armv6k, mpcore,
  hard-float VFPv2, 804 MHz, L2, 124 MB):
  https://deepwiki.com/cylin577/3DSC2/3.2-devkitarm-build-system
- Fit figures (bandwidth, RAM allocations, storage, precedents):
  `~/workspace/research_notes/jak1-new3ds-fit-deep-dive-20261203-0505/report.md`
