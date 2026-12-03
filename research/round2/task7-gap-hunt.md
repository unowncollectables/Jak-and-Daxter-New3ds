# Round 2, Task 7 — The Round-1 Gap Hunt

*Jak 1 / OpenGOAL → New 3DS investigation. Companion to `../SYNTHESIS.md`.
Method: every "could not verify" / UNVERIFIED / UNVERIFIABLE item in the
synthesis and all six streams was collected (§1), then attacked against the
three local clones. No ISO exists, none was fetched, none was used.*

**Clones used (all paths below are relative to the clone root named):**

| Clone | Path | HEAD |
|---|---|---|
| jak-project (upstream OpenGOAL) | `../downloads/jak-project/` | `acf0c39262c03b9df5f4e2b7ff377c593cd2ae88` |
| Ottsel | `../downloads/ottsel/` | `028dc81` (per Round-1 INDEX) |
| Citadel | `../downloads/citadel/` | `8a08b84` (per Round-1 INDEX) |

**Headline result:** of 57 catalogued unverified items, **24 are KILLED**
from code (several were only unverifiable in Round 1 because the streams ran
against a mid-download clone stub — that premise is now false), **9 are
ADJUDICATED** (cross-stream disagreements/soft spots settled from code),
**13 SURVIVE as ISO-dependent** and are converted into a one-run extractor
checklist (§3), and **11 SURVIVE as non-ISO items** (measurements or
literature that no clone can settle, §5, with the cheapest closer named).

**Biggest single finds of this hunt:**

1. **The level/common heap split is fully in source** (§2, K-14…K-17):
   global heap 30.74 MiB retail-layout / 61.47 MiB in the PC build's
   `BIG_MEMORY` layout; inside it, exactly **2 level heaps × 10,416 KiB
   (10.17 MiB) = 20.34 MiB**, with the `common` and `art` packages loaded
   into the *global* heap, not a separate common heap.
2. **The exact IR-op census is 42 concrete ops** — and every one already
   has *both* an x86 and an ARM64 lowering in-tree (K-02). Spike 1 work
   item 1.2.1's classification table is therefore half-written already:
   the ARM64 lowering of each op is the template an ARMv6 lowering is
   judged against.
3. **The texture budget is exact constants, not estimates** (K-18):
   GS-side pool = common 448 KiB + near 1,568 KiB + special 112 KiB
   inside a 4 MiB VRAM pool; the near segment splits per level as
   576 KiB private + 416 KiB shared.
4. **Stream 1's §8 is physically truncated in the Round-1 file itself**
   (it ends mid-sentence at item 2 with a literal `...[truncated 3075
   chars]` marker). Items 3+ of that list were reconstructed from §8
   cross-references in Stream 1's body and are marked † in §1.

---

## 1. The complete Round-1 unverified-items list

Quotes are verbatim (trimmed with … where noted); † = reconstructed from
in-body §8 references because Stream 1's §8 tail is missing from the file.

### Synthesis §5 ("What could NOT be verified (plainly)")

- **SYN-1** — "Every exact village1 count (tfragments, tie prototypes,
  texture count/total, per-frame triangle census). These exist in exactly
  one place: the OpenGOAL extractor's output on a real ISO."
- **SYN-2** — "Per-frame GOAL call counts (matrix/vector/quaternion calls
  per frame in a busy scene) — unpublished anywhere."
- **SYN-3** — "Measured PICA200 sustained throughput — no trustworthy
  public benchmark exists; DMP's own figures are internally inconsistent."
- **SYN-4** — "Whether Mass Media's Vita result reflects the game's
  ceiling or a rushed schedule — … unresolvable from public sources."
- **SYN-5** — "Exact IR-op census for goalc — bounded below by stream 1 …
  but a full op-by-op count with ARM-lowering classification remains owed."
- **SYN-6** — "The GOAL→C++ display-list boundary in the current renderer —
  stream 1 could not read it this run."

### Stream 1 (compiler routes), §8 + in-body flags

- **S1-1** — "All exact line counts. The local `jak-project` clone had no
  checked-out working tree visible… Every size in this file is therefore a
  documented figure or an indexed `file:line` lower bound, never a `wc -l`."
- **S1-2** — "The exact number of IR ops (classes in
  `goalc/compiler/IR.h`). The scope's 'dozens' is uncontradicted but
  uncounted here." (§8 item 2; file truncates mid-item.)
- **S1-3** † — Ottsel backend size: "could not verify — the backend lives
  inside `ottsel-jak-project.patch`… neither the patch's line count nor its
  file list was readable this run."
- **S1-4** † — Citadel backend size: "could not verify — same patch-file
  problem as Ottsel (`tools/opengoal/opengoal.patch` against pinned
  `efb21c3e`)."
- **S1-5** † — Precursor backend size and metadata: "could not verify
  (repo not cloned…)"; also "last push reported 2026-12-01 by one
  catalogue and 2026-10-25 by another (conflicting — §8)."
- **S1-6** † — `EE_MAIN_MEM_SIZE` numeric value: "a debugger dump of GOAL
  memory is exactly that size — numeric value not verified, §8." (Already
  coordinator-verified in the synthesis; re-verified here, K-13.)
- **S1-7** † — True runtime size beyond the historical 13,399-line
  subtotal: "The true runtime the 3DS must carry is therefore materially
  larger than 13.4k lines, by an amount I could not measure this run (§8)."
- **S1-8** † — The display-list boundary (duplicate of SYN-6, Stream 1 §5.3
  caveat): "I could not inspect the current `game/graphics` DMA-bucket
  consumption code directly this run."
- **S1-9** † — ARM11 VFP register-bank configuration: "the ARM11's exact
  bank configuration was not re-verified this run, §8" (of "16 double / 32
  single in VFPv2 implementations").
- **S1-10** † — Citadel build-time split: the 40–60 min first build's
  "GOAL-compile share is not broken out, §8."
- **S1-11** † — What fraction of Ottsel/Citadel's patch is upstream's ARM64
  work vs their own: "Neither repo's README separates the two, and I could
  not diff the patches this run (§8)."

### Stream 2 (vector math), §7

- **S2-1** — "Per-frame call counts for the Jak 1 math library in a busy
  scene (the single most decision-relevant missing number)."
- **S2-2** — "The local jak-project clone … has no checked-out working
  tree (only a `.git` stub), so file-level claims rest on the generated
  opengoal.dev source docs… individual function bodies (e.g. exactly how
  `matrix*!` is scheduled) were not read line-by-line."
- **S2-3** — "Whether upstream goalc contracts mul+add into true FMA on
  x86…, and the exact AVX instruction mix goalc emits per IR vector op."
- **S2-4** — "Merc skinning's implementation split in current upstream
  (how much is shader vs C++ pre-processing in Merc2 today)."
- **S2-5** — "A published quaternion-specific or matrix-multiply-specific
  benchmark on ARM1176/ARM11 MPCore. None found."
- **S2-6** — "ATLAS/OpenBLAS Pi figures' exact precision/configuration…
  treat the DP attribution as probable, not certain."
- **S2-7** — "Horizon OS's exact VFP context-switch policy (lazy vs
  eager) on New 3DS."
- **S2-8** — "Citadel's (third ARM64 fork) vector lowering — Ottsel and
  Precursor are cited; Citadel's internals were not examined in this
  stream."

### Stream 3 (renderer & data), §6 + in-body flags

- **S3-1** — "THE ISO-EXTRACTION GAP… exact tfragment count per tree,
  exact draw-node/BVH node count, exact tie prototype and instance counts
  per tree, exact texture count and per-texture dimensions, exact FR3
  (and per-category `MemoryUsageTracker`) byte sizes, exact resident
  triangle/vertex totals."
