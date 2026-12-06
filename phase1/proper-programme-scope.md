# Jak 1 — "Going at it proper": the real-game programme scope

Written Dec 5, 2026 (night-shift lane, Nate's authorization to
9 AM). Paper only — no code changed. Nate's direction, Dec 4–5:
correctness first (colours / textures / culling — Build 31 is in
his test queue carrying exactly that trio), then the proper game.
His observation stands as this document's premise: *"we are
making the engine rn no?"* — the harness has accreted streaming,
culling, collision, animation and a character controller. This
scope prices what the GOAL layer needs on top of it, from the
records on disk. Settled facts are cited, not re-derived:
`phase1/phase0-exit-report.md`,
`phase1/armv6-backend/COVERAGE.md`, `phase1/soak-rederived.md`,
`phase1/phase1-status.md` (Builds 29–31 sections),
`phase1/walk-mode-design.md`, `phase1/streaming-scope.md`,
`~/workspace/jak-phase0-scope.md` §0–§1.

**One framing fact before the ladder:** Nate's Phase 0 gate
decision (GO as re-priced / REDEFINE / PARK, exit report §6) is
still his and still owed, and the Dec 4 priority reorder put
correctness ahead of the 60 fps question. The ladder below is
deliberately **gate-independent at its base**: rungs 0–2 price
the unknowns any version of the decision needs, and no rung
presumes the gate's answer.

---

## 1. The runtime path — what exists today, and the ladder

### 1.1 What exists today (exactly)

**The compiler back end exists as a standalone artefact, not as
part of goalc.** `phase1/armv6-backend/src/` holds a register-file
definition written in goalc's allocator style (r9 = process,
r11 = symbol table, r10 = EE offset base; VFP bank as 8 vf quads)
and an emitter (`IGenARMv6.cpp`) with lowerings for **40 of 42 IR
ops**. The 2 stubs are `IR_Int128Math3Asm` / `IR_Int128Math2Asm`
(GOAL's 128-bit integer ops, `.paddw` family — lane-wise 32-bit
adds/subs over register pairs; the math slice uses none). One
named TODO rides along: `IR_FloatMath`'s DIV lowering does not yet
construct GOAL's explicit div-by-zero NaN (the ARM64 backend
spends ~17 instructions on it; `vector-normalize!` implements the
policy inline today).

**What has ever executed is a hand-driven math slice.** A driver
(`gen_math_slice.cpp`) generated 9 GOAL-convention functions
(vector dot/length/add/madd/cross/normalize, vector-matrix*,
quaternion*, matrix*) plus one snippet per op; the objects were
assembled with `arm-none-eabi-as`, linked **by hand** into the
harness, and executed by the harness's own C check section.
Build 7 (Dec 3, 2026): **ALL-PASS on hardware, fails=0**, all 10
checks bit-exact under the recorded NaN policy
(canonicalize-on-compare). Performance: **SOAK-REAL = 1.103 ms**
on hardware for the re-derived Sandover frame math mix, inside
the 4.0 ms budget (exit report §1, Spike 1).

**What does not exist:**

- **goalc integration.** goalc's object writer knows only x86 and
  ARM64 link kinds; IR declares per-target codegen for exactly
  two targets. COVERAGE.md names the three integration steps
  (per-class `do_codegen_armv6`, `InstructionSet::ARMV6` +
  allocator plumbing, ARMv6 link kinds + object writer) **and
  recommends skipping the third**: emit the `.s` this back end
  already produces, assemble it, link statically — the AOT model
  the ARM64 forks (Ottsel/Citadel) proved, and precisely what
  Build 3 did by hand. Sized there as mechanical, days not weeks.
- **A GOAL kernel / runtime of any kind.** The Phase 0 scope's
  "gk-lite" (§1.2.5: EE-memory block, symbol table + type graph
  from a build-time image, `kmalloc`, static construction,
  format→log, crash handler writing the log to SD, listener
  stubbed out) was scoped and **never built**. The math slice ran
  under the harness's C code, not under a kernel: no symbol table
  was ever constructed on device, no GOAL heap ever allocated, no
  static object ever built by GOAL code.
