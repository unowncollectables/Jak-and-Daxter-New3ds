# Jak 1 New 3DS — Phase 0 Exit Report

Written Dec 4, 2026 (night shift 1, Lane E), per
`~/workspace/jak-phase0-scope.md` §4. Verdict first, evidence
attached, nothing buried. Every number below traces to a record on
disk in this repo — the verdict files
(`hardware-verdict-build5.md`, the cumulative file for Builds 5–17;
`hardware-verdict-builds3-4.md`), `phase1-status.md`, the per-build
worklogs, `phase1/merc/`, `phase1/streaming/streaming-design.md`,
the citadel/lavatube conversion docs, and Nate's Build 17 log
(`~/workspace/user/files/jakp0-s2-log-bfe39930.txt`). Where a record
does not support a claim, this report says so instead of filling
the gap.

**Headline: neither spike failed. Spike 1 PASSES outright. Spike 2
lands in STOP-AND-DECIDE on Nate's own gate — not PASS, not FAIL.**
The renderer has never hit the 60 fps pass bar in a full scene on
hardware; it has also never fallen below the solid-30 floor in a
way the knobs couldn't address, because the biggest knob — VIS
culling — has not been turned on yet: every flight so far draws
everything, unculled. The decision in §6 is therefore a real one,
and it is Nate's.

---

## 1. Page 1 — the two verdicts

### Spike 1 — GOAL compiler (ARMv6 backend): **PASS** ✅

- **Correctness (hard gate): ALL-PASS on hardware.** Build 7
  (Dec 3, 2026): `ARMV6 summary fails=0 verdict=ALL-PASS` — all 10
  generated-code checks pass on Nate's real New 3DS: vector dot /
  length / cross, `vector+!`, `vector+*`, normalize including the
  zero-NaN policy, `vector-matrix*`, `quaternion*`, `matrix*`.
  Evidence: `hardware-verdict-build5.md`, Build 7 section.
- **Performance: SOAK-REAL = 1.103 ms/frame on hardware**, inside
  the scope §1.5 budget of ≤4.0 ms — the re-derived Sandover frame
  math mix, measured in the C baseline (Build 6 verdict, same
  file). The earlier 14.9 ms figure was an invented mix, retired
  when the mix was re-derived from real game load
  (`soak-rederived.md`; Build 3's C baseline ran that invented mix
  at 14.972 ms with all 19 math families PASS — the mix was wrong,
  not the code).
- **Coverage: 40 of 42 IR ops lowered** (`armv6-backend/COVERAGE.md`).
  The 2 stubs are the 128-bit integer ops — see the fidelity ledger.
- The road: Build 3 died silently in the check section; Build 6's
  breadcrumbs named the faulting function (`vector-cross`); root
  cause was the C inline-asm call wrapper clobbering a register
  before reading its operands — a class bug in all 5 multi-operand
  call sites, fixed as a class with real AAPCS trampolines
  (`goal_trampoline.s`), hardware-proven in Build 7.
- **What this means:** GOAL-compiled code runs correctly and cheaply
  enough on ARMv6 that the compiler is not the project's risk.
  The remaining backend work (goalc integration, the 2 stubbed ops,
  the process model) is engineering with known shapes, not research
  with unknown outcomes.

### Spike 2 — citro3d renderer (Sandover test): **STOP-AND-DECIDE** ⚠️

Per scope §2.6, graded exactly as written there:

- **PASS band** (locked 60 mono with headroom: ≥99% of frames
  ≤16.7 ms, AVG ≤11.5 ms, at fidelity Nate accepts): **NOT met** in
  any full-scene configuration. The only ~60 fps hardware result is
  Build 2's terrain-only scene (see table).
- **FAIL band** (below 30 even with all knobs turned, or a
  bandwidth wall no knob relieves): **NOT met either** — and the
  knob descent the scope prescribed was never completed, because
  the largest lever (VIS culling, scope knob 1 / R2) is not yet
  implemented in the harness at all. Every number below is
  *unculled, worst case*. You cannot honestly fail a spike on a
  test whose main culling system was never switched on.