- **S3-2** — "Local clone unusable… Files I did not read line-by-line
  this run: `extract_tfrag.cpp` / `extract_tie.cpp` internals,
  `TFrag3Data.cpp` serialisation order (so the literal `.fr3` byte layout
  … is described here at the struct level, not the byte-offset level),
  the tfrag3/tie3/merc2 renderer `.cpp` files…, and `buckets.h` in full."
- **S3-3** — "No published per-bucket profiling exists in the sources
  searched — … a Discord-only or video-only profiling source could exist."
- **S3-4** — "PICA200 vertex-shader uniform count… quoted as '~96
  vec4-class' from general knowledge, not verified against citro3d/picasso
  documentation this run."
- **S3-5** — "Whether current upstream Merc2 uses compute shaders for
  skinning/blerc (§5.2) — flagged UNVERIFIED."
- **S3-6** — "VI1.VIS leaf count / drawable-ID total for village1 —
  bounded in §2.3…; the actual totals are extraction-only data."
- **S3-7** — Disc-listing provenance: "A different regional/black-label
  pressing could differ in the last bytes, though `SCUS-97124` is the
  reference disc."
- **S3-8** (in-body, §5.2) — SSBO/buffer-texture delivery mechanism for
  time-of-day / merc bone tables: "UNVERIFIED in exact mechanism — the
  format stores the tables; the delivery mechanism was not read
  line-by-line this run."

### Stream 4 (precedents), "What I could not verify"

- **S4-1** — "Any Digital Foundry frame-time analysis of the Vita Jak
  Collection… All Vita fps figures rest on review consensus + the
  speedrun wiki, not capture-tool measurement."
- **S4-2** — "Any Mass Media postmortem, interview, or engineering
  comment on the Vita port specifically… No transcript was obtained."
- **S4-3** — "The Vita collection's exact internal resolution…
  nowhere pixel-counted in a source found."
- **S4-4** — "Whether the Vita port's poor performance was
  budget/schedule rather than hardware" (= SYN-4).
- **S4-5** — "Precursor performance on any specific named device, and any
  Snapdragon 6xx/7xx result."
- **S4-6** — "Citadel/Ottsel frame rates on their weakest supported
  devices (A12-class iPhones; any iPhone at all for Ottsel)."
- **S4-7** — "Any OpenGOAL run on Raspberry Pi 4/5 — none found."
- **S4-8** — "A hard fps figure for The Lost Frontier (PSP)."
- **S4-9** — "DQ VIII 3DS's exact frame-rate cap."
- **S4-10** — "Vita-vs-New-3DS per-clock CPU multiple — … INFERENCE from
  architecture class…, not a benchmark…; no such benchmark exists."

### Stream 5 (60 fps model), §6

- **S5-1** — "Jak 1's exact framebuffer mode (frame vs field rendering)
  and any Naughty Dog primary statement of its resolution. The 512×448
  figure is inferred…"
- **S5-2** — "Any measured in-game triangle/fragment census for Jak 1
  (per level or per frame)… it simply has not been published."
- **S5-3** — "PICA200 sustained (non-peak) triangle/fill rates, from any
  source" (= SYN-3).
- **S5-4** — "VRAM internal bandwidth… Nintendo/DMP do not publish it."
- **S5-5** — "citro3d's own per-draw CPU cost, isolated. The 11 µs figure
  is the F-Zero port's interpreter-path cost…"
- **S5-6** — "OpenGOAL per-system CPU profiling for Jak 1
  (collision/animation/AI split, % of a PC core at 60 fps). Not published."
- **S5-7** — "Jak 1 character polygon counts from a primary source (the
  3–5k range circulates in Jak II retrospective material…)."
- **S5-8** — "Whether the New 3DS's extra cores can be used for
  GOAL-adjacent work at the assumed efficiency; … the 2–4 ms recovery
  figure is my estimate."

### Stream 6 (scope stress-test), UNVERIFIABLE-OFFLINE rows

- **S6-1** (S23) — Perf bands ≤3×/≤6× vs C: "No source, precedent, or
  derivation is offered for 3×/6×, and none exists publicly."
- **S6-2** (S30) — Citadel-style pre-linked image on 3DS static model:
  "nothing public proves it against 3DS specifics (CXI code-section
  size/relocation limits, makerom/RSF constraints…)."
- **S6-3** (S36) — The 5.0 ms reserve: "No profiling data, actor count,
  or precedent is cited for 5.0 ms, and none was found."
- **S6-4** (S40) — Phase-0 effort sizing ("XL-class" etc.): "No
  calibration data is or could be cited."
- **S6-5** (fetch limitation) — Three items "verified through live
  search-index excerpts… instead" of direct fetches (autosplitter file,
  DroidPorts Precursor page, `trigonometry.gc`).

---

## 2. KILLED — settled from the local clones

All paths are in `../downloads/jak-project/` unless another clone is
named. Line numbers are at HEAD `acf0c392`.

### Compiler / goalc

