# Hero animation validation — Jak (eichar) + Daxter (sidekick) stance loops

Lane B, Dec 4, 2026. Host validation with
`phase1/artgroup/validate_hero_anim.py` (generalized from the Build 11
Samos validator), skinning against Lane A's
`phase1/merc/game-merc.j3dm` (eichar-lod0: 3,328 verts, max_bones 81;
sidekick-lod0: 1,311 verts, max_bones 47 — both present and parsed).
Clips: `eichar-stance-loop` and `sidekick-stance-loop`, both 11 frames,
speed 0.123458 → 7.41 fps, 1.485 s loop.

**Headline: the two heroes are opposite cases of the frame-matrix
question. Jak's M0/M1 are REAL and must be applied; Daxter's are a
non-issue. Do not copy the Samos treatment (bones 1/2 identity) onto
Jak — it shrinks him to 0.714×.**

---

## 1. M0/M1 report (measured, exact)

### Jak — `eichar-stance-loop`, matrix_bits=0 (both FIXED)

```
M0 = M1 = diag(1.4, 1.4, 1.4, 1)   — constant, no rotation, no translation
```

Same shape as Samos's trap (diag scale, fixed block) but a different
value (1.4, not 1.5) — and, decisively, a different relationship to
the skeleton (§2).

### Daxter — `sidekick-stance-loop`, matrix_bits=1

- **M1 FIXED = identity**, exactly.
- **M0 PER-FRAME** (head of every frame's data64 stream): rotation and
  scale are **identity in all 11 frames**; only the translation moves,
  a small sway that is 0 at frames 0 and 10 and peaks at frame 5:

| frame | M0 translation (m) |
|---|---|
| 0 | (0, 0, 0) |
| 1 | (+0.000128, −0.004393, −0.000170) |
| 2 | (+0.000600, −0.015405, +0.000390) |
| 3 | (+0.001200, −0.028673, +0.001234) |
| 4 | (+0.001691, −0.039452, +0.001959) |
| 5 | (+0.001840, −0.042717, +0.002188) |
| 6 | (+0.001600, −0.037068, +0.001932) |
| 7 | (+0.001135, −0.026249, +0.001415) |
| 8 | (+0.000610, −0.014118, +0.000788) |
| 9 | (+0.000185, −0.004261, +0.000241) |
| 10 | (0, 0, 0) |

Max |translation| ≈ 4.3 cm (Y dip at frame 5). This is an align-node
sway, and bone 1 (align) has **no children** in the sidekick jg — no
joint is parented to bone 1 — so M0 cannot deform the body walk at
all. It only matters if a future harness consumes the align node for
placement; at ≤4.3 cm it is below placement noise either way.

## 2. Treatment A/B (skinned, ≥5 phases: 0 / 2.2 / 4.4 / 6.6 / 8.8)

Treatments: **(a)** Build 11 treatment — bones 1/2 identity,
transformqs verbatim. **(b)** Full walk — bones 1/2 = M0/M1.
Reported uncompensated (the discriminating form: height vs bind
height, feet vs y=0) and with the B11 harness fold
(inv(main frame-0 *local*) — the harness inverts the raw transformq
local via `tqLocal`, so the fold does **not** cancel a scaled M1).

### Jak — bind skin height 3.2455 m (y 0..3.2455)

| treatment | height (m) across phases | ymin | verdict |
|---|---|---|---|
| (a) identity, no comp | 2.261–2.291 | −0.007 | coherent but **0.714× scale** |
| (a) identity, B11 comp | 2.251–2.279 | −1.032 | same shrink, origin at main |
| (b) full M, no comp | **3.165–3.207** | **−0.010** | **bind height, feet at 0** |
| (b) full M, B11 comp | 3.151–3.191 | −1.033 (all phases) | correct size, origin at main |

Why (b) is right for Jak and was wrong for Samos: **Jak's bind
skeleton itself carries the 1.4.** 81 of 83 bind worlds have basis
row lengths exactly (1.4, 1.4, 1.4) (exceptions: align/prejoint) —
the global scale is in his inverse-bind data, so the walk needs
M = diag(1.4) at bones 1/2 to cancel it, and with M applied the
skinned stance reproduces the authored mesh (height 3.17–3.21 m vs
bind 3.2455 m, the small deficit being the stance crouch; feet at
y = −0.010 ≈ 0). Samos's bind worlds were unit-scale (row lengths
1.000) while his M was 1.5 — a genuine mismatch, hence the trap.
Jak at (a)'s 2.26–2.29 m would also be visibly wrong against the
proven cast scale: Keira (assistant-lod0) is 2.743 m and the explorer
2.785 m in the same J3DM metre space; a 2.29 m Jak-with-hair-spikes
would stand well under Keira. At (b) he is 3.17–3.21 m including the
hair spike (joint top MhairB 2.9418 in bind; skin p99 = 3.03 m).

