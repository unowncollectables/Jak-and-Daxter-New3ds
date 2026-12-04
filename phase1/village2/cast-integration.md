# Village2 cast — Build 16 integration spec (J3DA extraction + clips + traps)

Dec 4, 2026. The village2 (Rock Village) counterpart of the village1
Lane B work (`phase1/population/lane-b-clips.md` is the method).
Village2 is converted (`phase1/village2/conversion.md`): 47 merc
models, 169 placed actors, identity transform confirmed. This lane
supplies what was missing for characters on screen: the J3DA
animation files, the janim clip choice per placed character, and
the per-character trap measurements. **No .3dsx was built and
nothing was pushed — the parent integrates Build 16 from §5.**

Validators (host, `validate_*.py` style):
`phase1/village2/validate_village2_cast.py` (generalizes
`validate_cast_anim.py` to this cast; full output
`validate_village2_cast_output.txt`) and
`phase1/village2/measure_village2_cast.py` (compact trap numbers
quoted here; output `measure_village2_cast_output.txt`).
Loop seconds = `num_frames / (speed × 60)`, the hero convention.

## 1. Extraction — VI2.DGO art groups (`phase1/village2/artgroup/`)

The shipped `artdump` only targeted VI1.DGO + GAME.CGO, so the
village2 groups had never been extracted. One tool change
(`decompiler/artdump_main.cpp` in the jak-project tree, AI-assisted):
the target DGO list is now `argv[2]`, a comma-separated list,
defaulting to the original `VI1.DGO,GAME.CGO`; the census header
prints the actual sources. Rebuilt incrementally and run as:

```sh
./build/Release/bin/artdump \
  /home/hatch/workspace/jak-3ds-port/phase1/village2/artgroup "VI2.DGO"
```

Outputs in `phase1/village2/artgroup/`: `census.txt`,
`reconciliation.txt`, and **33 `.j3da` files from 35 art groups**
(2 groups are anim-only with no joint group, the same rule as
village1). All 47 village2-merc models that have an art group are
covered, including every cast model below plus the village2 props
(pontoons, swamp-blimp/tetherrock, precursor-arm, medres set,
warpgate, village2cam, jaws, sunken-elevator, …).

**Reconciliation: EXACT — 2,139/2,139 blocks reconciled** across
all 35 VI2 groups (fixed block + every frame of every anim
simulated): data64/data32 consumed byte-exactly with
K = hdr num_joints; data16 exact up to the <16 B quadword tail
padding per block (the village1 rule, worklog §2 of
`phase1/artgroup/lane-extractor-worklog.md`). No K-offset
interpretation was needed anywhere. (The village1 run's standard
was 4,162/4,162 over VI1+GAME; this run is the VI2 scope at the
same standard.)

Cross-checks:

- J3DA anim counts match the `-ja` elements of each art group in
  `engine/data/art-elts.gc` **exactly for all ten cast groups**:
  sage-bluehut-ag 3, assistant-village2-ag 10, warrior-ag 1,
  gambler-ag 6, geologist-ag 1, flutflut-bluehut-ag 3,
  ogreboss-village2-ag 6, oracle-ag 1, sharkey-ag 2, jaws-ag 1.
- `sharkey-lod0.j3da` and `oracle-lod0.j3da` also exist in VI1.DGO;
  the VI2 copies differ from the village1 extractions by **exactly
  1 byte each** (the DGO-name digit in the header) — identical
  skeletons, clips and measurements, verified with `cmp -l`.
- Every chosen clip below has `matrix_bits = 0` (both frame
  matrices FIXED) unless noted.

## 2. The cast — who has a real ground placement

From `placements.csv` (support = probed bundle surface, err =
trans.y − support_y). Core cast = the five named villagers plus
the two hut companions the data supports; oracle and sharkey are
the village1-precedent special cases; ogreboss is measured but
**excluded** (§4).

