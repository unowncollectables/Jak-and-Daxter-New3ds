# Citadel cast — Build 18 (Lane A) integration spec

Dec 4, 2026, night shift 1, Lane A. The citadel counterpart of the
village2 work (`phase1/village2/cast-integration.md` is the method).
Integrated in the lane tree `phase1/spike2-b18-citadel/` (copy of
spike2-b17; b17 untouched): `setupCharsCitadel()`, level-table
cast=3, `MAX_CHARS` 13 → 16, BUILD_NUM 18. **Builds clean** (§6).
Validators: `measure_citadel_cast.py` (+ `_output.txt`, the trap
numbers quoted here) and `validate_citadel_cast.py` (+ output):
**PASS, 14/14 cast rows** (model in bundle, clip exists, joints ≤
ANIM_MAX_JOINTS 96, palette ≤ MERC_MAX_BONES 128, frame-matrix
diag as measured).

## 1. Extraction — CIT.DGO art groups (`phase1/citadel/artgroup/`)

Citadel's groups had never been extracted. Same shipped `artdump`
(the village2 argv[2] DGO-list change), run as:

```sh
./build/Release/bin/artdump \
  /home/hatch/workspace/jak-3ds-port/phase1/citadel/artgroup "CIT.DGO"
```

60 art groups → 56 `.j3da` files. **Reconciliation: EXACT —
2,434/2,434 blocks** across all CIT groups (the one "NOT FOUND"
line in reconciliation.txt is the tool's hard-coded village1
sage-clip sanity string, not a citadel group). All files are
ISO-derived workspace/SD only, never GitHub.

## 2. Census — who is a character, who is placed

Character = placed actor whose etype has a merc model in
citadel-merc.j3dm AND an art group with clips. Of 307 placements,
the character etypes are babak (×5), the four sagecages,
assistant-lavatube-end, and citb-robotboss. Everything else is
machinery/props (citb-* parts, discs, arms, launchers, crates,
money, eco…) — out of this lane's scope by the brief's own
definition, not dropped silently.

**Placed (14 harness rows):**

| row | actor | model / clip | placement basis |
|---|---|---|---|
| babak ×5 | babak-391/392/393/394/396 | babak-lod0 / `babak-idle` | support_y + 0.070 (see §3) |
| assistant | assistant-lavatube-end-3 | assistant-lavatube-end-lod0 / `assistant-lavatube-end-idle` | dump trans, feet-corr, +0.012 |
| cage ×4 | blue/red/yellow/green-sagecage-1 | citb-sagecage-lod0 / `citb-sagecage-<sage>-idle` | dump trans verbatim, dump yaw |
| sage ×4 | (child processes of the cage actors — no own actor rows) | bluesage/redsage/yellowsage/green-sagecage-lod0 / `<sage>-idle` janims | cage trans verbatim, yaw-corrected (§3) |

The sages have no actor rows of their own in the dump: in the game
each `citb-sage` is spawned by its cage actor at the cage's trans.
Placing sage + cage as a pair at that trans is the game's own
construction, not an invented placement. Cage and sage clips are
frame-count-synced pairs (151 f for blue/red/yellow, 92 f green) —
they sway together.

**Non-placements (named, with reasons):**

- **evilbro-citadel / evilsis-citadel** — models in the bundle
  (75 joints each) and art groups exist, but **no actor rows** in
  citadel-actors.json: they are cutscene spawns of the citb-sage
  logic, with no level placement to take verbatim. Their only
  idle clips are also **1 frame** (bind-pose class, the oracle
  precedent): evilbro main f0 is a 179.4° X-flip with skin ymin
  −1.163 ident; evilsis main is exact identity, ymin +0.001. A
  future cutscene lane has everything it needs on disk.
- **citb-robotboss-1** — has an actor row (2794.485, −35.000,
  −4712.790) but **no support surface** and is a **9-model
  assembly** (body + head, nose, gun, belly, both shoulders, both
  arms, each its own skeleton group); the body model's only idle
  is **1 frame, K=1, main identity** — bind pose. Measured anyway:
  M0 = M1 = identity, bind y +2.329..+34.932 (origin at arena
  floor). Excluded per the village2 ogreboss precedent (boss
  encounter, no honest single-model placement); a boss lane can
  plant the assembly at the dump trans in bind pose.
- **citb-bunny** — full art group (7 clips; janim `citb-bunny-idle`
  151 f @60, matrix_bits=2 — the only cast-adjacent clip with a
  per-frame M1; FULL treatment plants it, ident sinks it 0.19 m)
  and a merc model, but **no actor row**: bunnies are spawned by
  the citadelcam "citadel-bunnies" event. No placement exists to
  take verbatim.
- **citadelcam-1** — a 4-joint camera actor, not a character.

## 3. Clips and trap treatments (all measured, none assumed)

Loop seconds = frames / (speed × 60). Every placed character has
`apply_mtx = false` and `matrix_bits = 0` (both frame matrices
FIXED) — with the one headline exception in kind, not in value:

