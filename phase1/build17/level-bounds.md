# Build 17 Lane A — level bounds & generic-orbit cameras for lavatube / citadel

Computed from the actual geometry bundles by
[`level_bounds.py`](level_bounds.py) (stdlib-only host parser, this
folder). Every number below is traceable to that script's output;
nothing is hand-estimated. Statistics only — no game data is
reproduced here.

## Orbit numbers the integrator should hardcode

Harness config keys: `camcx, camcz, camr, camey, camly, camperiod`.

| Level | Geo file | nch | Tris | Bounds x | Bounds y | Bounds z | **cx** | **cz** | **r** | **eyeY** | **lookY** | **period** |
|---|---|---:|---:|---|---|---|---:|---:|---:|---:|---:|---:|
| lavatube | `phase1/lavatube/lavatube-full-shrub-geo0.bin` | 34 | 1,087,696 | [1292.57, 2857.66] | [-80.76, 134.72] | [-4548.81, -3306.44] | **2075** | **-3928** | **619** | **10** | **-6** | **75** |
| citadel | `phase1/citadel/citadel-full-shrub-geo0.bin` | 17 | 666,996 | [2110.44, 3002.51] | [-136.64, 283.70] | [-4983.53, -4439.78] | **2556** | **-4712** | **324** | **-14** | **-30** | **75** |

Full parse stats:

| Level | File bytes | ntex (in geo bundle) | Verts | Draws | xz diag. half-extent | y p25 / p50 / p95 |
|---|---:|---:|---:|---:|---:|---|
| lavatube | 50,787,096 | 0 | 1,383,066 | 149 | 999.12 | -6.11 / 17.96 / 96.24 |
| citadel | 30,653,332 | 0 | 832,704 | 288 | 522.37 | -30.24 / -3.02 / 86.93 |

Both bundles are geometry-only (`ntex = 0`); textures live in the
sibling `.j3dt` (see Verification).

## How each orbit number is derived

- **cx, cz** = centre of the vertex-position bounding box on x/z
  (e.g. lavatube cx = (1292.57 + 2857.66)/2 = 2075.11 → 2075).
- **r** = 0.62 × xz diagonal half-extent
  = 0.62 × 0.5 × hypot(x extent, z extent)
  (lavatube: 0.62 × 999.12 = 619.46 → 619; citadel: 0.62 × 522.37 =
  323.87 → 324). Justification: the harness projection is 60°
  vertical (`Mtx_PerspTilt`, spike2-b17 `main.c`), ≈88° horizontal on
  the 400×240 top screen, so at distance r the frame spans ±0.96·r at
  the centre plane — with this factor, ±0.60 × the diagonal
  half-extent, i.e. the central ~60% of the level is in frame at the
  centre plane while the camera stays *inside* the level's footprint
  (r < diag. half-extent), orbiting through the level instead of
  outside its walls/scenery. Framing the *whole* level in one frame
  would need r ≥ ~1.04 × diag. half-extent and would put the camera
  outside the level for much of the circle; that is not what the
  flown generic orbits do either.
- **lookY** = 25th percentile of vertex Y (nearest-rank), rounded.
  Raw y min/max are single-vertex outliers (pits, towers, sky
  geometry) and must not set the camera; the lower quartile tracks
  ground-floor height, since terrain/building bases dominate the low
  vertex counts and roofs/towers form the sparse upper tail.
- **eyeY** = lookY + 16, where +16 is the eye-above-look offset of
  the one hand-tuned generic orbit we have (Build 16 village2:
  eyeY 26 over lookY 10). The offset is kept fixed rather than scaled
  by the y span, which tower/pit outliers inflate.
- **period** = 75 s, the period of every generic orbit flown so far.
- All values rounded to the nearest integer, matching the
  integer-valued config lines flown in Builds 15/16.

## Sanity references (village1 / village2, from `builds/sdcard-b16/jakp0/`)

| Level | Geo file | nch | Tris | Bounds x | Bounds y | Bounds z | cx | cz | r | eyeY | lookY | period |
|---|---|---:|---:|---|---|---|---:|---:|---:|---:|---:|---:|
| village1 | `village1-full-shrub-geo0.bin` | 17 | 508,695 | [-5739.22, 2361.48] | [-22.82, 377.28] | [-5139.91, 235.53] | -1689 | -2452 | 3014 | 22 | 6 | 75 |
| village2 | `village2-full-shrub-geo0.bin` | 18 | 590,437 | [99.80, 566.34] | [-32.16, 165.93] | [-1843.12, -1419.85] | 333 | -1631 | 195 | 25 | 9 | 75 |

### village2 suggestion vs. the orbit actually flown in Build 16

Flown (Build 16, `config-village2.txt`): centre **(300, -1640)**,
**r 85, eyeY 26, lookY 10, period 75**.
Suggested by formula: centre **(333, -1631)**, **r 195, eyeY 25,
lookY 9, period 75**.

- **Centre: strong agreement.** Δ = (+33, +9) on a level 467 × 423
  units across. Corroborated independently by Build 15's earlier
  generic orbit for the same level, which used centre (334, -1635) —
  within 1 unit in x and 4 in z of the bounds centre.
