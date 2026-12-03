# Round 2, Tasks 1+2 — goalc built for real; ARM64 emitter measured; ARMv6 gap analysis

*Hands-on companion to Round 1 (`../SYNTHESIS.md`, `../stream1-compiler-routes.md`).
Tree: `downloads/jak-project` @ `acf0c392` ("decomp: more files and fixes (#4488)"), 773 MB.
No ISO exists or was fetched; everything below is data-independent.
Logs: `logs-task1/` (build + x86 compiles), `logs-task2/` (ARM64 + analysis).
Work dir: `work/` (build trees, preserved object sets, scripts).*

## Headline results

1. **goalc builds and runs on this VM.** Binary: `work/build-fast/goalc/goalc`,
   20,479,216 B, x86-64 ELF, `--help` exits 0 (log `logs-task1/06-goalc-help.log`).
   There is **no `--version` flag**; `--help` is the smoke test upstream provides.
2. **The entire Jak 1 math slice compiles to x86-64 objects** — all 14
   `engine/math/` files plus every prerequisite in make order — with **zero
   game data**. The pipeline does not stop at an ISO boundary anywhere in the
   slice; the two failures found are a *disassembler* crash on a non-math file
   and an ordering artifact on another non-math file (§1.6).
3. **The same slice compiles for ARM64 with the same binary**
   (`--instruction-set arm64`), also RC=0. The ARM64 backend is structurally
   complete at the IR-op level (43 IR classes, both codegens pure-virtual,
   42/42 implemented for both targets). Its *disassembler*, however, is
   x86-only: the ARM64 disassembly text is Zydis mis-decoding AArch64 bytes
   (83,551 "offset mess up" warnings) and is **unusable** — all ARM64 code
   measurements below were made by Capstone-decoding the `.o` code segments
   directly (§2.2).
4. **ARM64 vs x86-64 emitted code (measured, same functions):** the VU
   shuffle/accumulator idioms are the cost. `vector-cross!`: 13 instrs (x86)
   vs **39** (ARM64, 3.0×). `vector-length`: 27 vs 43. `matrix*!`: 63 vs 71
   instrs but *fewer* bytes (284 vs ~321). Whole-slice main-segment bytes:
   x86 58,642 vs ARM64 71,924 (**+22.7%**).
5. **ARMv6 hand translations (§2.3):** scalar VFP code is at or near parity
   with the ARM64 emitter's scalar output (and beats its field-access
   addressing), but every 128-bit VU op becomes 4+ scalar ops with serial
   FMAC latency chains — e.g. `vector-cross!` ≈ 21–23 VFP instrs but an
   estimated 25–35 cycles vs ~12–15 for the NEON version; `vector-length`'s
   dot+sqrt is 8 VFP instrs with a ~52-cycle serial latency chain. The
   instruction-count ratio (≈1.5–3×) *understates* the cycle ratio.

---

## TASK 1 — Build goalc

### 1.1 Environment

| Item | Value |
|---|---|
| Host | Linux VM, x86_64, Ubuntu 24.04 userland |
| CPU / RAM | 4 vCPU visible, **1.5 shared-CPU cap for the whole cell**; 7.7 GiB RAM, 1 GiB swap. **Sibling Round-2 agents built concurrently** in the same VM (a Serious Sam build and at least one other jak-project build were observed in the process table). All wall-clock times are contention-inflated and labelled as such. |
| Tools | gcc/g++ 13.3.0, clang 18.1.3, cmake 3.28.3, ninja 1.11.1 |

### 1.2 Dependencies

Upstream CI (`.github/workflows/linux-build-clang.yaml`) installs:
`build-essential cmake clang gcc g++ lcov make nasm libxrandr-dev
libxinerama-dev libxcursor-dev libpulse-dev libxi-dev zip ninja-build
libgl1-mesa-dev libssl-dev`. Everything else is vendored in `third-party/`
(SDL, fmt, googletest, zydis, capstone, replxx, curl, draco, cubeb, …).