Displacement-vs-bind is large under both treatments (RMS 59 cm at
(b), 88 cm at (a)) and is **not** a validity metric here, per the
Samos precedent: the stance is a posed idle (main yaw −23.0°, arms
down) measured against a bind pose, so extremities legitimately sit
far from bind. Height + feet + cast scale decide, and all three
point the same way.

**Chosen for Jak: (b) full walk, M0/M1 applied.** With the B11 fold,
his feet sit at ymin = −1.033 m relative to the placement origin at
every phase (stable to ±0.001 — no ground bob), so the harness
placement Y must be ground Y + 1.033 (§5).

### Daxter — bind skin height 1.8913 m (y −0.4623..+1.4290, ears/tail included)

| treatment | height (m) across phases | ymin (no comp) |
|---|---|---|
| (a) identity | 1.611–1.694 | −0.268..−0.098 |
| (b) full M | 1.611–1.694 | identical to (a) at every phase |

Treatments are **bit-identical in outcome**: M1 = I and M0 touches
only the childless align bone. **Chosen for Daxter: either — use the
B11 treatment (a) for uniformity with the harness; there is no M
trap in his data.** His stance height varies 1.61–1.69 m across the
loop (ear/tail motion), feet never at y=0 — see §4, that absence is
the placement evidence.

## 3. Bind anatomy (measured)

Method: bind worlds = inverse of the J3DA inverse-bind matrices;
height = world-Y span of joint translations, cross-checked against
the J3DM bind-pose vertex span.

### Jak (eichar-lod0, 83 joints, K=81)
- Joint Y span: −0.0025 (Lball) .. +2.9418 (MhairB) → **2.9443 m**;
  skin span **3.2455 m** (hair mesh extends past the tip joint).
- All positions below are in Jak model space (the 1.4-scaled
  skeleton space = J3DM space; this is the space the harness's
  palette lives in).
- **Lshould (jg13) bind world: (+0.224, +2.037, −0.070)**
- **neckB (jg6) bind world: (0.000, +2.310, +0.056)**
- main (jg2) bind world: (0, +1.442, 0) — pelvis-height root.
- Stance frame-0 (treatment b): Lshould world (0.199, 2.117, −0.114);
  in comp space (after invmain fold): **Lshould (0.138, 1.089, −0.215)**,
  neckB (−0.066, 1.271, −0.088).

### Daxter (sidekick-lod0, 49 joints, K=47)
- Joint Y span: −0.1219 (tailEnd) .. +1.3236 (earMidR) → **1.4455 m**;
  skin span **1.8913 m** (y −0.4623..+1.4290 — ear tips and tail fur
  extend past the joints). No bind scale anywhere (all row lengths 1.0).
- X span (joints) ±0.636 — that is his ears flared in bind, not body
  width. Z span −0.062..+0.146.