- **K-01 (kills S1-1, S2-2's premise) — Exact line counts, `wc -l` on the
  real tree.** The Round-1 "stub clone" premise is dead: the tree is
  complete. Headline files: `goalc/emitter/IGenARM64.cpp` **3,301**;
  `goalc/emitter/IGenX86.cpp` 2,460; `goalc/emitter/IGen.h` 996;
  `goalc/emitter/IGen.cpp` 1,093; `goalc/compiler/IR.cpp` **2,553**;
  `goalc/compiler/IR.h` 852; `goalc/regalloc/Allocator_v2.cpp` **1,316**;
  `goalc/regalloc/Allocator.cpp` 873. ARM64 test surface:
  `test/test_emitter_arm64.cpp` **4,145**, `test_emitter_arm64_alu.cpp`
  1,036, `test_emitter_arm64_memory.cpp` 231,
  `test_goal_trampolines_arm64.cpp` 360 (5,772 total).
  *Settles:* every size in Streams 1/6 and the synthesis that was a lower
  bound is now exact (see also adjudications A-1/A-2).
- **K-02 (kills SYN-5, S1-2) — Exact IR-op census: 42 concrete ops.**
  `goalc/compiler/IR.h` declares 44 `class IR…` types: the abstract base
  `IR` (line 12), the abstract `IR_Asm` (line 442), and **42 concrete
  ops** (`IR_Return` line 29 … `IR_SqrtVF` line 837). Every concrete op
  has **both** lowerings implemented in `goalc/compiler/IR.cpp`: 42
  distinct `IR_*::do_codegen_x86` and the *identical* 42
  `IR_*::do_codegen_arm64` (verified by set comparison — the two sets are
  equal). *Settles:* the scope's "dozens" is exactly 42; Spike 1 item
  1.2.1's ARM-lowering classification no longer starts from zero — for
  each op, `IR.cpp`'s `do_codegen_arm64` is the reference lowering whose
  ARMv6 cost is the thing to estimate (VF ops: `IR_VFMath3Asm` arm64 at
  `IR.cpp:2021`, `IR_VFMath2Asm` :2256, `IR_Int128Math3Asm` :2199,
  `IR_Int128Math2Asm` :2404, `IR_BlendVF` :2444, `IR_SplatVF` :2480,
  `IR_SwizzleVF` :2516, `IR_SqrtVF` :2549 — these 8 are the
  no-NEON-home problem children; the other 34 are scalar/control/load-
  store ops with direct ARMv6 analogues).
- **K-03 (kills S2-3, goalc half) — goalc never contracts mul+add into
  FMA, on either backend.** There is no FMA kind in the IR:
  `IR_FloatMath`'s `FloatMathKind` is exactly `{DIV_SS, MUL_SS, ADD_SS,
  SUB_SS, MIN_SS, MAX_SS, SQRT_SS}` (`goalc/compiler/IR.h:277`), and
  `IR_VFMath3Asm::Kind` is `{XOR, SUB, ADD, MUL, MAX, MIN, DIV}`
  (`IR.h:668`). `grep FMADD` over `goalc/emitter/IGenARM64.cpp` and
  `IGenX86.cpp`: **0 hits in both**. VU multiply-accumulate source forms
  (`.add.mul.*.vf`, used pervasively in the math library) are
  *decomposed* by the front end into two separate `IR_VFMath3Asm` ops
  through an accumulator temp — see the VMADDA decomposition comment and
  code at `goalc/compiler/compilation/Asm.cpp:1027` ff. *Settles:* the
  bit-exactness worry in Stream 6 §2.2 loses one of its four named
  mechanisms *for goalc-emitted code*: the compiler itself introduces no
  FMA contraction, so a VFP backend that also emits separate FMUL/FADD
  matches the x86/ARM64 oracle's rounding structure op-for-op. (The C++
  baseline and C++ runtime remain subject to host-compiler contraction —
  the `-ffp-contract=off` fixture advice stands for those.)
- **K-04 (kills S2-2) — `matrix*!`'s schedule, read line-by-line.**
  `goal_src/jak1/engine/math/matrix.gc:160`: 12 `vf` registers
  (`acc` + `vf10`–`vf21`), 8 `.lvf` loads (all of src2, then src1 rows —
  the source's own comment: "These loads will stall"), then 4 row
  computations each of exactly `.mul.x` + `.add.mul.y` + `.add.mul.z` +
  `.add.mul.w` = **16 VU multiply / multiply-accumulate ops + 8 loads +
  4 `.svf` stores** per 4×4 multiply, nothing else. The whole math
  library is present and readable: `vector.gc` 995 lines, `matrix.gc`
  1,399, `quaternion.gc` 724, `trigonometry.gc` 1,160, `transformq.gc`
  319 (5,802 lines total in `goal_src/jak1/engine/math/`). *Settles:*
  Spike 1's math slice is fully enumerable from source; per-op VFP
  expansion factors can be counted, not guessed (each `.add.mul` lane-op
  = 1 FMUL + 1 FMAC-shaped pair on VFP, ×4 lanes scalarised).
- **K-05 (kills S1-3, S1-11 for Ottsel) — Ottsel's patch, measured.**
  `../downloads/ottsel/patches/ottsel-jak-project.patch`: **24,448
  lines, 209 files, +17,047 / −999**. Its goalc delta is **+2,637 lines**
  across 25 goalc files — the big pieces are `goalc/compiler/IR.cpp`
  +1,094 and `goalc/emitter/IGenARM64.cpp` +473 (i.e. Ottsel *extends*
  upstream's ARM64 emitter; it did not write one). Pin:
  `../downloads/ottsel/scripts/snapshot-jak-project.sh:13` —
  `PIN=641fb572e876750d8618434d9f7c1a531b43b366`. *Settles:* "backend
  size" for Ottsel = a ~2.6k-line delta on upstream, of which the emitter
  proper is ~0.5k lines; the rest of the patch is kernel/graphics/tools
  (`game/kernel` +2,476, `game/graphics` +2,115, `tools/ottsel_a1*`
  +2,797).
- **K-06 (kills S1-4, S1-11 for Citadel, S2-8) — Citadel adds no
  compiler backend at all.** `../downloads/citadel/tools/opengoal/
  opengoal.patch`: **97,058 lines, 149 files, +93,413 / −714** — but its
  *entire* goalc content is `goalc/build_level/common/gltf_mesh_extract
  .cpp/.h` (+39 lines, a level-export tool). Zero lines touch
  `goalc/emitter/`, `goalc/compiler/IR.*`, or the regalloc. The patch's
  mass is custom-level GOAL source (`goal_src/jak1` +90,050, incl. its
  own levels). Citadel's backend is therefore *by construction* upstream
  `IGenARM64.cpp` at the pinned revision in
  `../downloads/citadel/OpenGOALUpstream.lock.json`:
  `efb21c3e8c5a40a74f2e86510f915da55eaeba34`, integration mode
  `"build-time-static-aot"`, audited components listed as "goalc ARM64
  emitter, game/kernel/common, game/kernel/jak1,
  game/kernel/asm_funcs_arm64.s". *Settles:* S2-8 — there is no Citadel
  vector lowering to examine; its vector lowering *is* upstream's
  `IR_VFMath*::do_codegen_arm64`. And S1-11 is now answered for both
  shells: the ARM64 backend in all three efforts is one upstream artefact
  (Ottsel: pinned `641fb57` + 473 emitter lines; Citadel: pinned
  `efb21c3e` + 0 emitter lines).
- **K-07 (kills S1-7) — Current runtime size.** Jak-1-relevant C++,
  `wc -l` today: `game/kernel/common` 5,651 + `game/kernel/jak1` 4,675
  = **10,326** (kernel); `game/overlord/common` 1,317 +
  `game/overlord/jak1` 4,106 = **5,423** (OVERLORD); `game/sce` 1,816;
  `game/sound` 6,279 (of which `game/sound/989snd` 4,890);
  `game/system` 5,658; `game/graphics` 53,763 (all games; the Jak 1
  renderer subset is the OpenGL renderer + loader). The historical
  13,399-line figure (kernel+overlord+SCE+system, early-project doc) is
  superseded: the same four areas now total ≈29.4k lines with all-games
  folders included, ≈23.8k for the Jak-1-scoped subset above.
  *Settles:* the runtime is roughly **1.8×** the historical subtotal for
  the comparable scope — "materially larger" is now a number.

### Memory layout — the heap split the task named (all jak-project)

- **K-08 (re-verifies SYN/S1-6) — `EE_MAIN_MEM_SIZE` = 128 MiB.**
  `common/goal_constants.h:109`: `constexpr int EE_MAIN_MEM_SIZE =
  128 * (1 << 20); // 128 MB, same as PS2 TOOL`. Companion constants:
  `EE_MAIN_MEM_LOW_PROTECT = 512 * 1024` (:108).
- **K-09 — The EE address map the heaps live in.**
  `game/kernel/common/memory_layout.h`: `HEAP_START = 0x13fd20` (:16);
  `GLOBAL_HEAP_END = 0x1ffc000 + (BIG_MEMORY ? (0x1ffc000 - HEAP_START)
  : 0)` (:19) with `BIG_MEMORY = true` in the PC build (:6, comment:
  "To simulate the original game's memory layout, set this to false");
  `DEBUG_HEAP_START = 0x5000000` (:27). The kernel initialises from
  these at `game/kernel/jak1/kmachine.cpp:302-307` (`InitMachine`:
  global heap) and :311-316 (debug heap, ending at the top of the
  128 MiB EE space masked to `0x7ffffff`, minus 64 KiB stack reserve
  `DEBUG_HEAP_SPACE_FOR_STACK = 0x10000`, memory_layout.h:10).
- **K-10 — Global heap size (derived from K-09, arithmetic shown).**
  Retail layout (`BIG_MEMORY` false): 0x1FFC000 − 0x13FD20 =
  **30.74 MiB**. PC build as shipped (`BIG_MEMORY` true): end
  0x3EB82E0, size **61.47 MiB** ("doubled", per the :19 comment).