| actor (placements.csv) | model | trans (x, y, z) | support_y | err |
|---|---|---|---|---|
| sage-bluehut-1 | sage-bluehut-lod0 | (387.204, 22.376, −1550.083) | 22.375 | +0.001 |
| assistant-bluehut-1 | assistant-village2-lod0 | (383.239, 22.376, −1550.181) | 22.375 | +0.001 |
| flutflut-bluehut-1 | flutflut-bluehut-lod0 | (383.239, 22.376, −1550.181) | 22.375 | +0.001 |
| assistant-levitator-1 | assistant-village2-lod0 | (355.185, 7.789, −1768.879) | 7.777 | +0.012 |
| warrior-1 | warrior-lod0 | (319.160, 9.401, −1620.295) | 9.406 | −0.005 |
| gambler-1 | gambler-lod0 | (315.238, 9.403, −1644.594) | 9.406 | −0.003 |
| geologist-1 | geologist-lod0 | (189.744, 10.315, −1605.137) | 10.292 | +0.023 |
| oracle-2 | oracle-lod0 | (240.547, 12.383, −1530.380) | 11.706 | +0.677 |
| sharkey-25 | sharkey-lod0 | (354.610, 0.000, −1697.115) | — (open water) | — |
| villageb-ogreboss-1 | ogreboss-village2-lod0 | (246.572, 40.402, −1762.522) | — (no surface) | — |

All cast rows carry dump yaw = 0.0; facing is carried by the
clip's main transform via the fold / feet-correction, exactly as
for the village1 cast. flutflut-bluehut-1 and assistant-bluehut-1
share one trans in the dump (the bird stands beside Keira in the
blue hut) — that is retail data, not a copy error.

## 3. Headline table — clips and traps

