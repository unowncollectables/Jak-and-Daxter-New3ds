# Lavatube conversion — Jak 1 New 3DS port Phase 1

Dec 4, 2026. Third level converted end-to-end with the village1
pipeline, and the geometry-heaviest so far. **All bundles are
ISO-derived (Nate's own disc) — workspace / SD only, never GitHub.**

Two converter breaks were found and fixed in the tool this lane
(§2, §3); both fixes pass the village1 + village2 byte-identical
regression gate in their default configuration.

## Deliverables (this directory)

| file | bytes | md5 |
|---|---|---|
| `lavatube-full-shrub-geo0.bin` | 50,787,096 | `157a5ed795afdd51aaf9fb4a4ac7497f` |
| `lavatube.j3dt` | 1,379,336 | `2362405e9b4e0873ec7932ebf0bbd09a` |
| `lavatube-merc.j3dm` | 1,750,994 | `eb1b8f626263f233195cd4bcee07a7b3` |
| `manifest.csv` | 268 rows | per-texture manifest for the J3DT |
| `placements.csv` / `placements.py` / `placements.log` | 436 actors | §6 |
| `validate_lavatube.py` | — | independent host validation (PASS, §1) |
| `merc-account.txt` | — | merc strip-window accounting (§5) |
| `geo-convert.log`, `tex-convert.log`, `merc-convert.log` | — | converter stdout |
| `geo-convert-first-run.log` | — | the shipped-converter run that exposed §2 |
| `lavatube-full-shrub-geo0-unsplit.bin` | 50,786,632 | `9a5051659ae249abce3e2cab8727ce4c` — pre-§3-fix bundle, kept as evidence |

Build & run (converters in their home lanes; libcommon from the
OpenGOAL build tree):

```sh
# geometry (phase1/shrub, converter FIXED this lane — §2, §3)
./fr3_to_j3d_v4 ../../phase0/extracted/lavatube.fr3 0 0 \
  ../lavatube/lavatube-full-shrub-geo0.bin --no-textures --split-big-draws
# textures (phase1/textures, unchanged tool)
./fr3_to_tex ../../phase0/extracted/lavatube.fr3 lavatube.j3dt manifest.csv
# merc (phase1/merc, unchanged tool; lavatube's J3DT is its own bundle)
./fr3_to_j3dm ../../phase0/extracted/lavatube.fr3 lavatube-merc.j3dm
```

## 1. Geometry reconciliation (J3DL v3, geometry-only, `num_textures=0`)

Census = `phase0/extracted/census/lavatube.txt`, geo0 for tfrag/tie.
Bundle = the **split** bundle (§3); unsplit record counts in brackets
where they differ.

| layer | census draws | bundle draws | census tris | bundle tris | verts: census → bundle |
|---|---|---|---|---|---|
| tfrag geo0 | 36 | 36 (chunk 0) | 9,818 | 9,818 | 15,194 → 15,194 (exact) |
| tie geo0 | 100 | 105 records [100 unsplit] | 1,016,528 | 1,016,528 | 16,268 packed prototypes → 1,322,644 unpacked (9,880 matrices) → 1,283,542 emitted |
| shrub | 7 | 8 records [7 unsplit] | 61,350 | 61,350 | 768 packed prototypes → 84,328 unpacked (1,016 matrices) → 84,330 emitted |
| **total** | **143** | **149 records** | **1,087,696** | **1,087,696** | **1,383,066 bundle verts, 34 chunks** |

Every delta named:

- **Draws +6 (143 → 149 records):** the §3 split records — 5 tie
  draws and 1 shrub draw each exceeded the 60,000-vert chunk cap and
  were split at tri granularity into 2 records apiece (same tex_id /
  flags, tris in original order). No draw was dropped or merged.
- **Tie verts −39,102 vs unpacked** (1,322,644 → 1,283,542):
  unpacked verts referenced by no emitted static draw — the class
  that carries the deferred wind instances (wind draws NOT emitted,
  rule B5: **32,920 tris**, exactly the census `wind_tris` for geo0),
  verts of draws whose strips expand to zero triangles (dropped by
  `emit_tree`, the village1 lane-B gap), and orphans — **minus** 8
  boundary verts duplicated by the §3 splits (counted in the emitted
  figure). The census's own packed count (16,268) is prototypes only,
  the same convention village1/village2 flagged.
- **Shrub verts +2 vs unpacked** (84,328 → 84,330): §3 split
  boundary duplication, nothing else. Census shrub `tris_vis=0` is
  the census convention (shrub has no visgroups); the converter's
  per-draw assert against `ShrubDraw::num_triangles` passed 7/7 with
  no mismatch lines.
- **Wind:** 32,920 tris deferred under rule B5, as village1/village2
  (census `wind_draws=2`, `wind_inst_groups=170`).
- **Unused LOD levels (future streaming saving, as village2):** tie
  geo1 is a duplicate of geo0 (1,016,528 tris); geo2 is 816,304
  (−20%), geo3 283,200 (−72%). tfrag geo1/geo2 are 9,226 / 6,220.
  This bundle is geo0, per spec.
- **hfrag:** census all-zero; nothing to convert. **Collision**
  (55,632 census verts) is not part of this pipeline for any level
  converted so far; not converted here either.
- Independent validation (`validate_lavatube.py`, loader-logic
  parse): header/version OK, all 34 chunks parse, consumed bytes ==
  file size exactly, every draw's `index_count % 3 == 0`, ranges
  in-bounds, all indices < chunk vcount, all tex_ids in [0, 268).
  Geometry references **58 distinct tex_ids** (min 16, max 98) — all
  inside lavatube's own 268-record J3DT (§4), FR3 order, no remap.
- Scale check vs the brief's "~2.4× village1": geo0 static is
  1,087,696 tris = **2.14×** village1's 508,695. The 2.4× figure is
  the census all-geo-levels TOTAL (3,219,174 vs village1's
  1,363,319 = 2.36×). Both stated so nobody budgets off the wrong
  one.

## 2. Tool fix 1: the tie sky-skip deleted the whole level (FIXED)

First run of the shipped converter (log:
`geo-convert-first-run.log`) produced only 71,168 tris: **both tie
trees were SKIPPED** ("sky/far tree, out of flight volume") —
100 draws / 1,016,528 tris, 93.5% of the level's geo0 geometry.

Diagnosis. The skip fired when a tie tree's bounds centre was
> 300 m from the level centre (the data-derived tfrag anchor,
village2's fix). Lavatube is a ~1.5 km linear tube, not a compact
village: tie tree 1 (104,536 tris) is centred 462.3 m from the
anchor but sits on the playable field; tie tree 0 (911,992 tris) is
centred 1,785.8 m away with a 2,690.8 m bounds radius — inflated by
unreferenced wind-instance verts in its unpacked buffer. Evidence
both trees are real level geometry, not sky: with `--all-tie`,
**every emitted tri of both trees lands inside the level's actor
field** (436 actors, x 1328–2824, z −4534…−3331, from
`decompiler_out/jak1/entities/lavatube-actors.json`); tree 0's
1,184,874 unpacked verts come from 9,880 instance matrices — tube
structure instanced along the tube, not a shell.

Two cheaper rules were tried and rejected with evidence, measured
on village1 tree 2 (the one genuine background tree in the shipped
levels — its emitted chunk spans x [−8155, 6558], z [−7058, 230]):

- *Nearest unpacked vertex ≤ 300 m:* tree 2 has a stray unpacked
  vert 13.6 m from the village centre → would emit it.
- *Near-vertex fraction over unpacked verts:* tree 2 reads
  frac300 = 0.87 — its unpacked buffer is dominated by verts its
  static draws never reference.
- *Emitted-tri centroid fraction:* tree 2 reads 0.88 within 800 m —
  its sky tris are huge (areas to 75,730 m²), so centroids sit
  mid-sky. (Tree 2 is in fact a MIXED tree: ~16k local detail tris,
  ~9.4k background-shell tris at tex 293–298, ~8k near-zero-area
  tris in a ring ~255 m out. The shipped decision drops it whole;
  this fix does not relitigate that.)

Fix (in `phase1/shrub/fr3_to_j3d_v4.cpp`, documented in-source):
**emit-then-decide.** A far-centred tree (dist > 300 m) is emitted,
then its chunks are rolled back iff **< 99% of its emitted tris have
all three verts within 1,200 m (xz) of the level centre**. Measured:
village1 tree 2 frac1200 = 0.9253 → skipped, as shipped; lavatube
tree 0 frac = 1.0000, tree 1 frac = 1.0000 → emitted. `--all-tie`
still disables the skip entirely.

**Regression gate: PASS.** Reconverting village1 and village2 with
the fixed converter reproduces the shipped bundles **byte-for-byte**
(village1 md5 `ade23f3a967b78f9239e9a4c83d47db7`, village2
`ef53237f41da98bb095ca08b7e41f503`, both sides).

## 3. Tool fix 2: u16 index wraparound in >65,536-vert chunks (FIXED, opt-in)

Found while validating lavatube, and it is **not lavatube-only**.
The chunker caps chunks at 60,000 verts but keeps a single draw
larger than the cap whole in one chunk (the shipped rule). Indices
are u16, so any chunk past 65,536 verts silently wraps: measured in
the shipped bundles, every such chunk has exactly 65,536 distinct
index values, the remaining verts unreachable and their indices
wrapped onto wrong verts —

| bundle | corrupt chunks (verts) | tris in them |
|---|---|---|
| village1 (shipped) | chunk 8 (97,586) | 79,672 |
| village2 (shipped) | chunks 4 (98,242), 6 (86,188), 13 (69,660) | 219,9
| village2 (shipped) | chunks 4 (98,242), 6 (86,188), 13 (69,660) | 210,252 |
| lavatube (unsplit run) | chunks 4 (72,814), 10 (71,008), 11 (119,192), 14 (94,952) | 300,904 |

How this survived two hardware-flown levels is a fair question —
the wrapped indices land on other verts of the same draw (same
texture, same neighbourhood of the same instanced prototype set),
so the corruption reads as scrambled-but-plausible geometry rather
than a crash or an obvious hole; nobody had yet asserted
`distinct_indices == verts` on a chunk. It is nonetheless wrong
data, and lavatube puts 27.7% of its tris in such chunks, so this
lane does not ship the unsplit form as the deliverable.

Fix: `--split-big-draws` flag in `fr3_to_j3d_v4.cpp` (both
`emit_tree` and `emit_shrub_tree`). An over-cap draw is split at
tri granularity across chunks: extra OutDraw records with the same
tex_id/flags, tris in original order, boundary verts duplicated
per chunk (+10 verts total for lavatube). **Default OFF** — flag-off
output is byte-identical for village1 + village2 (gate re-run after
this change: PASS, same md5s as §2), because re-issuing the shipped
levels' bundles is a deliberate decision for the port owner, not a
default a converter lane flips. The lavatube deliverable is built
WITH the flag; the unsplit bundle is kept alongside as evidence
(`lavatube-full-shrub-geo0-unsplit.bin`, md5
`9a5051659ae249abce3e2cab8727ce4c` — also byte-identical to the
`--all-tie` probe run, cross-confirming §2's diagnosis).

Split-bundle chunk audit (independent parse): all 34 chunks
≤ 60,000 verts (six chunks sit exactly at the cap: 4, 9, 11, 13,
17, 32), and in **every** chunk `distinct_indices == verts` with
`max_index == verts − 1` — no wrapped index, no orphan vert.

## 4. Textures — `lavatube.j3dt` (268 textures, FR3 order = record index)

Source RGBA 6,158,784 B (census exact). Converter: `fr3_to_tex`,
unchanged. Independent re-parse in `validate_lavatube.py` agrees
with the converter's stdout on every number below.

| format | count | payload bytes |
|---|---|---|
| ETC1 | 187 | 736,608 |
| ETC1A4 | 70 | 553,472 |
| RGB565 (fallback) | 8 | 60,928 |
| RGBA8 (fallback) | 3 | 7,936 |
| **payload total** | **268** | **1,358,944** |
| file total | | 1,379,336 (payload + 24 B header + 268×76 B records) |

Fallbacks: 11 (4.1% of textures) — the RMSE 10.0 escape, same policy
as village1 (5.2%) / village2 (6.9%). Index textures: 0 (census
agrees). Alpha scale: PS2 GS scale confirmed again (global max
exactly 128, normalised ×2 by the converter). Texture payload is
**smaller than village1's** (1.36 MB vs 2.63 MB) despite the level's
geometry being 2.14× — lavatube reuses a tight 268-texture set
(geometry references only 58 distinct ids; the merc layer references
more, all in [0, 268), validator-checked). 268 ≤ the loader's
`MAX_TEXTURES 1024` with room to spare; the bundle stands alone as a
level-local bundle, per the streaming design.

## 5. Merc — `lavatube-merc.j3dm` (J3DM v1)

Converter `fr3_to_j3dm`, unchanged. Host validation
(`validate_j3dm.py … 268`): 22 models, consumed == file size, weight
sums max error 0.0000 (0 bad), 0 negative tex_ids, 2 eye draws,
8 envmap effects (envmap pass remains the named Build 9 fidelity
cut, as village1/village2). `merc_account` strip accounting agrees
with the converter exactly.

| quantity | census | converted | reconciliation |
|---|---|---|---|
| models | 22 | 22 | exact |
| source draws | 120 (effects_draws) | 122 device draws | all_draws replaced by fix+mod splits under Merc2's rule: +2 net |
| triangles | 17,869 (= 53,609/3 truncated — a file stat) | **24,597 strip windows, 0 degenerate** | sum over chosen draws of strip windows = 24,597 (`merc_account` agrees exactly); the census figure is arithmetic on the raw index array, same as village1/GAME/village2 |
| indices out | 53,609 (source array) | 73,791 | = 24,597 × 3 (expanded lists) |
| vertices | 30,778 (group array) | 30,773 emitted | 27,356 group verts referenced by chosen draws + 3,417 mod-array verts appended per effect; of the 3,422 group verts unreferenced by chosen draws, 3,417 are all_draws-only verts displaced 1:1 by those mod copies and **5 are referenced by nothing in the FR3 at all** (extractor orphans; village2 had 17, village1 12) |
| field-sum check | — | chosen-rule `num_triangles` field sum 26,251 vs 24,597 windows | +1,654 field inflation, all on assistant-lavatube-start-lod0 (converter note: 4 draws whose strip expansion != num_triangles): the extractor leaves the unsplit draw's count in the field; the index data partitions cleanly — the field, not the data, is wrong (same known defect as village1/GAME/village2) |

Cast/props in the bundle: assistant-lavatube-start-lod0 (91 bones —
the Keira stand-in at the tube entrance), energyhub/energybase/
energyarm/energydoor/energyball (the energy-hub set), lavaballoon,
lavabase, lavafall + sewers, lavashortcut, lavayellowtarp,
chainmine, darkecobarrel, ecovalve, racer-geo + racer-explode (the
zoomers), ef-plane, water-anim-lavatube-energy-lava.
(Note: the converter log's embedded "census (phase0)" line prints
village1's numbers — a stale hard-coded comparator in the tool,
not lavatube data. The real census is the table above.)

## 6. Placements — source EXISTS, attempted, identity transform verified

The entity dump exists in the workspace:
`decompiler_out/jak1/entities/lavatube-actors.json` (**436 actors**)
in the OpenGOAL tree — the same retail entity dump family used for
village1/village2. Method: village1's, unchanged (`placements.py`
imports `population/analyze.py`'s parser/surface math verbatim):
identity transform, support surface = highest near-horizontal
bundle surface ≤ trans.y + 0.05 at the actor's (x, z), yaw =
atan2(f.x, f.z), f = R(quat)·(0,0,1). Full table: `placements.csv`
(all 436 actors with model mapping, support_y, err, yaw). Probed
against the SPLIT bundle (1,087,696 tris — same tri set as unsplit).

**Identity-transform verdict: CONFIRMED for lavatube.**

| actor | trans (x, y, z) | support y | err (m) |
|---|---|---|---|
| assistant-lavatube-start-1 | (1335.82, 32.34, −3560.40) | 32.312 | +0.024 |
| lavabase-9 | (1844.63, 7.88, −3421.29) | 7.877 | +0.005 |

384/436 actors have a support surface; 109 are within |err| ≤ 0.05 m.
The classes without / with offsets are the expected ones, stated
plainly:

- 272 `lavatube-part` particle emitters and the `lavatube-lava`
  volume: no ground expectation (the no-support list is dominated
  by them, plus lavafall/ecovent volumes).
- The energy-hub cluster (energyhub-1, energybase-2, energydoor-3
  at ~(2386, −10, −3445)) has **no static-bundle support**: the hub
  floor is the actors' own merc structure (energybase/energyhub are
  merc models), not static geometry — energydoor-4 next door probes
  the tube floor 21.4 m below the structure. Not a transform error:
  the assistant anchor 1 km away pins the transform.
- `lavabase` actors sit at a consistent err ≈ +1.05…+1.17 m (six of
  them): an actor-origin offset above their base surface, uniform
  across instances — the same signature as village2's elevated
  props, not scatter.
- `racer` (zoomer) actors are airborne on the tube course by
  design (err +0.67…+2.27 m over the track surface).

No placements were invented: every row is dump trans + probed
bundle surface.

## 7. Harness-fit verdict

Loader = `phase1/spike2-b15/source/main.c` (`loadRealData`): J3DL v3,
one `linearAlloc` vertex buffer (32 B/vert) + one u16 index buffer
per chunk, hard reject if `num_chunks > MAX_CHUNKS 40`.

| quantity | lavatube (deliverable) | limit / reference | verdict |
|---|---|---|---|
| chunks | **34** | MAX_CHUNKS 40 | **FITS**, 6 spare — but only because of §3: the unsplit bundle was 30 chunks of which 4 were corrupt; splitting is what makes the count honest |
| bundle file | 50,787,096 B | village1 23,863,482 B | 2.13× village1 on disk |
| verts (linear) | 1,383,066 × 32 B = 44,258,112 B (42.2 MiB) | — | |
| indices (linear) | 3,263,088 × 2 B = 6,526,176 B (6.2 MiB) | — | |
| **geometry linear total** | **50,784,288 B ≈ 48.4 MiB** | 178 MB profile: **27%** | **FITS** with ~130 MB headroom (FCRAM is 256 MiB total, 64 MiB OS-reserved per the streaming design — linear memory is not the wall) |
| texture payload | 1,358,944 B resident if fully loaded | MAX_TEXTURES 1024 vs 268 records | FITS trivially |
| merc file | 1,750,994 B | village2 merc 3,503,513 B | smaller than village2's |
| whole SD package | 53,917,426 B ≈ 51.4 MiB | village1 ~29.5 MB, village2 ~34.5 MB | fine for SD |
| draws / tris per frame (harness draws everything, unculled, per eye) | 149 draws / **1,087,696 tris** | village1: 264 draws / 508,695 tris | **the real wall — see below** |

**What would have to change for lavatube to fly:**

1. **Nothing in the loader for memory or chunk count.** With the
   §2/§3 converter fixes the bundle loads as-is under the shipped
   loader rules: 34 ≤ 40 chunks, ~48.4 MiB linear against the
   178 MB profile, 268 ≤ 1024 textures. No MAX_CHUNKS raise, no
   format change, no loader patch.
2. **Frame cost is the open question, and it is a rendering wall,
   not a loading wall.** The harness draws the whole bundle
   unculled every frame (per eye in stereo). Lavatube is 2.14×
   village1's tri count; village1's full static scene measured
   ~28–30 fps on Nate's hardware in the Build 8 configuration, so
   a naive linear scale puts unculled lavatube at roughly
   **13–14 fps** (estimate, stated as such — lavatube's draws are
   fewer and larger, 149 vs 264, which helps submission overhead
   but not vertex throughput). To fly at village1's frame rate it
   needs what every level will eventually need, in order of
   leverage: (a) **visibility culling** — the census carries the
   structure the bundle throws away (tfrag 492 visgroups, tie
   12,010 visgroups / BVH); a tube is the best case in the game
   for it, since almost none of a 1.5 km tube is visible from any
   point in it; (b) the **geo2/geo3 LOD step** (−20% / −72% of tie
   tris, §1) for the far tube; (c) wind draws (32,920 tris) remain
   deferred under B5 either way.
3. **A decision for the port owner (not made here):** whether the
   shipped village1/village2 bundles get re-issued with
   `--split-big-draws` (§3). Their corrupt chunks are already
   hardware-flown as-is; re-issuing changes hardware-proven data
   and needs a reflight. The flag is in the tool, default off,
   whenever that call is made.

## 8. Walls

- The tie sky-skip (§2) and the u16 index wrap (§3) were the
  walls; both fell to converter fixes with byte-identical
  regression gates in default configuration. §3's re-issue
  question for the shipped levels is deliberately left open
  (§7.3).
- Nothing else: textures and merc converted with the shipped
  tools unmodified; placements ran with the village1 method
  unmodified.

**Decision update (Dec 4, 2026, Build 16):** the port owner
approved the re-issue ("do what you must to make it right"). The
village1 and village2 bundles were re-issued with
`--split-big-draws` and census-proven (phase1/reissue/), the split
became the converter default (`--no-split-big-draws` restores the
old behaviour; five byte-exact regression gates), and the
re-issued bundles shipped in Build 16 for their reflight. §7.3's
open question is closed.