- **STOP-AND-DECIDE band, as scoped:** solid-30-class results with
  60 not reached. That is where the full-scene numbers sit
  (25–35 fps unculled static; ~19–25 fps with casts). Per Nate's
  standing rule — 60 fps is the pass bar; solid-30 is a
  stop-and-decide, not a pass — **this spike does not pass.** It
  stops here, with the evidence on the table, for the call in §6.
  The one material caveat Nate should weigh: the untested culling
  lever is precisely the one the scope expected to move this
  number most, so "60 unreachable" is *not* a finding of this
  spike. "60 unproven, with the main road to it still unbuilt" is.

**The combination:** a proven compiler + an unproven-at-60,
proven-at-~30-unculled renderer. Phase 1 as originally scoped
assumed both spikes green. One is green; the other is yellow with
a named, unbuilt road. §4 prices Phase 1 as it actually stands
tonight, and §6 spells out the three calls.

### Renderer flights — the fps table (all hardware, distinct frames)

| Build | Scene | Hardware result |
|---|---|---|
| 2 | village1 terrain only, 102 draws / 64,404 tris | repeat=1 **~59 fps**; repeat=3 ~44 fps; repeat=6 ~22.5 fps (`phase1-status.md`) |
| 3 | Spike 1 C baseline (no scene) | all 19 math families PASS; invented soak mix 14.972 ms (`hardware-verdict-builds3-4.md`) |
| 4 | full static village1 (tfrag+tie), 243 draws / 407,276 tris, checker textures | AVG 39.95 ms (**~25 fps**), MAX 49.77, no hitch spikes |
| 5 | same scene, **667 real textures** | AVG 28.52 ms (**~35 fps**), MAX 32.54 — real textures+mips *cheaper* than the pathological checker |
| 6 | Spike 1: SOAK-REAL + ARMv6 checks | SOAK-REAL **1.103 ms**; ARMv6 died inside `vector-cross` (breadcrumb named it) |
| 7 | Spike 1 ARMv6 checks, trampoline fix | **ALL-PASS, fails=0** — Spike 1 closed |
| 8 | + shrub layer, 264 draws / 508,695 tris | AVG 35.88 ms (**~27.9 fps**), MAX 39.88 — vegetation cost ~7.4 ms vs Build 5 |
| 9 | + Samos skinned, procedural idle | AVG 38.51 ms (~26 fps); skinning measured **2.237 ms/frame** — the 0.2–0.5 ms model falsified ~5–10× |
| 10 | skinning optimisation A/B (same scene) | skin 0.927 ms (2.4× faster, above the 0.37–0.45 model); frame AVG 37.32 ms (~26.8 fps) |
| 11 | Samos plays his **real** idle clip | anim 0.260 ms, skin 1.068 ms, frame 37.44 ms (~26.7 fps); **Nate saw the animation** |
| 12 | + Jak + Daxter, real clips | frame 39.63 ms (~25.2 fps); cast all-in ~3.2 ms for 3 characters; one 89 ms max frame |
| 13 | full village1 cast, 13 characters, real placements | **crashed before frame 1** — alignment fault (see §3) |
| 14 | Build 13 + alignment fix | all 13 load and animate; frame AVG **53.61 ms (~18.7 fps)**; MAX 236 ms (transition outlier) |
| 15 | village2 static via texcache, 269 draws / 590,437 tris, no cast | AVG 42.12 ms (~23.7 fps), MAX 44.20 — tightest pacing yet; texcache exact (737 loads, 0 misses, 3,108,544 B resident) |
| 16 run 1 | village1 re-issued bundles (split-draws fix) | chunks=17, 508,695 tris exact, 13 mercs, AVG 53.49 ms — in line with Build 14 |
| 17 | selector + loading bar; village1 then village2 **in one launch** | **selector hardware-proven**; village1 FINAL AVG **53.53 ms**, village2 populated FINAL AVG **50.02 ms** (~20 fps); texcache exact again (737 loads, 0 misses, 3,108,544 B). Lavatube/citadel were in the package as first flights; Nate's log contains no FINAL lines for them and his tries are still open — no verdict is claimed for them here |