| character | chosen clip (janim) | frames / fps / loop | apply_mtx + measured scale | fold_invmain + measured main f0 | posY offset (from support_y) | joints / K / palette |
|---|---|---|---|---|---|---|
| Sage (blue hut) | `sage-bluehut-idle` | 26 / 7.500 / 3.467 s | **false — SAMOS TRAP, factor 1.5.** M0 = M1 = diag(1.5,1.5,1.5,1) FIXED; FULL height 4.473–4.476 m vs bind 2.983 m = exactly 1.5×; tq/bind local ratio mean 1.002 (authored in bind space, the Samos signature) | **ON** — main f0 = 77.6° about (0.03, −1.00, 0.03), yaw-dominant placement main (Samos pattern); comp-space balls −1.009/−1.046, skin ymin −1.057 stable | **+1.057** | 74 / 72 / 75 |
| Keira (assistant-village2, ×2 instances) | `assistant-village2-idle-a` | 8 / 3.750 / 2.133 s | **false** — M0 = M1 = identity exactly; bind unit except 4 strap joints at 0.1033 (same accessory scale as village1 Keira) | **OFF — FLIP TRAP.** Main f0 = 176.9° about (−0.752, +0.031, −0.659); fold puts her balls at +1.434/+1.478 (the village1 Keira numbers to the millimetre — same rig family). Uncompensated she plants: balls at 0.000, skin ymin −0.0062 constant at all phases | **+0.006**, + feet-centre correction (§4) | **96 / 94 / 97 — at the ANIM_MAX_JOINTS=96 limit, zero headroom** (same as village1 Keira) |
| Warrior | `warrior-idle` (only clip) | 51 / 7.500 / 6.800 s | **false** — M0 = M1 = identity; bind 59/59 unit | **OFF — FLIP TRAP.** Main f0 = 158.0° about (−0.543, −0.283, −0.790); fold puts balls at +0.671, above his hips (+0.170). Uncompensated he plants: balls +0.001, skin ymin −0.006..+0.000 (the loop is a deep bow: height 3.06–4.20 m vs bind 4.97 m) | **+0.006**, + feet-centre correction (§4) | 59 / 57 / 60 |
| Gambler | `gambler-idle-tiptoe` | 25 / 15.000 / 1.667 s | **false** — M0 = M1 = identity; bind 72/72 unit | **ON** — main f0 = 58.2° about (−0.09, −1.00, −0.05), yaw-dominant; comp-space anatomy coherent and rock-stable (balls −1.403/−1.409, hips −0.202 at every phase) | **+1.431** | 72 / 70 / 73 |
| Geologist | `geologist-idle` (only clip) | 33 / 7.442 / 4.434 s | **false** — M0 = M1 = identity; bind 78/78 unit | **OFF — FLIP TRAP.** Main f0 = **180.0°** about (+0.707, 0, −0.707) (pure flip); fold puts balls at +1.832. Uncompensated he plants exactly: balls +0.000/+0.000, skin ymin −0.003..−0.001 | **+0.003**, + feet-centre correction (§4) | 78 / 76 / 79 |
| Flutflut (blue hut) | `flutflut-bluehut-idle-breathe` | 33 / 15.000 / 2.200 s | **false** — M0 = M1 = identity; bind 49/49 unit | **OFF + feet-centre correction.** Main f0 = 131.7° about +Y with a huge authored offset (−5.602, +1.811, +5.088) — the body stands 7.6 m from its origin in model space, so the offset must come out via the feet-centre path (Keira/explorer pattern), not the fold: uncompensated toe skin plants at +0.002, toe joints at y ≈ 0. (Fold would also work geometrically but shifts the whole bird by main's y; the correction path is the measured one.) | **+0.000**, + toe-centre correction (§4) | 49 / 47 / 50 |
| Oracle | **BIND POSE** — no usable animation exists (§4) | — (single anim has 1 frame) | false — M0 = M1 = identity; the one frame's main tq is exact identity | OFF (moot) | n/a — place at dump trans.y (see §4) | 6 / 4 / 7 |
| Sharkey (optional, water) | `sharkey-idle` | 31 / 15.000 / 2.067 s | **false** — M0 = M1 = identity; bind 13/13 unit | either — main = 11.4° pure yaw; village1 used ON | waterline: posY = dump trans.y = 0.000 (no ground exists) | 13 / 11 / 14 |

Every character fits the B15 harness caps (`ANIM_MAX_JOINTS 96`,
`MERC_MAX_BONES 128`); assistant-village2 fits only exactly.

### Clip inventories and janim provenance (GOAL defskelgroup)

J3DA clip names are the janim names minus the `-ja` suffix. No
clip was borrowed across characters and no non-janim clip was
substituted.

- **sage-bluehut-ag** (3 anims, all K=72): `sage-bluehut-idle`
  26f @7.500; `sage-bluehut-idle-stand` 8f @7.241;
  `sage-bluehut-idle-prec-arm` 44f @7.372. Janim from
  `levels/village2/sage-bluehut.gc` (`*sage-bluehut-sg*`):
  `sage-bluehut-idle-ja`; his idle state plays it as the base loop
  (idle-stand is the post-task art elem, not the default).
- **assistant-village2-ag** (10 anims, all K=94):
  `assistant-village2-idle-a` 8f @3.750; `idle-to-b` 3f @2.727;
  `idle-b` 8f @3.621; `idle-to-a` 3f @2.727; `idle-after` 8f
  @3.621; `idle-hut-breath` 16f @7.500; `idle-hut-look-right` 9f
  @15.000; `idle-hut-start-welding` 20f @15.000; `idle-hut-welding`
  4f @7.500; `idle-hut-stop-welding` 14f @15.000. Janim from
  `levels/village2/assistant-village2.gc`
  (`*assistant-village2-sg*`): `assistant-village2-idle-a-ja`.
  Both placed instances run this janim as their base loop: the
  levitator instance cycles a↔b through the transition clips, the
  blue-hut instance takes random excursions to the hut-look-right
  / welding clips — a single looping clip for Build 16 is the
  janim, per the hero discipline (same call as village1 Keira).
- **warrior-ag** (1 anim, K=57): `warrior-idle` 51f @7.500.
  Janim `levels/village2/warrior.gc`: `warrior-idle-ja`.
- **gambler-ag** (6 anims, all K=70): `gambler-idle-tiptoe` 25f;
  `idle-look-1` 28f; `idle-fidget` 44f; `idle-scratch-1` 31f;
  `idle-look-2` 45f; `idle-scratch-2` 26f (all @15.000). Janim
  `levels/village2/gambler.gc`: `gambler-idle-tiptoe-ja`. (His
  game idle state random-picks among all six; the defskelgroup
  janim is tiptoe, and tiptoe is what a single-clip build loops.)
- **geologist-ag** (1 anim, K=76): `geologist-idle` 33f @7.442.
  Janim `levels/village2/geologist.gc`: `geologist-idle-ja`.
- **flutflut-bluehut-ag** (3 anims, all K=47):
  `flutflut-bluehut-idle-breathe` 33f @15.000;
  `idle-start-scratch` 13f @30.000; `idle-scratch` 9f @30.000.
  Janim `levels/village2/flutflut-bluehut.gc`:
  `flutflut-bluehut-idle-breathe-ja`; his idle state loops it,
  with the scratch pair as excursions.
- **ogreboss-village2-ag** (6 anims, all K=71):
  `ogreboss-village2-idle` 95f @15.000; `idle-bored` 26f;
  `idle-alt` 56f; `throw` 40f; `victory` 40f; `pre-throw` 43f.
  Janim `levels/village2/village2-obs.gc`:
  `ogreboss-village2-idle-ja`. Measured in §4, not in the cast.
- **oracle-ag** (1 anim, K=4): `oracle-idle` **1f** @30.000 —
  bind pose, §4. **sharkey-ag** (2 anims, K=11): `sharkey-idle`
  31f @15.000; `sharkey-chomp` 8f @15.000 (janim
  `engine/common-obs/sharkey.gc`: `sharkey-idle-ja`).

## 4. Per-character evidence and special cases

### Feet-centre corrections (fold-OFF characters)

Measured at frame 0, uncompensated, village1 Lane B method
(feet centre = mean of Lball/Rball worlds; authored facing =
ankle→ball horizontal direction, atan2(x, z), L/R averaged).
Apply with the existing `applyFeetCorr` (harness yaw =
actor_yaw − auth_face; origin shifted back by the rotated feet
centre):

```
assistant-village2: feet_c = (-0.386, +0.110)  auth_face = -77.04 deg (-1.34457 rad)
    (L/R facings splay -56.05/-98.03 deg in idle-a; the pelvis axis
     cross-checks at -82 deg. Her offset is small, so the splay
     costs little. Skin ymin -0.0062 -> offset +0.006.)
warrior:            feet_c = (-0.160, -0.061)  auth_face = -111.00 deg (-1.93732 rad)
    (L and R facings agree exactly: -111.00/-111.00 deg.)
geologist:          feet_c = (+0.114, +0.154)  auth_face = +78.11 deg (+1.36332 rad)
    (L/R +89.99/+66.23 deg; pelvis axis cross-checks at +90 deg.)
flutflut-bluehut:   toe_c  = (-5.555, +5.118)  auth_face = +128.54 deg (+2.24350 rad)
    (No Lball/Rball: centre = mean of the 8 toe joints, facing =
     ankle->frontToe, L/R +126.9/+130.0 deg, head-hips cross-check
     +130.6 deg. Toe skin ymin +0.002 -> offset +0.000. His tail
     feathers are authored 0.17-0.22 m BELOW the toe plane in
     every treatment (dominant bones tail2/tail3/tailFL/tailFR at
     all 5 phases) — expect the tail to kiss/clip the floor
     slightly; that is the authored pose, not a placement error.
     Do NOT plant by the tail.)
```

### Sage (blue hut) — the Samos trap, second instance

Same 74-joint rig, same clip family as village1 Samos:
M0 = M1 = diag(1.5) FIXED, bind unit except beard/belly detail
joints that carry the 1.5 locally (6/74 non-unit, none of them
structural). FULL treatment height 4.473–4.476 m = exactly 1.5×
the ident height (2.982–2.984 m, = bind 2.983 m). Ident loop:
skin ymin −0.001..+0.001, loop seam RMS 0.06 cm — clean. Root
drift is real authored motion (main trans span z 0.348 m, max dev
0.366 m — he paces/rocks in this idle; it returns, seam is clean).
Fold ON with offset +1.057 puts his balls at ≈ 0 (comp
−1.009/−1.046 + 1.057). **apply_mtx = false, fold = ON** —
identical treatment to village1 Samos, as expected.

### Gambler — fold ON

Yaw-dominant main (58.2° about −Y) with a small authored offset;
comp-space landmarks are constant to ±0.001 across all 5 phases
(balls −1.403/−1.409, ankles −1.275/−1.281, hips −0.202) — the
folded pose is the stable one. Loop seam frame0↔frame24: RMS
0.00 / max 0.00 cm (authored closed loop). Offset +1.431 from
comp skin ymin (−1.4313 at phase 0).

### Warrior — fold OFF

The fold's comp-space balls (+0.671) sit above his hips (+0.170):
folding stands him on his head. Uncompensated, both balls are at
+0.001 and the lowest skin verts are ankle-boned at 0.000. His
idle is a slow deep bow (51 frames, 6.8 s): height swings
3.06–4.20 m, head reaching x −1.274 at frame 0. Loop seam RMS
0.20 cm / max 4.71 cm — acceptable, no substitute clip exists
(only anim in the group).

### Geologist — fold OFF

Main f0 is a pure 180.0° flip about the horizontal diagonal
(+0.707, 0, −0.707) — the cleanest flip trap in either village.
Uncompensated: balls at +0.000/+0.000, loop seam RMS 0.05 cm.
His main also wanders (max dev 0.392 m, z span 0.429 m — he
rocks/shifts weight in the idle; no net drift past the seam).

### Oracle — BIND POSE (proof, same as village1)

From the file itself (`oracle-lod0.j3da`, **1,055 bytes total** —
and the VI2 copy is byte-identical to the VI1 extraction except
the 1 header byte naming the DGO):

- `anim_count = 1`; the single anim `oracle-idle` has
  `num_frames = 1`, K = 4, speed 0.5; its only frame's main
  transformq is **exact identity** (trans (0,0,0), quat
  (0,0,0,1), scale (1,1,1)); main translation span 0.0000 on
  every axis. Playing it is indistinguishable from bind pose.
- The J3DM model is the same 4-vert quad centred on the origin
  (y −0.250..+0.248, max_bones 3): the real oracle statue mesh
  is not in this bundle — a Lane A / coordinator problem, not
  something a clip choice can fix (village1 verdict, unchanged).

Placement note: oracle-2's err is +0.677 (support 11.706 vs trans
12.383) — the statue stands on a pedestal the surface probe reads
as the floor below. Ship bind pose at the **dump trans**
(240.547, 12.383, −1530.380), NOT at support_y. Do not borrow
another character's clip.

