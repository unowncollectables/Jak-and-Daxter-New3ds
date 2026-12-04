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

## Lane A — GAME.fr3 conversion + textures (Dec 3, 2026, hero lane)

Jak + Daxter for the flight build. Full write-up:
`phase1/merc/game-merc-conversion.md`. Correction to an earlier
line in this log: eichar-lod0 and sidekick-lod0 **are** in
GAME.fr3's merc data (27 models; `merc_inspect` lists both) — the
old "NOT in the FR3 merc data" line was wrong.

- **`--tex-offset N` added to `fr3_to_j3dm.cpp`** (default 0, added
  to every draw's tex_id). Regression gate PASS: village1.fr3
  reconversion is byte-identical to `village1-merc.j3dm`
  (md5 8278f32b1d85f8531f98af6bac81a5f8).
- **`game-merc.j3dm` converted** (GAME.fr3, `--tex-offset 667`;
  574,881 B, 27 models, 9,942 verts, 9,124 tris, 113 device draws
  from 107 all_draws). `validate_j3dm.py game-merc.j3dm 1013` all
  green. eichar-lod0: 3,328 verts / 3,593 tris / 16 draws /
  82-slot palette (mats_used 80). sidekick-lod0: 1,311 verts /
  1,296 tris / 17 draws / 48-slot palette (mats_used 46). Weight
  sums exact (max err 0.0000) for both.
- **Reconciliation exact, deltas named** (new probe
  `merc_effect_probe.cpp`, per-effect and index-space-correct):
  merc_inspect's touched counts for both characters are inflated
  by mod-space indices read as group indices (eichar +400,
  sidekick +280 spurious verts — they land on fuel-cell-lod0's
  group verts, which is also why inspect's eichar bbox y-min
  −1660.05 and z-min −1934.04 match fuel-cell's exactly). GAME
  has 0 orphan group verts; the 898 group verts referenced only
  by replaced all_draws are displaced 1:1 by mod-array copies.
- **eichar tall bbox resolved:** y-max 13293.54 FR3 (3.245 m) is
  genuine — effect 3, Jak's **hair + right-ear base** (primary
  bones MhairA/MhairB/Rearbase, tex 327 'eichar' 128×64 ETC1A4,
  envmap 314). Body top is 2.868 m; hair starts at the crown
  (2.426 m) and spikes ~0.38 m above it. No effect in either
  model is non-body equipment; nothing was excluded — all 33
  character draws are in the bundle. Per-effect tables (draws,
  fix/mod split, textures, envmaps, bboxes, bone evidence) are
  in the conversion doc; effects carry no names in the FR3, so
  identifications rest on textures/eye_id/blerc/bone weights.
  Eyes: eichar effect 1 (2 eye draws), sidekick effect 2
  (2 eye draws).
- **Textures:** `fr3_to_tex` on GAME.fr3 → `game.j3dt` +
  `game-manifest.csv`: 346 textures, 0 index textures, payload
  1,614,400 B (ETC1 102 / ETC1A4 225 / RGB565 10 / RGBA8 9),
  19 fallbacks. All eichar/sidekick draw tex_ids (raw) < 346
  (eichar 315–327, sidekick 331–344).
- **Merged bundle:** new tool `phase1/textures/merge_j3dt.py` →
  `combined.j3dt` (4,325,336 B, 1,013 records = village1 667 +
  GAME 346; index_tex_count 0 — both sources are 0, and
  spike2-b11's `loadTextureBundle` never reads header offset 12,
  verified in main.c). Host verify PASS (loader-mirror checks:
  count ≤ 1024, bounds, per-level size math; both halves re-parse
  to source-identical records/payloads). One deviation, named in
  the doc: village1 data_offsets shift +26,296 (346×76 record
  growth) — a zero-shift merge is impossible in J3DT layout;
  village1 payload bytes and all other record fields are
  byte-identical, GAME records shift only in data_offset
  (+2,684,616).

---

# Lane B — hero animation validation (Jak + Daxter), Dec 4, 2026

Brief: generalize the Samos validator to the heroes, measure M0/M1
for their stance loops, decide treatments, Daxter placement, and
Jak's ground spot. Full write-up:
`phase1/artgroup/hero-anim-validation.md`; tool:
`phase1/artgroup/validate_hero_anim.py` (parameterized j3da/clip,
optional J3DM skinning). Lane A's `phase1/merc/game-merc.j3dm`
landed during the run, so the A/B is fully skinned (eichar 3,328
verts, sidekick 1,311 verts) — no landmark fallback needed.

## M0/M1 — the two heroes are opposite cases

- **Jak (`eichar-stance-loop`, matrix_bits=0): M0 = M1 =
  diag(1.4, 1.4, 1.4, 1), constant.** Looks like Samos's 1.5 trap but
  ISN'T: Jak's bind skeleton itself carries the 1.4 (81/83 bind
  worlds have row lengths exactly 1.4). Full walk (b) reproduces the
  authored mesh: height 3.165–3.207 m vs bind 3.2455 m, feet at
  y = −0.010. The B11 identity treatment (a) shrinks him to
  2.26–2.29 m (0.714×) — shorter than Keira (2.743 m, same metre
  space), visibly wrong. **Jak's treatment: (b), M0/M1 applied.**
  With the B11 invmain-local fold his feet sit at −1.033 m vs the
  placement origin at every phase → placement Y = ground + 1.033.
- **Daxter (`sidekick-stance-loop`, matrix_bits=1): M1 = identity
  (fixed); M0 per-frame is identity rotation/scale with a pure
  translation sway, 0 at frames 0/10, peaking at frame 5
  (+0.0018, −0.0427, +0.0022) — max 4.3 cm.** Bone 1 (align) has no
  children in his jg, so M0 cannot touch the body walk: treatments
  (a) and (b) are bit-identical (height 1.611–1.694 m across the
  loop). **Daxter's treatment: (a) for uniformity; no trap exists.**

## Anatomy (bind, invbind chain + skin cross-check)

- Jak: joint span 2.9443 m (MhairB top), skin 3.2455 m. Lshould
  (jg13) bind (+0.224, +2.037, −0.070); neckB (jg6) bind
  (0, +2.310, +0.056); main bind (0, +1.442, 0).
- Daxter: joint span 1.4455 m (earMidR top, tailEnd bottom), skin
  1.8913 m (ears/tail past joints), no bind scale. Bind origin at
  feet level (balls y +0.019) — but the stance clip does not keep
  him there (below).

## Daxter placement: SHOULDER (decided on evidence)

- Main channel: near-identity placement — trans (0.115, 0.661,
  0.048), max loop deviation 3.4 cm, no authored offset/yaw (contrast
  Samos's 1.11 m / 66°). It carries a constant 39.7° perch lean
  (quat axis (0.39, −0.01, 0.92)).
- Decisive: the stance plants **nothing** at y=0 in his own model
  space — feet (balls) at +0.126/+0.140, ankles +0.222, tail +0.062
  (frame 0; frame 5 higher). Ground-authored clips plant at 0
  (Jak −0.010, Samos's staff +0.009); Daxter's clip is authored
  against an attach frame.
- Legs: extension ratio 0.993/1.000 (fully straight), dangling
  down-forward past the seat (comp space: balls y −0.465/−0.494,
  z +0.264/+0.252; hips −0.096) — a perch dangle, not a stand.
- Attach: Jak's **Lshould jg13 / bone 14** (neckB rejected: midline,
  under the hair). `W_dax = W_jak · invmain_jak · world_jak[14] ·
  T(offset)`; bone-14 comp-space translation (0.138, 1.089, −0.215);
  Daxter's origin = his main joint, seat 0.096 below it, so target
  origin (0.138, 1.245, −0.215) in Jak comp space; **offset =
  (−0.108, +0.003, +0.026)** (R⁻¹·(0, 0.156, 0): seat drop 0.096 +
  0.06 shoulder-surface clearance; zero-clearance variant
  (−0.067, +0.002, +0.016)). His own invmain fold stays inside his
  palette compose as usual.

## Jak's ground spot (shrub bundle probe)

Parsed `village1-full-shrub-geo0.bin` (508,695 tris, near-horizontal
only, barycentric surface-Y sampling over r=0.5 m discs). The
toward-centre line is uneven (spread 0.10–0.14 m); the +x
perpendicular strip is flat (spread 0.026 m). **Jak: (34.09, −19.35),
ground Y = −0.355 m** (1.5 m from Samos; placement origin Y = +0.678
with the B11 fold). Facing yaw to village centre 0.0624 rad.
Flagged: the same probe measures Samos's own surface at −0.418 vs
his harness −0.52 (Δ0.10, unresolved — Jak's patch is +0.063 relative
to Samos's measured surface, the robust carry-over number).


## Integration — Build 12 (lead)

Harness `phase1/spike2-b12/` (copy of spike2-b11, generalized to a
per-char `Char` struct ×3: sage, eichar, sidekick; rider ordered
after parent). Integration of the two lanes surfaced one real
divergence the lanes could not see from their sides:

**Lane B's Jak verdict (treatment (b), full walk) required a harness
change Lane B didn't know it needed.** Build 11's compose hardcoded
bones 1/2 = identity — correct for Samos, but it would have rendered
Jak at 0.714× (2.26 m). Fix landed in b12: the loader now extracts
each clip's frame matrices M0/M1 from the data64 stream heads per
matrix_bits (`extractFrameMats`, provenance mirrored from
`validate_hero_anim.py`), and compose applies them at bones 1/2 only
for chars flagged `apply_mtx` (Jak: true; Samos: false — his trap
stands; Daxter: false — (a)/(b) bit-identical in his data). The
boot log carries the flag per character (`fmtx=FULL`/`ident`).
Extraction byte-verified host-side with the C code's exact offsets:
eichar matrix_bits=0, M0=M1=diag(1.4) zero-translation; sidekick
matrix_bits=1, M1 fixed = identity, M0 frame-5 translation
(+0.0018, −0.0427, +0.0022) — all matching Lane B's measured values.

**Placements as integrated:** Jak (34.09, +0.678, −19.35), yaw
0.0624 (Lane B's (b)+fold basis: feet at −1.033 vs origin, ground
−0.355). Daxter attach=1 (Jak), attach_bone=14 (Lshould),
attach_off = T(−0.108, +0.003, +0.026) — the harness attach
composition Wf_jak × world_jak[14] × attach_off × invmain_dax
matches Lane B's specified W_dax (the harness's Wf_jak already
carries the invmain_jak fold via groundWf). His ground fallback
pos = Jak's spot, used only if Jak himself fails to load. No
equipment effect was flagged by Lane A — all 33 character draws
ship. Texture bundle: harness tries combined.j3dt (1,013) first,
village1.j3dt fallback, bundle name logged.

**Banner discipline:** BUILD_NUM=12; verified in the compiled ELF —
`mov r3, #12` feeds the log-header snprintf (format "JakP0-Build
%d\n") and `mov r1, #12` feeds the console-banner printf. Package:
`builds/jakp0-build12-sdcard.zip` (full: 3dsx + config + scene +
combined/village1 bundles + both merc files + all three .j3da).
Test card: `builds/TEST-CARD-BUILD12.md`. Awaiting Nate's verdict.

## Build 13 — populate the village (Dec 4, 2026)

Two parallel lanes + convergence, per the phase1-status gap "rest of
the cast placed (needs actor positions)".

**Lane A — placements** (`phase1/population/lane-a-placements.md`,
scripts in the same folder). The game→harness transform is the
IDENTITY: the bundle converter emits verts as (x,y,z)/4096 with no
permutation/sign/scale and the harness places in the same space —
verified against the retail entity dump
(`decompiler_out/jak1/entities/village1-actors.json`): 10 ground
anchors match the bundle support surface to ≤0.024 m. Support
surface = highest surface ≤ trans.y (NOT topmost — roofs sit above
the explorer and Keira). Yaw pinned by ropebridge-5. Yield: 11
actor placements (sage, assistant, evilplant, explorer, farmer,
yakow×5, sharkey) + 2 named non-placements (oracle-1: dummy-quad
logic point inside its own baked-tfrag statue; warpgate-2: same
species). **Build 12's Samos spot was 285.4 m from sage-23's real
position** — Samos moves to the hut floor (−132.66, 46.20, 213.47).

**Lane B — clips** (`phase1/population/lane-b-clips.md`,
`validate_cast_anim.py`). Every choice is the art group's declared
janim, inventories reconciled exactly against art-elts.gc. All six
placeable cast members have a usable looping idle; oracle has none
(1-frame no-op in a 1,055-byte file — bind pose, and per Lane A it
isn't placed at all). Two new traps: (1) evilplant M1 = diag(6)
FIXED with unit bind = Samos-pattern trap, measured exactly 6.00×
under FULL → apply_mtx=false; (2) **the invmain fold itself** —
Keira/explorer mains are ~176.5° flips, yakow's is a 104.6° X-pitch
root frame; folding any of them inverts/pitches the character.
Farmer/sharkey/evilplant folds measured safe. Keira sits exactly
at ANIM_MAX_JOINTS (96 J3DA joints, palette 97 ≤ 128). Sharkey's
janim loop seam doesn't close (9.41 cm RMS / 28.79 cm max) — kept
and flagged, not substituted.

**Convergence — harness changes (spike2-b13):** MAX_CHARS 3→13;
per-char `fold_invmain` flag (loadAnimFor folds only when set);
per-char feet-centre correction for the two fold-OFF humanoids
(Keira feet (3.563, 4.656) facing −91.06°; explorer (7.410, −2.295)
facing +179.50° — origin = actor − Ry(yaw)·feet_c, yaw = actor
yaw − auth_face, computed in code via applyFeetCorr); placement-Y
offsets per Lane B §5 (Keira +0.032, explorer +0.016, farmer +1.047
sitting, yakow +0.000, evilplant +0.000, sharkey verbatim y=0).
Jak re-paired at the hut: Samos + (+1.49, −0.15) on the probed
46.203 floor plane (`population/probe_jak_hut.py`), placement Y
46.203 + 1.033 = 47.236 (his Build 12 invariant), yaw 2.4249 facing
the village centre; Daxter rides as before. Camera: 5-shot tour
(route 0–23 / fields 25–46 / explorer 48–61 / Keira 63–76 / hut
78–90, 2.5 s smoothstep blends) — sharkey gets no shot (260 m
offshore), named on the card. Boot log per-char lines now carry
fold=invmain/OFF alongside fmtx. BUILD_NUM=13 verified in the
compiled ELF at both banner sites (mov r1, #13 → console printf;
mov r3, #13 → log-header snprintf). Package:
`builds/jakp0-build13-sdcard.zip` (full: 3dsx + config + scene +
combined/village1 bundles + both merc files + all nine .j3da).
Test card: `builds/TEST-CARD-BUILD13.md`. Census flight — the
FINAL per-character lines price the full cast against Build 12's
39.63 ms / ~3.2 ms cast baseline. Awaiting Nate's verdict.
