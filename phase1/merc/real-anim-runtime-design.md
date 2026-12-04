# Jak 1 New 3DS — real animation runtime design (art-group spike, playback lane)

Dec 3, 2026. Design only — no code. This is the runtime that replaces
Build 9/10's procedural `composeBones()` with playback of REAL
extracted clips through the SAME, hardware-proven CPU skinning slot
(`bones[128][16]` palette → `skinopt_palette` → bucket loops in
`phase1/spike2-b10/source/main.c` + `phase1/merc/skin/skin_opt.h`).
It mirrors the game's own chain, as cited in
`real-animation-path.md`: joint-control channel → interpolated
joint-animation frame (additive transformq accumulation) → cspace
walk → bone × bind-pose skin matrices. The extractor lane's output
format is called **J3DA** here; this document is its runtime-side
contract. The pilot clip is Samos's default,
`sage-idle-ecorocks-breathe-ja` (`goal_src/jak1/levels/village1/sage.gc:13`),
on `sage-lod0` (74 jg joints, 71 real joints, 75 palette slots).

Conventions used throughout: harness matrices are row-major
`float[16]`, column vectors, `v' = M·v`, `mMul(o,a,b)` = a·b with b
applied first — exactly as in `main.c`. GOAL stores matrices
transposed relative to this (translation in the 4th *vector*, not the
4th column); every GOAL product cited below is stated in harness
order, which is the transpose of the GOAL text order. The J3DA
extractor owns that transposition, once, at export (§1.3).

---

## 1. Inputs — the J3DA contract, and the units question resolved

### 1.1 Skeleton section (one per character model)

Per jg joint, in jg order, `p = 0..73` for sage-lod0:

| field | type | source / rule |
|---|---|---|
| `name` | string | joint name (`mspace-h.gc:19`); debug/log only, never matched at runtime |
| `parent_bone` | i8 | bone index of the parent node: `joint.parent.number + 1`, or 0 when the joint has no parent (`process-drawable.gc`, `make-nodes-from-jg`). Nodes 1 (align) and 2 (prejoint) are parented to node 0 explicitly there, overriding whatever the jg says |
| `inv_bind` | float[16] | `joint.bind-pose`, normalised per §1.3 |

Runtime invariants the loader **validates** (reject → fallback, §5):
`parent_bone[b] < b` for every bone `b ≥ 1`, and palette slots
needed = jg joints + 1 (node 0) = 75 for sage, which must equal
the J3DM model's `max_bones + 1`.

### 1.2 Clip section (one per animation)

Header: `name`, `num_frames`, `speed` (f32, the
`art-joint-anim.speed` field, `art-h.gc:112-122`),
`mat_src[2] ∈ {FIXED, FRAME}` — the provenance of frame matrices
0 and 1, resolved by the extractor from `matrix-bits`
(`joint-anim-compressed-hdr`, `art-h.gc:51-55`). The bit semantics
are *inverted between the two decompressors* — `decomp-fixed`
takes the matrix when the bit is **clear** (`joint.gc:209,213`),
`decomp-frame` when it is **set** (`joint.gc:291,295`) — so J3DA
stores the resolved provenance, never the raw bits.

Body, mirroring the game's fixed/frame split exactly:

- **Fixed block** (once): 71 transformqs (48 B each: trans vec4,
  quat vec4, scale vec4 — the `transformq` layout,
  `transformq-h.gc:12`; w lanes are padding, see §2.3), plus matrix
  0 and/or 1 (64 B each) **iff** the corresponding `mat_src` is
  FIXED.
- **Per frame** (`num_frames` ×): 71 transformqs, plus matrix 0
  and/or 1 iff the corresponding `mat_src` is FRAME.

**Zero-fill rule (extractor obligation).** In the game, each
transformq *component* (trans / quat / scale, selected per joint by
the hdr control bits, `joint.gc:225-356`) is read from exactly one
of fixed or frame data. J3DA keeps the storage dense by zeroing,
in each frame, every component that comes from fixed, and zeroing,
in fixed, every component that comes from frames. The runtime then
never branches on control bits: it always adds fixed + frame[n] +
frame[n+1] (§2), and the zeros contribute nothing. One exception:
a joint whose quat comes from *nowhere* (no fixed quat, no frame
quat) must be given the identity quat (0,0,0,1) in fixed — this is
`decompress_anim`'s own fill rule (`fr3_to_gltf.cpp`, the
`quat_frames` fill loop) and it prevents a normalize-by-zero in
§2.3. The same fill applies to trans (0,0,0) and scale (1,1,1).