### Sharkey — optional water row

Identical file (1 header byte) and identical measurements to
village1: no ground plant exists; body extent at phase 0
y −2.072..+3.510; loop seam frame0↔frame30 RMS **9.41 cm** /
max 28.79 cm — the clip does not close and will pop every
2.067 s (flagged, not substituted; the only other clip is
`sharkey-chomp`, an action). If the parent wants him in Build
16: pos = dump trans (354.610, 0.000, −1697.115), yaw = dump
1.4156 rad, fold ON (harmless), apply_mtx = false.

### Ogreboss — measured, EXCLUDED from the Build 16 cast

- **No ground placement exists**: villageb-ogreboss-1 has no
  support surface in the bundle (the boss perch/cliff at
  y = 40.402 is not a probed floor), so there is no honest
  groundY to plant him on. He is a boss encounter, not a
  villager; shipping him at a guessed height would break the
  no-invented-placements rule.
- Traps, measured anyway for a future boss lane:
  **apply_mtx = false — M1-only trap.** M0 = identity,
  M1 = diag(1.5,1.5,1.5,1) FIXED; FULL height is exactly 1.5×
  ident at every phase (17.143–27.416 m vs 11.429–18.277 m);
  tq/bind ratio mean 0.991 (authored in bind space). His bind
  carries local non-unit scales (18/73 joints, e.g. head/jaw at
  0.871) but nothing that cancels a global 1.5.
  **Fold OFF**: main f0 = 170.5° about (−0.995, −0.016, −0.099)
  (X-pitch flip); folded skin ymin swings −11.90..−6.20.
  Ident phase-0 balls at +0.020. His idle genuinely moves
  (main drift max 1.764 m over 95 frames; loop seam RMS
  3.09 cm / max 31.52 cm — the janim does not close cleanly).
  If a boss lane ever places him: raw dump trans, ident,
  no fold, no clip-Y offset derivable from this data.

