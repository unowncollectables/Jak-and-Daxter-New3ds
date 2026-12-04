# Village2 (Rock Village) conversion — Lane A, Jak 1 New 3DS port Phase 1

Dec 4, 2026. Second level converted end-to-end with the village1
pipeline. **All bundles are ISO-derived (Nate's own disc) — workspace /
SD only, never GitHub.**

## Deliverables (this directory, copies in `builds/sdcard-b15/jakp0/`)

| file | bytes | md5 |
|---|---|---|
| `village2-full-shrub-geo0.bin` | 27,847,018 | `ef53237f41da98bb095ca08b7e41f503` |
| `village2.j3dt` | 3,164,584 | `bd33f35fcc60033b5c0d6b243e6ec936` |
| `village2-merc.j3dm` | 3,503,513 | `c637f05c7bd98ee1979872b49b810187` |
| `manifest.csv` | 737 rows | per-texture manifest for the J3DT |
| `placements.csv` / `placements.py` / `placements.log` | 169 actors | §5 |
| `validate_village2.py` | — | independent host validation (PASS, below) |
| `geo-convert.log`, `tex-convert.log`, `merc-convert.log` | — | converter stdout |

Build & run (same lines as the village1 lanes; libcommon from the
OpenGOAL build tree):

```sh
# geometry (phase1/shrub, converter FIXED this lane — see §2)
./fr3_to_j3d_v4 ../../phase0/extracted/village2.fr3 0 0 \
  ../village2/village2-full-shrub-geo0.bin --no-textures
# textures (phase1/textures)
./fr3_to_tex ../../phase0/extracted/village2.fr3 village2.j3dt manifest.csv
# merc (phase1/merc, no --tex-offset: village2's J3DT is its own bundle)
./fr3_to_j3dm ../../phase0/extracted/village2.fr3 village2-merc.j3dm
```

## 1. Geometry reconciliation (J3DL v3, geometry-only, `num_textures=0`)

Census = `phase0/extracted/census/village2.txt`, geo0 for tfrag/tie.

| layer | census draws | bundle draws | census tris | bundle tris | verts: census → bundle |
|---|---|---|---|---|---|
| tfrag geo0 | 98 | 98 (chunks 0–2: 88+7+3) | 37,864 | 37,864 | 48,132 → 48,132 (exact, no chunk duplication) |
| tie geo0 | 136 | 136 (chunks 3–10) | 338,344 | 338,344 | 22,137 packed prototypes → 420,420 deinstanced (= tree unpacked counts 332,642 + 87,778, exact) |
| shrub | 35 | 35 (chunks 11–16) | 214,229 | 214,229 | 1,787 packed prototypes → 290,819 deinstanced (4,387 matrices / 8,714 instance groups; = converter unpack count, exact) |
| **total** | **269** | **269** | **590,437** | **590,437** | **759,371 bundle verts, 17 chunks** |

**Zero unexplained deltas.** Every layer matches the census exactly on
draws and tris; the verts deltas are the known census convention
(packed prototype counts vs the converter's deinstanced world verts —
the same effect village1's shrub note flagged, here on tie and shrub).

Notes:

- **Tie geo levels (the census pattern the brief flagged):** village2's
  tie geo0 and geo1 are identical (136 draws / 338,344 tris), geo2 is
  299,184 tris, geo3 91,596. This bundle is geo0, per the deliverable
  spec and the village1 precedent; the geo1 duplicate means a future
  LOD step to geo2/geo3 is a real saving (~12% / ~73% of tie tris) if
  the streaming lane wants it. tfrag geo1/geo2 (29,580 / 10,310 tris)
  likewise unused.
- **Wind draws:** census reports `wind_draws=0` for village2 tie (no
  "wind draws NOT emitted" line in the log — village1 tie1 deferred
  3,024 wind tris under rule B5; village2 has none to defer).
- Chunking: draws never span chunks; single draws larger than the
  chunk vert cap stay whole (chunk 4: 98,242 verts / 1 draw), same
  rule as village1.
- Independent validation (`validate_village2.py`, loader-logic parse):
  header/version OK, all 17 chunks parse, consumed bytes == file size
  exactly, every draw's `index_count % 3 == 0`, ranges in-bounds, all
  indices < chunk vcount, all tex_ids in [0, 737). Geometry references
  **135 distinct tex_ids** (min 0, max 316) — all inside village2's own
  737-record J3DT (§3), so geometry↔texture indexing lines up by FR3
  order with no remapping, exactly as village1.

## 2. Tool fix: the tie sky-skip heuristic was village1-hard-coded (FIXED)

First run of the shipped v4 converter on village2 produced only
252,093 tris: **both tie trees were SKIPPED** ("sky/far tree, out of
flight volume") — 136 draws / 338,344 tris (57% of the level) silently
dropped. Root cause, in `fr3_to_j3d_v4.cpp` (inherited verbatim from
phase0 v3): the skip measured each tie tree's centre distance from
the hard-coded point **(36.6, 20.8)** — a village1 flight spot. Jak
levels share one world frame; village2's centre is ≈ (334, −1635),
~1.7 km from that point, so every real village2 tie tree tripped the
`dist > 300 m` rule. (tfrag and shrub have no such check and converted
exactly, which is what made the hole visible in reconciliation.)

Fix (in `phase1/shrub/fr3_to_j3d_v4.cpp`, documented in-source):

- The skip anchor is now the **bounds centre of the largest tfrag
  tree** (by emitted tris) of the level being converted, falling back
  to the original point if a level had no tfrag. A plain all-tfrag
  bounds midpoint was tried first and rejected with evidence: the
  tfrag set itself contains far-flung sky trees whose bounds drag the
  midpoint to (−1689, −2453) on village1. The main terrain tree
  dominates the tri count in both levels (village1 62,284/64,404;
  village2 37,100/37,864).
- `--all-tie` flag added: disables the skip entirely.
- The radius rule (`rad > 300 m`) is unchanged.

**Regression gate: PASS.** Reconverting village1 with the fixed
converter reproduces the shipped `village1-full-shrub-geo0.bin`
**byte-for-byte** (md5 `ade23f3a967b78f9239e9a4c83d47db7` both sides) —
and the computed village1 anchor came out as exactly (36.6, 20.8),
confirming where the original hard-coded point had come from.
Village2's tie trees then measure dist 6.0 m / 29.4 m from their own
level centre and are emitted in full.

## 3. Textures — `village2.j3dt` (737 textures, FR3 order = record index)

Source RGBA 12,087,296 B (census exact). Converter: `fr3_to_tex`,
unchanged. Independent re-parse in `validate_village2.py` agrees with
the converter's stdout on every number below.

| format | count | payload bytes |
|---|---|---|
| ETC1 | 442 | 988,480 |
| ETC1A4 | 244 | 1,995,136 |
| RGB565 (fallback) | 40 | 69,376 |
| RGBA5551 (fallback) | 4 | 43,520 |
| RGBA8 (fallback) | 7 | 12,032 |
| **payload total** | **737** | **3,108,544** |
| file total | | 3,164,584 (payload + 24 B header + 737×76 B records) |

Fallbacks: 51 (6.9% of textures, 4.0% of payload bytes) — the RMSE
10.0 escape working as designed, same policy as village1 (35 / 5.2%).
Index textures: 0 (census `index_textures=0`, bundle header agrees).
Alpha scale: PS2 GS scale confirmed again (global max exactly 128,
normalised ×2 by the converter).

**Size verdict (for the streaming lane):** village2's texture payload
is **3,108,544 B vs village1's 2,633,920 B — +18.0%** (file 3.16 MB vs
2.68 MB), on +9.9% more source pixels and +10.5% more textures
(737 vs 667). Per-level texture residency is therefore ~3.1 MB, not
village1's ~2.6 MB; budget the stream cache for the larger figure.
The whole village2 SD package is ~34.5 MB (geo 27.85 + tex 3.16 +
merc 3.50) vs village1's ~29.5 MB. Note also the loader cap from the
village1 merge work: a combined village1+village2 J3DT would be
667+737 = 1,404 records > the 1,024 `MAX_TEXTURES` cap — village2's
bundle must stay a **separate, level-local bundle** (as delivered),
not a merge candidate, unless that cap is raised.

**tex_id cross-check:** geometry bundle references ids 0–316 (135
distinct), merc references ids in [0, 737) with 0 negative (converter
asserts; validator re-checked against 737) — both index village2's
own J3DT by FR3 order, no offset applied or needed. (GAME.fr3's merc
needed `--tex-offset 667` only because it shared village1's merged
bundle; village2 stands alone.)

## 4. Merc — `village2-merc.j3dm` (J3DM v1)

Converter `fr3_to_j3dm`, unchanged. Host validation
(`validate_j3dm.py … 737`): 47 models, consumed == file size, weight
sums max error 0.0000 (0 bad), 0 negative tex_ids, 12 eye draws,
35 envmap effects (envmap pass remains the named Build 9 fidelity
cut, as village1).

| quantity | census | converted | reconciliation |
|---|---|---|---|
| models | 47 | 47 | exact |
| source draws | 385 (effects_draws = all_draws) | 399 device draws | mod-effect all_draws replaced by fix+mod splits under Merc2's rule: +14 net |
| triangles | 37,497 (= 112,493/3 truncated — a file stat) | **54,185 strip windows, of which 3 degenerate → 54,182 real** | sum of `num_triangles` over all_draws = 54,185 = strip-window count over the chosen draws (`merc_account` agrees exactly); the census figure is arithmetic on the raw index array, same as village1/GAME |
| indices out | 112,493 (source array) | 162,555 | = 54,185 × 3 (expanded lists, degenerates included — village1 pattern) |
| vertices | 60,955 (group array) | 60,938 emitted | 58,693 group verts referenced by chosen draws + 2,245 mod-array verts appended per effect; of the 2,262 group verts unreferenced by chosen draws, 2,245 are all_draws-only verts displaced 1:1 by those mod copies and **17 are referenced by nothing in the FR3 at all** (extractor orphans, also unreferenced by all_draws — village1 had 12, GAME had 0) |
| field-sum check | — | chosen-rule `num_triangles` field sum 61,994 vs 54,185 windows | +7,809 field inflation on split fix/mod draws (assistant-village2-lod0, gambler-lod0, geologist-lod0, sage-bluehut-lod0, warrior-lod0 carry the notes in `merc-convert.log`): the extractor leaves the unsplit draw's count in the field; the index data partitions cleanly — the field, not the data, is wrong (same known defect as village1/GAME) |

Cast in the bundle: sage-bluehut-lod0 (the blue-hut sage — same
74-bone sage rig), assistant-village2-lod0/1/2, warrior-lod0/1/2,
gambler-lod0/1/2, geologist-lod0/1/2, flutflut-bluehut-lod0,
sharkey-lod0, ogreboss-village2-lod0, plus props (pontoons, barrel,
precursor-arm, swamp-blimp, medres set, warpgate, cams…).

## 5. Placements — source EXISTS, attempted, identity transform verified

The village1 placement source has a village2 sibling:
`decompiler_out/jak1/entities/village2-actors.json` (169 actors) in
the OpenGOAL tree — the same retail entity dump family
`phase1/population/` used for village1. (`phase1/artgroup/census.txt`
covers only VI1.DGO/GAME.CGO art groups; it was not needed — the
entity dump is the placement source, as it was for village1.)

Method: village1's, unchanged (`placements.py` imports
`population/analyze.py`'s parser/surface math verbatim): identity
transform, support surface = highest near-horizontal bundle surface
≤ trans.y + 0.05 at the actor's (x, z), yaw = atan2(f.x, f.z),
f = R(quat)·(0,0,1). Full table: `placements.csv` (all 169 actors
with model mapping, support_y, err, yaw).

**Identity-transform verdict: CONFIRMED for village2.** The cast
anchors land on bundle surfaces at village1's standard of accuracy:

| actor | trans (x, y, z) | support y | err (m) |
|---|---|---|---|
| sage-bluehut-1 | (387.20, 22.38, −1550.08) | 22.375 | +0.001 |
| assistant-bluehut-1 | (383.24, 22.38, −1550.18) | 22.375 | +0.001 |
| flutflut-bluehut-1 | (383.24, 22.38, −1550.18) | 22.375 | +0.001 |
| warrior-1 | (319.16, 9.40, −1620.30) | 9.406 | −0.005 |
| gambler-1 | (315.24, 9.40, −1644.59) | 9.406 | −0.003 |
| assistant-levitator-1 | (355.18, 7.79, −1768.88) | 7.777 | +0.012 |
| geologist-1 | (189.74, 10.31, −1605.14) | 10.292 | +0.023 |

102/169 actors have a support surface; the 67 without are the
expected classes (money orbs, pontoons over water, water-vol,
villageb-part volumes, sharkey-25 in open water at y=0 — water is not
in the static bundle, same as village1's fishermans-boat). Elevated
props (ceilingflags, fireboulders) report the ground far below them
as support — they are not ground anchors and are not claimed as such.
No placements were invented: every row is dump trans + probed bundle
surface.

## 6. Walls

- The tie-skip bug (§2) was the only wall, and it fell to a converter
  fix with a byte-exact village1 regression gate.
- Nothing else: textures, merc, shrub, tfrag all converted with the
  shipped tools unmodified (textures/merc) or the one documented fix
  (geometry).