- **The process model.** GOAL's cooperative processes —
  suspend/resume with register preservation across suspends,
  stack unwinding, throw/catch — are the deepest untested
  compiler item (exit report §4 item 5, §5). The scope's own
  porting notes list exactly the CPU-specific kernel details a
  new target must redo here. Nothing has confronted it.
- **Any GOAL game code.** Zero lines of the decomp's game sources
  have been compiled by this back end. The decomp itself is
  complete and local: the Phase 0 extractor processed **24 level
  DGOs + GAME.CGO** from Nate's ISO (`phase0/extractor-run.md`),
  and the GOAL sources are cited throughout the programme's
  records (`goal_src/jak1/engine/level/…` in
  `phase1/streaming-scope.md`).

**Memory facts the ladder stands on.** GOAL has **no garbage
collector** (scope §0.1, verified): memory is fixed heaps — a
common heap plus per-level heaps, bump-allocated and discarded
wholesale — plus process pools. The game's working set was built
for **32 MB of EE RAM**. The harness today runs under the CIA's
178 MB grant (APPMEMALLOC 186,646,528 B) and Build 23 measured
**~82.7 MB free at level entry** with full harness residency
(geometry + texcache + cast) already inside that pool. Those
three numbers are why §3's first risk is priced as an experiment
and not a fear.

### 1.2 The bring-up ladder

Each rung: entry evidence (why we believe it can start), what it
builds, exit test (what proves it, on hardware unless stated —
hardware is the verdict in this programme).

**Rung 0 — goalc integration (host-side).**
*Entry:* COVERAGE.md's blocker list and its recommended
static-link route; the lowerings are written against the IR
classes' operand shapes so they port 1:1.
*Builds:* `InstructionSet::ARMV6` + allocator target plumbing
(the regfile drops into `Allocator_v2`'s per-target tables);
`do_codegen_armv6` across the 42 IR classes; the assemble-and-
static-link object path in place of an object writer. The 2
Int128 stubs stay stubbed until a failing check names them.
*Exit test:* goalc — not the hand driver — compiles the math
slice's GOAL sources; the resulting objects, linked into the
existing check harness, reproduce **Build 7's ALL-PASS on
hardware**. Host gate: the emitted `.s` for the slice diffs
clean (or explainably) against `armv6-backend/out/`.

**Rung 1 — gk-lite: a kernel alive in the harness process.**
*Entry:* the Phase 0 scope §1.2.5 design (written, unbuilt);
upstream `game/kernel` C++ as the reuse base; the harness's
proven boot/log/selector shell to host it.
*Builds:* the minimum C++ runtime — EE-memory block carved from
the app heap, symbol table + type graph constructed from a
build-time data image, `kmalloc` heaps (common heap first),
`new 'static` construction, GOAL `format` routed to the SD log,
a crash handler that preserves the failure log (house style),
listener/socket layer stubbed out entirely. One process: the
harness binary boots its selector as today, plus a GOAL entry
that initialises the kernel.
*Exit test:* on hardware, the kernel boots inside the harness,
constructs its statics, and executes the math slice **through
the kernel's own call path** (symbol-resolved, heap-allocated
arguments — not the harness calling raw functions), logging
PASS per check next to a heap census line (EE block base/size,
common-heap high water). The census line is §3 risk 1's first
measurement.

**Rung 2 — the process model, proven synthetically.**
*Entry:* rung 1's kernel; the scope's porting notes naming the
CPU-specific details (register preservation across suspends,
initial-argument passing, unwinding).
*Builds:* GOAL process creation, per-process stacks inside GOAL
memory, suspend/resume, and throw/catch, in gk-lite — exercised
by synthetic GOAL test processes written for the purpose
(ping-pong suspends across frames, a throw caught across a
process boundary, a process that allocates from its pool and
exits), in the math-slice check tradition.
*Exit test:* the process check section passes on hardware,
every check named in the log. This rung exists to price §3
risk 2 **before** any game code depends on it — the exit
report's warning is that Route-B-style shortcuts handle this
worst; the native back end must prove it handles it at all.

