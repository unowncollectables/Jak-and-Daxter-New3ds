# Lane B — cast animation clips for Sandover population (Build 13)

Dec 4, 2026. Method: identical discipline to the hero lane
(`phase1/artgroup/census-prediction.md`, `hero-anim-validation.md`).
Idle choice = the art group's declared janim in its `defskelgroup`
(GOAL sources at `/home/hatch/downloads/jak-project/goal_src/jak1/`);
frame-matrix treatment measured per character with
`phase1/population/validate_cast_anim.py` (generalizes
`validate_hero_anim.py`: same J3DA parsing, M0/M1 provenance from
`matrix_bits`, bind-scale comparison, treatment A/B skinning at 5
phases against `phase1/merc/village1-merc.j3dm`, both uncompensated
and with the Build 11 harness fold `inv(main frame-0 local)`).
Full raw validator output: `phase1/population/validate_cast_anim_output.txt`.
Loop seconds = `num_frames / (speed × 60)`, the hero convention.

## Headline table

| character | art group | chosen clip (or BIND POSE) | frames | loop s | apply_mtx verdict + measured scale | feet-plant / placement-Y offset | joints (J3DA / K / palette) |
|---|---|---|---|---|---|---|---|
| Keira (assistant) | `assistant-ag` | `assistant-idle-leaning-right` (janim) | 16 | 2.133 | **ident** — M0 = M1 = identity exactly (FIXED, mbits=0); treatments bit-identical; bind unit except 4 strap joints at 0.1033 (local accessory scale) | plants: Lball/Rball joints −0.025/−0.026, skin ymin −0.0316 constant at all phases → **offset +0.032, NO invmain fold** (see §2) + feet-centre/facing correction | 96 / 94 / 97 — **at the ANIM_MAX_JOINTS=96 limit, fits with zero headroom** |
| Explorer | `explorer-ag` | `explorer-idle` (janim) | 17 | 2.267 | **ident** — M0 = M1 = identity exactly (FIXED, mbits=0); bind 58/58 unit-scale | plants at phase 0: Lball +0.0014, skin ymin −0.0155 → **offset +0.016, NO invmain fold** (see §2) + feet-centre/facing correction; mid-loop skin ymin dips to −0.1308 = cane tip, not a foot | 58 / 56 / 59 |
| Farmer | `farmer-ag` | `farmer-sitting-cycle` (janim) | 24 | 9.739 | **ident** — M0 = M1 = identity exactly (FIXED, mbits=0); bind 63/63 unit-scale | SITTING pose; fold is safe (yaw-dominant main, §2). Comp-space: hips −0.135 stable, balls −0.738/−0.789, skin ymin −1.0472 at phase 0 → **offset +1.047 with the standard fold**; comp ymin range −1.047..−1.258 (the −1.258 extreme is Rhand + held item at ~frame 19–20, not feet) | 63 / 61 / 64 (J3DM max_bones only 42 — verts reference ≤ bone 42, walk/palette must still cover 64; harness already sizes `bones = max(max_bones+1, joints+1)`) |
| Yakow | `yakow-ag` | `yakow-idle` (janim) | 16 | 1.067 | **ident** — M0 = M1 = identity exactly (FIXED, mbits=0); bind 33/33 unit-scale | hooves plant at y=0: skin ymin +0.0001..+0.0004 at every phase → **offset +0.000, NO invmain fold** (fold would pitch the animal −104.6°, §2) | 33 / 31 / 34 |
| Sharkey | `sharkey-ag` | `sharkey-idle` (janim) | 31 | 2.067 | **ident** — M0 = M1 = identity exactly (FIXED, mbits=0); bind 13/13 unit-scale | **no ground plant — swimmer.** No feet; body extent at phase 0 y −2.072..+3.510 (loop ymin range −2.275..−2.072). Placement Y is a waterline choice, not derivable from the clip. Fold harmless (main = −11.4° yaw only, trans ≈ bind) | 13 / 11 / 14 |
| Evilplant | `evilplant-ag` | `evilplant-idle` (janim, only clip) | 17 | 1.133 | **ident — SAMOS-PATTERN TRAP, factor 6.** M0 = I, **M1 = diag(6,6,6,1)** FIXED (mbits=0); bind 15/15 unit-scale; clip tq translations match bind locals at ratio 0.99–1.00 (cf. Samos ≈1.000). FULL treatment gives height 3.70–4.06 m vs bind 0.661 m = exactly 6× → `apply_mtx = false` | rooted at origin: main trans identically (0,0,0); skin ymin +0.0026 at phase 0 (loop range −0.013..+0.006) → **offset 0.000** (fold safe: main is a pure 51.1° yaw, zero translation) | 15 / 13 / 16 |
| Oracle | `oracle-ag` | **BIND POSE** — no usable animation exists in the file (proof §3) | — (single anim has 1 frame) | — (0.033 nominal) | n/a — M0 = M1 = identity; the one frame's main tq is exact identity | n/a — the J3DM "model" is a 4-vert quad centred on the origin (y −0.250..+0.248); no feet, no body | 6 / 4 / 7 (J3DM max_bones 3) |