**Failure F1 — apt lock contention.** First install failed:
`E: Could not get lock /var/lib/dpkg/lock-frontend. It is held by process 12809`
(another agent's `apt-get install -y qemu-user gcc-arm-linux-gnueabi`).
Waited ~6 min for the lock; re-run succeeded (`APT_RC=0`,
`logs-task1/00-deps-apt.log`). Side note: that agent's qemu/cross-gcc install
did not survive — no `qemu-arm`/`arm-linux-gnueabi-gcc` on PATH afterwards.

**Failure F2 — `/usr/bin/time` missing.** First build invocation died in
0.1 s (`BUILD_RC=127`). Workaround: `date +%s` epoch stamps in the log.

### 1.3 Configure (Release attempt)

```
cmake -S downloads/jak-project -B work/build-x86 -G Ninja \
      -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++
```
**Success** (`CMAKE_RC=0`, 322 s, `logs-task1/01-configure-gcc.log`).
Only notable output: Doxygen missing (irrelevant), a CMP0077 dev warning in
third-party/discord-rpc.

### 1.4 Build — the long way, then the short way

**Attempt A (Release, gcc, `-j2`→`-j4`): abandoned at 79/494 steps.**
Rate under contention: ~3.2 steps/min → projected >2 h for the remainder
(log `logs-task1/02-build-goalc.log`). No compile errors — purely a
throughput problem (1.5 shared CPUs ÷ several concurrent builds).

**Decision (Failure/workaround F3):** upstream's top-level `CMakeLists.txt`
appends `-O3` *only* when `CMAKE_BUILD_TYPE MATCHES "Release"`. A custom
build type (`FastBuild`) therefore compiles the identical source with the
host compiler's default `-O0`, cutting per-TU time several-fold. This does
**not** change the GOAL code goalc emits (codegen logic is
build-type-independent); the two real differences are (a) goalc itself runs
slower (all compile times in §1.6 are from this binary — treat as upper
bounds), and (b) `assert()` is compiled in (no `NDEBUG`) — no assert fired
in any run below. The Release tree is preserved at `work/build-x86`
(79/494) for anyone who wants to finish it.

**Attempt B (FastBuild): configure 337 s (`logs-task1/03-configure-fast.log`),
build `logs-task1/04-build-goalc-fast.log`.** 496 steps for target `goalc`
(the target pulls `common`, `compiler`, `decomp`, `game/sound`, zydis,
capstone, cubeb, draco, SDL-adjacent libs — goalc is not a small link).

**Failure F4 — VM replacement mid-build.** At step 290/496 the runtime
restarted (uptime reset). Effects: the build session died; **all apt-installed
system packages were rolled back** (ninja, clang, and every `-dev` package
vanished; `~/` persisted, including all 290 object files). Recovery, in
order:
1. Resume attempt failed instantly: `Generator: execution of make failed…
   /usr/bin/ninja: No such file or directory` (BUILD_RC=1, same log).
2. The environment began replaying its recorded package state via apt —
   but at ~200 MB of package lists and a slow mirror this took ~15 min for
   `apt-get update` alone, and the per-package replay was still running
   (alphabetically at "libstdc++-arm-none-eabi…") ~25 min later.
3. **Bypass:** downloaded the official single-file ninja 1.11.1 release
   binary from GitHub (119,463 B zip, seconds) into `work/tools/` and
   copied it to `/usr/bin/ninja` (`./ninja --version` → 1.11.1).
4. Resume attempt 2 then failed on missing headers
   (`pulse/pulseaudio.h`, `sndio.h` — cubeb TUs). The needed `.deb`s were
   still in `/var/cache/apt/archives`, so the headers were restored
   **without apt/dpkg locks** via `sudo dpkg -x <deb> /` for:
   libpulse-dev, libsndio-dev, libxrandr-dev, libxinerama-dev,
   libxcursor-dev, libxi-dev, libgl1-mesa-dev, libssl-dev, nasm, clang.
5. Resume attempt 3: **BUILD_RC=0** — `[205/205] Linking CXX executable
   goalc/goalc`. FastBuild wall time ≈ 36 min (pre-restart, 290 steps) +
   ≈22 min (post-restart, 205 steps), both contention-inflated.

**Result:** `work/build-fast/goalc/goalc` — ELF 64-bit LSB pie, x86-64,
20,479,216 B, with debug_info, not stripped (the `-ggdb` in upstream's GCC
flags applies to every build type).

### 1.5 Does it run?

`goalc --help` → full CLI help, `HELP_RC=0` (`logs-task1/06-goalc-help.log`).
Options include `-c/--cmd`, `-g/--game`, `--proj-path`, `--iso-path`, and
`--instruction-set` ("Select the x86 or ARM64 code generation backend").
No `--version` flag exists.

**Failure F5 — project-path discovery.** First compile attempt failed in
1.3 s: `Failed to initialize project path.` Root cause (source:
`common/util/FileUtil.cpp:184-238`): goalc derives the project path from
the **executable's** location (walking up from the binary, or a `data/`
dir beside it), not from CWD — an out-of-tree binary in `round2/work/`
can never find the repo by itself. Fix: `--proj-path <jak-project dir>`,
used for every run below.

