# Citadel conversion — Jak 1 New 3DS port Phase 1 (streaming stress-test lane)

Dec 4, 2026. Third level converted end-to-end with the village1/village2
pipeline, and the texture-heaviest level in the game (1,216 textures /
35,426,560 B source per `phase0/extracted/census/citadel.txt`). This lane
exists to MEASURE citadel's ETC payload against the streaming design's
estimate. **All bundles are ISO-derived (Nate's own disc) — workspace /
SD only, never GitHub.**

## Deliverables (this directory)

| file | bytes | md5 |
|---|---|---|
| `citadel-full-shrub-geo0.bin` | 30,653,332 | `79d97a77daed6cdfd1c1e5ad191ffcbe` |
| `citadel.j3dt` | 8,891,384 | `22cacceac4ae73655f0c89d86ca9563c` |
| `citadel-merc.j3dm` | 4,480,783 | `9b9c97397873295587fb6193d0b9e45d` |
| `manifest.csv` | 1,216 rows | per-texture manifest for the J3DT |
| `placements.csv` / `placements.py` / `placements.log` | 307 actors | §5 |
| `validate_citadel.py` | — | independent host validation (PASS, §1/§3) |
| `merc-validate.log`, `merc-account.log` | — | merc validator + census cross-check tool output |
| `geo-convert.log`, `tex-convert.log`, `merc-convert.log` | — | converter stdout |

Whole citadel SD package: 44,025,499 B ≈ 42.0 MiB (geo 30.65 + tex 8.89
+ merc 4.48) vs village2's ~34.5 MB and village1's ~29.5 MB.

Build & run (converters in their home dirs; libcommon from the OpenGOAL
build tree, same lines as village2):

```sh
# geometry (phase1/shrub, converter FIXED this lane — see §2)
./fr3_to_j3d_v4 ../../phase0/extracted/citadel.fr3 0 0 \
  ../citadel/citadel-full-shrub-geo0.bin --no-textures
# textures (phase1/textures, unchanged)
./fr3_to_tex ../../phase0/extracted/citadel.fr3 ../citadel/citadel.j3dt ../citadel/manifest.csv
# merc (phase1/merc, unchanged; no --tex-offset, citadel's J3DT is its own bundle)
./fr3_to_j3dm ../../phase0/extracted/citadel.fr3 ../citadel/citadel-merc.j3dm
```

## 1. Geometry reconciliation (J3DL v3, geometry-only, `num_textures=0`)

Census = `phase0/extracted/census/citadel.txt`, geo0 for tfrag/tie.

| layer | census draws | bundle draws | census tris | bundle tris | verts: census → bundle |
|---|---|---|---|---|---|
| tfrag geo0 | 18 | 18 (chunk 0) | 2,186 | 2,186 | 3,348 → 3,348 (exact; tfrag is not instanced) |
| tie geo0 | 264 | 264 (chunks 1–14) | 620,766 | 620,766 (trees: 177,694 + 336,576 + 103,216 + 3,280) | 37,382 packed prototypes → 764,098 deinstanced (tree unpacked counts 220,970 + 410,778 + 128,246 + 4,104, exact) |
| shrub | 6 | 6 (chunks 15–16) | 44,044 | 44,044 | 604 packed prototypes → 65,258 deinstanced (674 matrices / 1,735 instance groups; = converter unpack count, exact) |
| **total** | **288** | **288** | **666,996** | **666,996** | **832,704 bundle verts, 17 chunks** |

**Zero unexplained deltas** — after the §2 converter fix. Every layer
matches the census exactly on draws and tris; the verts deltas are the
known census convention (packed prototype counts vs the converter's
deinstanced world verts, same as village1/village2).

Notes:

- **Tie geo levels:** citadel's tie geo0 and geo1 are identical
  (264 draws / 620,766 tris); geo2 is 408,450 tris, geo3 147,586. This
  bundle is geo0 per spec; a future LOD step to geo2/geo3 would save
  ~34% / ~76% of tie tris. tfrag geo1/geo2 (2,090 / 1,154 tris) likewise
  unused.
- **Wind draws:** census `wind_draws=0`; no "wind draws NOT emitted"
  line in the log — nothing deferred under rule B5.
- Chunking: draws never span chunks; single draws larger than the
  chunk vert cap stay whole (chunk 10: 143,048 verts / 1 draw — the
  big tie tree 1 draw), same rule as village1/village2.
- Independent validation (`validate_citadel.py`, loader-logic parse):
  header/version OK, all 17 chunks parse, consumed bytes == file size
  exactly, every draw's `index_count % 3 == 0`, ranges in-bounds, all
  indices < chunk vcount, all tex_ids in [0, 1216). Geometry references
  **82 distinct tex_ids** (min 9, max 279) — all inside citadel's own
  1,216-record J3DT (§3); the remaining records are merc/character-side
  textures. Geometry↔texture indexing lines up by FR3 order with no
  remapping, exactly as village1/village2.

## 2. Tool fix: the tie sky-skip radius rule was a village-scale assumption (FIXED)

First run of the shipped v4 converter on citadel produced only
49,510 tris / 27 draws: **tie trees 0–2 were SKIPPED** ("sky/far tree,
out of flight volume") — 617,486 of 620,766 tie tris (99.5% of the tie
layer, 92.6% of the level) silently dropped. Root cause, in
`fr3_to_j3d_v4.cpp`: the village2-lane fix had made the skip measure
distance from the level's own tfrag centre, but kept the original
second condition — skip if `dist > 300 m || rad > 300 m`. Citadel's
three main tie trees are centred 85.0 / 284.3 / 222.5 m from the level
centre (i.e. ON the level) but sprawl to radii 334.9 / 503.2 / 442.2 m,
so the radius rule alone dropped them. Radius is not a sky property:
a level that is simply big has big trees.

Fix (in `phase1/shrub/fr3_to_j3d_v4.cpp`, documented in-source): the
skip is now **distance-only** (`dist > 300 m`). Evidence that distance
alone is the right discriminator: the one genuine sky tree on record,
village1 tree 2, sits 3,535.2 m from its level centre — and its radius
is 8,209.8 m (a backdrop shell whose bounds contain the whole map), so
a radius test could never have been what identifies it. Known
trade-off, stated plainly: a hypothetical backdrop tree centred
within 300 m of a level centre with a huge radius would no longer be
skipped; no such tree exists in village1, village2 or citadel, and
`--all-tie` remains available as the explicit override.

**Regression gates: PASS, both.** Reconverting with the fixed
converter reproduces the shipped bundles **byte-for-byte**:

- village1: md5 `ade23f3a967b78f9239e9a4c83d47db7` both sides (its sky
  tree is still skipped — by distance now).
- village2: md5 `ef53237f41da98bb095ca08b7e41f503` both sides.

**Cross-check:** citadel converted with the fixed converter under
default flags is byte-identical to the same conversion run with
`--all-tie` (md5 `79d97a77daed6cdfd1c1e5ad191ffcbe` both sides) — the
fix and the override agree on this level, and no citadel tree is
being skipped by either path.

Observed in passing (not this lane's level, no action taken): the
existing `phase1/lavatube/geo-convert.log` shows the same skip
dropping both lavatube tie trees (dist 1,785.8 m / 462.3 m from its
tfrag anchor) — distance-only does NOT rescue lavatube tree 1
(462.3 m), so lavatube's anchor/geometry relationship needs its own
look before that bundle is trusted; it is not a citadel-style radius
false-positive.

## 3. Textures — `citadel.j3dt` (1,216 textures, FR3 order = record index) and the streaming verdict

Source RGBA 35,426,560 B (census exact). Converter: `fr3_to_tex`,
unchanged. Independent re-parse in `validate_citadel.py` agrees with
the converter's stdout on every number below.

| format | count | payload bytes |
|---|---|---|
| ETC1 | 669 | 3,207,776 |
| ETC1A4 | 516 | 5,171,968 |
| RGB565 (fallback) | 27 | 414,080 |
| RGBA5551 (fallback) | 0 | 0 |
| RGBA8 (fallback) | 4 | 5,120 |
| **payload total** | **1,216** | **8,798,944** |
| file total | | 8,891,384 (payload + 24 B header + 1,216×76 B records) |

Fallbacks: 31 (2.5% of textures, 4.8% of payload bytes) — the RMSE
10.0 escape working as designed (village1: 35 / 5.2%; village2:
51 / 6.9%). Index textures: 0 (census `index_textures=0`, bundle
header agrees). Alpha scale: PS2 GS scale confirmed again (global max
exactly 128, normalised ×2 by the converter).

### Streaming verdict — measured vs design

Design (`phase1/streaming/streaming-design.md` §1.2–§1.3), from the
village1 calibration ratio 0.2396 and range [0.1669, 0.3458]:

| | MiB |
|---|---|
| design point estimate | 8.09 |
| design range | 5.64 – 11.68 |
| **MEASURED payload** | **8,798,944 B = 8.391 MiB** |

**Citadel lands INSIDE the design range, +3.7% above the point
estimate.** Measured ratio payload/source = 0.2484 (vs village1's
0.2396 calibrator). Why slightly above the point estimate: citadel is
more alpha-heavy than village1 — ETC1A4 is 516 of 1,216 textures
(42.4% by count) and 58.8% of payload bytes. It is nowhere near the
GAME-style top of the range (0.3458): the range's sizing logic holds
on the hardest level in the game.

Budget check against the 16 MiB texcache budget (design §3):

- citadel measured 8.391 MiB + GAME pinned 1.54 MiB actual
  (1,614,400 B) = **9.93 MiB < 16 MiB** — the worst single level +
  pinned set fits with 6.07 MiB headroom. The design's guarantee ("a
  current level is never partially resident for budget reasons")
  survives measurement.
- Citadel alone (8.39 MiB) still exceeds all of VRAM (6 MiB) — the
  design's linear-memory (FCRAM) cache placement is reconfirmed as
  the only option, exactly as §2.1 of the design argued from the
  estimate.
- Neighbour headroom: 6.07 MiB free with citadel current + GAME
  pinned absorbs any neighbour's mip-0 stage-1 pre-load (~75% of its
  payload; the largest neighbour candidate, beach, is est. 3.39 MiB
  full / ~2.5 MiB mip-0) without purging current-level entries.

### Which loader paths can and cannot hold citadel (the 1,216 > 1,024 question)

- **Legacy harness loader — CANNOT.** `spike2-b15/source/main.c`'s
  `loadTextureBundle()` uses `#define MAX_TEXTURES 1024` and a static
  `C3D_Tex bundle_tex[1024]` array, and explicitly rejects any bundle
  with `count > MAX_TEXTURES`. Citadel's 1,216 records fail that check
  by themselves, before any two-level residency. (Same wall village2's
  report flagged for a merged village1+village2 bundle.)
- **texcache (`phase1/streaming/`, integrated in the Build 15
  harness) — CAN.** No per-bundle texture cap: per-bundle remap
  tables sized by the bundle's own `tex_count`, shared pool of
  `TEXCACHE_MAX_ENTRIES 3072`. Citadel needs 1,216 pool entries
  alone, 1,562 with GAME pinned alongside — both well under 3,072 —
  and 9.93 MiB under the 16 MiB byte budget. The Build 15 `main.c`
  already binds draws through `texcache_bind(slot, tex_id)`; the
  legacy loader coexists in that file as the older path, so which
  path a given build exercises is a harness wiring fact, not a format
  limit. J3DT v1 itself never had a cap (u32 `tex_count`).

## 4. Merc — `citadel-merc.j3dm` (J3DM v1)

Converter `fr3_to_j3dm`, unchanged. Host validation
(`validate_j3dm.py … 1216`, output in `merc-validate.log`): 94 models,
consumed == file size, weight sums max error 0.0000 (0 bad, from the
converter's own check of 78,568 verts), 0 negative tex_ids, 21 eye
draws, 106 envmap effects (envmap pass remains the named Build 9
fidelity cut, as village1/village2).

| quantity | census | converted | reconciliation |
|---|---|---|---|
| models | 94 | 94 | exact |
| source draws | 830 (effects_draws = all_draws) | 848 device draws | mod-effect all_draws replaced by fix+mod splits under Merc2's rule: +18 net (`merc_account` agrees: chosen draws = 848) |
| triangles | 45,525 (= 136,575/3 — a file stat) | **62,477 strip windows, of which 2 degenerate → 62,475 real** | sum of `num_triangles` over all_draws = 62,477 = strip-window count over the chosen draws (`merc_account` agrees exactly); the census figure is arithmetic on the raw index array, same as village1/village2/GAME |
| indices out | 136,575 (source array) | 187,431 | = 62,477 × 3 (expanded lists, degenerates included — village1 pattern) |
| vertices | 78,578 (group array) | 78,568 emitted | 75,024 group verts referenced by chosen draws + 3,544 mod-array verts appended per effect (derived by subtraction); of the 3,554 group verts unreferenced by chosen draws, 3,532 are referenced only by all_draws (displaced by mod copies, village-pattern) and **22 are referenced by nothing in the FR3 at all** (extractor orphans, also unreferenced by all_draws — village1 had 12, village2 17, GAME 0). The mod-appended count exceeds the displaced count by 12; that residual is arithmetic from the tool outputs, not traced per-vertex |
| field-sum check | — | chosen-rule `num_triangles` field sum 72,845 vs 62,477 windows | +10,368 field inflation on split fix/mod draws (7 models carry the note in `merc-convert.log`: assistant-lavatube-end-lod0, bluesage-lod0, evilbro-citadel-lod0, evilsis-citadel-lod0, green-sagecage-lod0, redsage-lod0, yellowsage-lod0): the extractor leaves the unsplit draw's count in the field; the index data partitions cleanly — the field, not the data, is wrong (same known defect as village1/village2/GAME) |

Note: the `census (phase0): models=50 …` line printed by both the
converter and `merc_account` is a hard-coded village1 comparison
string in those tools, not citadel data — the real citadel census
line is the table above (models=94, verts=78,578, indices=136,575,
effects_draws=830), and it reconciles as shown.

Cast in the bundle: the four sages (bluesage, redsage, yellowsage,
green-sagecage + the generic citb-sagecage), evilbro-citadel /
evilsis-citadel, assistant-lavatube-end, babak ×3 LODs, the
citb-robotboss assembly (body + head, nose, gun, shoulders, arms,
belly as separate models), and the citadel machinery set (citb-arm
a–d + shoulders, discs a–d, chains, coils, launcher, iris doors,
drop plats in four eco colours…).

## 5. Placements — source EXISTS, attempted, anchors weaker than village2's (stated plainly)

The entity dump exists: `decompiler_out/jak1/entities/citadel-actors.json`
(307 actors) in the OpenGOAL tree — the same retail entity dump family
used for village1/village2. Method: village2's, unchanged
(`placements.py` imports `population/analyze.py`'s parser/surface math
verbatim): identity transform, support surface = highest
near-horizontal bundle surface ≤ trans.y + 0.05 at the actor's (x, z),
yaw = atan2(f.x, f.z), f = R(quat)·(0,0,1). Full table:
`placements.csv` (all 307 actors with model mapping, support_y, err,
yaw).

**Identity-transform verdict: SUPPORTED, but not at village2's
standard of proof.** Citadel's named cast is mostly *suspended by
design* — the four sage cages hang in the final chamber, the robotboss
stands in its arena, the lavatube-end assistant is at a level exit —
so the village2-style cast-anchor table mostly reports "no surface",
which is the expected class for those actors (same as village2's
ceilingflags / water actors), not a transform failure:

| actor | trans (x, y, z) | support y | err (m) |
|---|---|---|---|
| babak-394 | (2875.69, −30.34, −4706.10) | −30.335 | −0.002 |
| babak-396 | (2793.39, −30.00, −4760.80) | −30.052 | +0.052 |
| babak-393 | (2759.86, −29.91, −4651.24) | −30.019 | +0.113 |
| babak-391 | (2826.85, −24.97, −4677.76) | −25.097 | +0.131 |
| babak-392 | (2821.87, −29.96, −4641.40) | −30.740 | +0.780 |
| green-sagecage-1 / red-sagecage-1 / blue-sagecage-1 / yellow-sagecage-1 | y +2.77 … −11.55 | none | — (suspended cages) |
| citb-robotboss-1 | (2794.49, −35.00, −4712.79) | none | — |
| assistant-lavatube-end-3 | (2793.83, −39.49, −4443.38) | none | — |

134/307 actors have a support surface; 27 sit within |err| ≤ 0.05 m.
The babak cluster (the level's ground-patrolling enemies) brackets
the bundle floor at centimetre level — babak-394 at −0.002 m is a
village-grade anchor — which is what supports the identity transform
here. babak-392's +0.780 m is the outlier: either it stands on a prop
surface not in the static bundle (crates are GAME-bundle merc, not
static geometry) or on a slope the near-horizontal filter rejects;
it is reported, not explained away. The 173 without a surface are the
expected classes (73 money orbs, citb-part volumes, discs/chains/
launchers mounted on walls and ceilings, the suspended cast above).
No placements were invented: every row is dump trans + probed bundle
surface.

## 6. Walls

- The tie sky-skip radius rule (§2) was the one real wall: it fell to
  a one-condition converter fix, gated byte-identical on BOTH prior
  levels, and cross-checked against the `--all-tie` override.
- Textures and merc converted with the shipped tools unmodified.
- No .3dsx was built and nothing was pushed anywhere, per the lane
  brief. Whether citadel *renders* within frame budget on hardware
  (666,996 tris geo0 is the largest scene yet, 1.83× village2's tie
  layer) is a harness/hardware question this conversion lane does not
  answer — the bundles are host-validated only.
