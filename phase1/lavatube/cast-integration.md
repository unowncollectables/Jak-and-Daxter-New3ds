# Lavatube cast — Build 18 (Lane B) integration spec

Dec 4, 2026. The lavatube counterpart of the village1/village2 cast
work (method: `phase1/village2/cast-integration.md`). Lavatube is
converted (`phase1/lavatube/conversion.md`): 22 merc models, 436
placed actors, identity transform confirmed. This lane supplies
what was missing: the LAV.DGO art-group extraction, the janim clip
choice per cast member, and the per-character trap measurements.
Integrated as `setupCharsLavatube()` in
`phase1/spike2-b18-lavatube/` (Build 18), selected by the level
table's lavatube row (cast code 4 — code 3 is Lane A's citadel in
its own tree; the coordinator renumbers at convergence if needed).

Validators (host): `census_lavatube_cast.py` (art groups × merc
models × placements; output `census_lavatube_cast_output.txt`) and
`measure_lavatube_cast.py` (compact trap numbers quoted here;
output `measure_lavatube_cast_output.txt`), plus
`assistant_measure_extra.txt` (feet-centre phase stability).
Loop seconds = `num_frames / (speed × 60)`, the hero convention.

## 1. Extraction — LAV.DGO art groups (`phase1/lavatube/artgroup/`)

The shipped `artdump` (target DGOs from argv[2], the village2 lane's
tool change) run as:

```sh
./build/Release/bin/artdump \
  /home/hatch/workspace/jak-3ds-port/phase1/lavatube/artgroup "LAV.DGO"
```

Outputs: `census.txt`, `reconciliation.txt`, and **20 `.j3da`
files from 25 art groups** (5 groups are anim-only / joint-group-
less, the village rule). **Reconciliation: EXACT — 1,687/1,687
blocks** across all 25 LAV groups, same standard as VI1/VI2.

Cross-checks:

- Every cast model's J3DA anim count matches the `-ja` elements of
  its art group in `engine/data/art-elts.gc`: assistant-lavatube-
  start-ag 2 (idle, idle-b), energyhub-ag 1, energybase-ag 1,
  energydoor-ag 1.
- Every chosen clip has `matrix_bits = 0` (both frame matrices
  FIXED) and, for every cast member, M0 = M1 = identity exactly —
  **no frame-matrix scale trap exists anywhere in this cast**
  (no Samos 1.5×, no evilplant 6×). `apply_mtx = false` throughout,
  measured per character in §3, not assumed.

## 2. The cast — census of all 436 placements

Lavatube has exactly **one character actor**. The rest of the 436
rows are props, pickups, volumes and emitters (§4 gives every
class a named verdict). The cast that ships:

| actor (placements.csv) | model | trans (x, y, z) | support_y | err |
|---|---|---|---|---|
| assistant-lavatube-start-1 | assistant-lavatube-start-lod0 | (1335.821, 32.336, −3560.399) | 32.312 | +0.024 |
| energyhub-1 | energyhub-lod0 | (2386.344, −9.964, −3445.385) | — (own geometry) | — |
| energybase-2 | energybase-lod0 | (2386.327, −10.041, −3445.427) | — (own geometry) | — |
| energydoor-3 | energydoor-lod0 | (2391.444, 0.795, −3539.443) | — (own geometry) | — |
| energydoor-4 | energydoor-lod0 | (2292.417, −2.662, −3445.490) | (tube floor −24.112, NOT used) | +21.449 to floor |

The energy-hub set-piece has no static-bundle support: its floor
is the actors' own merc structure (conversion.md §6), so — the
oracle/sharkey precedent — hub members ship at **dump trans +
dump yaw verbatim**, never at a probed floor. energydoor-4's
probed support is the tube floor 21.4 m below the structure;
using it would bury the door in the floor.

Dump yaws: assistant 0.0; energyhub 0.0090; energybase −3.1170;
energydoor-3 −1.6126; energydoor-4 0.0044.

## 3. Headline table — clips and traps

