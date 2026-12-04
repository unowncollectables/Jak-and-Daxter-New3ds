# Animation lane worklog — Phase 1 / Build 9 (merc + first animation)

Dec 3, 2026. Brief: open the character/animation lane — convert the
merc layer for village1 census-exact, study how merc skinning and
animation data are represented, price the per-frame cost, and fly
Build 9 with at least one character present and animating if the
pipeline honestly supports it.

## Done

- **Merc conversion — DONE, census-exact.** New converter
  `phase1/merc/fr3_to_j3dm.cpp` → `village1-merc.j3dm` (J3DM v1,
  2,912,293 B, workspace/SD only). All 50 village1 models with full
  skinning data (mats[3] + weights[3] per vertex). Reconciliation
  against the phase0 census is exact with every delta named
  (`phase1/merc/merc-conversion.md`): 44,080 real triangles (the
  census's "tris=34015" is indices/3, a file stat), 50,752 verts
  emitted (12 FR3 orphans referenced by nothing), weight sums exactly
  1.0 over the 3 stored weights, draws under upstream Merc2's
  fix/mod rule (345 device draws from 333 source draws). Host
  validator (`validate_j3dm.py`) parses the bundle loader-style and
  passes all checks. Three format traps documented: strip draws with
  restart markers (upstream unstrip convention incl. the winding
  test), fix draws indexing the GROUP array while mod draws index
  the effect's mod array, and `max_bones` being a max index
  (palette = field + 1, as upstream's alloc_bones).
- **Who is in Sandover — from the data.** sage (Samos, 74 joints),
  assistant (Keira, 93), explorer, farmer, yakow, sharkey, evilplant
  + props/backdrop shells. **Jak and Daxter are NOT in the FR3 merc
  data** (village1 or GAME.fr3, same tool) — their art groups aren't
  captured by the FR3 extractor's merc-ctrl path. Named as an
  art-group extraction problem, not a conversion gap.
- **Bind pose = raw positions.** Per-bone cluster analysis
  (`merc_cluster.cpp`): clusters sit at anatomical locations in one
  model space (shoulders ±x, feet at y=0 facing +z). Identity bone
  matrices reproduce the authored pose; no skeleton is needed to
  *draw* a character, only to *choreograph* one the game's way.
- **Animation study.** `phase1/merc/real-animation-path.md` (with
  citations): the real chain is joint-control channels → compressed
  joint-anim decompression + additive transformq blending → cspace
  hierarchy walk → bones-mtx-calc (camera × bone × bind-pose) → DMA
  palette. FR3 carries none of it (no hierarchy, no bind poses, no
  channels). The follow-on is a DGO art-group extractor for
  `-jg`/`-ja` + a runtime mirroring joint.gc's math; data volume is
  tens of KB per idle — the cost is code, not bytes.
- **Design + cost model BEFORE the flight** —
  `phase1/merc/animation-design.md`. Decision: CPU skinning (PICA
  uniform space caps GPU skinning at ~32 bones/pass; sage has 75
  palette slots). Modelled cost 0.2–0.5 ms per character per frame
  (memory-bound; sage = 4,156 verts, measured influence histogram
  61/37/2%). Build 9 times the skinning pass on device to falsify it.
- **Build 9 — DONE, packaged.** `phase1/spike2-b9/` (Build 8 harness
  + merc). Samos stands at (32.6, −0.52, −19.2) — a ground patch
  measured flat from the Build 8 bundle — yawed to face the village
  centre, running a procedural idle on the real skinning pipeline:
  whole-body sway about the ground origin, a 3.6 s breath (rise +
  chest rock) for the upper body, cumulative arm articulation
  (right arm free at full amplitude; left arm at ¼ — it holds the
  planted staff, whose clusters run ground→2.9 m through the left
  hand's grip), head nod/tilt with lagged hair/ponytail follow-
  through, and the head-bird's own small sway. Joint identities from
  `joint-nodes.gc` (sage-lod0-jg); pivots estimated from the FR3
  clusters (table in the design note). Camera: standard route
  0–45 s (Build 8-comparable), then a 2 s blend into a 45 s close-up
  orbit on Samos. Skinning is timed per frame and logged
  (STAT/FINAL `skin_total_avg/max`); merc draws sit outside the
  repeat= loop so their cost stays separable. BUILD_NUM 9 verified
  in the compiled artefact (`mov r3, #9` at the log-header snprintf).
  Builds clean (only the pre-existing strncpy warning).
- **Deliverables:** `builds/JakP0-Build9.3dsx`,
  `builds/sdcard-b9/` (3dsx + config + shrub bundle + j3dt +
  village1-merc.j3dm; shrub bundle md5 matches the validated copy),
  `builds/jakp0-build9-sdcard.zip` — the FULL package in one zip
  (11 MB), per the lesson from Build 8's partial delivery —
  and `builds/TEST-CARD-BUILD9.md` (also in `phase1/`).

## Deferred / named, not dropped

- **Real joint-anim playback** — needs the `-jg`/`-ja` art-group
  extractor + channel runtime (§5 of the design note). Build 9's
  skinning slot is shaped so that work only replaces the matrix
  source.
- **blerc** (facial blend shapes) — converted nowhere; faces neutral.
- **Envmap** effects (24 in the layer) — base draws only.
- **Eye draws** (7) — bound by tex_id; the game's blink-slot texture
  swapping is a later refinement.
- **The rest of the cast on stage** — converted, not yet placed:
  placing NPCs needs their actor positions (level actor data, not
  merc data) or hand placement like Samos's.
- The **ETC1A4 alpha verdict** is re-asked on the Build 9 card.

## Walls / risks for the hardware run

- First CPU-skinned character on this renderer: if Samos renders
  distorted, the skinning convention (not the data) is the suspect —
  the card asks for exactly that verdict, and bind-pose identity is
  the fallback diagnostic (a one-line harness change to freeze the
  idle would separate "skinning wrong" from "choreography wrong").
- Placement is measured from geometry vertices, not collision data;
  he may float or sink by a few cm on the real ground surface.
- Phase B's close-up assumes he is at his placement spot; if the
  placement is off, Phase A still prices the scene + skinning.

---

# Animation lane worklog — Phase 1 / Build 10 (skinning optimisation)

Dec 3, 2026. Brief: Build 9's verdict priced skinning at
**2.237 ms/frame** for Samos (design model: 0.2–0.5 ms) — profile
the pass, optimise toward ≤0.5 ms, ship a pure A/B Build 10.
Full write-up: `phase1/merc/skin-optimisation.md`; bench + sources:
`phase1/merc/skin/`.

## Profile (where the 2.237 ms went)

Cross-compiled Build 9's loop with the device flags and read the
disassembly. ~97 dynamic instructions/vertex at ~4.5 cycles each —
stall-bound, not flop-bound:
- per influence: a `vcmp`+`vmrs`+branch zero-weight test (vmrs
  serialises the pipelines), 12 individual `vldr`s for the bone
  matrix, serial row chains;
- per vertex: the world matrix applied per vertex, uv/colour
  re-derived per frame including **three `vdiv.f32`** (blocking,
  ~15–20+ cycles each) for `rgba/255`;
- memory: 216 KB AoS source streamed + 133 KB output written and
  flushed per frame;
- composeBones recomputing `sway*rise` / `(sway*rise)*rock` per
  bone (~170 matmuls where ~68 suffice).

## What Build 10 does

- Load-time conversion to a bucket-ordered SoA layout
  (`skin_opt.h`): vertices sorted by influence count (k order
  preserved), positions in one tight stream, index buffer remapped
  by the same permutation. Bundle untouched (md5 = Build 9's).
- Precomposed 3x4 palette (`(W·B)` rows 0–2, once per frame);
  per-vertex world transform gone; palette is 3.6 KB, L1-resident.
- Split buffers: positions only (12 B/vert, 49.9 KB flush/frame);
  uv+colour written once at load with Build 9's exact expressions.
- Hand-written **VFP assembly** for buckets 1+2 (98.3% of verts;
  `skin_asm.s`): batch `vldmia` matrix loads, interleaved row
  chains — ~27/~49 instructions per vertex vs GCC's ~64/~74.
  (The ARM11 has no NEON; VFPv2 is the whole story.)
- composeBones hoisting of the two shared products — bit-identical
  output, ~170 → ~68 matmuls.

## Correctness evidence (host bench, full 90 s idle cycle)

- Bone palettes, Build 10 compose vs Build 9: 6,481,200 floats,
  **0 differ**.
- Asm buckets vs C buckets under `qemu-arm -cpu arm11mpcore`:
  67,339,668 floats, **0 differ**.
- Build 10 vs Build 9 positions: 75.95% bitwise identical, max
  deviation **7.629e-06 m**, zero floats off by >1e-5 m.
- Shipped ELF verified: asm symbol present, one call site,
  BUILD_NUM 10 in the binary; only the pre-existing strncpy
  warning (carried since Build 2).

## Expectation

Modelled device cost ≈ **0.37–0.45 ms** (from instruction counts +
VFPv2 latencies; host x86 ratio 2.40× under-weights the removed
divides/streaming). Honest floor ~0.55–0.6 ms if stalls run 1.5×
worse than modelled. Frame average should drop ~1.8 ms to
≈36.7 ms if the model holds. Awaiting Nate's hardware verdict —
`skin_total_avg` in the Build 10 log is the A/B number.

---

# Art-group extractor spike (Dec 4, 2026) — REAL clips extracted, Build 11

Goal: pull REAL skeleton + animation data from the disc's DGO art
groups (which the FR3 extractor never captured), finish the playback
design against real data, and ship a build playing a genuine clip.
Outcome: **all three landed** — extractor, resolved design, and
Build 11 (Samos playing `sage-idle-ecorocks-breathe`, his real
default idle). Crew fanned out per Nate's Dec 3 standing order:
census-prediction lane, playback-design lane, extractor lane, then
integration + host validation + Build 11 by the lead.

## Census (prediction vs extraction — every must-match item matched)

- **Sage** (`sage-ag`, carrier **VI1.DGO**): 8 elements, **74
  joints**, default janim `sage-idle-ecorocks-breathe-ja` (*sage-sg*).
  Clips: cannon 23f, **ecorocks-breathe 7f**, ecorocks-peer 13f,
  levitate 8f, levitate-backward 8f. Breathe: speed 0.0625 →
  3.75 fps → **1.867 s loop**. Extracted names carry **no `-ja`
  suffix** (that's only the GOAL art-element name).
- **Jak is `eichar-ag`, not jak-ag** (*jchar-sg*): `eichar-lod0-jg`,
  83 joints, 156 elements, carrier **GAME.CGO**. Daxter =
  `sidekick-ag`, also GAME.CGO. `jak-white-ag` is a final-boss trap.
  (An early extractor summary mislabeled the sidekick dump as Jak's
  — corrected: `sidekick-lod0.j3da` is Daxter; Jak's is
  `eichar-lod0.j3da`.)

## Extractor + reconciliation

New `artdump` tool in the jak-project clone writes one `.j3da` per
art group (skeleton + all clips, compressed streams verbatim plus a
decompressed transformq section mirroring `decompress_anim`);
format in `artgroup/J3DA-FORMAT.md`. 55 groups extracted (~11 MB,
workspace only). **Reconciliation EXACT: 4,162/4,162 blocks** across
all 61 art groups at K = header num_joints; data16 residual
(0–14 B/block) proven quadword tail padding.

## The M0/M1 investigation (the one hard problem)

Measured facts: (a) sage's bind worlds are clean (row lengths 1.000
except belly's authored 1.500; height 2.983 m). (b) Every sage
clip's frame matrices are **M0 = M1 = diag(1.5, 1.5, 1.5, 1)**,
constant (sagesail's are identity, for contrast). (c) The clip's
transformq translations match bind locals at ratio ≈ 1.000 — the
clip is authored in unscaled space. (d) Applying M1 at bone 2 (the
straight source reading) yields height 4.492 m = 2.983 × 1.506.

Resolution by pose coherence: **bones 1/2 = identity**, all
transformqs verbatim → staff planted (bottom y = +0.009, tilt
≤ 1.2°), left hand resting 22 cm from the staff head, landmarks
anatomical, loop motion ≤ 7 cm, at every phase. Pinning `main` to
bind instead tears the hand 1.1 m off the staff: main's channel
carries authored placement (1.11 m offset, 66° yaw, ≤ 1.8 cm of
motion) and the prejoint-parented prop joints are placed in the
same root frame. What the game itself does with M0/M1 stays an open
game-fidelity question (the accumulator provably holds 1.5·I; the
game provably doesn't render him at 1.5×) — the port's treatment is
empirical and proven; same record in the design doc §7.
Corrections: `merc-ctrl.num-joints` = **72** for sage (not 71;
closes design O-7); design §3.3's column-scale closed form was
wrong (GOAL scales basis *rows*; fixed in place).

## Host validation

`artgroup/validate_sage_anim.py`: bind anatomy exact; resolved
treatment **PASS** at all phases (coherence metrics above;
displacement-vs-bind is not a validity metric for clips with baked
placement). Only 18 of 72 channels move in the breathe clip — a
subtle idle, as authored. The shipped C evaluator cross-checked
against the validator: skinned verts agree to **0.001 mm max**,
height identical.

## Build 11

`phase1/spike2-b11/` = Build 10 + real playback (J3DA loader,
evaluator replacing the procedural `composeBones`, placement
compensated by inv(main frame-0) in the palette fold, anim eval
timed as `anim_total_avg` vs the ~0.15 ms design price;
`skin_total_avg` stays A/B-comparable). Missing .j3da → bind pose +
`anim=NONE` in the log. Package: `builds/jakp0-build11-sdcard.zip`,
card: `builds/TEST-CARD-BUILD11.md`. Nate's hardware verdict pending.

## Next (named, not hidden)

- Jak (`eichar-ag`) + Daxter (`sidekick-ag`) playback: data
  extracted; needs their J3DM merc conversions + a default-clip
  choice (their janim is −1 in sources).
- Locomotion clips exercise root motion (design O-6); the placement
  compensation is calibrated for a standing idle.
- blerc (faces) and eye animation remain out of scope (O-1/O-3).