Sources: `hardware-verdict-build5.md` (Builds 5–16),
`hardware-verdict-builds3-4.md` (Builds 3–4), Build 17 log file
above, `phase1-status.md` (Build 2).

**Reading the table honestly:** frame cost today is dominated by
drawing *everything* (508k–1.09M tris/level, unculled) plus a
per-character skinning+anim cost of roughly 0.5–1.6 ms that scales
linearly with cast size (Build 14: 13 characters took the frame
from Build 12's 39.63 ms to 53.61 ms). Neither cost has had its
scoped countermeasure applied yet: no VIS culling for the first,
skinning round 2 (in flight tonight, Lane C) for the second.

---

## 2. The evidence pack

- **Hardware logs:** Nate's own runs, preserved in the two verdict
  files above (Builds 3–16) and the Build 17 log file; per-build
  test cards in `builds/TEST-CARD-BUILD*.md` and `phase1/TEST-CARD-*`.
- **Compiler evidence:** `phase1/armv6-backend/COVERAGE.md`
  (40/42 ops, from the lowerings themselves), `phase1/soak-rederived.md`.
- **Converter manifests:** per-level records in
  `phase1/citadel/conversion.md`, `phase1/lavatube/conversion.md`,
  `phase1/merc/merc-conversion.md`, `phase1/merc/game-merc-conversion.md`,
  `phase1/village2/`, `phase1/reissue/` (Build 16's census proof:
  tri totals exact, soup equality vs the unwrapped originals).
- **Screenshot set:** the scope (§4 item 2) asks for screenshots at
  the best configuration and at full fidelity. **Gap, named:** no
  screenshot set is referenced by any record on disk tonight.
  Nate's eyes verdicts exist as text (Build 14: "the rest looked
  good to me"; Build 15: colours "starting to be right but not
  everything was there") — the fidelity judgements in §3 rest on
  those words and the logs, not on a screenshot pack. Producing
  that pack is a small, named Phase 1 housekeeping item.

---

## 3. The fidelity ledger

### Proven faithful (hardware or byte-exact host proof)

| Item | Evidence |
|---|---|
| GOAL math slice semantics, incl. NaN policy | Build 7 ALL-PASS, bit-exact checks on device |
| Real texture pipeline end to end | 667 village1 textures → 2.63 MB (ETC1 412 / ETC1A4 220 / fallback 35); texcache on hardware exact twice (Builds 15, 17): predicted loads, 0 misses, byte-exact residency |
| Geometry conversion | census-exact per level (village1 508,695 tris; village2 590,437; citadel 666,996 / 17 chunks; lavatube 1,087,696 / 34 chunks); Build 16 re-issue census-proven after the split-draws fix found real corruption (village1 chunk 8: 25,862 corrupt tris; village2 chunks 4/6/13 wrapped, 210,252 tris affected) — found and fixed, not shipped silently |
| Real animation playback | art-group extraction reconciled 4,162/4,162 blocks (village1) and 2,434/2,434 (citadel, tonight, Lane A); Samos's real idle **seen by Nate** (Build 11); Jak/Daxter real clips (Build 12); per-character frame-matrix traps measured, not assumed (Samos 1.5× identity trap; Jak's diag(1.4) is REAL; evilplant M1=diag(6) trap) |
| Real placements | game→harness transform proven IDENTITY (10 ground anchors ≤0.024 m); 13-char village1 cast, 9-char village2 cast at retail actor positions |
| Selector + loading bar (Nate's Dec 4 UX rules) | Build 17 hardware-proven: both villages in one launch, no config swapping; LOADPROGRESS lines in the log |
| Alignment-fault class | Build 13 crash symbolicated to packed J3DA matrices read with `vldr`; fixed as a class via aligned staging (Build 14 proven: all 13 load) |

### Approximate (in force, priced, reversible or not)

| Downgrade | What it costs visually | What it buys | Reversible? |
|---|---|---|---|
| **Time-of-day baked at midday** | No day/night cycle — a real piece of Jak's identity | Zero per-frame relighting cost | Yes, at a price: per-frame tfrag vertex-colour updates are a bandwidth line item, **not yet measured** — the scope asked the exit report to estimate it from measured vertex bytes; no record on disk contains that estimate. Named gap. |
| **ETC1 / ETC1A4 texture compression** | Lossy colour on Jak's saturated/gradient art; 35 of 667 village1 textures already needed fallback formats | 2.63 MB for the whole village1 set; mips make real textures *cheaper* than the checker (Build 5) | **Permanent for those textures** at a given conversion setting; the escape hatch (RGB565/RGBA5551) exists and its count is reported per conversion |
| **CPU skinning instead of PS2 VU/merc hardware path** | None visually — same vertices | The only route on PICA; costs 0.93 ms/char class after Build 10 (was 2.237) | n/a — architectural, not a fidelity cut |
| **Sharkey janim loop seam** | 9.4 cm RMS loop discontinuity in the source data itself | — | No — shipped as-is, flagged; the flaw is in the retail clip data as extracted |
| **Fog / LOD / lowres knobs** (scope §2.4) | Designed, **not yet implemented or measured** in the harness | Unknown until VIS work lands | n/a — not yet spent |

### Open (not proven, not approximate — unresolved)

1. **ETC1A4 alpha — Nate's eyes verdict still open.** Asked on the
   Build 5, 8, 9 and later cards; no verdict in any record.
   Smooth fades / clean cutouts vs blocky scrambled transparency
   decides a single converter byte-order flip — structurally
   trivial either way, but the *fidelity* question (does the alpha
   look right?) is unanswered, and foliage is exactly where it
   shows. Build 14's general pass ("the rest looked good to me")
   explicitly did **not** individually confirm foliage alpha.
   A host-side audit lane (Lane F) is in flight tonight; its
   results are not in this report.
2. **blerc / eyes.** Blerc (facial blend shapes) is converted
   nowhere yet — faces stay neutral (`merc/animation-design.md`,
   `merc/real-anim-runtime-design.md` O-1: clips carry blerc data;
   eyes render, **blinking does not happen**). Eye draws exist in
   the converted data (eichar/sidekick eye effects identified in
   `merc/game-merc-conversion.md`), the envmap pass they belong
   with is not rendered, and no eyes-specific verdict exists.
3. **Envmap effects.** 24 across the village1 merc layer; base
   draws only. Named fidelity cut since Build 9, still open.
4. **The 2 stubbed IR ops.** `IR_Int128Math3Asm` /
   `IR_Int128Math2Asm` (GOAL's 128-bit integer ops, `.paddw`
   family) are stubbed in the ARMv6 backend. The math slice uses
   none, so the spike didn't need them. Lane-wise 32-bit adds/subs
   over register pairs; estimated small. They become a blocker
   only on the day real game code reaches for them — and a failing
   check will name that day.
5. **Jak's 60 fps gate, per level, against the §2.6 pass bar**
   (AVG ≤11.5 ms with the 5 ms actor/logic reserve, ≥99% frames
   ≤16.7 ms):
   - **village1 (Sandover): NOT MET.** Best full-scene static:
     28.52 ms (Build 5, ~35 fps). With the full 13-char cast:
     53.53–53.61 ms (~19 fps). Terrain-only reached ~59 fps
     (Build 2) — the pass bar's neighbourhood exists only with
     most of the scene removed.
   - **village2 (Rock Village): NOT MET.** Static 42.12 ms
     (~23.7 fps, Build 15); populated 50.02 ms (Build 17).
   - **lavatube: NO HARDWARE VERDICT.** 1,087,696 tris unculled;
     the ~13–14 fps figure in the night-shift baseline is an
     *estimate*, labelled as such there. Host culling bench
     (`lavatube/host_culling_bench_output.txt`) shows chunk-level
     culling alone barely helps there (99.4% of tris still drawn
     on the orbit) — lavatube's road is finer-grained VIS/LOD,
     not chunk culling.
   - **citadel: NO HARDWARE VERDICT.** 666,996 tris converted;
     first flight was in Build 17's package; no FINAL line in
     Nate's log.
   - **Solid-30 grading, per Nate's rule:** even the 30 fps line
     (AVG ≤25 ms with reserve, ≥99% ≤33.3 ms) is **not currently
     held with casts in any level**, and is held unculled-static
     only by village1's Build 5 configuration (28.52 ms AVG is
     itself above the 25 ms with-reserve line, though inside a
     bare 33.3 ms frame). Honest grade: **today's builds are
     sub-30 with casts, ~25–35 fps static, 60 unproven — with the
     culling/LOD road, the scope's own main lever, still unbuilt.**
     That is a stop-and-decide, exactly as Nate defined it — not
     a pass dressed up, and not a fail: the FAIL band requires the
     knobs turned, and they haven't been.

