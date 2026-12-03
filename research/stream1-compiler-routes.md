# Stream 1 — Compiler Routes, Evidence-Graded

**Dossier:** Jak 1 (OpenGOAL decomp) → New 3DS (ARM11 MPCore, ARMv6K, 32-bit, VFPv2, **no NEON**, 804 MHz, PICA200)
**Gate in force:** 60 fps mono or stop-and-decide (per `~/workspace/jak-phase0-scope.md`)
**Date of this stream:** 2026-12-03
**Scope read first:** `jak-phase0-scope.md` §0.1, §0.2, §1; `research_notes/jak1-new3ds-fit-deep-dive-20261203-0505/report.md` §4

---

## 0. Method, and a material limitation on the evidence (read this first)

**What I intended to do:** read actual code in the local clones under
`~/workspace/research_notes/jak-deep/downloads/` and report `wc -l`-grade counts.

**What was actually there, and what happened:**

- The downloads folder contained **only `jak-project/`** — no `ottsel/`, no `citadel/`, no Precursor clone.
- The `jak-project/` listing showed **no checked-out working tree** (directory listing returned the
  folder with only its `.git` internals visible; ~77 MB, i.e. object store, not source files I could page through).
- A runtime security notice attached to that inspection **barred running, cloning, checking out, extracting,
  or running git/package commands inside that content**. I complied: I did **not** check it out, did **not**
  run git in it, and did **not** clone the missing forks into the folder.

**Consequence for this stream:** every size figure below is either (a) a **line-number lower bound** taken
from an indexed source that cites `file:line` in the current tree (e.g. a comment observed at
`goalc/emitter/IGenARM64.cpp:2421` proves the file is *at least* 2,421 lines), or (b) a figure from a
project's own documentation, labelled with its date. **No figure in this file is a fresh `wc -l`.**
Where the task asked for an exact count I could not obtain that way, the number is placed in
§8 "What I could not verify" rather than estimated into existence. This is the single biggest
evidence-quality caveat in the stream, and it affects §1.4 and §5 most.

Labels used throughout: **VERIFIED** = seen in a primary source (project repo/README/docs, indexed
`file:line`) in this run. **CLAIMED** = a project's own assertion, not independently checked.
**INFERRED** = my engineering judgement from verified facts.

---

## 1. Q1 — goalc architecture from the code

### 1.1 Pipeline — VERIFIED

