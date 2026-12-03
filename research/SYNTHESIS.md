# Jak 1 on New 3DS — Deep Research Synthesis

*For Nate, waking up. Six research streams, ~290 KB of dossier behind this page
(`~/workspace/research_notes/jak-deep/`, INDEX.md maps it). Verdict first.*

---

## 1. The verdict

**Phase 0 as scoped still makes sense — but it needs six amendments before it
should be run, and the 60 fps gate survives only in a narrowed form.**

- **60 fps mono in Sandover-class scenes: alive, roughly a coin flip (~40%).**
  The quantitative model (stream 5) says the things we feared most — fillrate
  and the 6.4 GB/s bus — largely *dissolve* at 400×240: Jak 1's PS2 frame is
  512×448 interlaced, so mono 3DS is 0.42× the pixels, and a full line-item
  bandwidth model lands at ~8–13 MB/frame against a ~107 MB/frame budget
  (8–17%; ≤~35% with every estimate doubled). The deep dive's "bandwidth is
  the hardest bottleneck" framing should be **revised**: the real walls are
  (a) draw-call submission cost from the ARM11, (b) vertex throughput at
  peak-vista triangle counts, and (c) the VU→scalar-VFP translation penalty
  in logic/skinning.
- **Whole-game locked 60: improbable (~15%).** The precedent record
  (stream 4) is unanimous and brutal: the Vita collection — same game, same
  engine, a professional team, on hardware stronger than the New 3DS on
  nearly every axis — runs Jak 1 at ~20–30 fps with input lag; **no
  PS2/Wii-era 3D port on any 3DS, official or homebrew, runs at 60**; the
  weakest hardware with any public OpenGOAL 60 fps claim is Snapdragon
  865-class. Locked 30, by contrast, prices at ~80%.