---

## 4. Phase 1, re-priced from tonight's measurements

Phase 1 is no longer the scope's generic "remaining buckets are
engineering." Tonight it is a specific list, in dependency order,
each item grounded in a record:

1. **Culling / LOD — now the programme's centre of gravity.**
   Everything else waits on this number. VIS traversal (scope
   knob 1), tfrag LOD bias (knob 2), lowres-tree substitution
   (knob 3), fog-as-cap (knob 4). *Evidence it matters:* every
   flight is unculled; lavatube's host bench proves chunk-level
   granularity is insufficient there (99.4% drawn), so the work
   is real VIS at tfragment granularity, not a weekend frustum
   pass. *Effort/risk:* the largest single unknown left; it is
   also the only item that can move the §6 decision, which is
   why it is first. Until it lands, every fps projection —
   including the status page's older re-graded odds — is
   unpriced speculation.
2. **Casts per level — landing, level by level.** village1 done
   (13, hardware-proven), village2 done (9, hardware-proven in
   Build 17's populated 50.02 ms run). **Citadel cast LANDED
   tonight (Lane A):** CIT.DGO extracted 2,434/2,434 blocks
   exact, 14-row cast (5 babak, Keira-at-exit assistant, 4 cages
   + 4 sages — the green sage is the third instance of the Samos
   1.5× trap) integrated and host-validated PASS 14/14 in
   `spike2-b18-citadel`; evil twins / robotboss / bunny named as
   non-placements with reasons (`citadel/cast-integration.md`).
   Awaiting convergence into a numbered build + hardware.
   **Lavatube cast + culling work is IN FLIGHT tonight (Lane B)**
   — described as in-flight; no results are claimed here.
3. **Skinning scaling — round 2 in flight (Lane C).** Measured
   problem: ~0.93 ms/char skin + ~0.04–0.33 ms anim (Build 17
   FINAL per-character lines) sums to roughly +14 ms for a
   13-char cast over the empty scene. At the §2.6 reserve (5 ms
   for *all* actor/logic cost), a populated scene does not fit
   even if rendering were free. Round 2's results are not in
   this report; the item stays open and priced as *necessary*,
   not optional, for any 60 fps reading.
4. **Texture streaming — the remaining third.** Landed: per-level
   J3DT bundles, (slot, local id) remap pool, 16 MiB LRU,
   texcache hardware-proven exact on two levels; citadel's full
   census converted (1,216 textures / 35.4 MB source / ~8.09 MiB
   ETC est. — VRAM residency is arithmetically dead at 6 MiB,
   which is why the cache exists). **Still open:** async/DMA
   loads (loads are synchronous today), texture crossfade,
   neighbour-level prediction/pre-load in a real multi-level
   harness (Build 17's selector visits levels one launch at a
   time; nothing pre-loads a neighbour).
5. **Compiler completion.** goalc integration of the proven
   lowerings (COVERAGE.md sizes it: mechanical, days not weeks),
   the 2 stubbed 128-bit ops when real code names them, and the
   **GOAL process model** — Spike 1's stretch slice, never
   confronted; suspend/resume + throw/catch remain the deepest
   untested compiler item and the one Route-B-style shortcuts
   handle worst (scope §1.3.3). Priced as a real Phase 1 item,
   not a footnote.
6. **Carried debts, unchanged and named:** dynamic time-of-day
   (price unmeasured — see §3), audio (untouched by Phase 0
   entirely), collision/gameplay logic (no GOAL game code runs
   yet — the harness is C++ driving cameras and casts), the
   screenshot evidence pack (§2 gap), blerc/envmap (§3).
7. **UX already landed, not owed:** level selector + honest
   loading bar (Build 17, hardware-proven) — Nate's two standing
   rules from the Build 16 run are closed.

**Reserve re-derivation (scope §4 item 4, §2.6):** the 5.0 ms
actor/logic reserve does **not** survive contact with tonight's
numbers. Spike 1's share is fine (SOAK-REAL 1.103 ms of it), but
measured cast cost alone (skin+anim, 13 chars ≈ +14 ms frame
delta, Builds 12→14) is ~3× the whole reserve. Any Phase 1 plan
that keeps the 60 fps bar must first shrink cast cost (item 3)
and scene cost (item 1) until the arithmetic closes; the exit
report's job is to state that plainly, and it does: **at
tonight's measured costs, a populated Sandover frame is
~53.5 ms of work against a 16.67 ms budget. The gap is
culling + skinning + LOD, in that order — all named, none yet
landed.**

---

## 5. Open debts and known unknowns carried into Phase 1

Dynamic time-of-day (unpriced) · VIS culling/LOD (unbuilt) ·
skinning cost at cast scale (round 2 in flight) · streaming
async/DMA, crossfade, neighbour prediction · GOAL process model
(unconfronted) · 2 stubbed 128-bit IR ops · blerc/facial animation
and envmap pass · ETC1A4 alpha eyes verdict · audio (untouched) ·
collision and actual gameplay logic (untouched) · screenshot
evidence pack (missing) · lavatube/citadel hardware verdicts
(not yet run/logged by Nate).

---

## 6. The decision asked of Nate

**GO / REDEFINE / PARK — with the evidence above:**

- **GO — Phase 1 as re-priced in §4.** Accept that the 60 fps
  gate is *unproven, not met*, and fund the road that decides
  it: culling/LOD first, skinning round 2, casts per level,
  streaming completion, compiler integration. The gate gets
  re-graded when the culling build lands a hardware number.
  This is a bet that the unculled→culled delta is large — the
  scope's own R2 unknown, still genuinely unknown tonight.
- **REDEFINE — accept a new reading of the gate now.** E.g.
  30 fps rendering + interpolation (logic at full rate, the
  B2W2 pattern named in scope §2.6) counts as "60 somehow," or
  flat-30 is accepted for Jak as it conditionally was in his
  Dec 3 rulings (60 still required to count as "as good as the
  OG"; solid-30 was named a stop-and-decide point, not a pass).
  Under tonight's numbers even this needs the culling/skinning
  work — populated scenes are at ~19–20 fps, below a locked 30 —
  but it needs measurably less of it.
- **PARK — stop here, evidence preserved.** Both spikes' records,
  the converters, the casts and this report stay on disk; the
  project can be resumed or finally closed without re-running
  anything. The compiler PASS and the conversion pipeline are
  banked either way.

**Lane E's honest summary for the call:** the scary question
("can GOAL run on this chip at all?") is answered — yes, cheaply.
The fidelity pipeline (extraction → conversion → textures →
real animation → real placements) is proven end to end on real
hardware across four converted levels. The only question left is
the one Nate set as the gate: **60 fps, and the road to it runs
through culling work that has not been built yet.** Nobody should
call that a pass tonight, and nobody needs to call it a fail.

---

*Records consulted: jak-phase0-scope.md §4/§1.5/§2.6;
hardware-verdict-build5.md; hardware-verdict-builds3-4.md;
phase1-status.md; build15/16/17-worklogs.md; armv6-backend/
COVERAGE.md; soak-rederived.md; merc/{animation-design,
skin-optimisation, game-merc-conversion, real-anim-runtime-design}.md;
streaming/streaming-design.md; citadel/{conversion,
cast-integration}.md; lavatube/{conversion,
host_culling_bench_output.txt}; night-shift-1.md; Nate's Build 17
log (jakp0-s2-log-bfe39930.txt). Lane B (lavatube cast/culling)
and Lane C (skinning r2) were in flight at write time — no results
of theirs are claimed anywhere in this report.*
