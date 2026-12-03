# Spike 1 soak, re-derived — the real per-frame math load of Jak 1

**Date:** Dec 3, 2026 · **Status:** replaces the Round 2 soak mix as the Spike 1 reference load.
**Inputs:** Build 3 hardware timings (hand-written C baseline, New 3DS @ 804 MHz, all 19
families PASS — see `hardware-verdict-builds3-4.md` in this folder and the Build 3 log);
the decompiled game code in the local OpenGOAL clone
(`~/workspace/research_notes/jak-deep/downloads/jak-project`, game code under
`goal_src/jak1/`); the extracted village1 level census
(`~/workspace/jak-3ds-port/phase0/extracted/census/village1.txt`).

**One-paragraph verdict:** the Round 2 soak mix was invented, and it shows — it is
roughly **8× heavier than the real Sandover Village math load**. Priced with the
Build 3 stream timings, the re-derived mix costs **≈1.8 ms/frame typical
(range ≈0.9 ms low – ≈3.3 ms high)** in the C baseline, versus 14.972 ms measured
for the invented mix. The **4.0 ms allowance survives** — but only just at the
honest high end, and its meaning changes: it is a *worst-case cap*, not a typical
budget (typical is ~2 ms). The candidate scoring bands built on the old mix
(PASS ≤3× the C baseline) **do not survive unchanged**: 3× the real typical mix
is ~5.5 ms, which already breaks the 4.0 ms allowance. See §6.

---

## 0. Method, and a check that the pricing method is sound

Every line of the re-derived mix is priced with the Build 3 **stream**
(independent-element) ns/op numbers, summed linearly. Before trusting that,
check it against the one soak we have actually measured: the invented Round 2 mix.

| Round 2 mix line | Count | ns/op | Cost |
|---|---|---|---|
| vector-matrix*! | 20,000 | 304.18 | 6.084 ms |
| matrix*! | 4,000 | 968.71 | 3.875 ms |
| quaternion*! | 8,000 | 95.36 | 0.763 ms |
| quaternion-slerp! | 2,000 | 743.86 | 1.488 ms |
| vector-dot | 10,000 | 61.03 | 0.610 ms |
| vector-cross! | 10,000 | 77.34 | 0.773 ms |
| vector-normalize! | 10,000 | 142.72 | 1.427 ms |
| **Sum** | | | **15.020 ms** |

Measured on hardware: **14.972 ms**. The linear stream-rate model reproduces the
measured soak to within 0.3 %, so pricing a new mix the same way is legitimate.
(The chain/dependent timings are close to the stream timings for most families —
e.g. vector-dot 66.14 chain vs 61.03 stream — except slerp, which is *faster*
chained, 285.06 vs 743.86. Using stream rates is therefore conservative, and for
slerp wildly conservative; there are so few real slerps per frame, §4, that it
does not matter.)

Where the code does not give a hard count, this doc says so, states the
assumption, and carries a low/typical/high range instead of a point number.
Nothing below is presented with more precision than the evidence supports.

---

## 1. Who is actually alive in Sandover Village (village1)

### 1.1 The level's entity list — hard data

`decompiler_out/jak1/entities/village1-actors.json` in the OpenGOAL clone lists
**178 actors** for village1. By type:

| Count | Type | What it is |
|---|---|---|
| 65 | `villagea-part` | particle-emitter placements (see §5.3) |
| 35 | `money` | precursor orbs (pickups) |
| 13 | `hutlamp` | lamps |
| 12 | `med-res-level` | level-transition/resident props |
| 8 | `water-vol` | water volumes (trigger volumes, no skeleton) |
| 7 | `crate` | breakable crates |
| 5 | `yakow` | the yakow herd |
| 4 | `villagea-water` | water surface actors |
| 3 | `mayorgears` | the mayor's windmill gears |
| 2 each | `eco`, `ropebridge`, `windspinner` | vents / bridge / spinners |
| 1 each | `sage`, `assistant`, `explorer`, `farmer`, `oracle`, `fishermans-boat`, `windmill-sail`, `sagesail`, `evilplant`, `sharkey`, `revcycle`, `revcycleprop`, `reflector-middle`, `reflector-end`, `orb-cache-top`, `villa-starfish`, `warpgate`, `warp-gate-switch`, `village-cam`, `camera-start` | named one-offs |