Harness constants checked in `phase1/spike2-b12/source/main.c`:
`ANIM_MAX_JOINTS 96` (loader rejects `jc > 96`; clip select also
requires `K ≤ 96`), palette = joints+1, capped by
`MERC_MAX_BONES 128`. **Every character fits.** Keira fits only
exactly: joints 96 = the limit (her J3DM max_bones is 93 — the
"93 bones" figure is the merc number; the J3DA skeleton is 96).
Side note for the coordinator: B12's `MAX_CHARS` is 3 — raising it
for the population is a harness edit outside this lane.

## 1. Clip inventories (reconciled against `art-elts.gc`)

J3DA anim counts match the `-ja` elements of each art group in
`engine/data/art-elts.gc` exactly, for all seven groups. Every
clip in every group has `matrix_bits = 0` (both frame matrices
FIXED) unless noted. Speeds/fps are the file's own `speed` field.

- **assistant-ag** (`art-elts.gc:20-29`, 7 anims, all K=94):
  `assistant-idle-leaning-right` 16f @7.500fps; `assistant-idle-leaning-left` 16f @7.500;
  `assistant-idle-transition-right-to-left` 9f @10.000; `assistant-idle-transition-left-to-right` 9f @10.000;
  `assistant-idle-wiping-brow` 17f @10.000; `assistant-idle-transition-to-welding` 11f @9.375;
  `assistant-idle-welding` 4f @7.500.
- **explorer-ag** (`art-elts.gc:798-806`, 6 anims, all K=56):
  `explorer-idle` 17f @7.500; `explorer-idle2-look-at-map` 11f @7.500;
  `explorer-idle2-look-right-map` 5f @7.500; `explorer-idle3-step-right` 15f @15.000;
  `explorer-idle3-looking` 4f @7.500; `explorer-idle3-step-left` 11f @15.000.
- **farmer-ag** (`art-elts.gc:807-812`, 2 anims, both K=61):
  `farmer-sitting-cycle` 24f, speed 0.041072 → 2.464 fps;
  `farmer-standing-cycle` 14f, speed 0.040881 → 2.453 fps.
  (The ~0.041 speed is the file's own field — the farmer's cycles
  really are authored at ~2.46 fps; frames 10–12 of sitting-cycle
  are an identical hold.)
- **yakow-ag** (`art-elts.gc:2513-2524`, 8 anims, all K=31):
  `yakow-idle` 16f @15.000; `yakow-graze` 41f @7.500; `yakow-walk` 16f @15.000;
  `yakow-run` 16f @15.000; `yakow-kicked` 9f @15.000; `yakow-walk-right` 16f @15.000;
  `yakow-walk-left` 16f @15.000; `yakow-kicked-in-place` 31f @15.000.
- **sharkey-ag** (`art-elts.gc:1932-1935`, 2 anims, both K=11):
  `sharkey-idle` 31f @15.000; `sharkey-chomp` 8f @15.000.
- **evilplant-ag** (`art-elts.gc:770-772`, 1 anim, K=13): `evilplant-idle` 17f @15.000.
- **oracle-ag** (`art-elts.gc:1461-1463`, 1 anim, K=4): `oracle-idle` **1f** @30.000.

### How each default was identified (defskelgroup janim, GOAL sources)

| character | source | janim |
|---|---|---|
| assistant | `levels/village1/assistant.gc:12-15` (`*assistant-sg*`) | `assistant-idle-leaning-right-ja` |
| explorer | `levels/village1/explorer.gc:11-14` (`*explorer-sg*`) | `explorer-idle-ja` |
| farmer | `levels/village1/farmer.gc:10-13` (`*farmer-sg*`) | `farmer-sitting-cycle-ja` |
| yakow | `levels/village1/yakow.gc:117-120` (`*yakow-sg*`) | `yakow-idle-ja` |
| sharkey | `engine/common-obs/sharkey.gc:51-54` (`*sharkey-sg*`) | `sharkey-idle-ja` |
| evilplant | `levels/village1/village-obs.gc:439-442` (`*evilplant-sg*`) | `evilplant-idle-ja` |
| oracle | `levels/village_common/oracle.gc:15-18` (`*oracle-sg*`) | `oracle-idle-ja` (exists but is a 1-frame no-op, §3) |