| character | chosen clip (janim) | frames / fps / loop | apply_mtx + measured scale | fold_invmain + measured main f0 | posY | joints / K / palette |
|---|---|---|---|---|---|---|
| Keira (assistant-lavatube-start) | `assistant-lavatube-start-idle` | 13 / 3.673 / 3.539 s | **false** — M0 = M1 = identity exactly; bind unit except 4 strap joints at 0.1033 (the Keira accessory scale, third rig running) | **OFF — FLIP TRAP.** Main f0 = 178.4° about (−0.02, −0.02, +1.00) (Z-flip) with authored trans (4.920, 2.504, 5.759); fold puts skin ymin at −1.253 (buried). Uncompensated she plants: skin ymin +0.9762..+0.9767, ankle-boned, stable at all phases | support 32.312 **− 0.976** = 31.336, + feet-centre correction (§4) | 94 / 92 / 95 |
| Energy hub | `energyhub-idle` — **1 frame, exact identity = bind pose** (oracle rule; clip loaded for skeleton) | 1 / 15.000 / — | false — M0 = M1 = identity | OFF (moot — main is exact identity; fold would be identity too) | dump trans.y −9.964 | 3 / 1 / 4 |
| Energy base | `energybase-idle` | 31 / 7.500 / 4.133 s | false — M0 = M1 = identity; bind 24/24 unit | **OFF.** Main f0 = pure translation (−0.095, **+18.576**, −0.075), zero rotation — the authored placement of the base under the hub. Fold subtracts it: skin ymin −11.544 (buried 11.5 m). Uncompensated ymin +7.032..+7.490 (the structure hangs above its origin by design) | dump trans.y −10.041 (no offset derivable — no ground plant exists) | 24 / 22 / 25 |
| Energy door ×2 | **BIND POSE — no clip loaded** (§4) | — (janim is a one-shot, §4) | false | OFF (main identity) | dump trans.y | 8 / 6 / 9 |

All cast members fit the harness caps (`ANIM_MAX_JOINTS 96`,
`MERC_MAX_BONES 128`): Keira's K=92 is the tightest, 4 joints of
headroom (village2 Keira had zero).

### Clip inventories and janim provenance (GOAL defskelgroup)

J3DA clip names are the janim names minus the `-ja` suffix. No
clip was borrowed across characters.

- **assistant-lavatube-start-ag** (2 anims, all K=92):
  `assistant-lavatube-start-idle` 13f @3.673;
  `assistant-lavatube-start-idle-b` 10f @3.553. Janim from
  `levels/lavatube/assistant-lavatube.gc`
  (`*assistant-lavatube-start-sg*`): `assistant-lavatube-start-
  idle-ja`; her idle state plays it as the base loop and takes
  `idle-b` as a seek excursion (`ja-no-eval :group!
  assistant-lavatube-start-idle-b-ja`) — the single looping clip
  is the janim, per the hero discipline.
- **energyhub-ag** (1 anim, K=1): `energyhub-idle` 1f @15.000 —
  bind pose (see §3 table).
- **energybase-ag** (1 anim, K=22): `energybase-idle` 31f
  @7.500. Janim `levels/lavatube/lavatube-energy.gc`
  (`*energybase-sg*`).
- **energydoor-ag** (1 anim, K=6): `energydoor-idle` 32f
  @15.000 — the janim, but a one-shot (§4); not loaded.

## 4. Per-character evidence and special cases

### Keira — feet-centre correction (fold-OFF)

Measured at 4 phases of the janim and 4 phases of idle-b
(`assistant_measure_extra.txt`): feet centre and skin ymin are
constant to ±0.001 in both clips — the pose is a still lean.

```
assistant-lavatube-start: feet_c = (+4.804, +5.717)  auth_face = +172.80 deg (+3.01593 rad)
    (ankle->ball facings L/R +165.65 / +-180.00 deg, circular mean
     +172.80. The pelvis (thigh-axis) cross-check reads -165.4 deg,
     21.8 deg off the feet mean -- her idle pelvis is twisted
     relative to her feet; the feet mean is used, per the Lane B
     method every Keira so far has used, and the disagreement is
     recorded here for the hardware verdict. Skin ymin +0.9762 is
     ankle-boned (Lankle 14 / Rankle 6 of the 20 lowest verts) ->
     offset -0.976. Loop seam f0 vs f12 RMS 0.24 cm -- clean.)
```