Plus **98 ambients** (`village1-ambients.json`) — sound/ambience triggers with a
bounding sphere and no per-frame math at all.

So of 178 actors, **113 (65 particle placements + 35 orbs + 13 lamps) are not
characters in any sense**, and most of the rest are props. The joint-animated
population is tiny — that is the single biggest fact the invented mix missed.

### 1.2 The three tiers

**Tier A — full joint-animated skeletons** (a `process-drawable` with a
`joint-control`, updated by `do-joint-math!`, §2):

- **Jak** (`*jchar-sg*`, `engine/target/target-util.gc`) and **Daxter**
  (`*sidekick-sg*`, `engine/target/sidekick.gc`) — always present.
- **Sage, Assistant (Keira), Explorer, Farmer** — one each, skeleton groups in
  `levels/village1/sage.gc`, `assistant.gc`, `explorer.gc`, `farmer.gc`. They
  idle in place (leaning, sitting, map-reading cycles per their art groups);
  they do not walk the village, so they cost animation math but almost no
  collision or steering math.
- **5 × yakow** (`levels/village1/yakow.gc`) — graze/walk cycles, wander in
  their pen, are the only NPCs that move and collide regularly.
- **Oracle** (1, idle levitate/bob), **fishermans-boat** (1, idle bob — its
  skeleton is mostly a vehicle for the bobbing motion).

That is **≈12 skeletons** in typical village gameplay.

**Tier B — simple drawable actors with a root transform but no joint tree:**
orbs (35 — spin/bob, and only ones near Jak do any distance work), crates (7),
gears (3), windspinners (2), windmill-sail, sagesail, revcycle + prop, evilplant,
starfish, reflectors, ropebridges, lamps (13), med-res props (12), eco vents (2).
Order **~85 actors**, each costing a handful of vector ops and at most one
root-matrix compose per frame — *if* they update at all; several are static
drawables whose transform is set at spawn.

**Tier C — no per-frame math:** the 98 ambients, 8 water-vol volumes (tested
only when something enters them), warpgate/switch triggers, `camera-start`,
`village-cam`. Zero in the mix.

### 1.3 What is *not* CPU math, however big it looks

The village1 census (`phase0/extracted/census/village1.txt`) reports 3,774 TIE
instance matrices, ~1.36 M background triangles and 50 merc models. On the PS2
all of that is VU1/GPU work; in any sane 3DS port it is GPU work too. It must
**not** be priced as CPU `matrix*!` / `transform-vectors!`. This is exactly
where the invented mix went wrong: 20,000 `vector-matrix*!` per frame is a
*renderer* number dressed up as a *gameplay math* number. The benchmarked
`transform-vectors!` (bulk) family likewise belongs to the renderer budget,
not this soak; it is carried at **0** in the CPU mix below, deliberately.

---

## 2. Per animated character, per frame

Evidence: `engine/common-obs/process-drawable.gc`, method `do-joint-math!`;
`engine/anim/joint.gc`; `engine/anim/joint-h.gc`; `engine/gfx/foreground/bones.gc`.

For each Tier A process, every frame:

1. **Animation decompression / blending.** `do-joint-math!` calls the skeleton's
   `generate-frame-function` (= `create-interpolated-joint-animation-frame`,
   `joint.gc`) with `num-joints + 2`. A `joint-control` has **3 channels**
   (`joint-h.gc`: `channel joint-control-channel 3 :inline`); typically 1 is
   active, 2 during a transition. Per joint per active channel the decompressor
   accumulates a `transformq` (trans + quat + scale) interpolated between two
   frames — priced here as ≈3 `vector+*!`-equivalents per joint (trans lerp,
   scale lerp, quat components lerp; the original does this in VU/microcode
   code — `decompress-frame-data-to-accumulator` and friends are `def-mips2c` —
   but a CPU port pays CPU prices for it).
2. **Quaternion normalize, once per joint.**
   `finalize-frame!` (`joint.gc`): *"dotimes (tqi (- num-joints 2)) …
   (quaternion-normalize! (-> tq quat))"*. Hard-coded in the source: exactly
   one per joint per frame.