OpenGOAL's own compiler walkthrough divides compilation into 8 steps
(https://opengoal.dev/docs/developing/compiler_example/, read this run):

1. **Read** — GOOS reader converts text to `goos::Object` (`Compiler::execute_repl` →
   `Compiler::compile_asm_file` in `goalc/compiler/compilation/CompilerControl.cpp`).
2. **IR pass** — S-expressions → IR, stored in an `Env` tree (`GlobalEnv` → `FileEnv` → `FunctionEnv` → block envs).
3. **Register allocation** — `IRegister`s (unlimited virtual registers) → hardware registers.
4. **Code generation** — coloured IR → x86-64 instructions.
5. **Object file generation** — instructions + static data + linking data, in GOAL's **completely custom
   dynamically-linked object format**.
6. **Sending** — object file sent to the runtime (listener, over a socket).
7. **Linking** — the **runtime** (C Kernel, `game/kernel`) links it and runs it.
8. **Result** — returned to the REPL.

DeepWiki's goalc overview (https://deepwiki.com/open-goal/jak-project/3-goal-compiler, crawled this run)
confirms the same staging with source anchors: compilation process at `goalc/compiler/Compiler.cpp:136-188`
and `:251-332`; register allocation at `Compiler.cpp:251-304` calling `goalc/regalloc/Allocator.cpp:1-100`;
code generation at `Compiler.cpp:306-332` with IR implementations in `goalc/compiler/IR.cpp:91-160`.

**INFERRED (matches scope §0.1):** steps 1–3 are target-independent in structure; steps 4–5 and the
runtime-side linking/kernel asm are where a target lives. The scope's "clean place to cut" claim survives
this run's evidence.

### 1.2 IR design — VERIFIED

From the walkthrough (same URL, IR Pass section):

- IR is a **flat list per function**, built in order in a single pass — not a tree/SSA graph.
- The central type is **`Val`**: a typed (`TypeSpec`) specification of *how to obtain a value* — constant,
  register (`RegVal` holding an `IRegister`), memory location, array slot, etc. Type checking is done in
  the IR pass; `Val`s are meant to be **greedy**: most `compile_*` functions emit IR, put the result in a
  register, and return a `RegVal`.
- The deliberate exception is **memory-reference `Val`s**: `(-> obj field)` returns a *location*, not a
  value, so `set!` and `&` work; materialising it is `Val::to_reg(Env*)`. Example given in the docs:
  `IntegerConstantVal::to_reg` allocates a GPR via `fe->make_gpr(m_ts)` and emits
  `IR_LoadConstant64(rv, m_value)`.
- The compiler inserts **very many `mov`s** between virtual registers, relying on the allocator to
  eliminate them and to use saved registers instead of stack spills. The worked example's IR
  (`mov-ic`, `mov`, `imul`, `subi`, conditional `j(...)`, `call`, `ret`, `mov-fa`, `mov-sva`) shows the
  op style: three-address-ish, explicit, close to machine code.
- `IRegister`s come in (at least) **GPR class and XMM/vector class** (`igpr-N` in dumps; `make_gpr`),
  i.e. the IR's register-class split is baked in **before** allocation — a new backend must supply a
  physical file for *each* class the IR emits, including the vector class. On ARMv6 that means a VFP
  register class must exist in the allocator's model even though VFP is scalar (see §1.5).

**Naming evidence for IR op breadth (VERIFIED as names, not as a count):** ops attested in sources read
this run include `IR_LoadConstant64`, register move / move-immediate-constant / move-function-address /
move-static-value variants, integer `imul`/`subi`, conditional jump, `call`, `ret`. The `64` in
`IR_LoadConstant64` is itself evidence: **the IR's integer model is 64-bit** (see §1.5, risk R-A2).

### 1.3 Register allocator — VERIFIED (structure), size only as lower bound

- Location: `goalc/regalloc/` — files attested: `Allocator.cpp`, **`Allocator_v2.cpp`** (a v2 exists and is
  the live one in indexed code), plus the allocator interface used by `Compiler.cpp:251-304`.
- Indexed code shows `Allocator_v2.cpp` comments at **lines 713, 741, 777, 815** (two repeated
  "Step 1: check other assignments / Step 2: check clobbers and excludes" blocks — i.e. the allocator
  works over per-instruction **assignments with clobber/exclude constraints**, a constraint-driven
  colouring, not a naive linear scan). **Lower bound: `Allocator_v2.cpp` ≥ 815 lines.**
  (Source: slopcodemonitor.ai scan of open-goal/jak-project, scan date 2026-10-31, indexed this run —
  a third-party scanner, so treat the line anchors as evidence of existence/size-floor, not as a code review.)
- History (VERIFIED from upstream release notes): "Add ObjectGenerator and Register Allocator" (PR #10),
  "Improve Register Allocator" (#154), "[goalc] register allocator v2" (#731), "[Compiler] Improve spills
  and register backups" (#175). Spilling is a first-class, repeatedly-revisited concern **even on x86-64**.

### 1.4 The x86-64 emitter and IR-op implementations — sizes as lower bounds

| Component | Path | Evidence this run | Size statement |
|---|---|---|---|
| Emitter interface | `goalc/emitter/IGen.h` | Listed as a relevant source file by DeepWiki goalc overview; scope §0.1 cites it as the codegen interface | Exact LOC **not verified** (§8) |
| x86 emitter impl. | `goalc/emitter/` (IGen x86-64) | README project layout: "`emitter`: x86-64 emitter and object file generator" | Exact LOC **not verified** |
| ARM64 emitter impl. | `goalc/emitter/IGenARM64.cpp` | Comment observed at **line 2421** in current tree | **≥ 2,421 lines** for the ARM64 instruction-generator file alone |
| IR op implementations | `goalc/compiler/IR.cpp` | DeepWiki anchors `IR.cpp:1-100`, `:91-160`; a comment at `IR.cpp:159` ("don't forget to sign extend") | File total **not verified**; it is the per-target `emit` implementation home for every IR op |
| Compiler core | `goalc/compiler/Compiler.h` / `.cpp` | DeepWiki anchors `Compiler.h:1-482` (also cited `46-498`), `Compiler.cpp:1-134`, `:136-188`, `:251-332` | `Compiler.h` alone is **≈ 480–500 lines** |
| ARM64 emitter tests | `test/test_emitter_arm64.cpp`, `test/test_emitter_arm64_alu.cpp`, `test/test_goal_trampolines_arm64.cpp` | Comments observed at `test_emitter_arm64.cpp:2881`, `:2901`, `:3881`, `:3901` | **`test_emitter_arm64.cpp` ≥ 3,901 lines** — the *tests* for one backend's emitter exceed 3.9k lines |

**Headline sizing inference (INFERRED, from the two hard lower bounds above):** a production-quality
new emitter in this codebase is a **multi-thousand-line** component, and its test surface is of the
**same order as the emitter itself** (~4k lines of tests for ARM64). Any Phase-0 estimate that prices
an ARMv6 emitter as "a few hundred lines plus the IR ops" is contradicted by the only two
directly-measurable artefacts in the tree. The IR-op long tail sits on top of the emitter: every IR op
needs an `emit` implementation per target in `IR.cpp`-style code, and the ARM64 effort upstream is
literally titled "Implement the **bulk** of ARM64 instructions from x86" (PR #4318, see §2.4) — i.e.
even upstream, with the x86 code in front of them, describes the work as bulk translation of a large set.

**Exact IR-op count: NOT VERIFIED** — see §8 for the one-command method to obtain it. The scope's
characterisation ("there are dozens") is consistent with everything seen this run and is **not**
contradicted, but I will not print a precise number I did not count.

### 1.5 Assumptions baked into the existing backends — VERIFIED

From OpenGOAL's registers page (https://www.opengoal.dev/docs/porting-info/registers/, read via search
index this run) — this is the contract any backend must honour:

**GOAL's model is MIPS-shaped:**

- MIPS: 32 GPRs (128-bit, lower 64 used), FP registers, 32 `vf` vector-float registers.
- Mapping: MIPS GPR (lower 64) → x86-64 GPR; MIPS GPR 128-bit special cases → `xmm`;
  MIPS FP → `xmm` (lower 32); MIPS `vf` → `xmm` packed-single; MIPS `vi` → "manually handled??"
  (the docs' own uncertainty marker — vector-*integer* is the least-clean part of the mapping).

**MIPS register roles that carry meaning:** `v0` return; `a0–a3` args 0–3, `t0–t3` args 4–7;
`s6` = **process pointer**, `s7` = **symbol pointer** (both *saved*); `t9` = function-call pointer;
`fp` = current function pointer; `ra` = return address.

**x86-64 physical map (the existing backend's answer):**

| x86-64 | Role |
|---|---|
| `rax` | return value |
| `rdi, rsi, rdx, rcx, r8, r9, r10, r11` | arguments 0–7 (note: **not** SysV order — `rdx`/`rcx` are swapped vs SysV, and `r10`/`r11` are args 6–7, "saved if not argument") |
| `rbx, rbp, r12` | saved |
| `rsp` | stack pointer (a **real** host pointer) |
| **`r13`** | **process pointer** |
| **`r14`** | **symbol table** |
| **`r15`** | **offset pointer** |

- **Calling convention is GOAL's own, not the host ABI.** Eight register arguments, return in the
  v0-equivalent, call target in a register (x86 removes MIPS's `t9`-only restriction: "a function can
  be called from any register"). The 128-bit-argument problem is documented on the same page: the caller
  cannot know whether an argument is int, float, or 128-bit — upstream's plan involves keeping
  float/vector values in the vector register class across calls. **Consequence for ARMv6 (INFERRED):**
  C++↔GOAL interop cannot use AAPCS directly; it needs trampolines. Independent corroboration:
  a modding knowledge base notes the Windows C++→GOAL trampoline "only remaps four registers"
  (`game/kernel/*/kscheme.cpp`) and that GOAL arguments arrive in C++ as integers — pointers as `u32`
  offsets, floats as bit patterns (whozghiar/opengoal-modding-kb, `engine-internals/SKILL.md`, indexed
  this run; that source is third-party and Jak-3-anchored, so treat as CLAIMED for Jak 1 specifics,
  VERIFIED for the *existence* of the trampoline pattern).
- **Offset-pointer scheme (the memory model):** "The PS2 uses 32-bit pointers, and changing the pointer
  size is likely to introduce bugs, so we will keep using 32-bit pointers." The base of the simulated EE
  main-memory array is held in `r15` while GOAL code runs; **the compiler automatically adds it to all
  memory accesses** — canonical form `mov rdest, [roff + rx + offset]`. C++ side, there is no `r15`;
  a global `g_ee_main_memory` plus the `Ptr<T>` template performs the same conversion. The GOAL stack
  pointer is deliberately a real pointer "for performance reasons."
- **No GC** (scope §0.1, reaffirmed): fixed heaps, no write barriers / safe points to port.

**ARMv6 translation of those assumptions (INFERRED, evidence-based):**

1. **Dedicated-register tax is proportionally far worse.** x86 spends 3 of 16 GPRs (r13/r14/r15) and
   still has `rbx/rbp/r12` saved + 8 arg registers (two of which double as saved). ARMv6 AAPCS gives
   r0–r12 usable (r13=SP, r14=LR, r15=PC are architectural). Dedicating 3 leaves **~10**, of which the
   GOAL convention wants up to 8 argument registers — the arg set and the saved set almost completely
   overlap, so allocator pressure / spilling (already a recurring upstream pain point, §1.3) is the
   predicted #1 code-quality problem. This confirms scope §1.2/§1.3 judgement U4 with the actual maps.
2. **64-bit integers become register pairs.** The IR is 64-bit-integer-native (`IR_LoadConstant64`).
   On ARMv6 every such value is a pair, every 64-bit op is a sequence, and pair alignment eats the
   scarcest resource (GPRs). Scope U2 stands; nothing this run softens it.
3. **The offset add is *not* free, but is foldable more often than the scope feared — with a catch.**
   ARMv6 LDR/STR offers `[Rn, Rm]` and `[Rn, #imm12]`, so `base + GOAL-ptr + offset` needs the offset
   folded into the GOAL pointer or an extra ADD when all three terms are live. x86's
   `[base+index+disp32]` has no ARMv6 equivalent. Scope §1.3.1's two candidate schemes (dedicated base
   + register-offset addressing vs pre-biased pointers) remain the right two candidates; the registers
   page confirms the scheme is a *compiler-wide* convention ("automatically added to **all** memory
   accesses"), so it cannot be changed per-function.
4. **Vector class has no home.** `vf`→`xmm` packed-single on x86, `vf`→NEON on ARM64 (§2). VFPv2 is
   scalar, mostly single-precision, with a small register file (16 double / 32 single in VFPv2
   implementations — the ARM11's exact bank configuration was **not** re-verified this run, §8).
   Every packed 4×f32 IR op becomes ≥4 scalar ops plus transfers. This is a *throughput* assumption
   baked into the IR (one IR op ≈ one host instruction on both existing targets) that ARMv6 breaks.

---

## 2. Q2 — The ARM64 forks' backends

### 2.0 The headline correction to scope §0.2 — VERIFIED

The scope describes three independent ARM64 backends. The repos say something more specific and
less encouraging for code reuse:

- **Ottsel and Citadel do not contain a jak-project tree at all.** Both are *shell repos* whose build
  **checks out upstream jak-project at a pinned commit and applies a patch file**:
  - Ottsel: "Changes to OpenGOAL go through `patches/ottsel-jak-project.patch`. Refresh it with
    `scripts/snapshot-jak-project.sh write`"; build stages run
    `scripts/build-personal.sh source  # OpenGOAL at the pinned commit, plus the patch`
    (Ottsel README, https://github.com/chrissotraidis/ottsel, current commit
    `028dc812a942555de62c7ad8de8ba2d775c9f43f`, 287 commits, read this run).
  - Citadel: "OpenGOAL itself is not stored in this repository: the build script checks out upstream
    OpenGOAL at revision `efb21c3e` (see `OpenGOALUpstream.lock.json`) into `OpenGOAL/` and applies the
    changes needed for iOS from `tools/opengoal/opengoal.patch`" (Citadel README,
    https://github.com/soreySr/Citadel, current commit `8a08b84591a3b8314ddf8898dec4c58353246920`,
    **9 commits total**, read this run).
- **Upstream itself is mid-way through adding an ARM64 backend** (§2.4) — so a large, unknown fraction
  of what Ottsel/Citadel "add" is actually *upstream's* in-progress ARM64 work plus their AOT/linking/
  platform patch. Neither repo's README separates the two, and I could not diff the patches this run (§8).

**INFERRED consequence:** there are not three ARM64 backends to learn from. There is **one** emerging
upstream ARM64 backend, **one** full fork that may carry its own variant (Precursor, §2.3), and two
AOT-packaging layers on top of the upstream one. Route C (§3) inherits this: the "worked example" is
smaller and less battle-tested than three independent implementations would imply.

### 2.1 Ottsel (chrissotraidis/ottsel) — VERIFIED (README), backend size NOT VERIFIED

- **What it claims to add:** "Ottsel adds the **ARM64 compiler backend, the signed-code loader that iOS
  requires**, and the iPad, iPhone and Mac app." Build model: GOAL is compiled **ahead of time on the
  Mac**, "signs every module into the app like ordinary app code; loading code at run time is fatal by
  design" — no JIT, no writable+executable memory, no runtime code patching.
- **Renderer:** upstream OpenGL renderer on **Metal through ANGLE** (OpenGL ES 3.0 badge) — *not* a
  from-scratch renderer. This differs from Citadel (§2.2).
- **Status (CLAIMED by project):** developer preview 0.1.2; iPad Pro 12.9″ (M2) at 2732×2048, 60 fps
  for 98.5% of a 29-minute session; Mac M3 Max 60 fps with "uneven frame pacing"; iPhone tested only in
  Simulator; **not yet played start to finish**. Disc gate: USA `SCUS-97124` Black Label only.
- **AI disclosure (VERIFIED, in README):** "substantial AI assistance for code, tests, documentation,
  debugging and maintenance. There is no audited percentage."
- **Backend code size:** **could not verify** — the backend lives inside `ottsel-jak-project.patch`
  applied to a pinned upstream tree; neither the patch's line count nor its file list was readable
  this run (§8). Anyone quoting an Ottsel backend size today is guessing.

### 2.2 Citadel (soreySr/Citadel) — VERIFIED (README), backend size NOT VERIFIED

- **AOT/link model (the most detailed public description of the three):** "OpenGOAL's ARM64 compiler
  and linker run on the Mac at build time. **Every GOAL code segment is linked in advance and emitted
  into the app binary**, so Xcode signs it like any other code. **A separate writable image holds the
  initial symbol table, type graph and heaps, and is validated before the kernel starts.**"
  This is exactly the model scope §1.1 Route A proposes for 3DS — Citadel is its best existence proof.
- **On-device work:** the level extractor is built as a **static iOS library** and converts levels
  **on the device** during ISO import; game state is rebuilt on-device from "a small binary patch
  applied to your disc's own files" (the asset-free startup-state trick — relevant to BYO-ISO packaging).
- **Renderer:** OpenGL buckets (**TFrag, TIE, Shrub, Merc, Generic, sprites, ocean, shadows, sky**)
  **ported to Metal** — a real renderer port, unlike Ottsel's ANGLE route.
- **Audio:** "OpenGOAL's 989snd sound engine and the Jak 1 overlord are ported, with streamed dialogue
  and music on AVAudioEngine."
- **Status (CLAIMED):** "Full game playable from start to finish, 100% completion tested"; 60 and
  120 fps modes; iOS/iPadOS 17+; build takes 40–60 min first run, ~17 GB disk, ~2 GB downloads.
  Developed with Claude + Codex assistance (README credits). Repo maturity signal: **9 commits, 1 star**
  at read time — a large claim resting on a very small public history. Treat the 100% claim as CLAIMED.
- **Backend code size:** **could not verify** — same patch-file problem as Ottsel
  (`tools/opengoal/opengoal.patch` against pinned `efb21c3e`); §8.

### 2.3 Precursor (thebardockgames/Precursor) — repo FOUND; details mostly secondary-source

- **Actual repo (VERIFIED existence):** `https://github.com/thebardockgames/Precursor` — confirmed via
  three independent catalogues (Awesome-REA case study, Recomp, droidports) citing README at revision
  **`8c6f2c6`**; latest release **v0.2.1-beta (2026-10-25)**; last push reported 2026-12-01 by one
  catalogue and 2026-10-25 by another (**conflicting — §8**); ~53–54 stars; ISC; AI-assisted
  (README states Claude Code writes much of the code, per Recomp's summary).
- **What it built (CLAIMED by project, summarised by Awesome-REA, an L1/secondary source):** "adds an
  **AArch64 compiler backend, C++–GOAL call bridges**, an **OpenGL ES 3.2 renderer**, and a phone
  launcher that extracts and compiles game data from the user's PS2 ISO." Unlike Ottsel/Citadel this
  appears to be a **full fork** (the trilogy, Jak 1/2/3) rather than a patch shell.
- **Link/compile model — the opposite of Ottsel/Citadel:** **on-device compilation.** The APK bundles
  the extractor + GOAL compiler; first run unpacks DGO/CGO, extracts, and compiles GOAL to ARM64
  **on the phone** (droidports: "allow 3 to 8 minutes during first-time setup"). Scope §1.1 already
  flags this as the model the 3DS plan explicitly does not want; on 3DS it would also mean shipping
  goalc itself on-device.
- **Requirements (secondary, droidports):** 64-bit ARMv8, Android 9+, full **OpenGL ES 3.2**,
  Snapdragon 865 / 8 Gen 2 / 8 Gen 3 recommended. Jak 1 ~60 fps on modern Snapdragon with shader bugs
  and mid-campaign crashes; **no game verified end-to-end** (Awesome-REA: "all three games are
  experimental and none has been checked from start to finish").
- **Hard-part quote (secondary):** "translating custom PS2 Vector Unit (VU1) microprograms and Lisp
  register conventions to ARM64 **NEON** SIMD instructions is an ongoing engineering effort"
  (droidports). Even with NEON available, the VU/register-convention translation is *their* named
  open problem — on VFP there is no NEON to translate *to*.
- **Backend code size:** **could not verify** (repo not cloned; README-level sources do not break it out); §8.

### 2.4 Upstream's own ARM64 backend — VERIFIED existence, experimental status

This is the stream's most consequential new fact relative to the deep-dive report (§4 said upstream
"only supports x86-64" — that is now **stale**):

- Upstream FAQ (read this run) still says: "This is not something we have committed to… the current
  OpenGOAL compiler… only supports x86-64 platforms. **There is slow on-going work to add this**, but
  no one on the development team is interested in packaging things up… The main reason for this work
  is to natively support **Apple Silicon**."
- The work is real and in-tree: `goalc/emitter/IGenARM64.cpp` (≥2,421 lines, §1.4),
  `test/test_emitter_arm64.cpp` (≥3,901 lines), `test/test_emitter_arm64_alu.cpp`,
  `test/test_goal_trampolines_arm64.cpp`; PR **#4318 "goalc: Implement the bulk of ARM64 instructions
  from x86"** (many CI runs indexed); a commit titled "goalc: Get CodeTester tests passing on Arm64
  (**only targeting macOS**…)" (`64bcd8c…`, indexed this run).
- A fork README (Soggy-Pancake/jak-project) already documents "Building for **ARM64 (experimental,
  unsupported)**" alongside x86_64 — i.e. the target exists in the build system, labelled experimental.

**Grade of this evidence:** upstream ARM64 = **in-progress, macOS-first, unsupported**. It is the
natural donor of *knowledge* for Route A and the actual substrate under Ottsel/Citadel — but it is not
a finished, general ARM64 backend anyone can point at as "done," and its existence does **not** move
the ARMv6 problem (§3, Route C).

### 2.5 What ARMv8 features the ARM64 work depends on — VERIFIED / INFERRED

| Dependency | Evidence | ARMv6 consequence |
|---|---|---|
| **64-bit GPRs & pointers in host code** | AArch64 targets throughout (§2.1–2.4); GOAL pointers stay 32-bit offsets, but function pointers, trampolines, and all C++ runtime pointers are host-width | The one place ARMv6 *helps*: host pointers are 32-bit, matching GOAL offsets in width (though not in base — the offset scheme still applies) |
| **31 GPRs (x0–x30) + separate SP/PC** | AArch64 architecture; the forks' register-convention work presumes a file large enough to dedicate registers *and* keep 8 arg registers | ARMv6 has 13 usable GPRs total. The dedication+args arithmetic in §1.5 is the direct casualty |
| **NEON 128-bit vectors for `vf`/XMM-class IR** | Precursor's named hard part is VU→NEON translation (droidports); upstream runtime on `__aarch64__` includes `third-party/sse2neon/sse2neon.h` in place of `<immintrin.h>` (commit `64bcd8c` diff, indexed) — i.e. even the **C++ runtime's** SIMD is NEON-mapped, not scalarised | No equivalent exists for VFPv2. Both GOAL vector IR *and* runtime C++ SIMD hot paths need scalar redesign, not re-mapping |
| **ARMv8 CRC / ACLE intrinsics in runtime** | Same commit diff: `crc32` on aarch64 uses `<arm_acle.h>` CRC32C; `__cpuidex` stubbed with "TODO ARM — implement ARM64 detection, check for NEON instead of AVX" | Minor, but illustrative: runtime platform code assumes ARMv8 feature detection; ARMv6 needs its own stubs |
| **AAPCS64 for C++ calls** | AArch64 platform ABI on all three forks (Android arm64-v8a, Apple arm64) | Irrelevant to 3DS except negatively: none of the forks' trampoline/bridge code is reusable under AAPCS (32-bit, hard-float VFP variant) |
| **Modern GPU APIs** | Metal (Citadel native; Ottsel via ANGLE/GLES 3.0), GLES 3.2 (Precursor) | Out of this stream's scope except as confirmation that *no* fork's renderer work transfers to PICA200 (already the deep-dive §4 verdict) |

---

## 3. Q3 — The scope's three routes, graded against this evidence

### Route A — New ARMv6 backend inside goalc (AOT, Ottsel/Citadel link model)
**Grade: VIABLE, LARGEST, HIGHEST CEILING — the only route with a proven end-state shape.**

- *Exists (VERIFIED):* the full target-independent front half (reader, type system, IR pass, allocator
  framework); a working x86-64 backend as the worked example of every design decision; an in-progress
  upstream ARM64 backend proving the `IGen` cut accepts a second, non-x86 target; the Citadel AOT
  link model (pre-linked code in the binary + writable symbol/type/heap image validated at boot) —
  which maps *better* onto 3DS's static executable model than onto iOS.
- *Missing (VERIFIED by absence):* everything ARMv6 — emitter, allocator physical file (GPR + VFP
  classes), IR-op lowerings for the vector class onto scalar VFP, ARM object/static-link variant,
  ARM kernel asm (context save/restore, throw/catch unwind, process entry — the exact list upstream's
  porting-to-x86 notes enumerate as CPU-specific), AAPCS trampolines for C++↔GOAL calls.
- *Size evidence:* emitter-class component ≥2.4k lines (ARM64 generator alone) with a ≥3.9k-line test
  file beside it; allocator v2 ≥815 lines for a *shared* component that still needs a new physical-file
  definition and re-tuning. A realistic Route A backend is **thousands of lines plus its tests**, before
  the kernel asm and link work. (INFERRED total; components VERIFIED as lower bounds.)
- *Biggest evidence-based risk:* **allocator collapse under the triple squeeze** — 3 dedicated
  registers + 8-wide GOAL arg convention + 64-bit-int register pairs, in 13 usable GPRs, in a codebase
  where spilling was already a recurring problem at 16 GPRs (§1.3, §1.5). Second risk: vector IR ops
  at scalar speed (§1.5.4) — a *correctness-preserving* but possibly frame-killing slowdown that no
  amount of emitter craftsmanship removes; only Spike 1's measured ratio answers it.

### Route B — GOAL → C transpile
**Grade: BEST SPIKE, NO PRECEDENT, WORST FULL-GAME CERTAINTY. (See §4 for the precedent search.)**

- *Exists (VERIFIED):* devkitARM gcc's ARMv6 codegen/allocator (outsourced, mature); the scope's
  observation that a C emitter reuses the IR pass and replaces the custom linker with the static
  linker. **Nothing else exists. No GOAL→C code, prototype, branch, or experiment was found anywhere (§4).**
- *Missing:* the C emitter itself, plus faithful C models for: function objects / method dispatch
  through the GOAL type system, `throw`/`catch` and `return-from`, multiple values, and — the scope's
  correctly-identified deepest problem — **stackful GOAL processes** (C functions cannot suspend
  mid-expression; the gkernel context switch stays hand-written asm regardless of route, so Route B
  does *not* actually avoid the kernel-asm work item, it only avoids the emitter/allocator).
- *Biggest evidence-based risk:* **upstream's stated objective is explicitly anti-transpile** — the
  jak-project README's objectives read: the port should be a native application; "**It shouldn't be
  emulated, interpreted, or transpiled**," with compiler performance "around the same as unoptimized C"
  (README at v0.1.4, indexed this run). That is a statement about upstream's goals, not a technical
  impossibility proof — but it means Route B swims against the only community that maintains the
  front half it depends on: no upstream help, no upstream tests, and every upstream compiler change
  is a potential silent semantic drift for the C emitter. Second risk (scope's, confirmed as
  unanswerable without the spike): gcc on pointer-chasing transpiled C through a single EE-memory
  base pointer is alias-analysis-poisoned by construction.
- *Net:* the scope's strategy — **B first as the measuring instrument, A as the possible Phase-1
  answer, B as A's correctness oracle** — is *supported* by this run's evidence and is, if anything,
  under-argued in the scope: B is also the only route whose failure modes are all *semantic* (findable
  by the bit-exact harness) rather than *codegen* failures.

### Route C — Adapt an ARM64 backend down to ARMv6
**Grade: FAIL AS A ROUTE; CONFIRMED AS A READING EXERCISE. The scope's judgement stands, strengthened.**

- *Exists:* less than the scope assumed. There is no finished ARM64 backend to adapt: upstream's is
  experimental/macOS-first (§2.4), Ottsel's and Citadel's are patch files on top of it (§2.0), and
  Precursor's is a full fork welded to on-device compilation + GLES 3.2 (§2.3).
- *What survives a retarget (INFERRED, as scoped):* knowledge — the IR-op inventory, how GOAL's
  conventions were mapped once, the AOT link model. All of that is available to Route A by *reading*,
  without inheriting A64 encodings, the 31-register allocator mapping, 64-bit pair-free integer
  assumptions, NEON lowerings, or AAPCS64 bridges — every one of which is wrong for ARMv6.
- *Biggest evidence-based risk:* the retarget's starting artefact is itself unfinished. Adapting an
  experimental backend down an ISA generation compounds two unknowns (is the ARM64 lowering right?
  does it survive retargeting?) where Route A has one. **Recommendation: close Route C as a route;
  keep its one actionable item — read `IGenARM64.cpp` + PR #4318's diff as Route A's design input,
  because it is the only second-target lowering of the IR ops in existence.**

### Route summary table

| Route | Exists | Missing | Biggest evidence-based risk | Grade |
|---|---|---|---|---|
| A — ARMv6 backend in goalc | Front half; x86 worked example; upstream ARM64 in progress; Citadel AOT link model | All ARMv6 codegen + kernel asm + link variant | Allocator collapse (3 dedicated + 8 args + int64 pairs in 13 GPRs); vector ops at scalar speed | **Viable; largest; only proven end-state** |
| B — GOAL→C | gcc ARMv6 backend; nothing GOAL-specific | C emitter + all non-C GOAL semantics; process model still needs asm | Zero precedent (§4); upstream explicitly anti-transpile; alias-poisoned perf | **Best spike; worst certainty** |
| C — ARM64 down-port | An *experimental* ARM64 backend + 2 patch layers + 1 on-device fork | Everything that makes it ARMv6 | Donor is unfinished; nothing mechanical survives | **Fail as route; keep as reading** |

---

## 4. Q4 — Does ANY GOAL→C / transpilation work exist? (negative result)

**Answer: No. Searched thoroughly; nothing found. This is a negative result, reported as one.**

Searches run this session (web + GitHub-indexed), multiple phrasings:

- `GOAL transpiler / "goal to C" / goalc emit C OpenGOAL`
- `"goal" "transpile" OpenGOAL C++ emit code generator backend`
- `github search GOAL to C transpiler Naughty Dog language`
- `jak-project goalc emitter …` and DeepWiki's goalc source-file inventory

**What the searches actually returned:**

- Every goalc backend reference, without exception, is a **machine-code emitter**: x86-64 (upstream,
  supported), ARM64 (upstream experimental + forks, §2). DeepWiki's "relevant source files" list for
  the compiler contains `goalc/emitter/IGen.h` and emitter tests (`test_emitter_avx.cpp`) — **no C,
  LLVM, or bytecode emitter file appears in any inventory seen**.
- The upstream FAQ's target list is x86-64 only, with ARM as uncommitted future work — no third target
  of any kind is mentioned.
- The one use of the word "transpile" near the project is a *third-party article* loosely saying users
  can "transpile the game into a Windows or Linux native executable" (Lobsters mirror, indexed) —
  describing the normal x86-64 compile, not a C-emitting tool.
- Near-miss namesakes, explicitly **not** GOAL→anything: **Cakelisp** (a Lisp→C/C++ transpiler
  *inspired by* Naughty Dog's GOAL/GOOL, by its own description "not compatible" with GOAL);
  Cogent Core's **Goal** (an unrelated Go-augmented language that transpiles to Go); Goalchemy
  (Go-subset→7 languages). None touches Naughty Dog GOAL.
- The **decompiler** is sometimes confused with a transpiler: it converts PS2 GOAL *binaries* back to
  GOAL *source* (the reverse direction, same language). It is not a GOAL→C path, though (INFERRED) its
  IR2 machinery is the closest existing relative of what a C emitter's front half would need — a
  research lead, not a precedent.
- Upstream's objective statement (§3, Route B) — "It shouldn't be emulated, interpreted, or
  **transpiled**" — is positive evidence the absence is *deliberate*, not an oversight.

**Confidence in the negative:** high for public work (four independent query families, GitHub-indexed
sources, and the project's own docs all agree). Private/unpublished experiments cannot be excluded —
that caveat is in §8, and it does not change planning: **Route B starts from zero, with zero external
validation that the approach can carry full GOAL semantics.**

**GOAL→anything-else, for completeness (VERIFIED):** the complete list of targets that have ever
publicly existed is: **MIPS R5900** (Naughty Dog's original compiler, Allegro CL, workstation-hosted),
**x86-64** (OpenGOAL), **AArch64** (upstream experimental + §2 forks). No LLVM, JVM, WASM, C, C++, or
interpreter target for GOAL was found in any search this run.

---

## 5. Q5 — The C++ runtime footprint (`game/kernel` + `game/runtime` surface)

Note on layout: in the current tree the runtime is `game/` (kernel in `game/kernel`, per-game
subfolders e.g. `game/kernel/jak1/…` in later games' layout); there is no separate top-level
`game/runtime` folder in the inventories seen — "runtime" is the project's *name* for all of `game/`.
Flagged in §8.

### 5.1 Size — dated project figures + one current whole-repo scan

**Project's own `wc -l` (VERIFIED as published; DATE WARNING: from the porting-to-x86 notes,
an early-project document — treat as historical lower bounds, not current sizes):**

| Component | Path | Lines (as published) |
|---|---|---|
| C Kernel (GOAL linker, symbol table, type basics, heaps, listener plumbing, boot) | `game/kernel` | **7,432** — "mostly done" |
| OVERLORD (IOP driver: loading + sound) | `game/overlord` | **3,700** — "still has a lot to implement" (at that date) |
| SCE (Sony library implementations) | `game/sce` | **973** |
| System (host system functions: threading, I/O) | `game/system` | **1,294** |
| **Subtotal, those four only** | | **13,399** |

Source: https://opengoal.dev/docs/porting-info/porting_to_x86/ (read this run).
**Not in that subtotal:** `game/sound` (989snd), `game/graphics` (all renderers), `game/common`/
shared code, the EE-memory/debugger support, and per-game kernel files. The true runtime the 3DS
must carry is therefore **materially larger than 13.4k lines**, by an amount I could not measure this run (§8).

**Current whole-repo scale (third-party scan, for orientation only):** 4,404,731 lines across
10,734 files (slopcodemonitor.ai scan of open-goal/jak-project, 2026-10-31) — includes `goal_src`,
decompiler, tools, and third-party code; **not** a runtime figure. Do not quote it as one.

**Structural facts (VERIFIED, README "Technical Project Overview"):** the C Kernel contains the
**linker for GOAL's custom dynamically-linked object format**, low-level allocation, IOP
communication, the symbol table, strings, and the type system basics; it "listens for incoming
messages from the compiler" (the listener), initialises PS2-hardware equivalents, allocates the GOAL
heaps, loads the GOAL kernel, and executes the kernel dispatcher. The runtime allocates **one
contiguous block simulating EE RAM** (`EE_MAIN_MEM_SIZE`; a debugger dump of GOAL memory is exactly
that size — numeric value **not verified**, §8) and runs GOAL on a single EE thread.

### 5.2 Platform dependencies a 3DS port must replace or stub

| Dependency | Evidence | 3DS disposition (INFERRED) |
|---|---|---|
| **Threads** | IOP is modelled as **7 IOP threads, each an OS thread**, only one running at a time (single-core IOP emulation); plus the EE/game thread, IOP runtime thread (`game/system/iop_thread.h`), listener/debugger threads, and (later) overlord file ops on a thread pool (upstream release notes, #2749) | Collapse to the ARM11's cores deliberately: EE thread on the app core, IOP/overlord as a cooperative or second-core service. The *semantics* (cooperative IOP kernel: create/wakeup/start/sleep/delay, messageboxes) must survive even if the OS-thread model does not |
| **Sockets / listener** | goalc↔runtime REPL is a **socket** connection (`(lt)` "Listen to Target", socket-connected messages in the REPL docs); kernel functions can add socket use (modding KB) | **Stub out entirely on device** (scope §1.2 work item 1.2.5 already directs this). Consequence: no live REPL/hot-reload on 3DS — all iteration is rebuild-and-reinstall, which is why the AOT model (§2.2) is load-bearing |
| **File I/O** | OVERLORD is the ISO/DVD streaming layer (ISOFS); SCE libs expose files, memory cards, controllers to GOAL; extractor-style host file access throughout the PC runtime | Replace ISOFS-over-DVD with SD file I/O at the same RPC boundaries; memory card → SD save files. The RPC *shapes* (below) are the contract, not the medium |
| **Host windowing/input/audio APIs** | PC runtime: SDL (migrated from GLFW, upstream #2397), OpenGL 4.3 | Wholly replaced by libctru/citro3d/ndsp — out of this stream's scope except to note none of it is shared with the compiler question |

### 5.3 The PS2-hardware simulation surface (what must be replaced or stubbed)

**IOP + OVERLORD + SIF RPC — VERIFIED (porting-to-x86 notes):**
- The IOP framework implements: threads, messageboxes, **SIF RPC** from the EE, and **DMA from IOP to
  EE** (used for DGO loading — "tested and working" at that doc's date). EE-side wrappers live in
  `game/kernel/kdgo.cpp` (DGO loading) and `game/kernel/ksound.cpp` (sound).
- OVERLORD (Naughty Dog's IOP code, reimplemented in C++ in `game/overlord`) owns **sound and data
  loading**: its RPC surface includes Loader (music/soundbank loading into IOP memory on level
  change), Player/PLAY (VAG streamed-audio play/stop/pause/queue), and STR (streaming data back to
  the EE, incl. animation streaming). At the porting doc's date several of these were unimplemented;
  Citadel's README (§2.2) confirms the *current* state has overlord + 989snd working on iOS — the
  surface is real and load-bearing, not vestigial.
- **3DS disposition (INFERRED):** this is the runtime's largest *semantic* surface after the kernel
  itself. It cannot be deleted (level streaming and all audio flow through it), but it can be
  *flattened*: same RPC semantics, in-process, SD-backed, no emulated IOP thread scheduler fidelity
  beyond what message ordering requires. That flattening is a design decision Phase 0 should make
  explicitly — it is *not* forced by any evidence found.

**989snd + SPU2 — VERIFIED:**
- Sound is a third-party library, **989SND** (`game/sound`), which on PS2 uses the **SPU2** to decode
  ADPCM, apply ADSR, and do reverb/mixing. The porting notes' own lowest-effort plan — "reimplement
  989SND + the SPU as a single library," audio clock driven by the sound device, independent of the
  game thread — is precisely the shape a 3DS port needs on the DSP/ndsp side, and matches Nate's
  standing audio rule from his other ports (audio advances on the audio clock only).
- Citadel confirms the modern state: 989snd + overlord ported, streamed dialogue/music on
  AVAudioEngine (§2.2). So this surface is *solved twice* (PC, iOS) in host-audio terms; the 3DS work
  is retargeting the output stage, not re-deriving the engine.

**DMA / VU / GS — the surface that is mostly *not* there (VERIFIED by architecture, with a caveat):**
- OpenGOAL does **not** emulate the PS2 at the DMA-chain/VU-microprogram level for rendering. The PC
  runtime's renderers are **rewrites** (tfrag/tie/shrub/merc/generic/…) consuming **baked FR3 data**
  (scope §0.3, verified there), and GOAL-side DMA *construction* code produces display-list/bucket
  data that the C++ side consumes at a much higher level than GIF packets. The DMA that *is*
  simulated as a mechanism is the IOP↔EE transfer path (§5.3 above) and DGO loading.
- VU0/VU1: there is **no VU emulator** in the runtime. VU work in the original game surfaces in
  OpenGOAL as (a) GOAL `vf`-register math compiled to AVX/NEON (the §1.5 vector-class problem), and
  (b) renderer-side transforms reimplemented in C++. Precursor's "VU1 microprogram translation is
  ongoing" (§2.3) refers to this same problem from the fork side — GOAL inline VU-era code and
  register conventions — not to a microprogram interpreter a 3DS port would inherit.
- **Caveat (§8):** I could not inspect the current `game/graphics` DMA-bucket consumption code
  directly this run; the exact GOAL→C++ display-list boundary in current master is asserted here from
  the architecture/docs, not from reading that code. It is the first thing a follow-up code pass
  should pin down, because Spike 2's converter design depends on it.

**Kernel CPU-specific surface — VERIFIED (porting-to-x86 notes, "GOAL Kernel" section):**
the GOAL kernel "implements userspace threading and needs to know the details of how to back up the
current CPU state and restore it… the kernel and compiler agree on what registers may not be
preserved across a thread suspend… dynamic throw/catches, unwinding stack frames, and passing
initial arguments to a thread." Every item on that list is per-target work for ARMv6 under **both**
Route A and Route B (§3) — it is the shared, unavoidable kernel-asm set (scope work item 1.2.6).

---

## 6. Answers to the scope's Spike-1 unknowns, updated by this stream

- **U5 (IR-op long tail):** still uncounted (§8), but now *bounded by artefact size*: the ARM64
  generator file (≥2,421 lines) and its tests (≥3,901 lines) are the empirical cost of "the bulk" of
  one target's lowerings. Budget the audit (work item 1.2.1) to produce the real op count before any
  other Spike-1 estimate is trusted.
- **U7 (static-link feasibility):** **strengthened to near-settled.** Citadel's model — pre-linked
  code segments in the binary + a separate writable symbol/type/heap image validated before kernel
  start — is a shipped, working instance of exactly the proposed scheme, on a platform (iOS) that is
  *more* hostile to it than 3DS homebrew. Remaining 3DS-specific work is enumerating GOAL relocation
  types against makerom's static model (unchanged from scope).
- **U8 (build-time practicality):** new data point — Citadel's full first build (compile all GOAL +
  package) runs inside a **40–60 minute** first build on an Apple-Silicon Mac (with ~2 GB of
  downloads and mod-level preparation included; the GOAL-compile share is not broken out, §8).
  That is the only public end-to-end AOT timing for this codebase, and it says the *pipeline* is
  practical while leaving the per-slice compile-time extrapolation for Spike 1 to measure.
- **U1/U2/U4 (offset tax, int64 tax, allocator pressure):** no measurements exist anywhere public;
  §1.5 confirms all three are structural, not hypothetical. They remain Spike 1's reason to exist.

---

## 7. Bottom line for the parent dossier

1. **The compiler cut is real** (front half reusable; `IGen` has accepted a second target upstream),
   but the backend is a **multi-thousand-line** artefact with a test surface of the same order —
   measured lower bounds: ARM64 generator ≥2,421 lines, its emitter tests ≥3,901 lines, allocator v2
   ≥815 lines.
2. **There is exactly one ARM64 lineage, not three:** upstream's experimental, macOS-first backend;
   Ottsel and Citadel are AOT-packaging **patches on top of it**; Precursor is a separate full fork
   with the on-device-compile model the 3DS plan rejects. All of them assume 31 GPRs, 64-bit host
   pointers, NEON, and AAPCS64 — **none of their code transfers to ARMv6**; their *link model*
   (Citadel's) and *lowering knowledge* (upstream PR #4318) do.
3. **Route grades: A = viable/largest/only proven end-state; B = best spike, zero precedent,
   upstream philosophically opposed; C = closed as a route, retained as Route A's reading list.**
   The scope's B-first/A-parallel spike strategy is supported.
4. **GOAL→C does not exist anywhere** (§4, high-confidence negative). Route B is invention, not adoption.
5. **The runtime is not just a kernel:** ≥13.4k historical lines for kernel+overlord+SCE+system alone,
   plus 989snd/SPU, the IOP/SIF-RPC/DGO streaming semantics, and a per-target kernel-asm set
   (context switch, throw/catch, process entry) that **both** surviving routes must pay.

---

## 8. What I could not verify

1. **All exact line counts.** The local `jak-project` clone had no checked-out working tree visible
   and a security notice barred git/checkout/clone operations on it; Ottsel/Citadel/Precursor clones
   were **absent** from the downloads folder despite the task brief expecting them. Every size in
   this file is therefore a documented figure or an indexed `file:line` **lower bound**, never a
   `wc -l`. *To close:* one authorised checkout + `wc -l goalc/emitter/* goalc/compiler/IR.* \
   goalc/regalloc/* game/kernel/** game/overlord/** game/sound/**`.
2. **The exact number of IR ops** (classes in `goalc/compiler/IR.h`). The scope's "dozens" is
   uncontradicted but uncounted here. *To close:* count `class IR_` declarations in `IR.h` and
   `IR_*::
...[truncated 3075 chars]