Bind-pose cross-check: in bind she faces +z exactly (ankle→ball
0.00°) with feet_c (0.000, +0.159) — the clip's flip main is what
moves her authored offset to (4.804, 5.717) in uncompensated
space, the same signature as village1/village2 Keira.

### Energy doors — BIND POSE (proof)

`energydoor-idle` is the defskelgroup janim, but it is **not a
loop**: in `lavatube-energy.gc` the door's states
(`energydoor-opening` / `-closing` / `-opened` / `-closed-till-*`)
seek through the clip once per state change — it is the door's
open/close cycle. Measured: skin height swings 38.84..60.88 m
over the 32 frames and the f0↔f31 seam is **RMS 23.88 m / max
30.50 m**. Looping it in the harness would slam the doors shut
every 2.133 s. The doors' resting state (closed-till-near /
closed-till-task) is the closed pose = frame 0 = bind pose, so
both doors ship at bind pose with no clip loaded (the harness
logs anim=NONE for them — deliberate, named here, not a setup
failure). A future state-machine lane can seek the janim on
proximity; a looping cast cannot express it.

### Energy base — loop seam flag

`energybase-idle` does not close perfectly: f0↔f30 seam RMS
4.42 cm / max 14.52 cm (the hub machinery's idle has a reset
beat). Shipped as the janim anyway (sharkey precedent: flagged,
not substituted — it is the only clip in the group).

### Named non-placements — everything else in the 436

Measured per type by `measure_lavatube_cast.py` (all
`apply_mtx = false` — every LAV frame matrix is identity; mains
below), **excluded from the cast** with reasons. These are
mass-instance animated props: 90 placed instances across 8 types.
The character cast system skins every row every frame
(`MAX_CHARS` 13, ~0.9 ms per Keira-class rig); instanced scenery
belongs to a future instanced-prop lane, and its trap data is
recorded here so that lane starts from measurements:

| type | instances | clip | measured treatment (for the prop lane) |
|---|---|---|---|
| lavaballoon | 29 | `lavaballoon-idle` 31f @15, seam 0.00 | fold **OFF** — main carries an authored 0.75 scale (tq scale 0.7488; bind main also 0.75); folding inverts it and inflates the balloon 1/0.75 (height 6.18 vs 4.63). Airborne by design: dump trans verbatim (sharkey rule), probed err +1.13 class |
| chainmine | 24 | `chainmine-idle` 61f @15, seam 0.00 | main exact identity — fold moot. The mine hangs 23.0 m below its origin on its chain (bind y −23.00..+1.56): dump trans verbatim |
| lavabase | 12 | `lavabase-idle` 31f @15, seam 0.00 | main = pure translation (−1.025, 0, −3.402), no rotation — fold-neutral in Y. Actor-origin offset err +1.05..+1.17 uniform (conversion §6): posY = trans.y, not support |
| lavafall | 11 (+sewera 1, +sewerb 1) | `lavafall-idle` 31f @15, seam 0.00 | fold **OFF** — main trans (0, −0.407, +0.419); uncompensated ymin −0.002..+0.004 (plants at origin), fold lifts it +0.41 |
| lavayellowtarp | 2 | `lavayellowtarp-idle` 31f @15, seam 0.00 | **UNRESOLVED fold**: main = 91.0° rotation + trans y +3.155; ident height 4.74..7.08 vs fold 2.75..4.10 — host data alone does not say which way the tarp hangs; the prop lane must decide with eyes, not by analogy |
| darkecobarrel | 5 | `darkecobarrel-idle` **1f** = bind pose | main identity; the barrel hangs below its origin (bind y −14.82..+0.09). Bind-pose prop |
| racer (zoomer) | 4 | **no clip exists** — `racer-geo.j3da` has 0 anims (16 joints) | vehicles that drive the tube course; a static bind-pose racer at dump trans would be a parked car mid-course. No janim exists to loop. Excluded |
| energyarm / energyball | 0 placements | `energyarm-idle` 61f; `energyball-idle` 31f | hub children spawned by the energyhub process at its joints (the village2 jaws precedent) — no independent placement exists in the dump. Files extracted and on hand for an attach lane |
| ecovalve / ef-plane / water-anim-lavatube | 0 placements | ecovalve: no anims; ef-plane: 1f; water-anim: no anims in file | no placements in this level's dump (ecovent actors carry no model). Named, not placed |
| money ×33, crate ×10 | (GAME.j3dm) | — | pickups; their models live in GAME.j3dm, not lavatube-merc. Not cast |
| eco ×18, ecovent ×5, lavatube-part ×272, lavatube-lava ×1, camera-start ×2 | (no model) | — | pickups / volumes / particle emitters / camera markers: no merc model exists. Not cast |