### 1.3 Units — RESOLVED

Jak's internal length unit is 1/4096 m. Three data streams meet in
the skin matrix, and each arrives in metres by a different route:

1. **Transformq translations (clip data) — already metres in
   J3DA.** The game's decompressor works in game units (little
   trans = s16 × 4, big trans = raw f32; `joint.gc:225-276`). The
   reference decompressor converts on the way out: s16 ×
   `4/4096`, f32 ÷ 4096 (`fr3_to_gltf.cpp:1214,1259-1261`
   `decompress_anim`). Quats are s16 × 2⁻¹⁵
   (`0.000030517578125`), scales s16 × 2⁻¹² (`0.000244140625`) —
   both dimensionless, no unit question. The J3DA extractor applies
   exactly these scales; the runtime applies **none**.
2. **Bind-pose matrices (skeleton) — stored ×4096, unscaled once
   at export.** `joint.bind-pose` translations are in game units.
   The reference exporter divides them out and nothing else:
   `unscale_translation` divides only the three translation
   components by 4096, leaving the 3×3 untouched
   (`fr3_to_gltf.cpp:20-27`, applied at `:1184`). J3DA does the
   same, plus the §0 transposition into harness order. The runtime
   applies **no** scaling to bind poses.
3. **Merc vertex positions (J3DM) — already metres.** The FR3
   extractor multiplies unpacked positions by the merc-ctrl
   header's `xyz_scale` (`extract_merc.cpp:1193-1197,1740`), and
   our converter then divides by 4096 (`fr3_to_j3dm.cpp:10,83`:
   "Positions are emitted in METRES (FR3 game units / 4096)").
   Measured check: sage-lod0's J3DM y range is 0..2.98 m — a
   ~3 m character with staff, in metres, not 12,217 game units
   (the census bbox, `village1-merc-census.txt`, is pre-division).

**Why `skin = boneWorld × inv_bind` is then consistent.** At bind
pose, the cspace walk (§3) with the actor root at identity produces
`boneWorld[b]` = the joint's bind world transform, in metres
(all transformq translations metres, rotations/scales
dimensionless). `joint.bind-pose` **is** the inverse of that
transform — this is the lead's pinned fact, and it is confirmed by
two independent uses in the sources, which is worth stating
because the extractor's C++ field name (`bind_pose_T_w`,
`common_formats.h:16`) reads like the *forward* transform:

- `new-bones-mtx-calc-asm` computes skin = bone.transform ×
  bind-pose (`bones.gc:361-383`); at bind pose this must be
  identity for the authored mesh to render undeformed, which
  holds iff bind-pose = (bind world)⁻¹.
- The glTF exporter stores `bind_pose_T_w` *directly* as glTF
  `inverseBindMatrices` (`fr3_to_gltf.cpp:1175-1199`,
  `make_inv_matrix_bind_poses`) and computes glTF node locals as
  `bindp · inverse(bindc)` (`:1666-1670`), which equals the correct
  local transform `Wp⁻¹ · Wc` iff the stored matrix is `W⁻¹`.

So: metres × metres⁻¹-style product, dimensionless result applied
to metre vertices — `skin[b] · p` is in metres, in model space,
exactly what the Build 9/10 slot already consumes. No per-frame
unit work anywhere.

**Frame matrices 0/1** are the one place the reference
decompressor does *not* unscale (it never exports them as
transformqs). Their translations are game units in the raw data;
the J3DA extractor must apply the same ÷4096 to their translation
components (and the §0 transposition) at export. Runtime treats
them as metres, like everything else.

---

## 2. Channel player — one channel, looping, the game's accumulation

Scope: exactly one `joint-control-channel`, command `push`,
`frame-interp` (channel blend weight) = 1.0, full-body (no
group sub-range — §6). This is the configuration
`initialize-skeleton` seeds for the default anim
(`process-drawable.gc:370-390`).

### 2.1 Frame advance and time source

State: one float, `frame_num`, persistent across frames.

