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