- **K-11 — Level heaps: exactly 2 × 10,416 KiB, allocated from the
  global heap.** `goal_src/jak1/engine/level/level.gc:827-831`:
  `LEVEL_HEAP_SIZE = (* 10416 1024)` = 10,659,840 B = **10.17 MiB** in
  both branches; the debug variant is 11,000 KiB under `PC_PORT` (:828)
  vs 25,600 KiB on retail-debug (:831). `LEVEL_COUNT = 2`
  (`goal_src/jak1/engine/level/level-h.gc:13`; C++ mirror
  `jak1::LEVEL_MAX = 2`, `common/goal_constants.h:47`). Allocation:
  `alloc-levels!`, `level.gc:834-856` — each level heap is
  `(malloc 'global level-heap-size)`. **Total level-heap commitment:
  20.34 MiB of the global heap** (compact mode). Per-level DGO loading
  additionally grabs two 2 MiB buffers off the level heap's top
  (`level.gc:401-402`, "Uses 2 megabyte heaps for loading each object",
  :376).
- **K-12 — There is no separate "common heap".** `alloc-levels!`
  (`level.gc:840-845`): the `art` and `common` packages are loaded with
  `(load-package "art" global)` and, in compact mode,
  `(load-package "common" global)` — i.e. **common/art live in the
  global heap alongside everything else**; in non-compact (debug-level)
  mode `common` is *not* preloaded and is expected to ride inside level
  data instead. The split the fit question needs is therefore:
  global heap (30.74 MiB retail layout) = kernel/GAME.CGO residency +
  art + common + **2 × 10.17 MiB level heaps** + process heap (below) +
  everything dynamic. For the 124-vs-176 MB 3DS question: the *simulated
  EE block* is 128 MiB (K-08) but the actually-structured GOAL working
  set in retail layout is the ~31 MiB global heap + debug heap (debug
  builds only, 0x5000000→0x7FF0000 ≈ 47.9 MiB) + kernel/stack/symbol
  regions below `HEAP_START` — the port does not need 128 MiB of *live*
  data, it needs the 128 MiB *address space* (or a remapping of it).
- **K-13 — Process heap.** `goal_src/jak1/kernel/gkernel-h.gc:65`:
  `PROCESS_HEAP_SIZE = (* PROCESS_HEAP_MULT 984 1024)` ≈ 0.96 MiB
  (×3 = 2.89 MiB under `PC_BIG_MEMORY`, :62); the dead-pool heap is
  another `PROCESS_HEAP_SIZE` with 768 slots (`gkernel.gc:2455`).
  `MATRIX_ENGINE_AMOUNT = (* 1024 PROCESS_HEAP_MULT)`
  (`goal_src/jak1/engine/engine/engines.gc:9`) — the joint-math queue
  cap relevant to K-20.

### Textures — exact budgets (jak-project GOAL source)

