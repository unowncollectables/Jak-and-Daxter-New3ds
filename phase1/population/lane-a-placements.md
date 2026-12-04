# Lane A — Build 13 actor placements (Sandover village cast)

Dec 4, 2026. Lane A (actor positions). Source data: OpenGOAL entity dump
`decompiler_out/jak1/entities/village1-actors.json` (178 actors) and the
shipped scene bundle `phase1/shrub/village1-full-shrub-geo0.bin`
(508,695 tris, the exact geometry the harness renders). Scripts that
produced every number below are in this directory: `analyze.py`
(bundle parser + Lane B ground probe), `anchors.py` (support surfaces +
prop overlap), `oracle_check.py`, `ropebridge_check.py`,
`merc_models.py` (J3DM parser).

## 1. The transform: IDENTITY

```
harness_pos = (trans.x, trans.y, trans.z)        -- metres, y-up, scale 1
harness_yaw = atan2(f.x, f.z),  f = R(quat) * (0,0,1)   -- see §3
```

No axis permutation, no sign flip, no scale, no translation. The game
entity frame **is** the harness frame.

### Why, from first principles

1. **The converter defines the bundle frame, and it does not transform.**
   `phase1/shrub/fr3_to_j3d_v4.cpp`, `emit_tree()` / `emit_shrub_tree()`:
   `o.pos[0] = v.x / 4096.f; o.pos[1] = v.y / 4096.f; o.pos[2] = v.z / 4096.f;`
   — FR3 world verts (already deinstanced/world-baked by upstream
   `unpack()`) go into the bundle as (x, y, z) / 4096, in that order,
   with no permutation or negation. 4096 game units = 1 m.
2. **The harness adds no transform either.** In
   `phase1/spike2-b12/source/main.c` the scene VBO is drawn with only
   the camera `Mtx_LookAt` modelView, and characters are placed by
   `groundWf() = T(pos3) · Ry(yaw) · invmain` in the same space. So a
   bundle-frame position and a `pos3` are directly comparable.