**Rung 3 — first real game code.**
*Entry:* rungs 0–2 green; the decomp sources local.
*Builds:* goalc compiles a named slice of the game's own engine
sources — the kernel-adjacent layer the game itself starts from
(its math/util substrate and the engine basics that need no
level data and no hardware services beyond what gk-lite +
harness stubs provide: display/file/IO calls land on harness
stubs that log and answer minimally). Hardware-facing upstream
services (GS, IOP RPC) are stubbed at the same seams the game
code already abstracts them behind.
*Exit test:* a named real game function executes on hardware
under the kernel with its inputs built from real extracted data
(e.g. the game's own structures constructed from a real DGO's
bytes), its result logged and checked against the value the
decomp/host reference produces for the same input. "Real code,
real data, checked answer" — not a liveness demo.

**Rung 4 — one level, game-side data.**
*Entry:* rung 3; the converter/streaming records (the harness
already turns DGOs into everything the renderer eats).
*Builds:* village1's level data reaches the game's own level
structures. The game's loader is an async IOP RPC stream
(`load-dgo.gc`, streaming-scope §1.4); on this target the
harness's SD loader stands **behind the same interface** — the
game asks, the harness streams from the extracted DGO (offline-
prepared where the live format needs it). The harness renderer
then draws the static scene **from the game's level structures**
instead of its converter bundles — the data source changes, the
draw backend doesn't.
*Exit test:* Sandover's static scene rendered with the game-side
level as its source: drawn census and frame line comparable
against the Build 31 baselines for the same view, discrepancies
named (the game's data path and the converter's disagreeing
would itself be a finding).