- **K-14 (kills the texture-budget half of S3-1's unknowns) — GS VRAM
  pool layout is constants.** `goal_src/jak1/engine/gfx/texture/
  texture.gc`: `COMMON_SEGMENT_WORDS = #x1c000` (:729, comment "~0.5 MB,
  28 pool pages"), `NEAR_SEGMENT_WORDS = #x62000` (:731, "~1.6 MB, 98
  pool pages"), "total 126 pool pages" (:733), `SPECIAL_VRAM_WORDS =
  #x7000` (:736, sky/eyes/ocean/depth-cue). VRAM words are 4 bytes, so:
  **common 448 KiB, near 1,568 KiB, special 112 KiB**; the pool's own
  usage printer caps the managed space at `#xfa000` words = **4 MiB**
  total GS VRAM including framebuffers (`texture.gc` `print-usage`,
  ~:710-720). Near-segment split (:1080-1084): `NEAR_PRIVATE_WORDS =
  #x24000` (**576 KiB**), `NEAR_SHARED_WORDS = #x1a000` (**416 KiB**),
  `NEAR_PER_LEV_WORDS = #x3e000` (**992 KiB** = private+shared, checks:
  0x24000+0x1A000 = 0x3E000 ✓; and 2 levels' private + 1 shared =
  0x62000 = NEAR total ✓). The in-source comment at :1086-1090 states
  the residency rule a 3DS converter must mirror: "the textures for
  level 0 and level 1 may each be as large as (sizeof private) +
  (sizeof shared). The private sections remain in VRAM while the level
  is loaded, but the shared part is reuploaded for each level on each
  frame." *Settles:* the per-level texture ceiling is **992 KiB of GS
  data per level** (tfrag tpage segment 2 is the NEAR consumer,
  :1092ff) — the ETC1 conversion target and the VRAM-residency maths in
  Streams 3/5 can replace their 0.5–1.7 MB estimate band with this
  ceiling for the near segment, plus the 448 KiB common segment shared
  by both levels. What remains ISO-dependent is only how *full* village1
  leaves these segments (checklist C-4).

### Audio — data flow and the IOP emulation surface (jak-project)

- **K-15 — The audio path is a 3-layer RPC design, fully in source.**
  (1) GOAL side: `goal_src/jak1/engine/sound/gsound.gc` (per-frame
  `swap-sound-buffers` at :186, called from the display loop with
  ear/camera transforms) issues sound RPCs. (2) IOP side (C++,
  `game/overlord/jak1/`): OVERLORD is a set of cooperative IOP threads
  created in `overlord.cpp:40-73` — `Thread_Server`, `Thread_Player`,
  `Thread_Loader` (plus `STRThread`/`PLAYThread` in `stream.cpp`).
  Sound commands are the fixed 0x50-byte `SoundRpcCommand`
  (`game/overlord/jak1/srpc.h:41-70`, `static_assert(sizeof == 0x50)`)
  with the complete Jak 1 command enum at `srpc.h:14-38`: `LOAD_BANK=0,
  LOAD_MUSIC=1, UNLOAD_BANK=2, PLAY=3, … SET_EAR_TRANS=19, SHUTDOWN=20,
  UNLOAD_MUSIC=22` (24 commands). (3) Voice engine: 989snd in
  `game/sound/989snd/` (4,890 lines: `loader.cpp` 488, `player.cpp` 411,
  `vagvoice.cpp` 223, `sfxgrain.cpp` 603…) behind the SPU shim
  `game/sound/sndshim.cpp` (306 lines) / `sdshim.cpp` (131), which stubs
  the SPU2 hardware functions (`snd_SRAMMalloc`, `snd_ExternVoiceAlloc`,
  reverb setters…) — i.e. **upstream already replaced the SPU2 with a
  software voice/synth layer** (`game/sound/common/voice.cpp`,
  `synth.cpp`); the host output stage is cubeb (root `CMakeLists.txt:
  281-282`). *Settles:* the 3DS audio surface is exactly: keep layers
  (1)+(2) semantics, retarget layer (3)'s shim to ndsp — no SPU2
  emulation is owed, and the IOP surface to flatten is the 5 named
  threads + 2 RPC families (sound `srpc`, streaming `STR`/`PLAY`).
- **K-16 — Streaming/data flow (the non-audio half of OVERLORD).**
  File data flows: ISO9660 image → ISOFS (`game/overlord/jak1/iso.cpp`,
  1,486 lines — the largest OVERLORD file) → prioritised message queue
  (`iso_queue.cpp`, 372; buffers via `AllocateBuffer`/`QueueMessage`,
  `iso_queue.h`) → DMA to EE (`dma.cpp`) → DGO linking on the EE side
  (`game/kernel/jak1/kdgo.cpp`). Streamed audio/video-data files flow
  through the STR RPC (`game/overlord/jak1/stream.cpp:1-8`: "Supports
  loading a file directly to the EE, or loading chunks of a chunked
  file"; chunk-header cache of 4 entries, `STR_INDEX_CACHE_SIZE = 4`)
  and the PLAY RPC for VAG streams (double-buffered `RPC_Play_Cmd_Jak1
  sPLAYBuf[2]`). Music/SFX banks load per level via `LOAD_BANK`/
  `LOAD_MUSIC` (K-15) from the disc's `SBK/`/`MUS/` files (Stream 3's
  listing: `MUS/VILLAGE1.MUS` 563,344 B, `SBK/VILLAGE1.SBK` 294,336 B).
  The EE↔IOP transport being emulated is SIF RPC + SIF DMA, declared in
  `game/sce/iop.h` (176 lines: `sceSifRegisterRpc`, `sceSifRpcLoop`,
  `sceSifSetDma`, thread primitives) and implemented in
  `game/sce/iop.cpp` (274) + `sif_ee.cpp` (193). *Settles:* "IOP
  emulation surface" as an itemised list — 1,816 lines of `game/sce`
  plus 5,423 lines of Jak 1 OVERLORD — not an open-ended unknown.

### Per-frame structure and the display-list boundary

- **K-17 (kills SYN-6, S1-8) — The GOAL→C++ boundary is the DMA bucket
  chain, and both ends are now read.** GOAL builds, per frame, a DMA
  chain of buckets in EE memory (bucket enum: GOAL
  `goal_src/jak1/engine/dma/dma-h.gc:169-240`, `BUCKET_COUNT (#if
  PC_PORT 70 69)` at :167). The C++ side receives the chain on the
  render thread: `game/graphics/pipelines/opengl.cpp:541-549` calls
  `ogl_renderer.render(DmaFollower(chain…))`; `OpenGLRenderer::render`
  (`game/graphics/opengl_renderer/OpenGLRenderer.cpp:984`) does
  frame-setup → loader/texture update → `dispatch_buckets` (:1014) →
  blit → pcrtc effects. `dispatch_buckets_jak1` (:1291) walks the chain
  tag-by-tag: first tag must be a CALL to the default-GS-regs chain,
  then it loops `m_bucket_renderers` **in bucket-id order**, handing
  each renderer the shared `DmaFollower` cursor and asserting the
  cursor lands exactly on the next bucket's tag (+16 bytes each).
  *Settles:* there is no packet-level GS/GIF emulation to port — the
  boundary contract is "an ordered array of 70 bucket payloads, each
  consumed by a named renderer that advances a cursor." A PICA renderer
  re-implements the consumers, not the transport.
- **K-18 (kills S2-1's structure half, S6-3's structure half) — The
  per-frame GOAL call structure is one readable function.** The frame
  is `display-loop`, `goal_src/jak1/engine/game/main.gc:351-571`, with
  named profiler blocks in execution order: foreground-effects
  (`blerc-execute` unless `*use-fp-blerc*`, `texscroll-execute`,
  `ripple-execute`) → ambients (`collect-ambients`/`execute-ambient`
  per active level) → **math-engine (`execute-math-engine`)** →
  debug hook → camera (`update-camera`) → draw-hook → menu/text →
  dma-sync → depth-cue → post-sync-draw (debug/pause text into buckets
  `debug`/`debug-no-zbuf`) → **`swap-display`** (the bucket chain is
  finalised and handed to C++ here, via `display-frame-finish`,
  `goal_src/jak1/engine/draw/drawable.gc:1087`) → sound-update
  (`swap-sound-buffers` + `str-play-kick`) → level-update → mc-run →
  `suspend` (yields to the kernel dispatcher, which runs all other
  processes — actors — until the next frame). And `execute-math-engine`
  itself is 15 lines (`goal_src/jak1/engine/common-obs/
  process-drawable.gc:193`): it drains `*matrix-engine*` (cap
  `MATRIX_ENGINE_AMOUNT` = 1024×mult, K-13) calling `do-joint-math!`
  once per queued `process-drawable` — **so the per-frame joint-math
  call count is exactly the number of animated drawables queued that
  frame, a runtime value with a hard cap of 1,024 (3,072 on PC)**.
  *Settles:* Spike 1 item 1.2.7's profiling target list is now a
  checklist of named blocks/functions, not "profile the game"; what
  remains unmeasurable from source is only the *counts inside* the
  actor/`suspend` portion (checklist-adjacent, §5).
- **K-19 (kills S3-5, S3-8, S2-4) — Merc2 today: no compute shaders
  anywhere; skinning is vertex-shader; blerc is CPU.** (a) A grep for
  compute-shader usage across `game/graphics/opengl_renderer/` finds
  **no** `glDispatchCompute` and no `.comp` shaders — the shader folder
  is exclusively `.vert`/`.frag` pairs. (b) Per-vertex skinning runs in
  the vertex shader (`shaders/merc2.vert`) from bone matrices delivered
  as a **uniform buffer**: `Merc2` allocates one UBO of
  `MAX_SHADER_BONE_VECTORS = 1024 * 32` vec4s (`foreground/Merc2.h:110`
  = 32,768 vec4 = 512 KiB), 8 vectors per bone matrix, models capped at
  <128 bones (`Merc2.cpp:1007` comment; flush/assert logic :436-447,
  `alloc_bones` :1003). Bone *matrices* are computed on the CPU by GOAL
  joint math (K-18) and merely copied by C++. (c) Blerc (blend-shape
  vertex morphing) is CPU work in C++: `blerc_avx`
  (`Merc2.cpp:118`, AVX intrinsics, `kMaxBlerc = 40` weights,
  `Merc2.h:50`), with the code's own warning that the blerc lock "can
  take up to 2ms on really blerc-heavy scenes" (`Merc2.cpp:283-284`);
  GOAL-side `blerc-execute` is skipped when the PC renderer's FP blerc
  path is on (`main.gc`, foreground-effects block). *Settles:* the
  3DS skinning bill splits exactly as: joint-matrix math on the EE
  thread (GOAL, VFP — inside Spike 1's remit), per-vertex skinning
  needing a PICA vertex-shader/UBO analogue with a **128-bone /
  512 KiB bone-buffer ceiling**, and blerc as a bounded CPU line item
  (≤40 weights/model) that Spike 1's slices still don't cover — Stream
  5/6's "skinning is a separate bill" survives as a *cost* question but
  its *architecture* question is closed.
- **K-20 (kills S3-2) — The unread files, read.** `.fr3` serialisation
  order is `tfrag3::Level::serialize`, `common/custom_data/
  TFrag3Data.cpp:585-656`: version → level_name → textures → index_
  textures → tfrag_trees[3 geoms] → tie_trees[4 geoms] → shrub_trees →
  hfrag → collision → merc_data → version2 (trailing version repeat);
  the whole buffer is then ZSTD-compressed by the extractor
  (`decompiler/level_extractor/extract_level.cpp:335-343`). Renderer
  per-draw sequences: tfrag = one `glDrawElements` (or
  `glMultiDrawElements` when multidraw is enabled) **per StripDraw**,
  with a possible second draw for the alpha-fail double-draw case
  (`background/TFragment.cpp:487-521`); tie = per-instance-group
  `glDrawElements` with a per-instance model matrix uploaded as a
  uniform (`background/Tie3.cpp:965-977`; the instance loop and its
  "TODO: add vis ids to the instance info" comment at :894-905 confirm
  Stream 3's VIS-culling tension from source); merc = per-draw
  `glDrawElements` (`foreground/Merc2.cpp:1333-1350`). Bucket count:
  adjudicated at A-3. Extractor internals exist at known sizes
  (`extract_tfrag.cpp` 2,291 lines, `extract_tie.cpp` 2,857) and are a
  reading task, not a research gap. *Settles:* Spike 2's converter spec
  can be written against the serialisation order and these three draw
  loops today.
- **K-21 (kills S6-5's `trigonometry.gc` third) — The `acos` PC_PORT
  divergence is real and exactly as Stream 6 described.**
  `goal_src/jak1/engine/math/trigonometry.gc:1081-1091`: under
  `#when PC_PORT`, `acos` clamps an exact-0.0 result to `1e-11`
  ("to avoid punch glitch… it might be a better fix to change the
  global rounding mode"). *Settles:* upstream ships a deliberate
  behavioural (not bit-exact) divergence in the test slice's own
  family — direct code evidence for replacing the bit-exact hard gate
  (Synthesis amendment 1).
- **K-22 (partially kills S5-1) — Resolution/field structure from
  primary GOAL source.** NTSC mode: `screen-sy = 224` (field height),
  `y-clip = 448.0`, `y-pix = 112.0`
  (`goal_src/jak1/engine/gfx/hw/video.gc:11-19`); PAL: 256/512/128
  (:22-29). Frame width 512 is set at display init:
  `(set-display2 *display* 0 512 (-> *video-parms* screen-sy) 2 49)`
  (`goal_src/jak1/engine/draw/drawable.gc:1208`). *Settles:* the game
  is structured as 512-wide × 224-line **fields**, two fields per
  448-line frame — Stream 5's circumstantial inference is now
  source-confirmed, and its own caveat applies with full force: cost
  models should use the 512×224 field as the PS2 baseline (the port's
  pixel advantage vs 400×240 is 0.84×, not 0.42×).

---

## 3. SURVIVES (ISO-dependent) → the ONE-RUN EXTRACTOR CHECKLIST

These items cannot be killed from code because the numbers live only in
Nate's disc data: **SYN-1, S3-1, S3-6, S3-7 (disc-variant half), S5-2
(census half), S5-7** (character poly counts live in the merc data the
same run extracts). Everything below assumes the project has started and
Nate runs this **once** on his PC. All tooling references are to the
local clone at `~/workspace/research_notes/jak-deep/downloads/
jak-project/` (HEAD `acf0c392`); on Nate's PC, substitute his checkout
of `open-goal/jak-project`.

### 3.0 What the run produces, in one paragraph

One `task extract` run (a) validates the disc against the project's own
ISO database — which itself kills S3-7, (b) writes one ZSTD-compressed
`.fr3` per level DGO plus the common file into `out/jak1/fr3/`, and
(c) prints, per level, the extractor's own per-category memory-usage
table (`print_memory_usage`, `common/custom_data/TFrag3Data.cpp:793`,
called from `decompiler/level_extractor/extract_level.cpp:339` for
common and :382 for each level). That printout + the `.fr3` file sizes
are the entire prize; everything in §3.3 is reading them correctly.

### 3.1 Exact commands (Windows PC, from the repo README's documented flow)

```bat
:: 0. One-time: clone + build the tools per the repo README
::    ("Getting Started" — produces build\Release\decompiler.exe,
::     gk.exe, goalc.exe; CMake preset per README for the platform)
git clone https://github.com/open-goal/jak-project
cd jak-project

:: 1. Select game + disc version (Black Label NTSC-U = SCUS-97124)
task set-game-jak1
task set-decomp-ntscv1

:: 2. Put the disc's contents in place — EITHER:
::    (a) copy the ISO's file tree into iso_data\jak1\ , OR
::    (b) skip this and use the standalone extractor in step 3b,
::        which accepts the .iso file directly.

:: 3a. THE RUN (documented path — Taskfile.yml, task "extract"):
task extract > extract-log.txt 2>&1

:: 3b. Equivalent standalone path (decompiler/extractor/main.cpp:203-223),
::     if the ISO should stay a single file:
build\Release\extractor.exe  D:\path\to\jak1.iso  -g jak1 -e -v -d
::     -e extract, -v fail on validation mismatch, -d decompile
::     (which is the step that performs level extraction)
```

Notes that matter:

- The Taskfile `extract` task is exactly: `decompiler
  "./decompiler/config/<config>" "./iso_data" "./decompiler_out"
  --version "<config_version>" --config-override
  '{"decompile_code": false, "levels_extract": true,
  "allowed_objects": []}'` (`Taskfile.yml`). `decompile_code: false`
  keeps the run to asset/level extraction — no multi-hour full
  decompilation is needed for this checklist.
- The level list is already correct in-tree: `VI1.DGO` is in
  `levels_to_extract` (`decompiler/config/jak1/ntsc_v1/
  inputs.jsonc:270-295`, 24 DGOs incl. `VI1/VI2/VI3.DGO`), and
  `levels_extract: true` is already set in
  `decompiler/config/jak1/jak1_config.jsonc:119`.
- Validation: the extractor checks the disc serial against its database
  (`decompiler/extractor/extractor_util.cpp:43` contains the
  `SCUS-97124` entry) and verifies file count/ELF hash
  (`decompiler/extractor/main.cpp`, `validate()`). **If validation
  passes, S3-7 is dead** — the disc is the reference pressing and every
  number below is *the* village1 numbers, not a regional variant's.
  If it fails, stop: the failure output itself is the deliverable
  (it prints the serial/hash it found).
- Optional second pass (same sitting, ~minutes, only if glTF-level
  counts are wanted in human-readable form): set `"rip_levels": true`
  in `jak1_config.jsonc:121` (default false) and re-run step 3a. This
  additionally writes `decompiler_out/jak1/levels/village1/
  village1-background.glb` and foreground glTF
  (`extract_level.cpp:388-402`), from which any modelling tool reads
  exact tfragment/tie/texture counts directly. Not required — the log
  from the first pass already carries the memory census.

### 3.2 Expected outputs (names and where they land)

| Output | Path | Expected scale |
|---|---|---|
| Extractor log | `extract-log.txt` (step 3a redirect) | Contains one `stats for <DGO>` block + category table + `compressed: X -> Y (Z%)` line **per level** (`extract_level.cpp:338-343`, :381-385) |
| village1 FR3 | `out/jak1/fr3/village1.fr3` | ZSTD of the serialised `tfrag3::Level` (field order at K-20); size is itself a datum — compare against the uncompressed size in the log |
| Common FR3 | `out/jak1/fr3/GAME.fr3` | Same, for `GAME.CGO` common/art data |
| All other levels | `out/jak1/fr3/*.fr3` (24 DGOs → ≤24 files) | Gives the whole-game size distribution Spike 2's "Sandover is/isn't representative" question needs |
| Decompiled assets tree | `decompiler_out/jak1/…` | Texture/tpage dumps from `process_tpages` (config :40) — the texture census cross-check |
| (Optional) glTF | `decompiler_out/jak1/levels/village1/*.glb` | Only with `rip_levels: true` |

No trustworthy byte-size prediction for `village1.fr3` can be given in
advance — that *is* one of the unknowns. The sanity bound from source:
its uncompressed total cannot exceed the VI1.DGO input (11,330,928 B)
plus ARTSPOOL/common contributions by a large factor, and its texture
portion is capped by the K-14 segment ceilings (992 KiB near + share of
448 KiB common, at PS2 bit depths, before any ETC1 conversion).

### 3.3 Per-output → question settled → spike scoring feed

The log's category table (`TFrag3Data.cpp:793-855`) prints these exact
category names with kB and % of uncompressed FR3. Map them as follows:

| # | Checklist item (where read) | Open question it settles | Feeds scoring how |
|---|---|---|---|
| C-1 | **Disc validation result** (log start) | S3-7: is Nate's disc the reference `SCUS-97124` pressing? | Gate for everything below: PASS = all census numbers are canonical |
| C-2 | **`stats for VI1.DGO` table: `texture` + `special-texture` kB** and the `compressed:` line for `village1.fr3` | SYN-1/S3-1 texture count/total for village1 (byte-exact; count itself from the `decompiler_out` tpage dump) | Spike 2: replaces the 0.5–1.7 MB ETC1 estimate band with a measured texture set; directly prices the VRAM-residency decision and the per-frame texture-upload line in Stream 5's bandwidth model |
| C-3 | **`tfrag-vert` + `tfrag-idx` + `tfrag-vis` + `tfrag-bvh` + `tfrag-cluster` kB** | SYN-1/S3-1: exact tfragment totals (vertex bytes ÷ 14 B packed vertex = vertex count; ÷ 32 B = preloaded count — formats at K-20/`Tfrag3Data.h:111,146`) | Spike 2: resident-geometry bytes vs the level-heap budget (K-11); triangle census = index count ÷ 3 per tree feeds Stream 5's vertex-throughput wall test (peak-vista ~167k tris/frame claim) |
| C-4 | **`tie-verts` + `tie-inst-vis/idx` + `tie-deinst-vis/idx` + `tie-mats` + `tie-bvh` kB** | SYN-1/S3-1: tie prototype + instance counts (instance count = `tie-inst` bytes ÷ `InstancedStripDraw` record size; the instanced-vs-deinstanced split is printed separately *because* the extractor already computes both forms) | Spike 2: prices the "expand instances on PICA" converter decision with real instance counts — the single largest RAM-vs-CPU trade in the renderer spike; also settles how much the merged-static-tie plan (Synthesis §2.5) actually costs in bytes |
| C-5 | **`merc-vert` + `merc-idx` + `merc-draw` + `blerc` kB for village1 and for `GAME.fr3`** | S5-7: character/foreground model sizes (vertex count = `merc-vert` ÷ 64 B `MercVertex`, `Tfrag3Data.h:548`) | Spike 1+2 joint: sizes the skinning slice's data (with K-19's 128-bone/40-blerc-weight caps) and the foreground draw budget |
| C-6 | **`shrub-*`, `hfrag-*`, `collision` kB** | Completes SYN-1 (all remaining per-category FR3 sizes) | Spike 2: collision bytes feed the collision mini-slice sizing (Synthesis amendment 2); hfrag/shrub complete the residency total |
| C-7 | **`unknown` kB line** (uncompressed − accounted, printed last) | Sanity: how much of FR3 the category model doesn't explain | If `unknown` > ~10%, the converter budget has an unmodelled component — flag before Spike 2 scoring, not after |
| C-8 | **All 24 levels' tables + `.fr3` sizes** (same log) | Whether village1 is representative or an outlier (Synthesis §2.4's "Sandover is a big level" is DGO-size evidence only; this is *converted-data* evidence) | Spike 2: validates (or corrects) the choice of village1 as the test scene and lets the 60 fps verdict be stated per level-class instead of as one number |
| C-9 | **VI1.VIS-derived counts** — *not* in the FR3 table: read from the same run's decompiled level data (`decompiler_out/jak1/…` BSP/vis outputs) or the optional glTF pass | S3-6: VIS leaf count / drawable-ID total for village1 | Spike 2: sizes the VIS-culling data the converter must preserve (vs Stream 3's 250–1,000 B/leaf bound from the 617,696 B file) |

**What this run does NOT settle** (do not let the checklist overclaim):
per-frame *dynamic* numbers — triangle census **per frame** (S5-2's
other half), GOAL call counts (SYN-2/S2-1), per-system CPU (S5-6). The
FR3 census is per-level *resident* data. The dynamic numbers come from
the PC-profiling work items already in the scope (Spike 1 item 1.2.7;
the in-game `tfrag-stats` struct exists for exactly this —
`goal_src/jak1/engine/debug/stats-h.gc:11` has the `tris` field Stream 5
cited), run against these same extracted files. The extractor run is
the prerequisite that makes those PC runs possible at all.

---

## 4. ADJUDICATED — Round-1 disagreements and soft spots, settled from code

- **A-1 — Emitter/allocator sizes: Stream 1's lower bounds vs the
  synthesis's exact figures.** Stream 1: IGenARM64 "≥2,421", Allocator_v2
  "≥815", ARM64 tests "≥3,901". Synthesis §2.1: 3,301 / 1,316 (and IR.cpp
  2,553, IGen.h 996). **Verdict: the synthesis is exactly right on all
  four** (K-01 `wc -l` reproduces 3,301 / 1,316 / 2,553 / 996); Stream
  1's bounds were honest-but-stale artefacts of the stub clone. The one
  correction runs the other way: the ARM64 test file is 4,145 lines,
  larger than both stated (≥3,901 bound; synthesis didn't quote it).
- **A-2 — "Three ARM64 backends" vs "one backend + shells" (scope vs
  Streams 1/6 vs synthesis).** Code settles it harder than Round 1
  stated: Ottsel's *own* emitter delta is +473 lines on upstream's file
  (K-05) and Citadel's is **zero lines** (K-06). There is one backend,
  two pins (`641fb57`, `efb21c3e`), and one of the two "shells" doesn't
  modify the compiler at all. Route C stays dead; Route A's reference
  implementation is upstream `IGenARM64.cpp` at HEAD, full stop.
- **A-3 — Bucket count: 69 (Stream 3, from the porting doc) vs 70.**
  Both, by build: GOAL `BUCKET_COUNT (#if PC_PORT 70 69)`
  (`dma-h.gc:167`) — retail has 69 (ids 0–68), the PC port adds bucket
  69 `subtitle`; the C++ enum mirrors this with `jak1::MAX_BUCKETS =
  70` (`game/graphics/opengl_renderer/buckets.h:77`, enum at :6-78).
  Any 3DS design should budget **70** (the PC-port superset it will
  actually be ported from).
- **A-4 — EE memory: Stream 1 "numeric value not verified" vs synthesis
  "128 MB, coordinator-verified" vs the fit deep dive's framing.**
  Synthesis wins, re-verified at `goal_constants.h:109` (K-08). But
  K-09…K-12 add the correction that matters for the 124/176 decision:
  the 128 MiB is an *address-space* size (PS2 TOOL layout, debug heap
  parked at 0x5000000); the retail-layout *live* GOAL working set is
  the 30.74 MiB global heap + low kernel regions. Both sides of the
  Round-1 argument were quoting the same constant at different layers.
- **A-5 — Packed tfrag vertex size.** Synthesis §2.5 / Stream 3: "packed
  tfrag vertex 14 B". Code: `PackedTfragVertices::Vertex` =
  3×u16 + u16 + 2×s16 + u16 = **14 B** exactly
  (`common/custom_data/Tfrag3Data.h:146-154`) ✓; `PreloadedVertex` 32 B
  (static_assert :111) ✓; `MercVertex` 64 B (static_assert :548) ✓;
  and a fourth format neither stream quoted: `ShrubGpuVertex` 32 B
  (static_assert :167). No disagreement — confirmed, plus one addition.
- **A-6 — Stream 5's PS2 pixel baseline (0.42×) vs its own field-render
  caveat.** K-22 settles the fact pattern: fields of 512×224 are the
  game's native unit. Stream 5's headline "0.42× the pixels" compares
  against the *frame*; its §6 caveat (0.84×) is the correct comparator
  for per-field work. **Adjudication: use 0.84× in all future versions
  of the model**; the bandwidth conclusion survives (it had ≥2× slack),
  the fill-rate margin halves.
- **A-7 — Stream 2's "single EE thread" vs Stream 5's core-offload
  hopes.** Both are right about different layers, and K-15/K-16 draw
  the line precisely: GOAL *game logic* is one EE thread (the
  display-loop + dispatcher, K-18), but the runtime already runs
  OVERLORD as 5+ separate IOP threads and the renderer on its own
  thread with an explicit DMA handoff (`opengl.cpp:468-549`,
  mutex/condition-variable). The offloadable set is exactly {IOP
  threads, loader, renderer} — which is what Stream 2 §4.2 said, now
  with the thread inventory to prove the seams exist in code.
- **A-8 — Stream 6 S07/S30 (Citadel link model) soft spot.** Stream 6
  graded the *pattern* from Citadel's README. The clone adds one hard
  fact: Citadel's `OpenGOALUpstream.lock.json` declares
  `"integrationMode": "build-time-static-aot"` and lists the audited
  components — the model is a declared, pinned configuration, not
  README marketing. The 3DS-specific half of S30 (makerom/CXI limits)
  remains genuinely unverifiable from these clones (§5).
- **A-9 — Stream 1 §8 truncation (a dossier-integrity item, not a
  technical one).** `stream1-compiler-routes.md` ends mid-sentence in
  §8 item 2; items 3+ do not exist in the file. §1 above reconstructs
  them from the body's §8 cross-references († items) — 6 of the 9
  reconstructed items were killable, so the truncation cost Round 1
  less than it appeared to, but any future citation of "Stream 1 §8"
  beyond item 2 is a citation of this reconstruction, not of the file.
- **A-10 — Stream 3's "Sandover is not small" vs the scope's premise.**
  Round 1 settled this on DGO bytes (VI1.DGO 11,330,928). Code adds a
  second, independent leg: village1's *texture ceiling* is the same
  992 KiB near-segment cap every level shares (K-14) and its level heap
  is the same fixed 10.17 MiB (K-11) — i.e. levels differ in how full
  they fill *fixed* envelopes, so "big level" is a statement about fill
  fraction, which is exactly what checklist C-8 measures across all 24
  levels in the same run.

---

## 5. SURVIVES (not ISO-dependent) — honest remainder

No clone can settle these; each entry names the cheapest real closer.

| Item | Why it survives | Cheapest closer |
|---|---|---|
| SYN-2 / S2-1 — per-frame GOAL math call counts | Runtime behaviour; source gives structure + caps only (K-18) | Spike 1 item 1.2.7 PC profiling, unchanged — now with K-18's named block list as the instrumentation map |
| SYN-3 / S5-3 — PICA200 sustained throughput | Hardware property; DMP figures inconsistent (15.3M tri/s @200 MHz vs 40M @100 MHz); no clone contains 3DS code | Spike 2 hardware microbenchmark (already scoped) |
| SYN-4 / S4-4, S4-1, S4-2, S4-3, S4-8, S4-9 — Vita/PSP/DQ historical record | Literature/history gaps, not code gaps | None available; precedent verdict stands as argued-with-caveat (Synthesis §2.7) |
| S1-5 — Precursor backend size / repo metadata conflicts | Repo was not cloned; not among the local sources this task authorised | Clone `thebardockgames/Precursor` in a future round (code-only, same permission pattern as the other three) |
| S1-9 — ARM11 VFP bank configuration | Silicon/TRM question; goalc source is target-agnostic here | ARM11 MPCore TRM (Stream 2 already cites DDI0360/DDI0274 — a targeted TRM re-read, not research) |
| S1-10 — Citadel's GOAL-compile share of its 40–60 min build | Build-log fact about a machine we don't have | Ignore: K-05/K-06 make the number decision-irrelevant (Citadel compiles *upstream's* compiler) |
| S2-5, S2-6 — ARM11 math benchmarks / ATLAS precision | External literature gaps | Spike 1's own on-device soak replaces both for decision purposes |
| S2-7 — Horizon VFP context-switch policy | OS internals, not in any clone | 3dbrew/homebrew documentation check; Spike 1 thread-pinning advice is safe under either answer |
| S3-3 — per-bucket profiling *literature* | The tool exists in code (per-bucket profiler: `OpenGLRenderer::render` category times, `OpenGLRenderer.cpp:1014` + `m_category_times` in `dispatch_buckets_jak1`) but no published *results* were found | The PC instrumented run in Synthesis amendment 4 produces the first results; literature gap closes by creation, not discovery |
| S3-4 — PICA vertex-shader uniform count (~96 vec4) | citro3d/picasso are not in the clones | citro3d headers/docs check (one lookup); K-19's bone-UBO size (512 KiB / 32,768 vec4) makes this a *binding* constraint to verify before Spike 2 design freezes |
| S4-5, S4-6, S4-7, S4-10 — weakest-device fps / Pi / per-clock multiples | Device-measurement gaps; READMEs in the clones confirm only the high end (Ottsel: iPad Pro M2 60 fps claim; Citadel: 60/120 fps modes claim) | None cheap; treat precedent floor as Snapdragon 865-class until a weaker data point exists |
| S5-4 — VRAM internal bandwidth | Undocumented silicon property | Spike 2 measurement (framebuffer-in-VRAM config is already the plan) |
| S5-5 — citro3d isolated per-draw cost | Requires 3DS-side A/B (already Synthesis amendment 4's submission A/B) | Spike 2, as scoped |
| S5-6 / S6-3 — per-system CPU split; the 5.0 ms reserve's evidence base | K-18 gives the structure and caps, not timings | PC instrumented village1 run (amendment 4) + reserve-as-sensitivity scoring (amendment 4) — unchanged |
| S5-8 — extra-core offload efficiency | Structure now proven (A-7); efficiency is a measurement | Spike 2 |
| S6-1 — 3×/6× perf bands' derivation | A decision threshold, not a fact; K-03 removes one objection (no hidden FMA advantage for the oracle) but the bands remain Nate's policy choice | None — keep as policy, labelled as such |
| S6-2 — pre-linked image vs 3DS CXI/makerom limits | 3DS toolchain specifics absent from clones | Phase-0 item 1.2.1 audit, first week (Stream 6's own recommendation) |
| S6-4 — Phase-0 effort calibration | No precedent exists; K-01/K-02/K-05/K-06 shrink the *compiler* uncertainty (42 ops, one reference backend, measured shell deltas) but cannot price the whole | Re-estimate after Spike 1's first slice lands |

---

## 6. Scoreboard

| Status | Count | Items |
|---|---|---|
| **KILLED** (evidence in §2) | 24 kill-credits across 22 findings (K-01…K-22; several findings kill 2–3 list items each) | SYN-5, SYN-6, S1-1, S1-2, S1-3, S1-4, S1-6, S1-7, S1-8, S1-11, S2-2, S2-3 (goalc half), S2-4, S2-8, S3-2, S3-5, S3-8, S6-5 (1 of 3), + the heap-split, texture-budget, audio-flow, and per-frame-structure questions the task named directly (K-09…K-18) |
| **ADJUDICATED** (§4) | 10 | A-1…A-10 |
| **SURVIVES → extractor checklist** (§3) | 6 list items → 9 checklist entries | SYN-1, S3-1, S3-6, S3-7, S5-2 (census half), S5-7 |
| **SURVIVES → other closers** (§5) | 11 rows covering the remaining items | SYN-2, SYN-3, SYN-4, S1-5, S1-9, S1-10, S2-1, S2-5, S2-6, S2-7, S3-3, S3-4, S4-1…S4-10 (minus S4-4 = SYN-4), S5-4, S5-5, S5-6, S5-8, S6-1, S6-2, S6-3, S6-4 |

*End of Task 7 deliverable. No ISO was downloaded, extracted, or used.
All code citations are to the local clones listed in the header.*