- **The compiler question got *better*, not worse.** The scope's mental model
  of "three independent ARM64 forks" is wrong in a useful way (§2.1), and
  VFP11 is a better FPU than the scope feared (§2.2). Route A (new ARMv6
  goalc backend, AOT, Citadel's link model) is the only route with a proven
  end-state; Route B (transpile) is confirmed as a measurement spike only —
  **no GOAL→C transpiler exists anywhere**, and that's now a settled
  negative, not an unknown.
- **The renderer question got *sharper*.** FR3's draws are pre-batched
  (StripDraw + VisGroups), so a converter that preserves batching yields
  ~200–600 draws/frame (fine); a naive per-tfragment converter yields
  500–2,000+ (fatal). And Sandover is **not** the small hub level Spike 2
  assumed (§2.3) — the test gets harder, which makes it a better test.

**Bottom line for the go/no-go:** keep Phase 0, re-scope it per §4, and walk
in knowing the likely landing zone has shifted: the honest centre of mass is
now "locked 30 is very achievable, 60 is a Sandover-class-scene fight, and
the project's real Phase 0 question is the submission/skinning CPU bill —
not the bus." Under Nate's stated gate (60 or stop-and-decide), that makes
the STOP-AND-DECIDE band the *expected* exit, with much better evidence on
the table than the scope originally planned to produce.

---

## 2. Biggest new facts (all sourced in the stream files)

1. **There is one ARM64 backend, not three — and it lives upstream.**
   [Stream 1 + COORDINATOR-VERIFIED] The local clone of jak-project
   (HEAD `acf0c392`) contains `goalc/emitter/IGenARM64.cpp` — **3,301 lines**
   in-tree (plus `IGen.h` 996, `IR.cpp` 2,553, `Allocator_v2.cpp` 1,316) —
   upstream's own experimental, macOS-first ARM64 emitter. Ottsel and
   Citadel are **patch shells** over pinned upstream (Ottsel literally
   ships `patches/ottsel-jak-project.patch`; Citadel pins via
   `OpenGOALUpstream.lock.json`), adding AOT/signed-code packaging, not
   from-scratch emitters. Consequence: Route A's design reference is a
   *living, upstream-maintained* ARM64 emitter — better than the scope
   assumed — and Route C ("adapt a fork down") is even deader, because the
   donor is unfinished. Precursor's real repo was located
   (`thebardockgames/Precursor`, v0.2.1-beta): a full fork with
   **on-device** compilation (3–8 min in-APK), GLES 3.2, Snapdragon
   865-class — its named open problem is VU1→NEON translation.
2. **EE_MAIN_MEM_SIZE = 128 MB** [COORDINATOR-VERIFIED:
   `jak-project/common/goal_constants.h:109` — "128 MB, same as PS2 TOOL"].
   This settles an item the fit deep dive explicitly could not verify. The
   simulated EE memory block is 128 MB — which fits the 176 MB app profile
   but is a real argument in the 124-vs-176 MB question (§4, amendment 6).
3. **VFP11 is not a naive scalar FPU.** [Stream 2] Per ARM's VFP11 TRM:
   FMAC/FMUL/FADD at 1-cycle throughput (8-cycle latency), peak
   2 FLOP/cycle = 1.61 GFLOP/s @ 804 MHz; tuned ARM11-class libraries
   measure ~0.24–0.25 FLOP/cycle, naive code ~0.08. Sustained estimate for
   engine-shaped math: **0.25–0.45 GFLOP/s**. The scope's ≤3×/6× ratio
   bands vs a same-hardware C baseline are **realistic** (the baseline
   cancels the ISA gap; the bands measure codegen quality). The 4 ms soak
   budget is **tight but plausible** — an illustrative busy-frame mix lands
   at ~3.4–4.4 ms. Two traps priced: VFP short-vector mode is an
   issue-rate tool, not throughput (and gcc never emits it); and FMAC is a
   *chained* MAC, not a fused FMA — which feeds the bit-exactness problem
   (§3). NEON's gap: ~4× per op at ISA level, ~20–40× wall-clock per core
   once clock + out-of-order are counted. OpenGOAL runs **all** GOAL code
   on a single EE thread — cores 2/3 can only absorb IOP/streaming/audio/
   render-feed, never game logic.
4. **Sandover is a big level.** [Stream 3] From the NTSC-U disc file
   listing (no ISO downloaded): `VI1.DGO` = **11,330,928 bytes** — top-tier
   among Jak 1's DGOs; `VI1.VIS` = 617,696 bytes; VIS strings ≤16,384
   bits/leaf, one .VIS resident at a time. Spike 2's premise "Sandover is
   one of the game's small hub levels" is **weakened to broken**: the test
   scene is heavier than scoped, so a PASS there means more — and a FAIL
   is less damning for smaller levels. Exact tfragment/tie/texture counts
   for village1 are published **nowhere** (see §5).
5. **FR3 vertex formats confirmed from code** [Stream 3 +
   COORDINATOR-VERIFIED: `common/custom_data/Tfrag3Data.h` static asserts]:
   PreloadedVertex 32 B, packed tfrag vertex 14 B, MercVertex 64 B. Draws
   are StripDraws (one texture + one DrawMode + VIS-filtered index ranges
   over a BVH). Tie uses GL instancing + primitive restart — neither exists
   on PICA, so the converter must expand instances (the plan already merges
   tie statically; stream 6 flags that this destroys per-instance VIS
   culling — the tension is now explicit). Time-of-day: the interpolation
   is trivial (<0.1 ms) but *delivering* dynamic vertex colours has no
   cheap PICA path (rewriting them costs 24–72 MB/s of bus); recommendation
   is **8–16 pre-baked lighting slices** at ~+25–30% geometry bytes and
   zero per-frame cost.
6. **Submission path is a first-class unknown with a 45× spread.**
   [Stream 5] A real 3DS port author measured per-draw CPU cost cut **15×
   (11 µs → 0.7 µs)** by bypassing citro3d's abstraction. At Jak's draw
   counts, the choice between "citro3d as-is" and "batched/bypassed
   submission" spans ~0.6 ms to ~27 ms per frame. This — not bandwidth —
   is Spike 2's most important measurement. Also: PICA200 is
   **immediate-mode, not a tiler** (sourced from a shipping 3DS port
   author), but its 6 MB on-SoC VRAM keeps framebuffer traffic off the
   FCRAM bus, which is why the bandwidth model comes out comfortable.
   Caveat: DMP's published PICA figures are mutually inconsistent
   (15.3M tri/s @ 200 MHz vs 40M @ 100 MHz in different DMP material);
   stream 5 planned on the conservative lineage (20.5M tri/s → 342k
   tris/frame; peak-vista demand ~167k/frame = ~49% of peak, ~81%
   derated). Vertex throughput at peak vistas is a genuine wall candidate.
7. **The Vita precedent, reconciled.** [Stream 4] Jak 1 on Vita: ~20–30 fps
   average (speedrun-wiki "average 20 FPS… borderline unplayable";
   Destructoid/Pocket Gamer concur Jak 1 is the trilogy's worst *because*
   of its seamless world), documented double-jump input lag and eaten
   inputs, sub-native resolution, cut effects; homebrew overclocking only
   reaches ~25. Mass Media's own account: they had to "dig deep into
   LISP/GOAL" working "from the one known existing copy of running code on
   a dusty Naughty Dog PC." No technical postmortem of the Vita port
   exists. Vita vs New 3DS per-axis: Vita has 2× RAM, ~6–10× GPU compute,
   OoO cores + NEON; the New 3DS's only counters are 1.8× clock on a
   weaker core and a ~5× smaller mono framebuffer — **the small
   framebuffer is the port's one real lever**, and stream 5's model says
   it's a strong one.
8. **No per-bucket profiling exists anywhere.** [Stream 3] Negative
   finding: OpenGOAL has an in-game profiler tool but nobody has published
   per-system/per-bucket frame costs for Jak 1. A 3DS frame **cannot be
   pre-priced from literature** — Spike 2's hardware log would be the
   first real measurement of this game's costs on anything like this
   hardware. (Stream 5's CPU model is therefore anchored on an
   EE-utilisation *estimate*, labelled as such.)

---

## 3. Risks: confirmed, killed, and newly born

**Killed / demoted:**
- *Bandwidth as the binding constraint* — demoted from "the fight" to a
  managed line item (streams 3+5), provided textures stay resident and
  time-of-day is baked, not streamed. Per-frame texture re-upload is the
  one behaviour that reopens it.
- *"Is a GOAL→C transpiler maybe already out there?"* — settled negative
  (stream 1, four query families). Route B is greenfield or nothing.
- *VFP as hopeless* — stream 2's numbers make the math library's survival
  plausible; the bands were well-set.

**Confirmed / strengthened:**
- *Allocator collapse (scope risk K2)* — stream 1: GOAL's convention wants
  3 dedicated registers + an 8-register argument convention + 64-bit-int
  pairs inside 13 usable ARM GPRs, in a codebase where spilling already
  recurs at 16 GPRs. This is Route A's single biggest risk and it's real.
- *The precedent wall for 60 fps* — stream 4: zero counterexamples, two
  direct contradictions (Vita collection; every official 3DS port).
- *Process model as Route B's existential risk (K3)* — stream 6: the scope
  already knew; the stress-test shows the scope *under-weights* it (see
  amendment 3).

**Newly born (not in the scope's risk register):**
- *Bit-exactness is unachievable as written* — stream 6 (assumption S22,
  BROKEN): gcc FP contraction, VFP flush-to-zero, NaN-sign differences,
  and estimate instructions can each make a *correct* backend fail the
  hard gate; upstream itself already ships a bit divergence in the test
  slice (`trigonometry.gc`'s PC_PORT `acos` patch). The gate as written
  can kill a good backend — arguably the most dangerous flaw found,
  because it corrupts the spike's verdict rather than the port.
- *Skinning is a separate bill* — streams 2+5: CPU-pathed merc skinning
  prices at ~1.5–3.5 ms/frame and is *not* represented in Spike 1's math
  slice (which stream 6 shows is not the worst case — merc/bones uses
  streaming VU0-shaped code, and collision is one of the FAQ's own named
  AVX consumers). A Spike 1 PASS as scoped would not price the game's
  actual worst CPU costs.
- *The 5.0 ms reserve is evidence-free and internally strained* — streams
  5+6 converge: it must contain Spike 1's 4 ms math allowance, leaving
  ~1 ms for all actors/collision/audio; stream 5 audits it as optimistic
  by ~1.5–2×. The joint 16.5 ms frame can still close (core offload +
  pipelining), but not with that reserve as a constant.

---

## 4. Re-scoping the evidence demands (amendments to jak-phase0-scope.md)

The scope file itself was not edited (per instructions); these are the
amendments the dossier supports, in priority order:

1. **Replace the bit-exact hard gate with a three-tier gate** (stream 6):
   bit-exact only for correctly-rounded-op functions; bounded-ulp per
   family for trig/div/sqrt; behavioural class-matching for
   NaN/denormal/±0. Pin the FP environment and `-ffp-contract=off` into
   the corpus fixture for the oracle, both routes, and the C baseline.
2. **Add two throughput-only mini-slices to Spike 1** (streams 2+5+6):
   a merc/bones skinning slice and a collision slice, measured for cost
   only (no correctness gate). Rewrite risk K1's mitigation: the math
   library is the *first* slice, not the worst case.
3. **Promote Route B's process-model probe into the primary gate**
   (stream 6): the stretch slice currently carries no kill weight despite
   being B's existential risk. Also delete the scope's claim that Route
   B's numbers "bound" Route A, and record that all three shipped ARM
   efforts chose Route A. Route ordering survives (B measures first, A is
   the probable answer) — but as a decision procedure, not a bound.
4. **Make Spike 2's PASS a sensitivity result, not a point result**
   (streams 5+6): score the Sandover route at 3 / 5 / 7 ms reserves, and
   add one instrumented PC OpenGOAL actor-cost run for village1 to give
   the reserve an evidence base. Add a **skinning microbenchmark** and a
   **submission A/B** (citro3d vs batched/bypassed) to the spike — stream
   5 names these, with Spike 2's GPU-ms-vs-triangles readout, as the
   three measurements that resolve the 60 fps question.
5. **Rename the scripted route from "worst-case bound" to
   "characterisation"** (stream 6, S37 BROKEN): add a synthetic
   actor/particle stress segment, and pick the worst viewpoint from
   converter-derived bandwidth data — the PC survey's "worst" is measured
   on the wrong renderer and doesn't transfer.
6. **Rewrite §3's independence claim and re-open the memory decision**
   (stream 6, S38 BROKEN): the spikes are parallel in *build-out* but
   joint in *scoring* (Spike 2's pass band is defined by Spike 1's
   output; its harness needs Spike 1's math). And record 124 MB as a
   Phase-0 constraint with a Phase-1-exit re-decision: with
   EE_MAIN_MEM_SIZE verified at 128 MB, the 176 MB profile question is
   now concrete, not hypothetical.

Stress-test totals for the record (stream 6): 40 assumptions —
**16 CONFIRMED, 15 WEAKENED, 5 BROKEN, 4 UNVERIFIABLE-OFFLINE.** The
confirmed core is load-bearing and good (goalc pipeline, register
contract, FR3 baking, VIS culling, tfrag feature set, `village1`,
toolchain facts all verified against primary sources). The broken five
are all in the *measurement design*, not the architecture — which is the
best possible outcome for a stress-test: the plan's shape survives; its
instruments need recalibrating.

---

## 5. What could NOT be verified (plainly)

- **Every exact village1 count** (tfragments, tie prototypes, texture
  count/total, per-frame triangle census). These exist in exactly one
  place: the OpenGOAL extractor's output on a real ISO — the extractor
  even prints per-category memory usage, and that printout has never been
  published. **Flagged per Nate's instruction: one extractor run on his
  own disc, when/if a project starts, closes all of these at once.** No
  ISO was downloaded or used in this research.
- **Per-frame GOAL call counts** (matrix/vector/quaternion calls per frame
  in a busy scene) — unpublished anywhere; Spike 1's work item 1.2.7
  (PC profiling) remains the only way to get them, and the 4 ms soak's
  calibration depends on it.
- **Measured PICA200 sustained throughput** — no trustworthy public
  benchmark exists; DMP's own figures are internally inconsistent, and the
  one real-hardware datapoint found (a homebrew grass test) had an
  unsaturated GPU. All GPU modelling here uses the conservative DMP
  lineage and is labelled estimate.
- **Whether Mass Media's Vita result reflects the game's ceiling or a
  rushed schedule** — the strongest counter-argument to stream 4's
  precedent verdict, and unresolvable from public sources. It's recorded
  in stream 4's unverified section rather than buried.
- **Exact IR-op census for goalc** — bounded below by stream 1 (emitter
  and allocator sizes; coordinator-verified IGenARM64 at 3,301 lines),
  but a full op-by-op count with ARM-lowering classification remains
  owed — it is, correctly, Spike 1's work item 1.2.1.
- **The GOAL→C++ display-list boundary in the current renderer** — stream 1
  could not read it this run; flagged as the first follow-up code pass
  (the local clone is now complete, so this is a reading task, not a
  research task).

---

## 6. If Nate says go: what Phase 0 now looks like

Same two spikes, same parallel shape, same kill-cheap philosophy — with
the instruments fixed: three-tier correctness gate; math + skinning +
collision slices; submission A/B and baked-time-of-day in the renderer
spike; reserves scored as a sensitivity band; the exit question stated
honestly as "**is the measured landing zone 60, 30-with-a-redefinition
conversation, or a park — and here is the screenshot set and the logs to
decide it with.**" The dossier's centre of mass says the answer is most
likely the middle one. Nothing found tonight makes Phase 0 a bad buy;
everything found tonight makes it a better-instrumented one.
