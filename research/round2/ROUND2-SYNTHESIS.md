# Jak 1 / OpenGOAL → New 3DS — Round 2 Synthesis (hands-on)

**Round 1 was a reading pass. Round 2 touched the code: goalc was built and run, the math slice was compiled for two architectures and hand-translated to a third, a VFP benchmark harness was written and executed under ARMv6 emulation, the runtime was built and booted until it hit the ISO wall, a citro3d Spike 2 skeleton was compiled to a real .3dsx, and 24 of Round 1's 57 unverified items were killed against the source.**

Per-task reports: [task1-2-compiler.md](task1-2-compiler.md) · [task3-vfp-bench.md](task3-vfp-bench.md) · [task4-5-renderer-runtime.md](task4-5-renderer-runtime.md) · [task6-citro3d.md](task6-citro3d.md) · [task7-gap-hunt.md](task7-gap-hunt.md)

---

## Verdict first: did touching the code move the probabilities?

**Yes — modestly upward, and more importantly the risk moved.** Round 1's three unknowns (does a backend route exist? does batching survive? what does the math cost?) are now two measured quantities and one narrowed question.

| Gate | Round 1 | Round 2 | Move |
|---|---|---|---|
| Locked 60 mono, Sandover-class scenes | ~40% | **~45%** | ▲ small |
| Locked 60, whole game | ~15% | **~20%** | ▲ small, low confidence |
| Locked 30 mono | ~80% | **~85%** | ▲ |

### The working

**Upward pressure:**
- **The compiler route is no longer hypothetical.** goalc built on this VM and compiled the *entire* math slice (14 files, 43 with prerequisites) to x86-64 objects with **no ISO and no data boundary in the slice**. The same binary compiled the same slice for ARM64 (`--instruction-set arm64`, RC=0). The IR census is exact: **42 concrete ops, all 42 already lowered for both x86 and ARM64** — an ARMv6 backend starts from a structurally complete template, not a research question. (task1-2, task7 K-findings)
- **ARMv6 hand-translations came in at or better than parity with the current ARM64 emitter on scalar idioms** — the ARM64 code is not tight (slice main segments +22.7% vs x86; `vector-cross!` 13 x86 instrs → 39 ARM64). VFP folds addressing modes the ARM64 emitter pays instructions for. The gap that remains is **latency chains on VU-accumulator idioms** (`vector-length`: 8 VFP instrs but a ~52-cycle serial FMAC/FSQRT chain), not instruction count. (task1-2)
- **RAM reframed favourably.** The heap split is now source-exact: global heap **30.74 MiB** in the retail layout (61.47 MiB is the PC `BIG_MEMORY` config), containing **2 level heaps × 10,416 KiB = 20.34 MiB**, and *no separate common heap* — art/common load into global. The "128 MB" figure is EE address space, not live working set. The 124 MB New 3DS profile question is much less tight than Round 1 modelled. Texture budgets are small constants: per-level near ceiling **992 KiB** in a 4 MiB GS pool. (task7)
- **The draw-call claim survived code inspection** — batching granularity is exactly (tree, texture, DrawMode) per StripDraw, nothing re-splits below VisGroup boundaries, and static tie is deinstanced at load *by upstream's own design* (the 3DS "bake tie" plan is upstream's architecture, not a compromise). One correction: the converter must count **visible runs**, not API calls (new rule B7 in the spec). (task4-5)
- **Runtime code size is a non-issue:** `gk` built (1,099 steps) and stripped is **6,238,160 B**. The port's problem was never going to be code size; now that's measured, not assumed. (task4-5)
- **Spike 2 now physically exists as a starting point:** the citro3d skeleton compiles clean (zero warnings), renders 2,000 pre-batched textured strips from one static VBO with house-style FPS/AVG/MAX logging, config tiers 200/600/2000 draws, prebuilt .3dsx in `spike2-skeleton/`. The toolchain friction was near-zero (devkitARM was already installed and verified end-to-end). (task6)