- **Green sage (green-sagecage) — the SAMOS TRAP, third instance.**
  74 joints (Samos's rig, beard detail joints and all): M0 = M1 =
  diag(1.5,1.5,1.5) FIXED; FULL height 4.384–4.502 m vs bind
  2.983 m; ident height 2.923–3.001 m. **apply_mtx = false.**
- **Babak** (47 joints, K=45): M identity, bind all unit.
  `babak-idle` 15 f @9.546, loop 1.571 s, seam RMS 1.57 cm.
  Provenance: babak's defskelgroup janim is **−1** (none); the
  clip is code-driven — `engine/common-obs/babak.gc`'s nav-enemy
  idle plays `babak-idle-ja`. Main f0 is a 95.0° quadruped pitch
  frame: **fold OFF** (fold buries him, ymin −1.366..−1.335);
  ident plants both balls at +0.002, phase-0 skin ymin −0.070 →
  **posY = support_y + 0.070**, no feet-centre correction (yakow
  pattern; authored facing L/R splays ±20° about 0, feet centre
  (−0.054, +0.294)). babak-392 is the support outlier (trans
  +0.780 above probed support — prop/slope not in the static
  bundle, conversion.md §5); he is planted on his support like
  the others and the discrepancy is recorded, not hidden.
- **Assistant-lavatube-end (Keira)** (94 joints, K=92 — fits, 2
  spare): the Keira rig family exactly — M identity, the same 4
  strap joints at 0.1033, janim `assistant-lavatube-end-idle`
  8 f @3.750, loop 2.133 s (her only clip). Main f0 = 175.3° flip
  → **fold OFF + feet-centre correction**: feet_c =
  (−1.510, +2.852), authored facing +162.10° (L/R +161.32/+162.89,
  auth_face = 2.8293 rad). Ident skin ymin is a constant −0.0122
  → offset **+0.012**. No support surface exists at the exit (the
  warpgate actor shares her trans.y −39.494, which is the
  floor-authored value), so posY = dump trans.y + 0.012 — the
  oracle-pedestal precedent.
- **The sages and their cages — suspended, fold OFF, verbatim.**
  The cage bind spans y −12.382..+0.075: the origin is the hang
  point and the cage hangs BELOW it. Ident reproduces that
  (ymin −12.389..−12.384); fold flips the cage above its origin
  (ymin −0.077) — **fold OFF for all 8 rows**. The sages' idles
  (151 f @15.000, loop 10.067 s; green 92 f, 6.133 s) carry mains
  that dangle the body ~8 m below the origin, inside the cage:
  ident balls at y ≈ −8.15 for blue/red/yellow, −5.46 green
  (green's main is a 90.2° yaw; blue's a 174.0° X-pitch; red's
  173.7°; yellow's a 71.4° yaw). Fold would lift every sage out
  of his cage (fold ymin −2.75/−2.23/−1.49/−1.10) — OFF, and the
  dump trans is used **verbatim** (no ground exists; suspended
  by design, the sharkey precedent). Facing is corrected by yaw
  only — rotation about the hang origin, NO feet-centre
  translation (the dangling horizontal offset is authored pose,
  e.g. blue's hips at z +1.337): harness yaw = actor_yaw −
  authored facing → blue 0.3840 (facing 0.00°), red +1.0750
  (−61.59°), yellow −1.2470 (+71.45°), green 0.0 (L/R splay
  +8.6/−9.3° about ~0). Cage yaw = dump yaw verbatim (blue
  0.3840, others 0). Loop seams (ident, f0 vs last): blue RMS
  11.52 cm / max 52.55, red 8.53 / 24.37, yellow 1.57 / 9.15,
  green 0.06 / 1.09 — the coloured sages' 151-frame idles do not
  close perfectly; flagged here, not substituted (they are the
  janims; the cage clips share the same seam by construction).

## 4. Harness integration (spike2-b18-citadel)

- `setupCharsCitadel()` follows the village2 function pattern
  (the b17 tree's actual pattern — per-level function, not the
  CastEntry table the village2 spec proposed but b16 did not
  adopt): defaults apply_mtx=false, fold=false for every row
  (citadel is the first cast where fold is OFF across the board),
  `loadProgress("Characters", n, 14)` between character loads.
- Level table: citadel row cast 0 → **3**, title drops "(no cast
  yet)"; `applyLevel` maps cast 3 → `cfg_cast = "citadel"`;
  `loadLevelData` dispatches on it. Citadel merc tex ids index
  citadel's own J3DT, so the cast is correct in texcache mode
  (the village2 situation, not village1's).
- `MAX_CHARS` 13 → **16** (citadel needs 14; village1's 13 and
  village2's 9 unaffected). Largest rigs: assistant 94 joints /
  bluesage palette 93 — inside ANIM_MAX_JOINTS 96 /
  MERC_MAX_BONES 128.
- SD package additions for the convergence build (next to
  citadel-merc.j3dm, which the b17 package does not yet carry):
  `citadel-merc.j3dm` + 7 `.j3da` from `phase1/citadel/artgroup/`:
  babak, assistant-lavatube-end, citb-sagecage, bluesage,
  redsage, yellowsage, green-sagecage (all `-lod0.j3da`).

## 5. Build

`make` in `phase1/spike2-b18-citadel/` (devkitARM): **clean,
exit 0** — `spike2-b18-citadel.3dsx` built (253,432 B). Only
warnings are the pre-existing b17 ones (texcache snprintf /
linker GNU-stack note); none from the new code.

## 6. Test

Azahar 2127.0.1 is present in this environment and was run once
(~50 s, SD card staged with the citadel bundle, merc, and the 7
cast .j3da files): **it produced no harness log at all**
(`jakp0-s2-log.txt` never created), and the level selector cannot
be driven headless in any case — so the cast-load confirmation
rests on the host validator (PASS 14/14, §0) and the trap
measurements, with Nate's hardware run as the real verdict.
Stated plainly: no emulator evidence for this lane.