3. **The entity dump is in the same units.** Actor `trans` is
   `[x, y, z, 1/4096]` in metres, y-up (the dump's own scale field).
   Steps 1–2 leave exactly one candidate transform — identity — and §2
   verifies it against the geometry itself.

### ⚠ What this means for Build 12's Samos

`SAGE_POS = (32.6, -0.52, -19.2)` is **not** sage-23's actor position
under the verified transform, and no transform maps one to the other
(they are 285.4 m apart horizontally, 46.7 m apart in Y). The Build 12
spot is what its own docs say it is: a hand-probed flat patch in the
village proper (Lane B's probe of that spot, hero-anim-validation.md
§5, finds its dominant surface at −0.418 m — real ground, just not
Samos's). Samos's real floor — the Samos's-hut floor plane at
y = 46.203, shared with warpgate-2 9.5 m away — is at his actor trans.
**Build 13 should move Samos to the §4 row for sage-23**; his clip
treatment is unaffected (the harness folds `inv(main frame-0)` per
character at load, so he stands on whatever `pos3` he is given).
Coordinator note: Jak's Build 12 spot was chosen as "1.5 m from
Samos" — if Samos moves to the hut, Jak/Daxter's hand spot
(34.09, −19.35) no longer sits next to him. Jak and Daxter have no
actor trans anywhere (they are the player; no `eichar`/`sidekick`
actor exists in the dump), so there is no data-driven Jak position —
that pairing decision is yours, it is not in this table.

## 2. Verification (requirement was < 0.25 m on ≥ 3 anchors; got ≤ 0.024 m on 10)

Method: for each actor, list every near-horizontal (|normal Y| > 0.7)
bundle surface at the actor's exact (x, z) by barycentric interpolation
over the bundle's triangles, and take the **support surface** = the
highest surface at or below `trans.y + 0.05`. (Topmost-surface probing
is wrong here — several actors stand under roofs/floors, e.g.
explorer-4 has surfaces at 11.00, 17.51, …, 32.94 stacked above him.)
A ground actor's `trans.y` must equal its support surface if the
frames coincide; any permutation/sign/scale error would scatter these
by metres across a map spanning x ∈ [−221, 86], z ∈ [−119, 215].

| anchor | game trans (x, y, z) | mapped harness pos | support surface in bundle | error (trans.y − support) |
|---|---|---|---|---|
| sage-23 | (−132.659, 46.198, 213.468) | same | 46.203 (hut floor) | **−0.006 m** |
| warpgate-2 (prop, same floor) | (−123.106, 46.198, 214.231) | same | 46.203 | **−0.006 m** |
| assistant-11 | (−134.468, 34.165, 202.410) | same | 34.141 (hut lower floor) | **+0.024 m** |
| evilplant-2 | (−137.789, 47.030, 215.282) | same | 47.030 (planter/ledge) | **−0.000 m** |
| explorer-4 | (−58.901, 11.002, 33.158) | same | 11.000 (house floor) | **+0.002 m** |
| farmer-3 | (−4.160, 1.626, −66.099) | same | 1.629 | **−0.003 m** |
| yakow-8 | (−21.531, 1.499, −47.486) | same | 1.499 | **+0.000 m** |
| yakow-9 | (25.400, 1.847, −59.908) | same | 1.846 (a 3.11 surface above is a fence/roof line, not support) | **+0.002 m** |
| yakow-10 | (81.050, 0.744, −68.507) | same | 0.752 | **−0.008 m** |
| yakow-11 | (74.780, 1.783, −99.331) | same | 1.781 | **+0.002 m** |
| yakow-12 | (38.212, 0.686, −119.033) | same | 0.686 | **−0.000 m** |

Corroborating (non-ground) prop anchors — merc model placed by
`R(quat) + trans` (standard right-handed quaternion rotation) and
tested against bundle verts:

| prop | result |
|---|---|
| ropebridge-5 (ropebridge-32-lod0, quat yaw −0.619) | 31% of endpoint verts within 0.75 m of bundle verts; all-vert median distance 1.27 m. With the **conjugate** quat: *nothing* within reach at all — this is the anchor that pins the quat convention (§3). |
| ropebridge-4 (ropebridge-32-lod0, near-identity quat) | spans the gorge at its trans; endpoints land within 0.55–1.99 m of cliff verts under either convention (quat too close to identity to discriminate — stated, not hidden). |
| windmill-sail-4 (windmill-sail-lod0) | trans (−94.963, 40.286, 43.013); 9% of sail verts within 0.6 m of bundle verts (the hub/tower-top contact); highest support surface below the axle is 39.84, 0.45 m under the axle centre — a mounted axle, not a ground actor. |
| mayorgears-10/11/12 (mayorgears-geo) | placed inside the windmill/mayor tower volume at z ≈ 43, y 23–31, meshing heights — interior mechanism, touches no baked surface (0–1 sampled verts within 0.6 m). Frame-consistent by position cluster, not a ground anchor. |
| sagesail-6 (sagesail-lod0) | placed centre (−158.674, 81.914, 220.896), sail disc spans y 57.8–105.9 above the sage-hut spire — airborne/mast-mounted, 0% contact expected and found. |
| fishermans-boat-2 (fishermans-boat-lod0) | trans (−11.095, 0.000, 100.856) is open water: no bundle surface exists there (water is the merc water-anim layer, not the bundle). Placed hull spans y −1.15…+9.04 about trans.y = 0 — hull below, mast above the y = 0 waterline. Consistent, not a ground anchor. |

## 3. Facing-yaw convention

Harness: `groundWf` applies `Ry(yaw)`; merc models face **+z** at
yaw 0 (bind anatomy, animation-design.md §1: feet at y = 0 pointing
+z). The harness's own yaw values are defined by
`SAGE_YAW = atan2(36.6−32.6, 20.8−(−19.2))` and Jak's 0.0624 — i.e.
**yaw = atan2(dx, dz) of the desired facing direction**, equivalently
facing = (sin yaw, cos yaw) in xz.

Game side: sage-23's quat is identity and (per the convention above)
that must mean facing +z, yaw 0 — consistent. For any actor,
`f = R(quat)·(0,0,1)` with the standard right-handed y-up quaternion
rotation (the convention ropebridge-5's placement verifies), and
`harness_yaw = atan2(f.x, f.z)`. For pure-Y quats this reduces to
`yaw = 2·atan2(q.y, q.w)` (sign-normalised). All yaws in §4 were
computed with the full `R(quat)` form, not the pure-Y shortcut.

## 4. Placement table — every character actor

`harness pos` = (trans.x, **groundY**, trans.z) where groundY is the
probed support surface of §2 (use it, not trans.y — they differ by
≤ 0.024 m, but groundY is the measured floor). Placement-Y adjustment
is relative to groundY, for bind-pose placement (`invmain` =
identity). **All character models have bind-pose ymin ≈ 0** (measured
from village1-merc.j3dm: sage 0.000, assistant 0.000, evilplant
+0.003, explorer −0.012, farmer −0.007, yakow 0.000), so the
adjustment is 0.00 for every ground character. Jak's +0.678 is *not*
a model property — eichar-lod0's bind ymin is also 0.000; his +0.678
comes from his clip's frame-0, and the harness already compensates
any character's clip automatically via the per-char `invmain` fold
at load. If Build 13 attaches real clips to these characters, keep
adjustment 0.00 and let `invmain` do the same job it does for Jak.

| etype | actor | merc model | harness pos (x, groundY, z) | trans.y (Δ vs ground) | yaw (rad) | Y adj | confidence / notes |
|---|---|---|---|---|---|---|---|
| sage | sage-23 | sage-lod0 | (−132.66, **46.20**, 213.47) | 46.198 (−0.006) | 0.0000 (identity quat) | 0.00 | **High.** Hut floor, shared plane with warpgate-2. Supersedes Build 12's hand spot — see §1 warning. |
| assistant | assistant-11 | assistant-lod0 | (−134.47, **34.14**, 202.41) | 34.165 (+0.024) | 0.0000 (identity quat) | 0.00 | **High.** Keira stands on the hut's lower floor, 12.06 m below Samos's floor; the 46.24 surface at her (x, z) is the floor above her head — do not snap her to it. |
| evilplant | evilplant-2 | evilplant-lod0 | (−137.79, **47.03**, 215.28) | 47.030 (−0.000) | **+1.5800** (quat (0, 0.7103, 0, 0.7039), faces +x) | 0.00 | **High.** Rooted plant: support is a planter/ledge surface 0.83 m above the hut floor (46.20). Exact 0.000 m match. |
| explorer | explorer-4 | explorer-lod0 | (−58.90, **11.00**, 33.16) | 11.002 (+0.002) | 0.0000 (identity quat) | 0.00 | **High.** Indoors: floor at 11.000 with five surfaces stacked above (roof at 32.94). Bind ymin −0.012 — feet sit 1.2 cm into the floor in bind pose; inside tolerance, adj left at 0. |
| farmer | farmer-3 | farmer-lod0 | (−4.16, **1.63**, −66.10) | 1.626 (−0.003) | −0.0002 (≈ 0) | 0.00 | **High.** Quat carries a ~1° x/z tilt (standing lean in the data); the harness is yaw-only, so the lean is dropped — negligible. Model bbox is 5.15 m tall because of his raised tool, not an origin problem (ymin −0.007). |
| yakow | yakow-8 | yakow-lod0 | (−21.53, **1.50**, −47.49) | 1.499 (+0.000) | **−2.1948** | 0.00 | **High.** |
| yakow | yakow-9 | yakow-lod0 | (25.40, **1.85**, −59.91) | 1.847 (+0.002) | **+1.4114** | 0.00 | **High.** A second surface at 3.11 above its (x, z) is overhead geometry, not its ground. |
| yakow | yakow-10 | yakow-lod0 | (81.05, **0.75**, −68.51) | 0.744 (−0.008) | **+3.0014** | 0.00 | **High.** |
| yakow | yakow-11 | yakow-lod0 | (74.78, **1.78**, −99.33) | 1.783 (+0.002) | **−0.5103** | 0.00 | **High.** |
| yakow | yakow-12 | yakow-lod0 | (38.21, **0.69**, −119.03) | 0.686 (−0.000) | **−0.6423** | 0.00 | **High.** |
| sharkey | sharkey-12 | sharkey-lod0 | (−221.19, **0.00**, 58.49) — **trans.y, not a ground** | 0.000 (n/a) | 0.0000 (identity quat) | 0.00 (vs trans.y) | **Medium — special case, read the note.** See below. |

### sharkey-12 — what the data supports

sharkey's trans.y is exactly 0.000 and there is **no bundle geometry
at all within 20 m** of its (x, z) — it is offshore, west of the
village, in open water (the bundle contains no water surface; the
sea is the merc water-anim layer). The data supports reading
trans.y = 0 as the **sea-surface swim origin**, not a ground
position: fishermans-boat-2, the other water actor, also has
trans.y = exactly 0.000, and the beach ground nearby sits at
y ≈ 0.7 / −0.4, i.e. 0 is the waterline, not the seabed.
sharkey-lod0's bind bbox (y −2.006…+3.510, z −5.336…+3.065) is a
swimming body centred near its origin — placed at trans.y = 0 it
sits in the surface exactly as authored. **Placement: use
(−221.19, 0.00, 58.49) verbatim, yaw 0, no ground snap** (there is
nothing to snap to). Do not expect it to read as a "standing"
character; it is the lurker shark on patrol at the surface.

## 5. Named non-placements

| actor | reason |
|---|---|
| **oracle-1** (oracle-lod0) | **Its statue is already in the scene.** oracle-lod0 in village1-merc.j3dm is a 4-vert / 2-tri dummy quad (0.5 × 0.5 m, z = 0 plane — same dummy as warpgate-lod0 and village-cam-lod0). The real oracle statue is baked tfrag geometry: 14,926 bundle verts within 6 m (x, z) of its trans, spanning y −4.5…+38.1, with the nearest bundle vert 0.47 m from the actor origin. The actor itself is a logic/interaction point: its bsphere centre equals its trans exactly (r = 6.93 m), and its origin sits *inside* the statue's geometry, 0.35–0.60 m below the 18.10/18.35 surfaces at its axis — there is no floor at its trans.y (17.747) because the point is inside the statue, not on the ground. Its quat is a full 3-axis quat (facing (−0.675, +0.171, −0.718), yaw −2.3872) — the statue's authored orientation, already baked. **Do not place the dummy quad.** |
| warpgate-2 (warpgate-lod0) | Not a character, listed for completeness: same 4-vert dummy merc model. Its floor (the hut floor, 46.203) served as a verification anchor in §2; the actor is a logic point in Samos's hut. |
| eichar / sidekick (Jak / Daxter) | No actor exists in the village1 dump (they are the player characters). Their Build 12 placements stand as-is; see the coordinator note in §1 about Jak's spot being defined relative to Samos's old hand spot. |

No character actor is missing a model: sage, assistant, evilplant,
explorer, farmer, yakow and sharkey lod0s are all present in
village1-merc.j3dm (census models 29, 0, 1, 2, 3, 48, 33). The full
actor census of the dump (178 actors) contains no other character
etypes — the remaining etypes are villagea-part, money, hutlamp,
crates, eco, water volumes, cameras and the props used as anchors
in §2.

## 6. Reproduction

```sh
cd ~/workspace/jak-3ds-port/phase1/population
python3 analyze.py        # all 178 actors: Lane B ground probe vs trans
python3 anchors.py        # §2 support surfaces, yaws, prop overlap
python3 oracle_check.py   # §5 oracle statue evidence, sharkey void
python3 ropebridge_check.py  # §2 ropebridge quat-convention test
python3 merc_models.py    # §4 bind-pose bboxes (ymin ≈ 0 evidence)
```