**Downward / cautionary pressure (why the moves are small):**
- **The math soak straddles the budget.** The benchmark harness (19 op families, GOAL semantics mirrored from source, correctness bit-identical between x86 host and qemu-arm ARMv6 runs) prices the scope's soak mix at **≈2.6 ms** under a pipe-throughput model vs **≈4.7 ms** at compiled-C instruction counts — against a 4 ms allowance. Which side of the line real generated code lands on *is* Spike 1's question; Round 2 narrowed it, did not settle it. (task3)
- **Round 1's pixel comparator was wrong in the pessimistic direction for us:** GOAL source confirms the PS2 original renders 512×224 *fields* (`video.gc:11`), so 400×240 is **0.84× a PS2 field**, not 0.42× of a full frame. The framebuffer lever is roughly half as strong as Round 1's stream 5 claimed. (Bandwidth was already shown non-binding, so this dents the fill argument, not the verdict — but the "5× smaller framebuffer" talking point is dead; it's ~1.2×.) (task7 adjudication)
- **Time-of-day baking is forced, and slightly harder than proposed.** Upstream delivers itimes via SSE2 interpolation into an 8192-entry 1D texture consumed by **vertex-shader texelFetch — which PICA cannot do at all**. Baking is mandatory; the spec upgrades it to two-slice lerp in the vertex program (+4 B/vertex). Dynamic mood events (palette fades, lightning) remain a fidelity debt with a TEV/fog-multiplier mitigation. (task4-5)
- **A bit-exactness hazard was found in practice:** NaN sign differs between x86 (`-nan`) and ARM (`nan`) for normalize(0-vector). Round 1 already replaced the bit-exact hard gate with a three-tier gate; Round 2 adds a concrete NaN policy item to settle before the first device run. Offsetting: **goalc never emits FMA** (verified — no FMA IR kind, zero FMADD in either emitter), removing one of the four bit-exactness divergence mechanisms Round 1 worried about. (task3, task7)

**Net:** the probability mass didn't swing because the central question — *generated-code quality on accumulator-heavy GOAL math, and vertex submission at peak vistas* — is exactly the question only Spike 1/Spike 2 hardware runs answer. What Round 2 changed is the shape of the risk: the compiler backend went from "invent one" to "port a structurally complete one whose current output is loose enough to leave headroom," and two of the three Phase 0 spikes now have working artefacts (benchmark harness + device protocol; renderer skeleton + converter spec) instead of descriptions.

---

## What Round 2 produced (artefacts, not just findings)

- `work/build-fast/goalc/goalc` — a running goalc (20,479,216 B), built on this VM (gcc 13.3 + Ninja; a custom FastBuild type was used after the Release build proved too slow under the VM's shared-CPU cap — disclosed in task1-2; emitted GOAL code identical).
- Preserved x86-64 and ARM64 objects for the full math slice in `work/{x86,arm64}/obj/` (math-only main segments: 58,642 B x86 vs 71,924 B ARM64).
- `bench/` — the Spike 1 benchmark harness: GOAL-semantics scalar math library, independent double-precision oracle, host runner, ARM11 device entry (libctru, numbered-build log to SD), VFP instruction counter, and the §6 on-device protocol with the ≤3× / 3–6× / >6× scoring written out.
- `spike2-skeleton/` — the Spike 2 citro3d skeleton source + prebuilt .3dsx (216,024 B), config-driven draw tiers, SD logging, and its hardware test protocol.
- The **converter specification** (task4-5 §4.5): named inputs/outputs, 10 normative batching rules, 6 texture policies, 3 validation gates — including gate V3, which turns Round 1's 200–600 draw estimate into a *computed* bound the moment one extractor run exists.
- The **one-run extractor checklist** (task7 §3): exact commands, expected outputs (`out/jak1/fr3/village1.fr3`, `GAME.fr3`, the `print_memory_usage` table), and a C-1…C-9 mapping from each output to the question it settles.

## The ISO wall, located exactly

`gk` boots with zero game data through filesystem init (if `out/jak1/iso` exists), IOP init, and EE kernel start — then dies on its first DGO load: **`[FAKEISO] failed to find KERNEL.CGO`**. The first ISO-derived file the whole pipeline demands is KERNEL.CGO, then GAME.CGO. Everything in Tasks 1–4 was done on the near side of that wall. (With the directory missing entirely, boot aborts earlier in `fake_iso.cpp` — a filesystem exception, 0.48 s in.)

## Failures worth knowing about (all documented in the task reports)

- goalc's disassembly printer **crashes** on `dma-disasm.gc` (`std::out_of_range` escaping the `:no-throw` path); the file compiles fine without `:disassemble`. A real upstream bug, found by running the thing.
- The ARM64 emitter's own disassembly output is garbage (its disassembler is x86-only/Zydis) — Task 2's ARM64 counts come from Capstone-decoding the objects directly, validated against the `0xaeaeaeae` function-tag counts.
- qemu-arm timing is **not usable** (physically impossible orderings observed); qemu supports correctness/execution claims only. Host timing on this shared VM swung 1.37–10.5 ms across runs; correctness was bit-identical every run.
- This VM was **replaced mid-build twice** during Round 2 (apt state rolled back, ninja lost); both builds recovered from fetched single-binary tools. Noted because it cost real time and will recur.
- Round 1's stream 1 file is physically truncated on disk (ends mid-item with a literal truncation marker); Task 7 reconstructed its missing items from cross-references and marked them †.

## What still needs the ISO (unchanged, now procedural)

Exact village1 census (tfragments/tie/textures/triangles), per-frame GOAL call counts, dynamic per-frame draw counts. All of it closes with the single extractor run specified in task7 §3, on Nate's own disc, if a project starts. Nothing in Round 2 improvised around this.

## Phase 0, as Round 2 leaves it

- **Spike 1** starts from: a built goalc, a proven ARM64 sibling backend, a working benchmark harness with device protocol, and a priced question (codegen quality on accumulator idioms; soak at 2.6 vs 4.7 ms modelled). First action unchanged: ARMv6 emitter skeleton against the 42-op IR.
- **Spike 2** starts from: a compiling renderer skeleton with the draw-tier harness, a converter spec with validation gates, forced-but-solved time-of-day design (two-slice lerp), and a run-count guard (rule B7) the Round 1 scope didn't have.
- **The gate stands as Nate set it:** locked 60 mono = pass (~45% in Sandover-class scenes on current evidence), solid 30 = stop-and-decide (~85% achievable), and the stop-and-decide band remains the single most likely Phase 0 exit — now with the instruments to make that decision on measurements instead of models.