- Per presented frame: `frame_num += dt_seconds × speed × 60`,
  where `dt_seconds` is **the harness's own measured frame
  interval** — the same `svcGetSystemTick()` delta `main()` already
  accumulates into `t` (`main.c`, main loop). The harness is
  vsync-driven (`C3D_FRAME_SYNCDRAW`), so dt is ~16.7 ms at 60 fps
  presentation, ~33.3 ms at the locked-30 rate; the clip advances
  by *wall time*, not by rendered-frame count, so it plays at its
  authored rate at either frame rate. This mirrors the game's
  `num-func-+!` / `num-func-loop!`: `frame-num += inc × speed ×
  time-adjust-ratio` per 1/60 s game tick
  (`process-drawable-h.gc:38-56`), and the clip's framerate is
  `speed × 60` (`decompress_anim`, `fr3_to_gltf.cpp:1237`).
- Effective rate stored in J3DA: if `speed ≤ 0`, the reference
  decompressor falls back to 30 fps (`speed > 0 ? speed×60 : 30`);
  the runtime uses the same rule (effective speed 0.5).
- **Loop wrap** (`num-func-loop!`, `process-drawable-h.gc:46-56`):
  duration `D = num_frames − 1`; after incrementing,
  `frame_num -= floor(frame_num / D) × D`, landing in [0, D).
  Negative increments are handled by the game's add-a-duration
  trick; our increments are always positive, but the formula is
  implemented as written.
- **End clamp** (`build-requests!`, `joint.gc:135-165`): with
  `base = (int)frame_num`, `frac = frame_num − base`: if
  `base ≥ num_frames − 1`, set `base = num_frames − 1, frac = 0`.
  Combined with the wrap, `base + 1 ≤ num_frames − 1` whenever
  `frac > 0`, so frame[n+1] is always in bounds. There is **no**
  interpolation across the loop seam — the game cuts from the last
  frame back to frame 0; looping clips are authored to match.
  We reproduce the cut, not a seam blend.

### 2.2 Accumulation (per presented frame)

Mirror of `init-frame!` → `process-request!` → `finalize-frame!`
(`joint.gc:168-176, 358-385`) for a single request of amount 1:

1. Zero the accumulator frame: 2 matrices (128 B) + 71 transformqs
   (71 × 48 B).
2. Add the **fixed** block at amount **1.0**.
3. Add **frame[base]** at amount **(1 − frac)**.
4. If `frac ≠ 0`, add **frame[base+1]** at amount **frac**.
   (Skipped entirely when frac = 0, as in `process-request!` —
   this also halves nothing else; it is a fidelity detail, the
   contribution would be zero anyway except for the hemisphere
   test in step 2.3, which must NOT run for a zero-weight quat.)
5. Finalize (§2.3).