### Jaws — not a cast row

`jaws-ag` extracted (1 anim, `jaws-idle` 1f, 6 joints) and
`jaws-lod0` is in village2-merc, but jaws has **no row in
placements.csv** — in the game it is a child process spawned by
assistant-bluehut (its mouth mechanism), with no independent
placement. No attach is spec'd for Build 16; the file is on hand
if a later lane wants the hut attach.

## 5. What the parent hard-codes / implements (Build 16)

Per-character constants (posY = support_y + offset; yaw = dump
yaw 0.0 before feet-correction):

```
sage-bluehut:       model=sage-bluehut-lod0       j3da=sage-bluehut-lod0.j3da
                    clip=sage-bluehut-idle        apply_mtx=false fold=ON
                    pos=(387.204, 22.375+1.057, -1550.083) yaw=0
assistant-bluehut:  model=assistant-village2-lod0 j3da=assistant-village2-lod0.j3da
                    clip=assistant-village2-idle-a apply_mtx=false fold=OFF feet_corr=ON
                    feet_c=(-0.386,+0.110) auth_face=-1.34457
                    pos=(383.239, 22.375+0.006, -1550.181) yaw=0
assistant-levitator:model=assistant-village2-lod0 j3da=assistant-village2-lod0.j3da
                    clip=assistant-village2-idle-a apply_mtx=false fold=OFF feet_corr=ON
                    feet_c=(-0.386,+0.110) auth_face=-1.34457
                    pos=(355.185, 7.777+0.006, -1768.879) yaw=0
flutflut-bluehut:   model=flutflut-bluehut-lod0   j3da=flutflut-bluehut-lod0.j3da
                    clip=flutflut-bluehut-idle-breathe apply_mtx=false fold=OFF feet_corr=ON
                    feet_c=(-5.555,+5.118) auth_face=+2.24350
                    pos=(383.239, 22.375+0.000, -1550.181) yaw=0
warrior:            model=warrior-lod0            j3da=warrior-lod0.j3da
                    clip=warrior-idle             apply_mtx=false fold=OFF feet_corr=ON
                    feet_c=(-0.160,-0.061) auth_face=-1.93732
                    pos=(319.160, 9.406+0.006, -1620.295) yaw=0
gambler:            model=gambler-lod0            j3da=gambler-lod0.j3da
                    clip=gambler-idle-tiptoe      apply_mtx=false fold=ON
                    pos=(315.238, 9.406+1.431, -1644.594) yaw=0
geologist:          model=geologist-lod0          j3da=geologist-lod0.j3da
                    clip=geologist-idle           apply_mtx=false fold=OFF feet_corr=ON
                    feet_c=(+0.114,+0.154) auth_face=+1.36332
                    pos=(189.744, 10.292+0.003, -1605.137) yaw=0
oracle:             model=oracle-lod0             j3da=oracle-lod0.j3da (loaded for skeleton; NO clip)
                    BIND POSE                     apply_mtx=false fold=OFF
                    pos=(240.547, 12.383, -1530.380)  (dump trans.y, not support_y)
sharkey (optional): model=sharkey-lod0            j3da=sharkey-lod0.j3da
                    clip=sharkey-idle             apply_mtx=false fold=ON
                    pos=(354.610, 0.000, -1697.115) yaw=1.4156 (dump)
                    (loop seam pop 9.41 cm RMS every 2.067 s — test-card flag)
attach: none for any village2 character.
```