- **lookY / eyeY: agreement within 1 unit** (9 vs 10, 25 vs 26).
  This is partly by construction (the +16 offset is calibrated from
  this orbit) but the lookY itself is not: p25 = 9.06 lands within
  1 of the hand-tuned 10 (and within 1 of Build 15's flown lookY 8).
- **Radius: deliberate disagreement, different intent.** The formula's
  195 is 2.3× the flown 85. Build 16's 85 is an *in-level close
  orbit*: the camera circles inside the village so the cast walks
  through the frame (per its config comment). The formula's 195 is a
  *framing* orbit for an unseen level: it stands the camera further
  off the centre so most of the level's core is in view — the right
  default for first-look footage of lavatube/citadel, whose cast is
  not the subject. If the integrator wants Build 16-style close
  coverage instead, keep cx/cz/eyeY/lookY and scale r down; the
  centre and heights are the parts the bounds actually validate.
- **village1 is the counterexample that bounds the method.** Its
  suggested centre (-1689, -2452) is nowhere near its flown local
  camera (orbit centre (36.6, 20.8), r 55, eyeY 9, lookY 3 in
  `main.c`): village1's bundle bounds include distant background
  scenery (x extent 8101 units), so a bounds centre is meaningless
  there. The method is only valid for compact single-area bundles —
  which village2, lavatube and citadel all are (xz extents ≤
  1565 × 1242, no outlier scenery shell). Cross-check with actor
  placements (`phase1/<level>/placements.csv`, centroid of x/z):
  lavatube placements centroid (2125, -3740) vs bounds centre
  (2075, -3928); citadel (2760, -4744) vs (2556, -4712). Both bounds
  centres sit inside the occupied area; the residual offsets are
  because placements concentrate in part of each level (citadel's
  western geometry carries no actors; lavatube's actors cluster
  toward the -3306 end of the tube), not because the centre is off
  the level.

## Verification

- **Chunk counts vs harness `MAX_CHUNKS` = 40** (spike2-b17
  `main.c`): lavatube **34 ≤ 40 OK**; citadel **17 ≤ 40 OK**;
  village1 17, village2 18. All four bundles parse strictly with the
  script: exact end-of-file consumption, every index < its chunk's
  vcount, per-draw index counts summing to each chunk's icount.
- **Totals cross-checked** against the existing independent
  validators: `phase1/citadel/validate_citadel.py` and
  `phase1/lavatube/validate_lavatube.py` report identical
  chunks/verts/tris/draws for both new bundles.
- **Texture counts (`.j3dt`, 24-byte header, count = u32 at
  offset 8):**
  - `phase1/citadel/citadel.j3dt`: version 1, **count 1216**
  - `phase1/lavatube/lavatube.j3dt`: version 1, **count 268**
  - (references: village1.j3dt 667, village2.j3dt 737 — both match
    their known counts.)
  - ⚠️ **Integrator flag:** citadel's 1216 exceeds the legacy
    loader's `MAX_TEXTURES` 1024 in spike2-b17 `main.c`
    (`loadTextures()` rejects count > 1024). Citadel must therefore
    run through the texcache path (`texcache=1`, as village2 did in
    Build 16), whose pool is `TEXCACHE_MAX_ENTRIES` 3072 — 1216
    fits. Lavatube's 268 fits either path.

## Caveats for the integrator

- **Citadel/lavatube eyeY is low by design and is the least-validated
  number.** Both levels' median vertex Y sits well above p25
  (citadel p50 -3.02 vs lookY -30; lavatube p50 17.96 vs lookY -6),
  so these are ground-hugging orbits. If hardware footage shows the
  camera clipping into structures, the first knob is eyeY/lookY
  toward p50+16 / p50 (citadel: 13 / -3; lavatube: 34 / 18) — do not
  change cx/cz/r on that account.
- **Tangential speed:** period is fixed at 75 s, so linear orbit
  speed scales with r: lavatube's camera moves at 2π·619/75 ≈
  52 units/s (citadel ≈ 27), vs ≈7 units/s for Build 16's village2
  orbit. Same angular rate as every flown orbit, but expect faster
  apparent motion on lavatube; lengthening its period is a taste
  call for Nate's hardware verdict, not a bounds question.
- **Format note:** the brief for this lane described the J3DL texture
  record as 9 bytes; its own fields (u16 w, u16 h, u8 fmt, u8
  max_level, u32 payload_bytes) sum to **10 bytes**, which is what
  the harness loader consumes and what `validate_bundle.py` uses.
  `level_bounds.py` parses 10 and documents why. All four bundles
  here have ntex = 0, so the discrepancy does not affect any number
  in this doc — but any future parser written to 9 bytes will
  desynchronise on a bundle that embeds textures.

## Reproduce

```sh
cd ~/workspace/jak-3ds-port
python3 phase1/build17/level_bounds.py \
    phase1/lavatube/lavatube-full-shrub-geo0.bin \
    --j3dt phase1/lavatube/lavatube.j3dt
python3 phase1/build17/level_bounds.py \
    phase1/citadel/citadel-full-shrub-geo0.bin \
    --j3dt phase1/citadel/citadel.j3dt
python3 phase1/build17/level_bounds.py \
    builds/sdcard-b16/jakp0/village1-full-shrub-geo0.bin \
    --j3dt builds/sdcard-b16/jakp0/village1.j3dt
python3 phase1/build17/level_bounds.py \
    builds/sdcard-b16/jakp0/village2-full-shrub-geo0.bin \
    --j3dt builds/sdcard-b16/jakp0/village2.j3dt
```
