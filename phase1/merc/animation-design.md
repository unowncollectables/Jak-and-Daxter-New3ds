# Jak 1 New 3DS — merc skinning & animation design note (Phase 1, animation lane)

Dec 3, 2026. Written BEFORE the Build 9 flight, per the lane brief:
the design and the per-frame cost model come first; the flight then
measures them. Companion documents: `merc-conversion.md` (the J3DM
bundle + census reconciliation), `real-animation-path.md` (how the
real game produces bone matrices, with citations), and
`village1-merc-census.txt` (per-model data from the FR3 itself).

## 1. What the merc data is (from the data, not from memory)

An FR3 level's merc layer is a `MercModelGroup`: one shared vertex
array, one shared index array, and a list of models. Each vertex
(`tfrag3::MercVertex`, 64 B) carries position + normal (bind pose,
model space, game units — the extractor already applied the model's
`xyz_scale`), UV (`st`), RGBA, **3 weights and 3 matrix indices**
(`mats[3]`). The PC skinning shader (`merc2.vert`) blends exactly 3
matrices per vertex; the third weight is NOT implicit — village1's
50,752 emitted vertices have weight sums of exactly 1.0 over the 3
stored weights (converter-checked, max error 0.0000). Draws are
triangle **strips** with `UINT32_MAX` restart markers; the converter
expands them to lists using upstream's own unstrip convention
(`fr3_to_gltf.cpp`: alternating window order + a per-run winding test
against the vertex normals).

Draw accounting follows upstream `Merc2`'s rule: an effect with
`has_mod_draw` renders its `fix_draw` + `mod_draw` (fix draws index
the group vertex array; mod draws index the effect's own
`mod.vertices`, the blerc-modifiable subset); otherwise `all_draws`
on the group array. Full reconciliation against the phase0 census is
in `merc-conversion.md` — headline: 50 models, 44,080 real triangles,
50,752 vertices emitted, every delta explained.

**Bind pose is the raw data.** Vertex positions are in model space at
bind pose: per-bone cluster analysis (`merc_cluster.cpp`) shows the
clusters sitting at anatomical locations (shoulders at ±x, hips low,
head high, feet at y=0 pointing +z). Identity bone matrices therefore
reproduce the model exactly as authored. Skinning is the classic
`p' = Σ w_k · B[m_k] · p`, with `B` = (bone world) × (inverse bind)
in the real game — and since our vertices are pre-bind-pose, our `B`
matrices are defined directly as bind→posed transforms, which is the
same slot in the formula.

## 2. Who is actually in Sandover (village1 merc, from the FR3 names)

Characters: **sage** (Samos, 74 bones), **assistant** (Keira, 93),
**explorer** (58), **farmer** (42, +lod1), **yakow** (33, +lod1),
**sharkey** (13), **evilplant** (15). Props/mechanisms: fishermans-
boat, hutlamp, mayorgears, orb-cache-top, reflector-middle, revcycle
(+prop), ropebridge-32, sagesail, villa-starfish, warp-gate-switch,
warpgate, windmill-sail, windspinner. Scenery shells: the `medres-*`
backdrop models for the neighbouring levels, `water-anim-*` rice
paddy/fountain surfaces, and three 2-triangle camera/oracle quads.

**Jak and Daxter are NOT in the FR3 merc data** — not in village1,
not in GAME.fr3 (checked with the same tool). Their models are drawn
through merc in the real game, but their art groups are not among the
`merc-ctrl` objects the FR3 extractor captures for these levels
(`real-animation-path.md` §2). Getting Jak himself is an art-group
extraction problem (see §5), not a merc conversion problem. Build 9
therefore flies **Samos** — the village's most complex resident
(74 joints, 5,163 tris at lod0, a staff, a bird on his head) and the
character whose in-game default is literally a breathing idle
(`sage-idle-ecorocks-breathe-ja`, sage.gc:13).

## 3. The renderer per frame: CPU skinning (decision + cost model)

Options priced against the standing budgets (33.3 ms locked-30 frame;
~4 ms math allowance with SOAK-REAL measured at 1.103 ms; scope §2.6's
5.0 ms actor/logic reserve inside a 60 fps frame):