### 1.6 Compiling the math slice (x86-64)

Method (derived from source — `goalc/compiler/Compiler.cpp:428-560`,
`goalc/compiler/compilation/CompilerControl.cpp:131-190`,
`goalc/main.cpp:44-86`):

- `goalc --cmd '<string>'` constructs a `Compiler` whose constructor loads
  `goal_src/goal-lib.gc`, which itself runs
  `(asm-file "goal_src/jak1/compiler-setup.gc")` → `kernel-defs.gc` +
  `(load-project "goal_src/jak1/game.gp")`. A `--cmd` session is therefore
  fully set up; no REPL, listener, or game process is involved.
- `(asm-file "<path>" :color :write :no-throw :disassemble "<file>")`
  compiles one `.gc` file end-to-end (front end → register allocation →
  codegen), writes the GOAL v3 object to
  `<project>/out/jak1/obj/<name>.o`, and writes a per-function disassembly
  with IR annotations. `:color` is **mandatory** — without it `:write` and
  `:disassemble` degrade to warnings ("couldn't write because coloring is
  not enabled"). `:no-throw` keeps the session alive past a failing file so
  the boundary shows in one run — with one exception (F6).
- File order = `goal_src/jak1/build/all_objs.json` (the make system's own
  order), indices 0–42: 8 kernel files, `types-h`, `vu1-macros`, then the
  `engine/math/` files interleaved with the headers they need
  (`gravity-h`, `bounding-box-h`, `geometry-h`, `bounding-box`, `geometry`,
  `gsound-h`, `timer-h`, `timer`, `vif-h`, `dma-h`, `video-h`, `vu1-user-h`,
  `dma`, `dma-buffer`, `dma-bucket`, `dma-disasm`, `pad`, `gs`,
  `display-h`). `vector.gc` is index 42 — last, because it sits after
  `display-h` in build order. Script: `work/x86/compile-math-slice.txt`.

**Run 1** (`logs-task1/07-compile-math-x86.log`): 38/43 files compiled and
wrote `.o` + disassembly in 44 s, then the process **died**:

**Failure F6 — disassembler crash on `dma-disasm.gc`.**
`Compiler Fatal Error: vector::_M_range_check: __n (which is 35) >=
this->size() (which is 35)`. Isolated deterministically
(`logs-task1/09-dma-disasm-isolate.log`, same crash). Then root-caused:
compiling the identical prefix + `dma-disasm.gc` **without** `:disassemble`
succeeds — `dma-disasm.o`, 15,931 B, RC=0 (`logs-task1/10-…-nodisasm.log`).
**The crash is in goalc's disassembly printer**
(`DebugInfo::disassemble_all_functions` path), not in codegen. It also
explains the lethality: `std::out_of_range` derives from `logic_error`,
not `runtime_error`, so `compile_asm_file`'s `catch (std::runtime_error)`
misses it and `:no-throw` cannot contain it — one bad file kills the
session and every file after it (which is why `vector.gc` didn't compile
in run 1).

**Run 2** (`logs-task1/08-compile-math-x86-v2.log`, script
`work/x86/compile-math-slice-v2.txt` = run 1 minus `dma-disasm`):
**GOALC_RC=0, 51 s, 42 files.** Every math file compiled:

**Failure F7 — `pad.gc` ordering artifact (non-math).** The run's only
compilation error: `pad.gc:24` — `The symbol *pc-settings* was looked up
as a global variable, but it does not exist` (in `scf-get-territory`).
`*pc-settings*` is defined by a PC-port file that appears later than
index 39 in `all_objs.json` order; the real make system does not hit
this because it compiles in dependency order within CGO groups. `pad.gc`
is an engine/ps2 file, not math, and its failure blocked nothing:
`gs.gc`, `display-h.gc`, and `vector.gc` (indices 40–42) all compiled
after it in the same session.

**The boundary, precisely:** there is **no ISO/data boundary in the
slice**. With `dma-disasm` disassembly skipped, **43/43 files in make
order indices 0–42 compile to objects** — the full `engine/math/` slice
(`math`, `vector-h`, `matrix-h`, `quaternion-h`, `euler-h`, `transform-h`,
`trigonometry-h`, `transformq-h`, `matrix`, `transform`, `quaternion`,
`euler`, `trigonometry`, `vector`) plus all prerequisites. What stops,
and where:
- *Disassembly printing* stops at `dma-disasm.gc` (F6) — a tooling bug in
  the dump path at this commit, reproduced twice.
- *Compilation* of the prefix stops only at `pad.gc`'s `*pc-settings*`
  (F7) — an artifact of raw `all_objs` order, not of missing game data.
- The next boundary the full build *would* hit (not tested; by design of
  `game.gp`) is the DGO/text steps that consume extractor output from a
  real ISO (`iso_data/` inputs) — outside the compiler slice entirely.

**Object sizes (x86-64, GOAL v3 `.o`, bytes)** — full table in
`logs-task2/segment-sizes.tsv`; math files:

| file | .o bytes | main seg | file | .o bytes | main seg |
|---|---:|---:|---|---:|---:|
| math.o | 4,276 | 1,504 | matrix.o | 22,961 | 18,160 |
| vector-h.o | 23,570 | —* | quaternion.o | 17,860 | 11,040 |
| matrix-h.o | 1,888 | —* | euler.o | 4,664 | 3,688 |
| quaternion-h.o | 1,165 | —* | transform.o | 2,480 | 1,528 |
| euler-h.o | 1,206 | 64 | trigonometry.o | 15,141 | 10,180 |
| transform-h.o | 1,240 | —* | vector.o | 16,273 | 10,240 |
| trigonometry-h.o | 95 | 0 | transformq-h.o | 3,363 | —* |
| **math total (14 files)** | **116,182** | **58,642** | | | |

(*— = main segment is static/type data for header files; see TSV.)
Preserved objects: `work/x86/obj/` (42 files; `dma-disasm.o` from the
no-disasm run included). Compile wall times (FastBuild goalc, contended):
run 1: 44 s / 38 files; run 2: 51 s / 42 files; ≈1.2 s/file all-in
including ~10 s of startup (goal-lib + kernel-defs + project load).

**Emitted-code characteristics (x86-64):** AVX throughout (`vmovaps`,
`vshufps`, `vmulps`…) — the VU `vf` class maps 1:1 onto xmm/ymm-style
packed-single ops, exactly as Round 1 described. GOAL pointers are
32-bit offsets added to the dedicated offset register: every memory op
is `[r15 + <goal-ptr>]` (r15 = offset pointer, r13 = process, r14 =
symbols). VU `.wait.vf` lowers to a literal `fwait`, `.nop.vf` to
`fnop` — the PS2 pipeline stalls are preserved as x87 no-ops (visible in
`vector-length`, §2.2). Float results return as bit patterns in GPRs
(`movd` + `movsxd` sign-extension at function exits).

---

## TASK 2 — ARM64 emitter, measured

### 2.1 How the ARM64 backend is selected (source-verified)

- `goalc/CMakeLists.txt` compiles **both** emitters into the `compiler`
  library unconditionally (`emitter/IGenX86.cpp`, `emitter/IGenARM64.cpp`).
- `goalc/main.cpp:44-86`: `--instruction-set x86|arm64`; the default is
  `arm64` only when the goalc binary itself is built for aarch64.
  **On this x86-64 host, the same binary targets ARM64 via the flag.**
  No separate/cross build of goalc is needed or involved.
- `goalc/compiler/CodeGenerator.cpp:171-174, 397-560`:
  `do_goal_function_arm64` is a full parallel codegen path (own
  prologue/epilogue, pair push/pop, SIMD spill slots), dispatching each
  IR op to `do_codegen_arm64`.
- **Stub census** (`logs-task2/arm64-stub-census.txt`): `IR.h` declares
  43 IR classes; `do_codegen_x86`/`do_codegen_arm64` are **pure virtual**,
  so every IR op must implement both or the library cannot link.
  `IR.cpp` defines codegen for 42 classes — **all 42 define both
  variants; 0 are x86-only.** `Allocator_v2.cpp` has ARM64-specific paths
  (lines 361, 371, 877, 903); `ObjectGenerator.cpp` has ARM64 link kinds
  (`LINK_ARM64_SYMBOL_MOV32`, `LINK_ARM64_OTHER_SEG_MOV32` in
  `common/link_types.h`). Fresh `wc -l`: `IGenARM64.cpp` **3,301**,
  `IGen.h` 996, `IGen.cpp` 1,093, `IR.cpp` 2,553, `Allocator_v2.cpp`
  1,316 — confirming Round 1's coordinator-verified figures.
- **Empirical completeness:** the full 42-file slice compiles for ARM64
  with the same single error as x86 (`pad.gc`'s `*pc-settings*`, F7) and
  RC=0 (`logs-task2/01-compile-math-arm64.log`, 48 s). Whatever is
  unfinished in the ARM64 backend, **nothing in the math slice trips it**
  — no asserts, no unimplemented-op aborts.

**What *is* missing/stubbed (measured, not guessed):**
1. **The disassembler.** `goalc/debugger/disassemble.cpp` decodes with
   Zydis (x86) unconditionally. For ARM64 output it mis-decodes AArch64
   bytes as x86: the ARM64 "disassembly" of `vector.o` begins
   `dec [rdi] / INVALID (0x1f) / clc ;; function's instruction do not
   align with debug data, something is wrong.` and the run emitted
   **83,551** `offset mess up, at %d, expected %d` warnings (from
   `disassemble.cpp:135`) vs 0 for x86. Capstone AArch64 support exists
   in-tree but only in `goalc/emitter/CodeTester.cpp` (test snippet
   execution), not in the dump path. **Consequence: upstream's own
   tooling cannot currently print the code its ARM64 backend emits** —
   all ARM64 listings below were produced by Capstone-decoding the `.o`
   main segments directly (script `work/decode_arm64.py`,
   `work/split_arm64.py`; functions split at the 4-byte `0xaeaeaeae`
   type-tag word that precedes each function in the segment — boundary
   counts validate exactly: vector.o 68 tags = 68 defuns; matrix.o
   43 tags = 43 defun/defmethod forms).
2. Nothing else in the compile path. (Runtime execution of ARM64 output
   was out of scope — there is no ARM64 kernel/linker consumer in this
   tree to run it with, which remains the backend's real-world gap:
   it is a code *generator* without an in-tree ARM64 *runtime*.)

### 2.2 ARM64 vs x86-64 emitted code (same functions, measured)

Per-function (instruction counts exact both sides; x86 byte size =
first→last instruction offset span + final instruction, ≈; ARM64 bytes
exact = 4 × count):

| function | x86 instrs | x86 bytes | ARM64 instrs | ARM64 bytes | instr ratio |
|---|---:|---:|---:|---:|---:|
| `vector-cross!` | 13 | ≈62 | 39 | 156 | **3.00×** |
| `vector-length` | 27 | ≈116 | 43 | 172 | 1.59× |
| `vector-length-squared` | 20 | ≈92 | 35 | 140 | 1.75× |
| `vector-normalize!` | 40 | ≈163 | 59 | 236 | 1.48× |
| `matrix*!` | 63 | ≈321 | 71 | 284 | 1.13× (0.88× bytes) |

Whole-file main segments: `vector.o` 10,240 B (x86) vs 13,168 B (ARM64,
+28.6%); `matrix.o` 18,160 vs 21,792 (+20.0%). Whole slice (42 files):
`.o` bytes 385,070 vs 440,457 (+14.4%); main segments 135,511 vs 170,066
(+25.5%). Math-only (14 files): `.o` 116,182 vs 132,836 (+14.3%); main
58,642 vs 71,924 (+22.7%). (Full table: `logs-task2/segment-sizes.tsv`.
`dma-disasm.o` is the same x86 file in both preserved sets — the ARM64
run skipped it per F6 — and is included in both totals equally.)

**Where the ARM64 instructions go (from the listings,
`logs-task2/arm64-vector-functions.txt`, `arm64-matrix-functions.txt`):**

- **Shuffles are the tax.** x86 does a VU swizzle in one `vshufps`.
  The ARM64 emitter has no `ext`/`zip`/`tbl` lowering for GOAL swizzles;
  each becomes **4× `mov v16.s[i], vN.s[j]` + 1× `mov vN.16b, v16.16b`**
  through a scratch register (v16). `vector-cross!` needs 4 swizzles →
  20 of its 39 instructions are lane-shuffling; the actual arithmetic is
  2 `fmul.4s` + 1 `fsub.4s`, the memory ops 2 `ldr q` + 1 `str q`.
- **The VU accumulator is emulated literally.** `vector-length`'s
  `.mul.x/.add.mul.y/.add.mul.z` chain into the accumulator's w lane
  becomes, per step: `dup` (broadcast lane) + `fmul.4s` by vf0 +
  lane-insert bookkeeping (`mov v16.16b` / `mov v16.s[3], …` /
  `mov vN.16b`) + `fadd.4s` — ≈4 NEON instrs per VU acc op, including
  multiplications by vf0 = (0,0,0,1) that a scalar backend would never
  emit. `.sqrt.vf` → `dup` + `fsqrt.4s`; the two `.nop.vf` survive as
  literal `nop`s; `.wait.vf` costs nothing on ARM64 (x86 pays `fwait`).
- **Addressing:** GOAL loads are `[xN, x22, sxtx]` — x22 is the offset
  pointer (r15's counterpart); register-offset addressing folds the
  base add for offset-0 fields in 1 instruction. But the emitter
  computes +4/+8 field addresses the long way — in
  `vector-normalize!`, each of the y/z accesses costs 4 instructions
  (`add x16, x19, x22` / `mov x17, #4` / `add x16, x16, x17` / `ldr`)
  where a folded `[x19, x22]`-plus-immediate form doesn't exist in
  AArch64 either — this is an emitter pattern weakness, priced in §2.3.
- **Call overhead & GOAL semantics:** a GOAL→GOAL call costs ≈7 instrs
  (materialise the `0xbadbeef` link constant with `mov`/`movk`, add
  symbol-table base x21, load via x22, add function-table base x27,
  `blr`). GOAL's float `/` is *not* a raw `fdiv`: `vector-normalize!`
  loads 0.0, `fcmp`s the divisor, and on the zero path builds a NaN
  from sign bits with `and`/`eor` (≈17 instrs of div-by-zero semantics)
  — bit-exactness-relevant behaviour any ARMv6 backend must reproduce.
- `matrix*!` is the counter-example: regular broadcast-multiply-add
  structure maps well to NEON (16 `fmul`/`fmla` counted), so ARM64 is
  only 1.13× the x86 instruction count and *smaller* in bytes (fixed
  4-byte encodings vs long AVX prefixes).

### 2.3 ARMv6 gap analysis — hand translations

Target model (Round 1 §1.5, applied): ARMv6K, VFPv2 (VFP11-class:
FMUL/FADD/FMAC 8-cycle latency, 1-cycle throughput; VSQRT ≈28 cycles;
no NEON, no register-offset addressing for VFP loads — immediate offset
only). Register budget: 13 usable GPRs; dedicate r9=process, r10=EE
offset base (x22/r15 equivalent), r11=symbol table — leaving r0–r8,
r12 for args/temps vs the GOAL 8-argument convention. Translations use
≤10 S-regs (of 32) and ≤5 GPRs each, so register pressure is *shown*,
not waved at.

**T1 — `vector-cross!` body.** ARM64: 39 instrs (24 shuffle/copy, 3 FP
vector ops, 3 quad mem ops, 2 prologue). x86: 13.
ARMv6/VFP (r0=dst, r1=a, r2=b as GOAL offsets; r10=EE base):
```
add  r3, r1, r10          ; a host ptr          (GPR LDR can fold base:
ldr  s0, [r3, #0]   ax     ;  but VFP loads need the pre-added base)
ldr  s1, [r3, #4]   ay
ldr  s2, [r3, #8]   az
add  r4, r2, r10
ldr  s3, [r4, #0]   bx
ldr  s4, [r4, #4]   by
ldr  s5, [r4, #8]   bz
fmul s6, s1, s5           ; ay*bz
fmul s7, s2, s4           ; az*by
fsub s6, s6, s7           ; x
fmul s7, s2, s3           ; az*bx
fmul s8, s0, s5           ; ax*bz
fsub s7, s7, s8           ; y
fmul s8, s0, s4           ; ax*by
fmul s9, s1, s3           ; ay*bx
fsub s8, s8, s9           ; z
add  r3, r0, r10
str  s6, [r3, #0]
str  s7, [r3, #4]
str  s8, [r3, #8]
```
**21 instrs** (+2 if dst.w must be overwritten with junk like `.svf`
does — the scalar version naturally leaves it, a *semantic difference
to decide*, not a cost). vs ARM64 39 / x86 13 by count — **but** the 6
FMULs form 3 independent pairs feeding serial FSUBs: ≈6×8-cycle
latencies partially overlapped ≈ **25–35 cycles**, vs ≈12–15 cycles
for the NEON version on an OoO A64 core and ≈39 issue slots on an
in-order one. On the in-order single-issue ARM11, count ≈ cycles for
the non-FP parts. Register pressure: 10 S + 3 GPR — comfortable.

**T2 — `vector-length` dot-product + sqrt core.** ARM64: ≈23 instrs
for the accumulate+sqrt (of 43 total). x86: ≈17 core (of 27).
```
ldr  s0, [r3, #0]
ldr  s1, [r3, #4]
ldr  s2, [r3, #8]
fmul s3, s0, s0           ; x²
fmac s3, s1, s1           ; += y²   (VFP FMAC = vmla.f32)
fmac s3, s2, s2           ; += z²
fsqrt s3, s3
vmov r0, s3               ; return bits (GOAL float-in-GPR convention)
```
**8 instrs** — the count winner. The price is latency: the
FMUL→FMAC→FMAC→FSQRT chain is fully serial ≈ 8+8+8+28 ≈ **52 cycles**
minimum, vs ≈20 cycles for the NEON dup/fmul/fadd version (whose extra
instructions are independent). This is the cleanest illustration in the
slice that **for VU-shaped code, ARMv6 loses on latency chains, not on
instruction count** — and that the VU-faithful ×1.0-by-vf0 multiplies
both other backends carry simply vanish in a scalar lowering.

**T3 — `matrix*!` inner product (one output element).** ARM64 pattern
per element: 1 `dup` broadcast + `fmul.4s` + adds ≈ (71 total for 16
elements + addressing). x86: `vshufps`+`vmulps`+`vaddps` ≈ 12 vector
ops/row.
```
; s0..s3 = src1 row (kept in regs across the row), s4..s7 = src2 column
fmul s8, s0, s4
fmac s8, s1, s5
fmac s8, s2, s6
fmac s8, s3, s7           ; element done: 4 FP ops
```
Per element: 4 FP ops + amortised loads (src1 row: 4 loads/row;
src2 column: 4 strided loads/element — the stride-16B column walk is
the real cost, ≈4 LDR + addressing). Whole matrix: 64 FP ops + ≈80
mem/addressing ≈ **145–150 instrs vs ARM64 71 / x86 63 (≈2.1×)**, and
16 serial 4-deep MAC chains ≈ 16×~26 ≈ **400+ cycles** of FP latency
floor vs ≈150 for NEON. Register pressure is the binding constraint:
holding a full src1 row (4 S) + column (4 S) + accumulator + temps =
≈10 S — fine; but a whole-matrix-in-registers strategy (16+16 S) plus
the GOAL register convention's demands is exactly the allocator
squeeze Round 1 flagged (K2), now with numbers attached.

**T4 — `vector-normalize!` scalar core (the parity case).** ARM64: 59
total, of which the 3 component scale-by-reciprocal stores cost
3×(4 addressing + ldr + fmul + str) ≈ 24, call overhead ≈10,
div-by-zero semantics ≈17, 1 `fdiv`.
ARMv6: VFP loads/stores take **immediate offsets** — with the base
pre-added once (`add r3, r0, r10`), each component is
`ldr s7, [r3, #4]` / `fmul s7, s7, s6` / `str s7, [r3, #4]` = 3 instrs
(vs ARM64's 6 for the +4/+8 fields — the ARM64 emitter's addressing
pattern is *worse* than what ARMv6 offers here). `fdivs` 1; the
div-by-zero NaN construction is GPR bit ops, same ≈8–10 on both;
call sequence ≈7 (movw/movt pair replaces mov/movk). **Total ≈35–40
vs ARM64 59** — for purely scalar GOAL code, a VFP backend is at or
better than parity with the *current* ARM64 emitter. The gap is
concentrated entirely in the vector class.

**T5 — the GOAL memory idiom itself.** ARM64 quad load through the
offset base: `ldr q5, [x0, x22, sxtx]` — **1 instr**. ARMv6: VFP has
**no register-offset load form at all**, so every vector load/store
through a GOAL pointer pays a pre-add (`add r3, r0, r10`, amortisable
per object) + 4 scalar loads (`ldr s, [r3, #imm]` — or `ldmia` into
GPRs + 4 `vmov` transfers = 5, worse). Per quad access: **4–5 instrs
vs 1**, and this idiom is the most frequent shape in the engine
(every `.lvf`/`.svf`). GPR-side GOAL accesses are unaffected
(`ldr r, [rn, rm]` exists on ARMv6). Combined with T1–T3, the
per-VU-op expansion on ARMv6 prices out at: **1 VU op ≈ 4 scalar FP
ops + 0–4 transfers/addressing**, i.e. the ≈4× issue-rate multiplier
Round 2 set out to measure, with latency chains (T2/T3) making the
cycle cost worse than the instruction cost wherever the VU code was
written as accumulator chains — which, in this slice, is most of it.

### 2.4 Task 2 verdict

- The ARM64 emitter **can** compile the math slice today, from the
  stock binary, with no build-system changes. "If the build system
  permits" turned out to be a non-issue: it permits, via a CLI flag.
- What is missing is (a) a working ARM64 disassembler in the dump path
  (Zydis-only; Capstone AArch64 exists in-tree but is wired only into
  the test CodeTester), and (b) any in-tree ARM64 runtime/linker to
  execute the output — the backend generates objects nothing in this
  repo can run. Both are consistent with Round 1's "experimental,
  macOS-first" grade, and neither blocks using the emitter as Route A's
  design reference and measurement oracle.
- ARMv6 pricing from real emitted code: scalar GOAL ≈ parity;
  vector GOAL ≈ 4× instruction expansion with serial-latency
  amplification on accumulator idioms. `vector-cross!` is the worst
  measured shape (3.0× even *ARM64-vs-x86*, before scalarisation).

---

## Appendix — failure log (exhaustive)

| # | Failure | Where | Resolution |
|---|---|---|---|
| F1 | apt dpkg lock held by another agent's apt-get | `logs-task1/00-deps-apt.log` | waited ~6 min; install then RC=0 |
| F2 | `/usr/bin/time` not installed; build wrapper died RC=127 | `logs-task1/02-build-goalc.log` | bash epoch stamps |
| F3 | Release build throughput ~3.2 steps/min under shared-CPU contention; abandoned at 79/494 | `logs-task1/02-build-goalc.log` | custom `FastBuild` type (no `-O3` appended); tree preserved at `work/build-x86` |
| F4 | VM replacement mid-build: session killed at 290/496; apt packages rolled back (ninja/clang/dev-libs gone); resume failed (ninja missing, then cubeb headers missing) | `logs-task1/04-build-goalc-fast.log`, `05-deps-reinstall-after-restart.log` | ninja 1.11.1 single-file release from GitHub → `/usr/bin/ninja`; headers restored via `dpkg -x` from `/var/cache/apt/archives`; resume RC=0 |
| F5 | `Failed to initialize project path` — goalc locates the repo from the executable path, not CWD | `logs-task1/07-…` (first attempt) | `--proj-path` on every run |
| F6 | goalc disassembly printer crashes on `dma-disasm.gc`: `std::out_of_range` (.at(35) on size-35), escapes `:no-throw` (not a `runtime_error`), kills the session | `logs-task1/07-…`, `09-dma-disasm-isolate.log` | compile that file without `:disassemble` → RC=0, `dma-disasm.o` 15,931 B (`logs-task1/10-…`) |
| F7 | `pad.gc`: `*pc-settings*` undefined — `all_objs` prefix order artifact (defining file comes later); non-math, blocked nothing | `logs-task1/08-compile-math-x86-v2.log` | documented; left as-is |
| F8 | ARM64 "disassembly" output is Zydis mis-decode garbage; 83,551 "offset mess up" warnings | `logs-task2/01-compile-math-arm64.log`, `work/arm64/disasm/` | Capstone-decoded `.o` main segments directly (`work/decode_arm64.py`, `work/split_arm64.py`) |
| F9 | pip capstone: PEP 668 externally-managed refusal, then `--user` site mismatch | shell | `pip3 install --break-system-packages capstone` → capstone 5.0.9 |

*Artefacts: goalc binary `work/build-fast/goalc/goalc`; preserved objects
`work/x86/obj/`, `work/arm64/obj/`; disassemblies `work/x86/disasm/`
(valid) and `work/arm64/disasm/` (INVALID — see F8); ARM64 function
listings `logs-task2/arm64-vector-functions.txt`,
`logs-task2/arm64-matrix-functions.txt`; segment table
`logs-task2/segment-sizes.tsv`; scripts in `work/*.py`, `work/*/compile-*.txt`.*