3. **Parented compose, once per joint.**
   `do-joint-math!` loops over all `num-joints` node-list entries from index 3
   and calls `cspace<-parented-transformq-joint!` on each (unless a joint has a
   custom `param0` override). The commented-out GOAL source of that function
   (in `joint.gc`) shows what it is: build a rotation matrix from the joint's
   quaternion (the `quaternion->matrix` computation, done with VU outer
   products), scale it, then a full `matrix*!` against the parent bone's
   transform. Priced as **1 × quaternion->matrix + 1 × matrix*! per joint**.
   This is the honest heavy line of the whole frame — see the caveat in §6.3.
4. **Skinning-matrix calc, once per bone.** In `bones.gc`,
   `bones-mtx-calc-execute` / `new-bones-mtx-calc-asm` computes, per bone, the
   final skinning matrix from the bone transform and the camera matrix
   (cf. `cspace-calc-total-matrix!`, `joint.gc`: `matrix*!` of bone transform
   with `*math-camera* camera-temp`). Priced as **1 × matrix*! per joint**.
   (On PS2: VU. In a CPU-baseline accounting it belongs here; a GPU-skinned
   port would move it out — §6.3.)
5. **Root transform.** One `transformq` compose for the process root
   (`cspace<-transformq!` / `matrix<-transformq+trans!` path, plus the
   no-skeleton fallback in `do-joint-math!`), plus alignment/aim joint mods
   on a few joints. Priced per skeleton as ≈1 quaternion*! + 1
   quaternion-normalize! + 1 quaternion->matrix + ~10 assorted vector ops.

### Joint counts — the honest gap

The exact `num-joints` per skeleton lives in the binary `art-joint-geo` data,
**not** in any `.gc` file in the clone, and no extracted joint-count table was
found in the phase0 material. The counts below are therefore **assumptions**,
chosen from the models' visible complexity (humanoid with fingers/face joints
vs. quadruped vs. prop) and stated as ranges. They are the largest single
uncertainty in this doc, and the low/high columns exist because of them.

| Skeleton | Count live | Joints each (assumed) | Joints total (typ.) |
|---|---|---|---|
| Jak | 1 | 55–70 (60) | 60 |
| Daxter (sidekick) | 1 | 25–35 (28) | 28 |
| Sage / Assistant / Explorer | 3 | 35–45 (40) | 120 |
| Farmer | 1 | 30–40 (35) | 35 |
| Yakow | 5 | 18–28 (22) | 110 |
| Oracle | 1 | 8–16 (12) | 12 |
| Fishermans-boat | 1 | 2–6 (4) | 4 |
| **Total** | **≈12 skeletons** | | **≈370 joints** (range ≈300–500) |

**Per-frame joint totals (typical, 370 joints):**
740 × matrix*! (compose + skinning calc), 370 × quaternion-normalize!,
370 × quaternion->matrix, ≈1,100 × vector+*!-equivalents (decompression
blending, 1 active channel typical; a second active channel during transitions
adds ≈370 more — inside the high range).

---

## 3. Collision per frame

Evidence: `engine/collide/collide-cache-h.gc`, `engine/collide/collide-shape*.gc`,
`engine/collide/collide-target-h.gc`, `engine/target/*`.

The collide system is a **single global cache**: `*collide-cache*` holds at most
**100 prims and 461 triangles** (`collide-cache` deftype: `prims
collide-cache-prim 100`, `tris collide-cache-tri 461`; `*collide-cache-max-tris*
460`). Every query first *fills* the cache with background/foreground geometry
near the query volume, then *probes* it. Two consequences:

- No query can ever test more than 100 prims / 461 tris — that is the hard
  ceiling, not a guess.
- Realistically, a fill only pulls in prims whose bounding spheres intersect
  the query box/line-sphere, so a village query tests a small subset.

Who queries in village gameplay, per frame:

| Querier | Queries/frame | Realistic prim tests per query | Notes |
|---|---|---|---|
| Jak (`collide-shape-moving` target control: ground y-probe, wall/sphere sweeps, push-aways) | ~3 (ground probe + sphere fill/probe + edge/ride checks) | 10–30 | the only full collide-shape-moving actor in motion most frames |
| Yakow × 5 | ~1 each, and only while walking (grazing = none) | 5–15 | simple ground/wall checks |
| NPC villagers × 4 | ~0 | — | stationary; their collide shapes are *targets* others test against, not querier |

...[truncated 8530 chars]