**(a) CPU skinning into a dynamic vertex buffer (CHOSEN).**
Per frame, for one character: compose ≤74 bone matrices, then for
each vertex blend ≤3 matrix transforms of position (the flight
shader consumes position/UV/colour only — normals are converted and
carried in the bundle but the current TEV pipeline doesn't light by
them, same as the static layers).

- Bone composition: 74 × ~3 mat4 multiplies worst case ≈ 15k flops —
  noise (<0.01 ms).
- Vertex blend, sage-lod0: 4,156 verts. Influence histogram measured
  from the converted bundle: 61% 1-matrix, 37% 2-matrix, 2%
  3-matrix → ≈1.41 transforms/vertex ≈ 5,850 transforms ≈ 150k
  flops + addressing. (Bone palette size is `max_bones + 1` = 75
  slots for sage — the FR3 field is the maximum index, exactly as
  upstream's `alloc_bones(max_bones + 1)` treats it.)
  Memory: read 4,156 × 52 B (216 KB), write 4,156 × 32 B (133 KB),
  one data-cache flush of the written range per frame.
- **Modelled cost: 0.2–0.5 ms per character per frame** (memory-bound,
  not flop-bound). Build 9 times the skinning call on hardware and
  logs avg/max — the model is falsifiable by the same run that demos
  it. A full Sandover cast (sage + assistant + explorer + farmer +
  yakow ≈ 17k verts) models at ~1–2 ms — inside the 5.0 ms reserve.

**(b) GPU skinning in the PICA vertex shader (DEFERRED, named).**
Bone matrices as uniforms: citro3d's vertex-shader uniform space is
96 vec4s; a 4×3 bone matrix is 3 vec4s → ≤32 bones per pass, and
sage has 74. Workarounds (split draws by bone subset, or 2-pass)
multiply draw calls and state churn; per-vertex index attributes
also need a new shader + vertex format for the whole pipeline.
It is the scaling route if character counts grow past what (a)
prices out, and the J3DM bundle already carries everything it
needs (mats + weights per vertex). Not needed to prove animation.

**(c) What the real game does** (for contrast): GOAL computes bone
world matrices through the cspace hierarchy, then
`bones-mtx-calc` emits camera × bone × bind-pose per bone
(128 B/bone) which the renderer consumes verbatim
(`real-animation-path.md` §1, §3). Our CPU path replaces that whole
chain with our own matrix source (§4); the skinning slot it feeds is
identical in shape.

## 4. Build 9's animation: procedural idle on the real pipeline

FR3 contains **no skeleton**: no joint hierarchy, no parents, no
bind-pose joint transforms, no anim channels (confirmed in
`real-animation-path.md` §2 — the extractor only reads `merc-ctrl`
objects). Real joint-anim playback is therefore impossible from FR3
alone; §5 names the follow-on that unlocks it.

What Build 9 does instead is honest and labelled: **procedurally
composed bone matrices through the real skinning pipeline.** The
joint *identities* are not guessed — sage's joint list by number is
in the GOAL sources (`joint-nodes.gc`, `sage-lod0-jg`, 74 nodes),
and each joint's *pivot* is estimated from the FR3 vertex data
itself: the proximal end of the joint's primary-vertex cluster
(`merc_cluster.cpp` output, units ÷4096 = metres):

| joint | # | pivot (m, model space) | source cluster |
|---|---|---|---|
| Lshoulder | 17 | ( 0.325, 1.540, −0.170) | mat17 inner end |
| Lelbow | 18 | ( 0.576, 1.545, −0.187) | mat18 inner end |
| Lhand | 19 | ( 0.920, 1.533, −0.160) | mat19 inner end |
| Rshoulder | 20 | (−0.272, 1.537, −0.173) | mat20 inner end |
| Relbow | 21 | (−0.613, 1.546, −0.186) | mat21 inner end |
| Rhand | 22 | (−0.911, 1.534, −0.166) | mat22 inner end |
| head (neck) | 5 | ( 0.062, 1.443,  0.068) | mat5 cluster base |
| bird base | 43 | (−0.337, 2.246, −0.293) | mats42–46 centroid |

The staff (joints 35–39) is planted: its clusters run from y=0 to
y≈2.9 m at x≈+1.03 m, passing through the LEFT hand's grip
(mat19 centre y≈1.53 m) — so the left arm is the staff arm and is
kept near-still; the right arm does the visible motion. The bird
(joints 42–46) sits on top of the head at (−0.34, ≈2.3, −0.3).

Per-bone matrix composition (model space, bind→posed):
`B_i = Sway · Breath_i · Chain_i`, where
- **Sway** (all bones): rotation about the ground origin —
  Rz(0.35°·sin(2πt/4.7+1.1)) · Rx(0.5°·sin(2πt/5.9)). Feet sit at
  the pivot, so they don't slide.
- **Breath_i**: for the upper-body set (chest 4, belly 74, head
  group, both arm chains, staff, bird, ponytail): a smooth inhale
  b(t) = ½−½cos(2πt/3.6 s) drives a +1.0 cm rise and a 0.6° chest
  rock about (0, 1.294, 0). Legs/hips/feet stay planted.
- **Chain_i** (arms): cumulative articulation, composed in bind
  space — forearm matrix = R(shoulder)·R(elbow), hand =
  R(shoulder)·R(elbow)·R(wrist), fingers inherit their hand.
  Right arm: shoulder 2.2°·sin(2πt/4.0), elbow +1.5° phase-lagged,
  wrist +1.0°. Left (staff) arm: same form at ¼ amplitude.
  Head group (5–16, 42–48): nod/tilt about the neck pivot,
  1.2°·sin(2πt/6.7) + 0.8°·sin(2πt/5.1); hair/ears/beard/ponytail
  take the same rotation at 1.2× angle with a 0.35 rad lag
  (secondary follow-through); the bird adds its own
  1.5°·sin(2πt/2.3+2.0) about its base pivot.

All angles are small by design: pivot estimates are centimetre-grade,
and at ≤2.5° a centimetre of pivot error is sub-millimetre of skin
error. What this proves is the *pipeline* — bone matrices in,
correctly skinned character out, at a measured per-frame cost. The
choreography is a stand-in and is labelled as such on the test card.

Placement: Samos stands at (32.6, −0.52, −19.2) in the village —
a flat, vertex-dense patch of ground measured from the Build 8
bundle (lowest-vertex spread 0.02 m over 50 verts) — yawed ≈6° to
face the village centre. The flight runs the standard route for
45 s (scene numbers comparable to Build 8), then the camera moves
to ≈5.5 m in front of him for a 45 s close-up orbit (±50°), so the
idle is actually visible. His model→world (yaw + translation) is
applied after skinning, in the same per-frame pass.

## 5. The road to REAL animation (named follow-on, not this build)

From `real-animation-path.md`: the missing data lives in the DGO
art groups — `sage-lod0-jg` (art-joint-geo: joints + parents +
bind-pose matrices) and the `*-ja` elements (art-joint-anim:
`joint-anim-compressed-control` — fixed block + per-frame fixed-point
trans/quat/scale, per-joint control bits). The follow-on lane is:
(1) a DGO art-group extractor for `-jg`/`-ja` (the decompiler
already parses these object types for other tools); (2) a runtime
that mirrors the game's own math — decompress channels, accumulate
transformqs with frame interpolation (additive, sign-corrected,
normalized — joint.gc:358-385), walk the cspace hierarchy
parent-first, emit bone × inverse-bind; (3) feed the SAME skinning
slot Build 9 proves. Data volume is a non-issue (tens of KB per
idle loop compressed; ~3.5 KB/frame raw). The cost is code, and
Build 9's design deliberately keeps the skinning side identical so
the follow-on only replaces the matrix source.

Also carried, named: **blerc** (facial blend shapes in
`effect.mod.blerc`) is converted nowhere yet — faces stay neutral;
**envmap** effects (24 across the layer) render base draws only;
**eye draws** (7 in the layer) bind their `tree_tex_id` like any
other draw in Build 9 — the game's blink-slot texture swapping is a
later refinement.