- **Origin vs body:** in bind, his origin sits at **feet level**
  (Lball/Rball joints at y = +0.0187, tailEnd hanging to −0.1219
  behind/below). His main joint bind world is (0, +0.5209, +0.0183).
  But that bind relationship does **not** survive into the stance
  clip (§4): in stance, nothing in his body touches y=0.

## 4. Daxter placement decision: **SHOULDER**

### Main-channel analysis (transformq k=0 → bone 3 `main`)
Per-frame translation: x +0.109..+0.119, y +0.660..+0.685,
z +0.048..+0.073. **Near-constant**: max deviation from frame 0 over
the whole loop is **3.4 cm** (a breathing bob, mostly +y/+z drift to
frame 5 and back). It carries **no authored ground placement** —
contrast Samos's main (1.11 m horizontal offset, 66° yaw). What it
does carry is a constant **lean**: frame-0 quat (0.133, −0.002,
0.313, 0.941) = **39.7° of rotation about axis (0.39, −0.01, 0.92)**
— a sideways-forward perch lean, present in every frame. His main
sits at y ≈ 0.66 in model space (bind main local height 0.52 + pose).

### The decisive evidence — the stance plants nothing at y=0
Uncompensated stance landmarks, frame 0 (identical at frame 10;
frame 5 similar, all *higher*):

| landmark | stance y (m) | bind y (m) |
|---|---|---|
| Lball / Rball (feet) | **+0.126 / +0.140** | +0.019 |
| Lankle | +0.222 | +0.019 |
| tailEnd | +0.062 | −0.122 |
| hips | +0.588 | +0.431 |
| head | +1.079 | +0.982 |

Jak's stance plants his feet at y = −0.010 and Samos's plants his
staff at +0.009 — ground-authored clips put their contact at the
model origin plane. Daxter's stance lifts **every** candidate
contact ≥6 cm off the plane, feet ≥12.6 cm. Placed on the ground at
his origin he would hover with his tail in the air; the clip is
authored relative to an attach frame, not a ground plane. In Jak 1
that attach frame is Jak's shoulder.

### Leg channels — extended, dangling
In the stance pose (comp space, origin at his main): hips at
y = −0.096; both legs at **extension ratio 0.993 (L) / 1.000 (R)**
(thigh→ankle reach ÷ segment sum — fully straight, not tucked);
ankles at y = −0.436/−0.459, balls at y = −0.465/−0.494 with toes
pushed forward to z = +0.264/+0.252. Legs hang straight down-forward
past the seat — a perch dangle, not a weight-bearing stand (a
standing Daxter would have feet flat at the origin plane, per bind).

### Harness-ready attach math (Jak treatment (b), frame-0 numbers)
Daxter rides **Jak's Lshould — jg13, bone 14** (neckB jg6/bone7
rejected: midline, comp-space (−0.066, 1.271, −0.088) puts him on
Jak's neck under the hair (MhairB comp y = 1.89); Lshould is the
anatomical shoulder and his canonical perch).

```
W_dax = W_jak · invmain_jak · world_jak[14] · T(offset)
```
- `world_jak[14]` at stance frame 0: translation (0.199, 2.117, −0.114)
  in Jak model space; after the invmain_jak fold (comp space):
  translation **(0.138, 1.089, −0.215)**.
- Daxter's origin, after his own invmain fold (which stays inside his
  palette compose as usual), **is his main joint**: his seat (hips
  joint) sits 0.096 m below origin, tailBase 0.169 m below, feet
  dangling to −0.49 m, toes +0.26 m forward (his comp-space axes).
  So the origin must sit **above** the shoulder point by the seat
  drop (0.096) plus shoulder-surface clearance (~0.06 — the Lshould
  joint is inside the shoulder mesh): desired origin in Jak comp
  space = (0.138, 1.089 + 0.156, −0.215) = **(0.138, 1.245, −0.215)**.