**Rung 5 — the game's update loop drives the world.**
*Entry:* rung 4; walk mode's controller/camera as the harness
stand-ins being replaced.
*Builds:* the game's per-frame update runs the level: level
processes alive, placed actors under **game-side** animation
(the game's art-group/joint code replacing the harness's janim
playback), the **game's own camera** replacing the harness
orbit/walk camera, harness pad input feeding the game's input
interface. The player process itself — Jak under the game's own
target/control code — is this rung's stretch form; its floor
form is the game loop iterating with its processes and camera
while the harness still places the player.
*Exit test:* a timed hardware session in the log: the game loop
iterates a named frame count with its own processes, camera and
actors; per-frame logic time is a printed line (this is §3
risk 3's measurement); exit clean through the harness's
teardown discipline.

Beyond rung 5 the programme stops being a ladder and becomes
the game: missions, enemies, eco, the full actor set — priced
by whatever rungs 3–5 measured, and sequenced by Nate.

---

## 2. The interface map — consumed vs replaced, seams named

| Harness system | Verdict | The seam |
|---|---|---|
| **Renderer** (citro3d layer, VIS visgroups + cells + vrun coalescing, per-tree LOD, texcache-fed draws) | **Consumed as the draw backend** through rung 5 | The game's own renderer submits display buckets (tfrag/tie/shrub/merc) to a GS; ours consumes converted bundles. The seam is *data source*, not draw calls: rung 4 swaps the source from converter bundles to game-side level structures; the game's bucket submission itself is **not** re-implemented — the harness renderer stays as the backend behind the level-data interface. If a later phase wants the game's own submission order/effects (envmap pass, time-of-day vertex updates), it plugs in here, priced then. |
| **Streaming / residency** (lavatube slot-arena window, village entry-demand streaming, loader thread on core 2) | **Consumed as the transport; policy replaced later** | The game's model is two level slots, a status lifecycle, and load boundaries in the world (streaming-scope §1.2–1.3). The harness's window/selector policy is a stand-in. Seam: the DGO request interface — the game issues load/display commands, the harness's SD machinery satisfies them (rung 4). The two-slot lifecycle replaces the selector policy when game code starts issuing those commands for real. |
| **Texcache** (demand-driven, LRU, TEXMISS discipline) | **Consumed as-is** | The game's texture system demand-loads tpages into a small VRAM pool, working set rebuilt per frame (streaming-scope §1.5) — the texcache already *is* that shape. Seam: texture demand originates from game-side draws instead of harness draws; no interface change. |
| **VIS / LOD tables** (J3DV trailers, J3TL sidecars) | **Consumed as-is** | They ride the converted geometry. If rung 4's game-side data path carries the same geometry, the same tables index it. PVS (the .VIS leaf layer) stays parked as scoped — it was the game's draw-culling layer, and it becomes *more* relevant, not less, once game code draws; it stays third in the culling order per the vis-lod scope. |
| **Animation** (janim playback, CPU skinning r2 + walk stage, cast tables at retail placements) | **Consumed until rung 5, then replaced** | The harness plays the game's clips with its own evaluator; the game's art-group/joint/process code is the real thing. Seam: per-actor pose evaluation — harness evaluator drives placed actors through rung 4; game-side animation takes over actor-by-actor at rung 5. Skinning (the vertex work) is harness-side either way — the game's code produces poses, ours skins them. |
| **Walk collision** (render-mesh sampling, swept landing) | **Replaced by the real collide mesh** | The collide mesh lives in the level DGO data the converter never extracted; **no extractor exists in-tree** (walk-mode-design §2). The game's physics fills its collide-cache from that mesh — harness sampling cannot serve it. **The extractor's place in the order: a data lane that can land any time from rung 3 onward, and must land before any rung where game physics or player control is judged** (rung 5's stretch form). Walk-mode sampling stays as the harness fallback and as the extractor's cross-check (its anchors were proven against retail placements to ≤0.024 m). |
| **Camera** (orbit + walk follow cam) | **Replaced at rung 5** | The game's camera system is game code; harness cameras are test instruments. Seam: view/projection provision to the renderer — the renderer already takes its frustum from the camera provider (the tour branch arming the frustum in B27 is the precedent). |
| **Entity / actor system** (placement tables, cast lists) | **Replaced — this is the point of "proper"** | Harness placements are frozen retail data the harness animates; the game's entity system spawns, thinks and despawns. Seam: the placement data itself (retail actor records) is the shared input both consume. |
| **Player control** (walk-mode controller, C-stick camera) | **Replaced at rung 5 (stretch)** | Harness input already reads the real devices (circle pad, IRRST C-stick proven B29). Seam: pad state delivered to the game's input interface instead of the harness controller. |
| **Audio** | **Nobody has it** | Untouched by Phase 0 and by the harness (exit report §5). The game's audio is IOP-side in the original; an NDSP back end behind the game's sound interface is a later programme of its own, not a rung here. Named so it is never silently assumed. |
| **Bottom-screen UI / selector / logging** | **Consumed as-is** | Nate's standing UX (quiet screens, status line, log-to-SD) is programme infrastructure, not game surface; the GOAL entry joins the selector like every other mode. |

---

## 3. The honest unknowns — the three largest unpriced risks

**Risk 1 — Kernel + game heaps inside the grant, alongside the
renderer.** The EE block is 32 MB by the original's design and
Build 23 measured ~82.7 MB free at level entry — but that
measurement is the *harness's* residency (full geometry bundles,
texcache, cast). The proper programme holds the renderer's
residency **and** the EE block **and** the kernel's C++ side
**and** two level heaps' worth of game-side level structures
(possibly duplicating data the harness holds in bundle form
until rung 4's source swap retires the duplication). Whether
the sum fits with headroom — and what the game's heap
high-waters actually are on real level data — is unmeasured.
*Cheapest experiment:* rung 1 itself. gk-lite's boot census
(EE block, common-heap high water, free-at-entry printed next
to the harness's own residency lines) prices the kernel's
share for the cost of the first rung; rung 4's load prices the
level share. No separate experiment is cheaper than the ladder's
own first steps — which is an argument for starting them.

**Risk 2 — The process model on ARMv6.** Suspend/resume
register preservation, per-process stacks, throw/catch: named
in the exit report as the deepest untested compiler item, and
the one every shortcut handles worst. If the calling/suspend
conventions the back end assumes cannot carry the game's
process semantics, the discovery is expensive **in proportion
to how much game code already depends on it** — which is why
it is a rung (2) and not a hope. *Cheapest experiment:* the
synthetic process check section of rung 2 — a handful of
purpose-written GOAL processes on hardware, in the exact
format that priced the math slice for ~nothing. Until it runs,
every schedule statement about "the game running" carries this
asterisk.

**Risk 3 — Frame-time composition once real logic runs.** The
pieces are measured and none of them is the sum: SOAK-REAL
1.103 ms is a *math mix*, not game logic; full-cast skin+anim
is ≈5.88 ms (B30, bucket stage out); walk-mode frames average
28.99 ms with 26.4% drawn (B30) before LOD/streaming deltas
B31 is testing now. The exit report's reserve re-derivation
already falsified the naive version (a 5 ms actor/logic reserve
against a then-measured ~14 ms cast delta). What no record
contains: GOAL process overhead per frame, entity think/physics
cost on real actor counts, and how logic time composes with a
culled, LOD'd render frame. *Cheapest experiment:* rung 5's
floor form — game processes alive on a static scene, logic ms
printed per frame. A cheaper preliminary exists and is worth
naming: extend the soak tradition with a **process-mix soak**
(rung 2's synthetic processes, scaled to a plausible actor
count, timed on hardware) — it bounds the process-overhead
term before any real game code exists.

*Named but not top-three:* the 2 stubbed Int128 ops (small,
self-announcing — a failing check names the day); the
FloatMath NaN-construction TODO (bounded, one lowering);
goalc build-time practicality for the full source set (host
cost, parallelisable, U8 in the Phase 0 scope — it can annoy,
it cannot kill); the collide extractor (unbuilt, but its input
format is the DGO the extractor already parses for everything
else — effort risk, not existence risk).

---

## 4. First-rung proposal — the smallest "proper" build

**Working title: PROPER-0** (numbered at dispatch, in the
programme's sequence). One build that proves the ladder's first
step end-to-end: goalc-produced code, running under a kernel,
in the harness, on hardware. Rungs 0+1 with rung 2's cheapest
slice folded in as a check section — because goalc output with
nothing to run it is a host artefact, and a kernel with no
goalc output has nothing to run; either half alone proves
nothing end-to-end.

**Contents**
1. goalc integration per COVERAGE.md's recommended route:
   `InstructionSet::ARMV6` + allocator plumbing + per-class
   `do_codegen_armv6`, emitting `.s` for assembly + static
   link. Target source set: the math slice's GOAL sources
   (the exact corpus Build 7 hand-proved).
2. gk-lite, Phase 0 scope §1.2.5 as written: EE block, symbol
   table + type graph from a build-time image, common heap,
   static construction, format→SD-log, crash handler
   preserving the log, listener stubbed out. Upstream kernel
   C++ reused wherever devkitARM accepts it.
3. The harness gains a **GOAL selector entry** (alongside
   WALK/flight entries; no config swapping, per standing
   rules). Boot path: kernel init → statics → the math slice
   executed **through the kernel's call path** → a three-check
   process section (spawn + suspend/resume across frames;
   throw caught across a process boundary; pool alloc + exit)
   → census lines (EE block, heap high-waters, free-at-entry
   beside the harness residency lines) → clean exit through
   the existing teardown discipline.
4. Log discipline as everywhere in this programme: first line
   self-reports the build number; every check prints its own
   PASS/FAIL line; failures preserve the log (class 67).

**Gate (host/Azahar, before hardware)**
- goalc emits the slice; emitted `.s` diffed against
  `armv6-backend/out/` (identical or every difference
  explained in the worklog).
- The build boots in Azahar if the VM cooperates (the B23–B31
  pattern says it may not; a starved smoke is recorded as such,
  not retried into theatre) — the host gate that must pass is
  the compile/link/census-shape one; hardware is the verdict.

**Card (Nate's run, ~2 minutes)**
Install the CIA from the sdcard zip as usual → launch → pick
the GOAL entry → it runs itself (no input needed beyond the
pick) → START out when the log's final line lands → send
`sdmc:/jak3ds/jakp0-s2-log.txt`. The log decides everything:
kernel boot line, per-check PASS lines, process-section PASS
lines, the census. One photo if anything on screen surprises.

**What it retires if it passes:** goalc integration risk
(rung 0), kernel existence + the first heap numbers (rung 1,
risk 1's first price), and the process model's cheapest
evidence (rung 2's core question, at synthetic scale).
**What it does not claim:** any game code, any level, any
frame-time statement. Those are rungs 3–5, dispatched on this
build's evidence.

---

*Records consulted: phase0-exit-report.md (§§1, 3–6);
armv6-backend/COVERAGE.md; soak-rederived.md; phase1-status.md
(Spike 1/2 sections, Builds 23–31 verdicts); walk-mode-design.md
(§2, collide); streaming-scope.md (§1); vis-lod-scope;
jak-phase0-scope.md (§§0.1, 1.2.5, 1.3). Where a number appears
above, its record is named beside it; where no record exists,
the text says so.*