"Add" is per component, exactly as `decomp-fixed`/`decomp-frame`
do it: `acc.trans += amount × src.trans`,
`acc.scale += amount × src.scale`, and for quats §2.3. It is a
weighted sum of transformqs — **not** slerp, not matrix lerp.
Multi-channel blending in the real game falls out of running
several requests into the same accumulator; with one channel at
amount 1 the weights sum to 1 per component (fixed and frame
components are disjoint by §1.2's zero-fill rule).

### 2.3 Hemisphere correction and finalize

Per quat contribution, in contribution order (fixed, frame[n],
frame[n+1]) — `joint.gc:254-271` and `:330-347`, identical in both
decompressors:

```
dot = dot(src.quat, acc.quat)          // against the RUNNING accumulator
if (dot < 0) src.quat = -src.quat      // same hemisphere before adding
acc.quat += amount × src.quat
```

Note the first contribution tests against the zeroed accumulator:
dot = 0, not < 0, no flip — the fixed quat (or frame[n]'s, if the
joint has no fixed quat) sets the hemisphere for the rest. This
ordering is observable and is preserved.

Finalize (`finalize-frame!`, `joint.gc:379-389`): for each of the
71 transformqs, set `trans.w = scale.w = 1` (storage hygiene only;
the runtime ignores w lanes) and **normalize the quat**
(`quaternion-normalize!`). Trans and scale are NOT normalized or
clamped — they are weighted sums and are used as-is.

### 2.4 The two frame matrices under the same blend

Matrices do not accumulate like transformqs in a different way —
they use the identical additive mechanism, one level up:
`add-scaled-matrix!` (`joint.gc:194-196`) is a 16-element
`dest[i] += scale × src[i]`, called by `decomp-fixed` /
`decomp-frame` for matrices 0 and 1 with the same amounts as the
transformqs (fixed × amount, frame[n] × amount(1−frac),
frame[n+1] × amount·frac). So the runtime blends matrices with
exactly the §2.2 weights, element-wise, from whichever source
`mat_src` names (the other source contributes zeros / is absent —
for matrices the extractor simply omits the non-source copy,
§1.2). No orthonormalization afterwards: the game doesn't do any,
and a weighted sum of two near-rigid matrices at frac∈[0,1] is
what the game itself feeds the cspace walk. (Contrast §6, node 1:
the *align* path blends matrices by `matrix-lerp!` instead — a
different consumer of the same data.)

---

## 3. Cspace walk — accumulator frame → `bones[]` skin palette

Outputs into the existing `static float bones[MERC_MAX_BONES][16]`,
in **model space** (actor root at identity — §3.1). Index map
(lead-pinned, consistent with `mspace-h.gc:49-57` and
`make-nodes-from-jg`): jg joint `p` ↔ bone `p+1`; frame transformq
`k` (0-based) ↔ bone `3+k`; frame matrices 0/1 → bones 1/2.

### 3.1 Bone 0 — actor root, and the W fold

In the game, node 0 has no joint; its `param0` is
`cspace<-transformq!` with `param1` = the actor's root transformq
(`make-nodes-from-jg`, `process-drawable.gc:122-136`), and
`do-joint-math!` calls it first, separately from the frame data
(`process-drawable.gc:246-248`): bone 0 = root transformq →
matrix. It is placement, not animation.

In the harness, placement already lives in exactly one place:
`skinMerc()` builds `W = T(SAGE_POS) · Ry(SAGE_YAW)` and
`skinopt_palette` folds it into every palette entry
(`pal[i] = W · B[i]`). Therefore:

> **boneWorld[0] := identity.** The runtime's whole walk is in
> model space; W applies placement once, in the palette fold,
> exactly as in Builds 9/10. Baking placement into bone 0 as well
> would double-apply it. `skinopt_palette`, `skinMerc`, and the
> bucket loops stay byte-identical (§5).

### 3.2 Bones 1 and 2 — the frame matrices

Both nodes are parented to node 0 (`make-nodes-from-jg` sets
`parent` = node 0 for both). Their treatment differs, and the
difference is in the sources:

- **Bone 2 (prejoint, jg joint 1).** `param0 =
  cspace<-parented-matrix-joint!`, assigned in
  `make-nodes-from-jg` itself (`process-drawable.gc:143-147`), and
  `do-joint-math!` calls nodes 1–2's `param0` with a pointer to
  frame matrix 0 / 1 respectively (`process-drawable.gc:249-253`).
  `cspace<-parented-matrix-joint!` (`joint.gc:1139-1141`) computes
  `bone.transform = M · parent.bone.transform`. Harness form:
  **boneWorld[2] = boneWorld[0] · M1 = M1** (boneWorld[0] = I),
  where M1 is the §2.4 blended matrix 1.
- **Bone 1 (align, jg joint 0).** The default skel template is
  `((align root #f) (prejoint root cspace<-parented-matrix-joint!))`
  (`process-drawable.gc:120`): the align node's `param0` is
  **#f** — in the stock `do-joint-math!` loop its call is skipped
  and frame matrix 0 is *not* consumed there. Bone 1 is written
  instead by the align machinery when the actor installs it:
  `align-control`'s `compute-alignment!` (`aligner.gc:9-77`) sets
  node 1's bone from the channel matrices via
  `matrix-from-control!`, whose single-channel case
  (`matrix-from-control-channel!`, `joint.gc:981-1004`) clamps
  frame-num and blends the two bracketing matrices with
  **`matrix-lerp!`** — a plain element-wise lerp at frac, *not*
  the §2.4 additive accumulation, and not parented at that point
  (alignment then works from the resulting world-ish transform).

  **Design decision for Build 11:** boneWorld[1] =
  boneWorld[0] · lerp(M0[base], M0[base+1], frac) — i.e. the
  align-control's lerp semantics for the matrix itself, composed
  under the root like its sibling. Rationale: Samos's idle is a
  stationary breathe; he does not locomote, so the align channel
  carries at most a small root sway, and both candidate semantics
  (this, or identity) differ only by what M0 actually contains.
  The extractor lane is asked to **report M0's deviation from
  identity** for the pilot clip at J3DA build time; if M0 is
  identity within float noise, the choice is moot and this section
  collapses to boneWorld[1] = I. If it is not, the lerp form is
  the one with a source behind it. Flagged as open item O-2 (§6).

### 3.3 Bones ≥ 3 — transformq walk

For node `b = 3..74`, joint `p = b − 1`, transformq `k = b − 3`:

1. **Local matrix** from the finalized transformq via
   `matrix<-transformq!` (`engine/math/transformq.gc:171-199`):
   build R from the quat (`quaternion->matrix`), apply scale by
   multiplying each basis row of R by the corresponding scale
   component, set translation = trans:
   `local[i][j] = R[i][j] × scale[i]` for the 3×3,
   `local[i][3] = trans[i]`, bottom row (0,0,0,1).
   **[Correction, Build 11 implementation:** an earlier draft of
   this section also stated a "closed form" `T · R · diag(scale)`
   (column-scaling, `scale[j]`). That form is wrong: the GOAL
   source scales each basis *row* vector by one scale component
   (`.mul.x.vf` per row in `matrix<-transformq!`), which is the
   `scale[i]` form above. The shipped runtime and the host
   validator both use `scale[i]`. Immaterial for the pilot clip
   (its scales are ≈1) but load-bearing in general.**]**
2. **World**: `boneWorld[b] = boneWorld[parent_bone[b]] ·
   local[b]`, evaluated in **increasing bone index order**.
   Parent-before-child is guaranteed structurally: a joint's
   parent always precedes it in the jg array — the extractor's
   own reader resolves parents through a map of *already-seen*
   joints and asserts `joint.number == index`
   (`extract_joint_group.cpp:20-46`), `make-nodes-from-jg` derives
   every node's parent as `joint.parent.number + 1` < its own
   node index, and `do-joint-math!` itself walks nodes in index
   order (`process-drawable.gc:254-262`). The J3DA loader's
   `parent_bone[b] < b` validation (§1.1) re-checks it on our
   side.
3. **Skin**: `bones[b] = boneWorld[b] × inv_bind[b − 1]` for
   `b ≥ 1` — the game's `new-bones-mtx-calc-asm` step
   (`bones.gc:361`: skin[i+1] = bones[i+1].transform ×
   joints[i].bind-pose), minus the camera premultiply, which the
   harness never had (the palette fold applies W; the camera is a
   shader uniform). Bones 1 and 2 take the same step with the
   align/prejoint bind poses (joints 0 and 1).

### 3.4 Palette slot 0

In the game, `new-bones-mtx-calc-asm` loops `i = 0..count−2` and
writes output slots **1..count−1** — pris-mtx slot 0 is never
written by it. Our palette slot 0 must still hold *something*,
because `skinopt_palette` folds W into every slot the layout can
reference. Measured on the actual bundle (this design pass,
parsing `village1-merc.j3dm` with the loader's own layout):
**sage-lod0 vertices reference 68 distinct mats values with
nonzero weight, minimum 3, maximum 74** — slots 0, 1 and 2 are
never referenced (slots 1–2 are still computed above: bone 2 is
node 3's parent, so the walk needs it regardless). Design:
**bones[0] := identity**, so slot 0 skins as pure W if any future
model references it — the sane port choice where the game itself
leaves the slot undefined. (Per-model re-check of the minimum
referenced mat is a one-line loader assertion when the cast
expands; see §6.)

---

## 4. Price — per-frame CPU cost and per-clip memory

All counts for sage-lod0: 71 transformqs, 74 walk nodes, 75
palette slots. A mat4 multiply is 64 mul + 48 add = 112 flops.

### 4.1 Playback math (the new work)

| stage | work | flops |
|---|---|---|
| Zero accumulator | 2×16 + 71×12 floats | (884 writes) |
| Blend transformqs | 71 tq × 3 contributions × 27 (trans 6 + scale 6 + quat: dot 7 + scaled-add 8) | ≈ 5,750 |
| Blend matrices 0/1 | 2 × 3 contributions × 32 (`add-scaled-matrix!`) | ≈ 190 |
| Finalize | 71 × (quat dot 7 + normalize ≈ 4 mul + 1 div/sqrt) | ≈ 800 + 71 div |
| transformq→matrix | 74 × ≈ 40 (quat products ≈ 27 + scale 9 + trans copy) | ≈ 2,960 |
| Cspace walk | 74 × 112 (mat4 × mat4) | ≈ 8,290 |
| Skin (boneWorld × inv_bind) | 75 × 112 | ≈ 8,400 |
| **Total new math** | | **≈ 26,400 flops + 71 divides** |

(The palette fold, 75 × 36 ≈ 2,700 flops, already exists in
Build 10 and is inside its measured number below.)

Working set: two clip frames (2 × 3,536 B) + fixed (3,536 B) +
accumulator (3,536 B) + boneWorld (75 × 64 B) + skin palette
(75 × 64 B) ≈ 24 KB — L1/L2-resident, no streaming. This is the
opposite profile from vertex skinning: flop-and-latency bound on
a tiny footprint, not memory bound.

**Calibration.** Build 10 hardware (lead-measured): compose +
skin + flush = **0.93 ms** for 4,156 verts ≈ 5,850 vertex
transforms plus a 49.9 KB buffer flush — i.e. the device does
~150k flops of *streaming* work, with all its stalls, in under a
millisecond. Our 26.4k flops are scalar VFP on resident data;
even at a pessimistic 10 cycles/flop effective (dependent chains,
loop overhead, the 71 divides) that is ~265k cycles ≈ **0.33 ms**;
at a realistic 3–5 cycles/flop, **0.10–0.17 ms**. Planning number:
**0.15 ms per character per frame, 0.35 ms worst case.**

### 4.2 Verdict vs budgets

Budgets (`animation-design.md` §3): ~4 ms math allowance
(SOAK-REAL measured 1.103 ms of scene math), 5 ms actor reserve,
33.3 ms locked-30 frame (16.7 ms at the 60 goal).

- **One character (Samos):** playback 0.15 ms + skin 0.93 ms ≈
  **1.1 ms total** (≤1.3 worst case) — inside the 4 ms math
  allowance with ~3.7× headroom, and ~22% of the actor reserve.
  The playback math is ~16% of the skinning it feeds.
- **Full 5-character Sandover cast** (sage + assistant +
  explorer + farmer + yakow, ≈17k verts, `animation-design.md`
  §3): playback scales with joint count (cast total ≈ 312 walk
  nodes vs sage's 75 → ≈ ×4.2) ≈ **0.65 ms** (≤1.5 worst case);
  skinning scales with verts ≈ 0.93 × 17/4.156 ≈ **3.8 ms**.
  Total ≈ **4.5 ms nominal — inside the 5 ms actor reserve, but
  the headroom is ~0.5 ms and it is the *skinning*, not the
  playback math, that consumes it.** At locked-30 this is
  irrelevant (33.3 ms frame); at the 60 fps goal the cast would
  need the skinning lever (fewer verts / LOD), not a cheaper
  player. Playback is never the binding constraint at any cast
  size this level contains.

### 4.3 Load-time memory per clip

Per the §1.2 layout, per frame: 71 × 48 B + 2 × 64 B =
**3,536 B** (worst case, both matrices per-frame; FIXED-sourced
matrices are stored once instead). Plus the fixed block, one more
3,536 B worst case, plus the skeleton section
(74 × (64 B inv_bind + parent/name overhead) ≈ 5–6 KB):

| clip length | clip bytes | + fixed + skeleton |
|---|---|---|
| 50 frames | 176,800 B (172.7 KiB) | ≈ 185 KiB total |
| 100 frames | 353,600 B (345.3 KiB) | ≈ 360 KiB total |

Five characters × one idle each ≈ under 2 MB — a non-issue on
New 3DS, matching `real-animation-path.md` §4's estimate. No
streaming: the whole clip is resident; per-frame reads are the
two bracketing frames only.

---

## 5. Integration — Build 11 as a clean A/B against Build 10

Exactly one thing changes: **where `bones[]` comes from.**
Everything downstream of `bones[]` is byte-identical, so
`skin_total_avg` remains the comparison number (it will now
include playback math — that inclusion is the measurement
Build 11 exists to make).

In `phase1/spike2-b10/source/main.c` (renumbered BUILD_NUM 11):

1. **Replaced:** `composeBones(float t)` →
   `static void animComposeBones(float dt_seconds)`, same
   destination (`static float bones[MERC_MAX_BONES][16]`), same
   call site inside `drawMerc()`'s timed region. Internals:
   advance `frame_num` (§2.1) → accumulate (§2.2/2.3) → walk
   (§3) → write skin matrices. The procedural pivots/angles
   block goes away with it.
   Fallback, in house style (never a black screen / never no
   character): if the J3DA file is missing or fails validation,
   `animComposeBones` calls the retained procedural
   `composeBones(t)` and the log says so (item 4).
2. **Added:** a J3DA loader beside `loadMerc()` —
   `static bool loadAnim(void)`, reading
   `sdmc:/jakp0/sage.j3da` (filename is the extractor lane's to
   confirm), called from `main()` immediately after `loadMerc()`.
   It fills: joint table (parent_bone[], inv_bind[]), clip
   (fixed block, frame array, num_frames, speed, mat_src[]), and
   cross-checks joint count against `merc_bones` (§1.1). New
   header-only unit `anim_runtime.h` (player + walk, shared with
   a host bench exactly as `skin_opt.h` is shared with
   `bench_skin.c`) is preferred over growing main.c's body; the
   loader itself stays in main.c with the other loaders.
3. **Byte-identical, do not touch:** `skin_opt.h`, `skin_asm.s`,
   `skinopt_palette` / bucket calls and the W construction in
   `skinMerc()`, the J3DM loader and layout conversion, camera
   route/phases, scene/texture loaders, config parsing, and the
   timing instrumentation — `drawMerc()` still times
   compose+skin+flush as one region and accumulates the same
   `skin_win_*` / `skin_tot_*` counters feeding the same log
   lines.
4. **Log changes are additive only:** one header line after the
   merc line, e.g.
   `anim source=real clip=sage-idle-ecorocks-breathe-ja frames=N speed=F bones=75`
   or `anim FALLBACK: sdmc:/jakp0/sage.j3da not loaded -- procedural idle (setup issue, not a renderer failure)`,
   mirroring the existing merc/texture fallback lines. STAT/FINAL
   formats unchanged.

Host-side verification before the flight (cheap, falsifiable):
(a) **Bind-pose identity check** — feed the walk a synthetic
frame whose locals reproduce bind pose; skin must come out
identity to float noise (catches transposition, scale-order, and
units errors in one shot). (b) **Accumulator check** — at
frac = 0 the output transformqs must equal fixed + frame[base]
exactly (bit-level, same expression shapes). (c) M0 deviation
report (§3.2) printed by the extractor, read before the flight.

---

## 6. Risks / open items

- **O-1 blerc (named, out of scope).** Clips carry blerc data
  (`art-joint-anim.blerc-data`, `art-h.gc:40`; per-frame
  blend-shape bytes ride along in the compressed control and
  surface as `decompress_anim`'s `blend_shape_data`). They drive
  the merc effects' `mod.blerc` targets — facial expressions.
  This runtime ignores them: **faces stay neutral**, exactly as
  in Builds 9/10. J3DA may carry the bytes opaquely for a later
  lane; the player neither reads nor prices them.
- **O-2 align node (bone 1) semantics.** §3.2's lerp-and-parent
  choice vs the stock game's align-control path: the sources
  show *what* `compute-alignment!` computes but not whether
  sage's process (a `process-taskable`) installs an align-control
  for this idle, and the M0 content of the pilot clip is not yet
  measured. De-risk order: extractor's M0-deviation report →
  if non-trivial, a host A/B of the two bone-1 forms against the
  OpenGOAL PC build's bone dump for the same clip. Bounded to
  one bone's sway; cannot break the rest of the walk.
- **O-3 eye draws.** `art-joint-anim.eye-anim-data`
  (`merc-eye-anim-block`, `art-h.gc`) drives the game's eye
  texture swapping (`eye.gc`); J3DM draws carry `eye_id` but
  Builds 9/10 bind `tree_tex_id` statically. Real playback does
  not change this: eyes render, blinking does not happen.
  Separate refinement, named in `animation-design.md` §5.
- **O-4 clips whose matrices come from frames, not fixed.**
  Handled by design (`mat_src`, §1.2/§2.4) and priced at the
  worst case in §4 — but the pilot clip's actual provenance is
  unmeasured. If sage's idle has both matrices FIXED, per-frame
  storage drops by 128 B/frame and the matrix blend reads the
  same fixed matrices every frame (still accumulated, per the
  game). No runtime branch changes either way.
- **O-5 partial-body channels.** The game's channels support
  group sub-ranges (`joint-control-channel` group-sub-index /
  group-sub-size, `joint-h.gc:37`) and a 3-channel blend tree.
  This design is one full-body channel — sufficient for a
  standing idle, insufficient for locomotion + upper-body
  layering. The accumulator design (§2.2) extends to it
  unchanged (more requests, same math); the J3DA clip format
  does not need to change, but the player API in §5 is written
  for one channel and will need the multi-request form then.
- **O-6 prejoint/align at non-idle clips.** §3.2's treatment is
  calibrated for a standing idle (no root locomotion, no
  alignment updates). A clip with real root motion exercises
  M0/M1 far harder; revisit O-2 before playing one.
- **O-7 slot-74 loop bound in the game's asm.**
  `new-bones-mtx-calc-asm` as decompiled writes slots
  1..count−1 with count = num-joints + 3 (`bones.gc:361`,
  `real-animation-path.md` §1) — for sage that arithmetic lands
  one short of slot 74, which sage's vertices *do* reference
  (§3.4). The game's merc DMA path maps matrix numbers through
  per-fragment `mat-dest-data`, so the asm bound and the FR3
  index space are not directly comparable; regardless, this
  runtime computes **all** slots 1..74 from the jg, and
  Builds 9/10 already proved on hardware that a mats-indexed
  palette renders sage correctly. Noted so nobody "fixes" our
  walk to match the asm bound.
- **Contradiction check vs the lead's pinned facts: none that
  overturn a fact.** Two were chased and resolved in the text:
  the bind-pose naming trap (§1.3 — the pinned inverse-bind
  reading is the only one consistent with both in-source uses),
  and bone 1's provenance (§3.2 — the pinned "frame matrices
  0/1 → bones 1/2" holds for bone 2 by direct assignment; for
  bone 1 the frame matrix reaches the bone through the align
  path with lerp, not accumulation, semantics — a refinement of
  the pinned fact, flagged here rather than silently smoothed
  over). Everything else — index maps, decompression scales,
  accumulation order, hemisphere correction, finalize
  normalize, parent rule — matched the sources as pinned.

## 7. Implementation findings (Build 11, measured — supersedes where noted)

The extractor landed (`phase1/artgroup/`, J3DA format) and the pilot
runtime shipped in Build 11. Measured resolutions:

- **O-7 CLOSED.** `merc-ctrl.num-joints` for sage = **72**
  (= jg length 74 − 2), not the 71 estimated in
  `real-animation-path.md` §4. With 72, `do-joint-math!` covers
  nodes 3..74 and the palette writes slots 1..74, belly included.
  No off-by-one exists in the game's chain.
- **O-2 / O-4 / O-6 RESOLVED BY MEASUREMENT, against §3.2's design.**
  All five sage clips have `matrix_bits = 0`, and their fixed-block
  frame matrices are **M0 = M1 = diag(1.5, 1.5, 1.5, 1)** —
  constant, no rotation or translation (contrast: sagesail's are
  identity). The host A/B (`validate_sage_anim.py`) is decisive:
  applying M1 at bone 2 as §3.1/§3.2 designed makes the skinned
  pose exactly 1.5× the bind height (4.492 m vs 2.983 m) and tears
  the left hand 1.6 m off the staff; **bones 1/2 = identity**
  yields the coherent authored pose at every phase (height
  2.995 m, staff planted at y = +0.009 and vertical, Lhand 22 cm
  from the staff head, per-phase motion ≤ 7 cm). The clip's
  transformq translations independently match the bind locals at
  ratio ≈ 1.000 (chest/head/hips), so the clip is authored in
  unscaled space and no cancellation exists in the data. The port
  runtime therefore keeps M0/M1 **out of the skinned walk
  entirely** (bones 1/2 identity; §3.2's lerp(M0) bone-1 form is
  superseded). What the game itself does with these matrices —
  they feed the align/prejoint cspaces, whose real consumer is
  actor placement, not body deformation — remains an open
  game-fidelity question, recorded in `phase1/lane-anim-worklog.md`;
  it does not block playback. Revisit before any clip whose
  matrices are non-constant (none of sage's are).
- **Placement is data, not noise.** `main` and the prop joints
  parented to prejoint (staffMAIN family, cameras) carry authored
  placement relative to the actor root: this clip *plants* the
  staff (bind pose parks it at a rest position) and stands Samos
  1.11 m from the art origin with a 66° facing. The runtime keeps
  those channels verbatim and compensates placement in the
  palette fold (`W · inv(main frame-0 world)`), so the actor
  stands where the harness places him. Displacement-vs-bind is
  therefore **not** a validity metric for clips with baked
  placement; pose-coherence metrics (staff planted/vertical,
  hand-on-staff, anatomical landmarks, height) are.
- **Price confirmed in range.** The shipped evaluator (blend 72
  transformqs + 74-bone walk + 74 skin compositions) is a small
  fraction of the §4 estimate's flop count at pilot scale; the
  on-device number is Build 11's `anim_total_avg` log line.

---

*Companion documents: `real-animation-path.md` (the game's chain,
cited), `animation-design.md` §3/§5 (budgets; this is the §5
follow-on), `skin-optimisation.md` (the slot's cost history),
`merc-conversion.md` (J3DM format and census reconciliation).*