J3DA clip names are the janim names minus the `-ja` suffix, as
with the heroes. No clip was borrowed across characters, and no
non-janim clip was substituted: the farmer's janim is the
**sitting** cycle (the standing cycle exists in the same group
but is not the declared default), and Keira's janim is the
leaning-right idle (the game state machine cycles it with the
leaning-left idle via the two transition clips; a single looping
clip for Build 13 is the janim, per the hero discipline).

## 2. The invmain-fold trap — NEW for this cast (read before hard-coding)

The B12 harness folds `inv(main frame-0 local)` into every
character's placement (`loadAnimFor` computes it unconditionally).
That fold is only valid when main's frame-0 local is a
**placement** transform (yaw + offset), as for Samos (66° yaw)
and Jak. Measured main frame-0 rotations for this cast:

| character | main f0 rotation | fold verdict |
|---|---|---|
| assistant | **176.5° about (−0.677, +0.028, −0.735)** | **DO NOT FOLD.** The fold puts her head at comp y = −0.716 and her balls at +1.434/+1.478 — she renders head-down. In uncompensated space she is coherent: head +2.181, hips +1.412, balls −0.025/−0.026. Her main is a flipped root frame (like the yakow's), not a placement. |
| explorer | **176.6° about (+0.101, +0.055, −0.993)** | **DO NOT FOLD.** Same flip: comp-space balls at +1.320/+1.340, head below hips. Uncompensated: head +2.043, Lball +0.0014. |
| farmer | 136.3° about (+0.245, **+0.962**, +0.119) — yaw-dominant | Fold SAFE (Samos pattern). Comp-space anatomy is coherent sitting: hips −0.135, balls −0.738/−0.789, ankles −0.804/−0.854, stable at all phases. |
| yakow | **104.6° about (+1, 0, 0)** (pure X pitch) | **DO NOT FOLD.** Main is the quadruped's pitched root frame; the fold would pitch the whole animal by −104.6°. Uncompensated he stands correctly (hooves at y ≈ 0). Comp-space height inflates to 5.87–5.99 m vs the true 4.35–4.56 m — the fold's signature here. |
| sharkey | 11.4° about (0, −1, 0) — pure yaw | Fold harmless: comp and no-comp heights/ymin identical at phase 0 (5.5819 m / −2.0720). Either setting works. |
| evilplant | 51.1° about (0, +1, 0) — pure yaw, zero translation | Fold safe (and nearly a no-op: comp vs no-comp ymin differ by ≤0.0002). |
| oracle | identity | moot (bind pose). |

For the two no-fold humanoids the coordinator must also handle
the authored horizontal offset that the fold would have removed.
Measured at frame 0, uncompensated (model space):

- **Keira:** feet centre (avg of Lball/Rball worlds) =
  **(+3.563, −0.026, +4.656)**; authored facing (ankle→ball,
  horizontal) = **−91.06°** in atan2(x, z) convention (she faces
  −X in model space). If the harness places her origin at spot S
  with yaw φ, she stands at S + Ry(φ)·(3.563, ·, 4.656) facing
  φ − 91.06°; subtract the rotated feet-centre to stand her on S.
- **Explorer:** feet centre = **(+7.410, +0.010, −2.295)**;
  authored facing = **+179.50°** (faces −Z in model space). Same
  correction form.

The yakow needs no horizontal correction: his body is centred on
the origin in uncompensated space (bind Z span −2.350..+3.065,
feet at y=0), facing +Z (head joint at z = +2.294).

## 3. Oracle — proof of no usable animation (bind-pose placement)

From the file itself (`oracle-lod0.j3da`, **1,055 bytes total**):

- `anim_count = 1`; the single anim `oracle-idle` has
  `num_frames = 1`, K = 4, speed 0.5.
- Its only frame's main transformq is **exact identity**:
  trans (0,0,0), quat (0,0,0,1), scale (1,1,1); main translation
  span over the "loop" is 0.0000 on every axis. Playing it is
  indistinguishable from bind pose.
- The skeleton has **6 joints and no body**: `align`, `prejoint`,
  `oracle`, `camera`, `oraclereye`, `oracleleye` — the eye/camera
  nodes sit at bind y = 0 with clip worlds at +7.31/+8.93 (they
  are not skinned by the village model).
- The J3DM model `oracle-lod0` in village1-merc.j3dm is
  **4 verts, 1 draw, max_bones = 3**, y −0.250..+0.248 — a single
  quad centred on the origin, not a statue mesh. The real oracle
  body mesh is not in this bundle; that is a Lane A / coordinator
  problem, not something a clip choice can fix.

Verdict: **BIND POSE.** Do not borrow another character's clip.

## 4. Per-character evidence trail

All numbers from `validate_cast_anim.py` (5 phases per loop:
0 / 20% / 40% / 60% / 80%), treatment (a) ident unless stated.
Displacement-vs-bind is **not** quoted as a validity metric (per
the Samos precedent — these clips carry authored placement/pose);
height vs bind height, feet/root at the origin plane, and loop
seam are the discriminators.

### Keira — assistant-lod0 (3,981 verts, J3DM max_bones 93)
- Bind: skin height **2.7434 m** (y 0..+2.7434); joint Y span
  0..2.6672 (top Rhair1); main bind (0, 1.5304, 0.0585).
  Non-unit bind scales: only jg59/77/90/92 strap joints at
  0.1033 — local accessory scale, no global scale.
- Clip: M0 = M1 = I exactly. Ident loop height 2.670–2.683 m
  (lean crouch vs bind 2.743). Skin ymin **−0.0316 at every
  phase** (constant — the steadiest plant in the cast).
- Root drift: main trans span x 0.0039, y/z 0.0000; max dev from
  frame 0 = **0.0039 m**. Loop seam frame0↔frame15: RMS 0.00 cm,
  max 0.01 cm — clean loop.
- Camera joints walk to y = −32.85 (unskinned, no verts — same
  pattern as Samos's camera nodes; ignore).

### Explorer — explorer-lod0 (2,458 verts, max_bones 58)
- Bind: skin height **2.7847 m** (y −0.0116..+2.7731); joints
  0..2.6845; all 58 bind worlds unit-scale.
- Clip: M0 = M1 = I exactly. Ident loop height 2.763–2.971 m
  (he leans/sways on his cane — height genuinely varies).
  Skin ymin: −0.0155 (ph 0), −0.0558, −0.1216, **−0.1308**
  (ph 10.2), −0.0505. The deep extreme is vert-dominant bone 49
  `caneMID` — the cane tip, measured — not a foot. Feet joints
  at phase 0: Lball +0.0014, Rball +0.0194, Lankle +0.1001.
- Root drift: main trans span x 0.0273 / z 0.0098, y constant;
  max dev **0.0290 m**. Loop seam frame0↔frame16: RMS 0.00 /
  max 0.00 cm (frame 16 == frame 0 — authored closed loop).

### Farmer — farmer-lod0 (3,220 verts, max_bones 42)
- Bind: skin height **5.1539 m** — that figure is hat/hair tips
  (hat joint y 3.628, hair joint y 4.339, both unskinned-detail
  accessories above headEND 2.985); the body proper is human
  scale (head joint 2.670, hips 1.681, balls −0.005). All 63
  bind worlds unit-scale. Bind pose is a T-pose (hands at
  x ±1.498..±2.063) — displacement vs bind is meaningless here.
- Clip (sitting): M0 = M1 = I exactly. Ident no-comp height
  4.823–5.268 m (hat/hair sway). With the (safe) fold: height
  4.130–4.370 m, ymin −1.0472 / −1.0902 / −1.0471 / −1.0969 /
  −1.2581. The −1.2581 extreme's lowest verts are dominant
  bones 12 `Rhand` and 14 `fagLeft` — his hand and the item he
  holds swing down at ~frame 19–20; his feet do not move
  (comp balls −0.738/−0.789 at every phase, hips −0.135 ±0.001
  except −0.117 at that same beat).
- Root drift: main trans span x 0.0029 / y 0.0264 / z 0.0039;
  max dev **0.0236 m**. Loop seam frame0↔frame23: RMS 0.02 /
  max 0.09 cm — clean loop. No-comp phase-0 feet: Lball −0.0007,
  Rball −0.0049 (authored at the origin plane before the fold).

### Yakow — yakow-lod0 (2,325 verts, max_bones 33)
- Bind: skin height **4.0948 m** (y 0..+4.0948 — the top is
  head-bone horn/ear mesh; top joint leftEAR 2.9049, body main
  at y 2.4686, head forward at z +2.294). All 33 unit-scale.
- Clip: M0 = M1 = I exactly. Ident loop height 4.352–4.559 m,
  **skin ymin +0.0001..+0.0004 at all five phases** — hooves on
  the plane for the whole loop, zero placement offset.
- Root drift: main trans x span 0.0791 (±4 cm sway), y span
  0.0254, z constant; max dev **0.0487 m** — a breathing sway
  that returns, no net drift. Loop seam frame0↔frame15:
  RMS 0.27 / max 1.32 cm — near-closed, sub-visible cut.
- tq-vs-bind local ratios: 0.988–1.001 (mean 0.999) — the clip
  is authored exactly in bind space.

### Sharkey — sharkey-lod0 (1,354 verts, max_bones 13)
- Bind: skin height **5.5156 m** (y −2.0057..+3.5099 — the
  body's long axis, not a standing height); joint Y span
  −1.6055..0. All 13 unit-scale.
- Clip: M0 = M1 = I exactly. Ident loop height 5.582–5.785 m;
  ymin −2.0720 (ph 0) varying to −2.2750 mid-loop (fin/body
  sway). Nothing in the clip references a ground plane: main
  trans y ≡ 0, z ≡ −0.2598 (≈ bind −0.2609), x sways
  −0.1992..+0.1982 — he swims in place. Max root dev from
  frame 0 = **0.2305 m**, all in x, zero net drift.
- **Loop seam is the one rough edge in the cast:**
  frame0↔frame30 skinned RMS **9.41 cm**, max **28.79 cm** —
  the clip does not close; looping it cuts visibly. It is still
  the janim and the only idle in the group (the other clip is
  `sharkey-chomp`, 8f, an action) — flagged for the test card,
  not substituted.

### Evilplant — evilplant-lod0 (221 verts, max_bones 15)
- Bind: skin height **0.6608 m** (y +0.0026..+0.6634); joints
  0..0.5712; all 15 unit-scale; mesh and skeleton agree at this
  size (221 verts — a small plant, not the jungle boss).
- The trap, measured both ways (ident / FULL, no comp):
  height **0.617–0.677 m / 3.699–4.059 m**; FULL = 6.00× the
  ident size, exactly the M1 diag(6) factor, with nothing in
  the skeleton to cancel it. tq-vs-bind local translation
  ratios (frame 0, 12 joints with |bind| > 1 cm): 0.991–1.001
  for every joint except `head` (0.648 — a pose difference, its
  direction differs, not just length) — the Samos signature
  (his proven-trap ratios were 0.997–1.001).
- Root drift: **zero** — main trans is (0,0,0) in all 17 frames;
  only its yaw quat sways (51.1° base yaw ± ~6°). Loop seam
  frame0↔frame16: RMS 0.00 / max 0.00 cm (frame 16 == frame 0).

### Oracle — oracle-lod0 (4 verts, max_bones 3)
- Bind pose only, per §3. For the record: bind "height" 0.4980 m
  is the quad; the single clip frame animates nothing (its
  skinned disp RMS of 7.64 cm vs bind is just the clip's
  identity main tq differing from the `oracle` joint's bind
  local (−0.0433, 0, −0.0629) — there is no body to animate).

## 5. What the coordinator hard-codes (summary)

```
assistant: clip=assistant-idle-leaning-right apply_mtx=false fold=OFF  posY = groundY + 0.032
           + feet-centre correction (3.563, 4.656), authored facing -91.06 deg
explorer:  clip=explorer-idle                apply_mtx=false fold=OFF  posY = groundY + 0.016
           + feet-centre correction (7.410, -2.295), authored facing +179.50 deg
           (cane tip reaches groundY - 0.115 mid-loop at this offset; feet never do)
farmer:    clip=farmer-sitting-cycle         apply_mtx=false fold=ON   posY = groundY + 1.047
yakow:     clip=yakow-idle                   apply_mtx=false fold=OFF  posY = groundY + 0.000
sharkey:   clip=sharkey-idle                 apply_mtx=false fold=either  posY = waterline (Lane A)
           (loop seam cut 9.4 cm RMS / 28.8 cm max — expect a visible pop each 2.067 s)
evilplant: clip=evilplant-idle               apply_mtx=false fold=ON   posY = groundY + 0.000
oracle:    BIND POSE (no clip)               apply_mtx=false fold=OFF  posY = n/a (quad centred on origin)
```

`fold=OFF` means invmain must be identity for that character —
the B12 `loadAnimFor` computes it unconditionally, so this needs
a per-character flag in the harness, exactly like `apply_mtx`.