Also extracted but unplaced in lavatube: `assistant-lavatube-end`
art group is **not** in LAV.DGO (it ships in the finalboss DGO —
Keira's end-of-game variant is Lane A's citadel/finalboss
territory, not this level's).

## 5. What the harness hard-codes (Build 18, as integrated)

`CAST_LAVATUBE[]` in `spike2-b18-lavatube/source/main.c`
(CastEntry pattern, §3/§4 numbers; posY = support + offset for
Keira, dump trans for the hub set):

```
assistant:  model=assistant-lavatube-start-lod0 j3da=assistant-lavatube-start-lod0.j3da
            clip=assistant-lavatube-start-idle   apply_mtx=false fold=OFF feet_corr=ON
            feet_c=(+4.804,+5.717) auth_face=+3.01593
            pos=(1335.821, 32.312-0.976, -3560.399) yaw=0 (dump)
energyhub:  model=energyhub-lod0  j3da=energyhub-lod0.j3da
            clip=energyhub-idle (1f bind)        apply_mtx=false fold=OFF
            pos=(2386.344, -9.964, -3445.385) yaw=0.0090 (dump)
energybase: model=energybase-lod0 j3da=energybase-lod0.j3da
            clip=energybase-idle                apply_mtx=false fold=OFF
            pos=(2386.327, -10.041, -3445.427) yaw=-3.1170 (dump)
energydoor3:model=energydoor-lod0 j3da=NULL clip=NULL (BIND POSE)
            pos=(2391.444, 0.795, -3539.443) yaw=-1.6126 (dump)
energydoor4:model=energydoor-lod0 j3da=NULL clip=NULL (BIND POSE)
            pos=(2292.417, -2.662, -3445.490) yaw=0.0044 (dump)
attach: none.
```

Harness notes:

- Level table: lavatube row cast 0 → **4**, title drops "(no cast
  yet)"; `applyLevel` maps cast 4 → `cfg_cast = "lavatube"`;
  `loadLevelData` dispatches `setupCharsLavatube()`. (Cast code 3
  is Lane A's citadel in its tree — renumber at convergence if
  the coordinator prefers.)
- Lavatube merc tex_ids index lavatube's own J3DT (conversion.md
  §5, validator-checked), so the cast is correct in texcache
  mode — the village2 situation, not village1's.
- `MAX_CHARS` unchanged (13 ≥ 5). Keira's 94 joints / K=92 sit
  inside `ANIM_MAX_JOINTS 96` with 4 to spare.
- SD package additions for the convergence build (next to
  `lavatube-merc.j3dm`, already in the b17 package):
  `assistant-lavatube-start-lod0.j3da`, `energyhub-lod0.j3da`,
  `energybase-lod0.j3da` from `phase1/lavatube/artgroup/`.
  (Doors need no .j3da — bind pose from the J3DM alone.)

## 6. Files

- `phase1/lavatube/artgroup/` — census.txt, reconciliation.txt,
  20 `.j3da` (extraction of LAV.DGO).
- `phase1/lavatube/census_lavatube_cast.py` +
  `census_lavatube_cast_output.txt` — census cross-check.
- `phase1/lavatube/measure_lavatube_cast.py` +
  `measure_lavatube_cast_output.txt` — trap measurements.
- `phase1/lavatube/assistant_measure_extra.txt` — Keira
  feet-centre phase stability + low-bone evidence.
- `phase1/lavatube/cast-integration.md` — this spec.