- `offset` (bone-14 local frame, frame 0, accounting for the bone's
  1.4-scaled rotation R): **offset = (−0.108, +0.003, +0.026)**
  (this is R⁻¹·(0, 0.156, 0); verified R·offset = (0, 0.156, 0)).
  If the harness prefers a pure seat-on-joint attach with no surface
  clearance, use offset = (−0.067, +0.002, +0.016) (= R⁻¹·(0, 0.096, 0)).
- Because the attach rides `world_jak[14]` per frame, Daxter
  inherits Jak's shoulder motion through the loop automatically;
  the offset is a constant. Recompute offset if Jak's clip changes
  (it is derived from frame-0 bone rotation).

## 5. Jak's ground spot (shrub bundle probe)

Method: parsed `phase1/shrub/village1-full-shrub-geo0.bin` (J3DL v3,
508,695 tris), kept near-horizontal tris (|normal Y| > 0.7), sampled
surface Y by barycentric interpolation on a 9×9 grid over an r=0.5 m
disc at each candidate; reported = dominant cluster (histogram peak
±0.1 m). Sanity check at Samos's spot (32.6, −19.2): dominant
surface **−0.418 m**, cluster spread 0.100 m — note this is **0.10 m
above** his harness placement y = −0.52, so either Build 9's −0.52
came from a different measure (vertex-based) or Samos stands ~10 cm
sunk; flagged for the lead, and the *relative* deltas below are the
robust part.

| candidate | dist/dir from Samos | ground Y (m) | cluster spread | read |
|---|---|---|---|---|
| (32.75, −17.71) | 1.5 m toward centre | −0.400 | 0.136 | uneven |
| (32.80, −17.21) | 2.0 m toward centre | −0.386 | 0.130 | uneven |
| (32.85, −16.71) | 2.5 m toward centre | −0.376 | 0.099 | sloped |
| (31.11, −19.05) | 1.5 m perp (−x) | −0.535 | 0.095 | sloped down |
| (30.61, −19.00) | 2.0 m perp (−x) | −0.577 | 0.077 | descending |
| **(34.09, −19.35)** | **1.5 m perp (+x)** | **−0.355** | **0.026** | **flat** |
| (34.59, −19.40) | 2.0 m perp (+x) | −0.368 | 0.026 | flat |
| (35.09, −19.45) | 2.5 m perp (+x) | −0.382 | 0.026 | flat |

**Recommended Jak spot: (x, z) = (34.09, −19.35)** — 1.5 m from
Samos on the +x perpendicular (away from the toward-centre slope),
**ground Y = −0.355 m** (dominant surface; patch flatness: 2.6 cm
spread, σ = 0.007 over the r=0.5 disc — the flattest patch found
within 3.5 m; the whole +x strip out to 2.5 m is equally flat if
more clearance from Samos is wanted). The patch is +0.063 m above
Samos's measured surface (−0.418) — in Samos's harness convention
(−0.52) that maps to ≈ −0.457 before the comp adjustment below.

Placement Y for the harness: Jak's feet sit at −1.033 relative to
the B11-fold placement origin (§2), so **placement origin Y =
−0.355 + 1.033 = +0.678** (or −0.457 + 1.033 = +0.576 in the
Samos-convention mapping). Facing: yaw to village centre (36.6, 20.8)
from his spot = atan2(2.51, 40.15) = **0.0624 rad (3.58°)** in the
harness's Ry convention (Samos's equivalent is the familiar 0.0997).

Daxter needs no ground spot — he ships on the shoulder (§4).

## 6. Caveats

- All A/B numbers are skinned against game-merc.j3dm as delivered by
  Lane A during this run; if Lane A re-exports, re-run the validator
  (one command per character, see its docstring).
- The Daxter offset's 0.06 m surface clearance is an estimate from
  joint-vs-mesh anatomy, not a measured mesh contact; expect ±3 cm
  of visual tuning on hardware.
- The Samos-spot Y discrepancy (−0.418 measured vs −0.52 harness) is
  unresolved from geometry alone; Jak's *relative* placement (+0.063
  vs Samos's surface, same probe) is the safe number to carry.