### Harness changes needed (spike2-b15 `main.c` → Build 16)

`setupChars()` is village1-hardcoded (13 hand-written blocks,
village1 file names and placement constants). Spec a
**data-driven per-level cast table** instead of a second
hand-written function:

1. **One table type for both levels.** A static array of
   entries with exactly the fields the current `Char` setup
   consumes:
   ```c
   typedef struct {
       const char* label;      // log label (ch->name)
       const char* merc_file;  // "village2-merc.j3dm"
       const char* model;      // "sage-bluehut-lod0"
       const char* j3da_file;  // "sage-bluehut-lod0.j3da", NULL = no anim file
       const char* clip;       // "sage-bluehut-idle", NULL = bind pose
       float pos[3];           // final pos3 (support_y + offset already applied)
       float yaw;              // actor yaw before feet-correction
       bool  apply_mtx;
       bool  fold_invmain;
       bool  feet_corr;
       float feet_cx, feet_cz; // model-space feet/toe centre
       float auth_face;        // radians
       int   attach;           // char index or -1
       int   attach_bone;
       float attach_off[3];
   } CastEntry;
   ```
   Two static tables — `CAST_VILLAGE1[]` (the existing 13 rows,
   transcribed from the current `setupChars` body, including
   Jak's apply_mtx=true and Daxter's attach) and
   `CAST_VILLAGE2[]` (the 8 rows above, + sharkey as a 9th
   row behind the same drop-on-missing behaviour) — selected by
   the Build 15 level config (the same key that selects
   `data=`/`texbundle=`; e.g. a `cast=village1|village2|none`
   config key defaulting to the level's own cast).
2. **`setupChars()` becomes a loop**: initialise defaults
   (attach=−1, apply_mtx=false, fold=true, feet_corr=false,
   identity invmain/attach_off — the current defaults), copy the
   entry's fields, call `applyFeetCorr` when `feet_corr` is set,
   then `loadMercFor` / `loadAnimFor` with
   `sdmc:/jakp0/<merc_file>` and `sdmc:/jakp0/<j3da_file>`.
   Preserve the current failure semantics: a missing file drops
   only that character and the boot log names it. Preserve
   ordering semantics: a riding character must come after its
   parent (village1's Daxter row stays after Jak's).
3. **`MAX_CHARS`**: village2 needs 9 (8 + optional sharkey) —
   inside the current 13, so no raise is needed for village2
   alone; keep the table length as `num_chars` per level.
   assistant-village2's 96 joints sit exactly at
   `ANIM_MAX_JOINTS` — do not lower it.
4. **SD package**: copy the 8 cast `.j3da` files from
   `phase1/village2/artgroup/` (sage-bluehut, assistant-village2,
   flutflut-bluehut, warrior, gambler, geologist, oracle,
   sharkey) into the Build 16 package next to `village2-merc.j3dm`.
   Note the Build 15 caveat: chars are forced off in texcache
   mode (merc tex ids live in combined-bundle space) — village2
   merc tex ids index **village2's own J3DT** (conversion.md
   §3/§4), so the cast build must run chars with the village2
   bundle bound the village1 way, or the texcache must learn the
   per-level bundle first. That wiring is the parent's call;
   this spec's numbers do not depend on it.

## 6. Files

- `phase1/village2/artgroup/` — census.txt, reconciliation.txt,
  33 `.j3da` (extraction of VI2.DGO).
- `phase1/village2/validate_village2_cast.py` +
  `validate_village2_cast_output.txt` — full validator run.
- `phase1/village2/measure_village2_cast.py` +
  `measure_village2_cast_output.txt` — compact trap measurements.
- `phase1/village2/cast-integration.md` — this spec.
- Tool change (jak-project tree, not this repo):
  `decompiler/artdump_main.cpp` — target DGOs from argv[2].
