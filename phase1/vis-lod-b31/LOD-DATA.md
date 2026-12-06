# Jak Build 31 — Lane 3: LOD bundles + tree tables (Dec 5, 2026)

All work in `phase1/vis-lod-b31/`. Converter source is a patched COPY
(`fr3_to_j3d_vis_b31.cpp`); the original `phase1/vis/fr3_to_j3d_vis.cpp`
is untouched (diff of the copy = only the `--trees` sidecar: TreeRec
table, flag parse, tfrag/tie-post-rollback/shrub recording marks, and
the J3TT writer before write-out — no emission or output-byte change).

## Build

```
JAK=~/workspace/research_notes/jak-deep/downloads/jak-project
BL=~/workspace/research_notes/jak-deep/round2/work/build-fast
g++ -std=c++20 -O2 -I$JAK -I$JAK/third-party/fmt/include fr3_to_j3d_vis_b31.cpp -o fr3_to_j3d_vis_b31 -L$BL/common -lcommon -Wl,-rpath,$BL/common
```

## Converter command lines used (all from `phase1/vis-lod-b31/`)

Byte gates / geo0 (these invocations also produced the geo0 J3TT files):

```
./fr3_to_j3d_vis_b31 ../../phase0/extracted/village1.fr3 0 0 village1-geo0-gate.bin --no-textures --vis --trees village1-trees-geo0.j3tt
./fr3_to_j3d_vis_b31 ../../phase0/extracted/citadel.fr3  0 0 citadel-geo0-gate.bin  --no-textures --vis --trees citadel-trees-geo0.j3tt
```

LOD generation:

```
./fr3_to_j3d_vis_b31 ../../phase0/extracted/village1.fr3 1 2 village1-lod1.bin --no-textures --vis --trees village1-trees-geo1.j3tt
./fr3_to_j3d_vis_b31 ../../phase0/extracted/village1.fr3 2 3 village1-lod2.bin --no-textures --vis --trees village1-trees-geo2.j3tt
./fr3_to_j3d_vis_b31 ../../phase0/extracted/citadel.fr3  1 2 citadel-lod1.bin  --no-textures --vis --trees citadel-trees-geo1.j3tt
./fr3_to_j3d_vis_b31 ../../phase0/extracted/citadel.fr3  2 3 citadel-lod2.bin  --no-textures --vis --trees citadel-trees-geo2.j3tt
```

Audit reference (no-VIS) bundles were generated the same way minus
`--vis`/`--trees`, into `/tmp/*-novis.bin` (scratch, not a deliverable),
because `audit_vis_bundle.py` takes `<vis.bin> <reference-novis.bin>`.

Merge + validation:

```
python3 merge_trees.py village1-trees.bin village1-trees-geo0.j3tt village1-trees-geo1.j3tt village1-trees-geo2.j3tt
python3 merge_trees.py citadel-trees.bin  citadel-trees-geo0.j3tt  citadel-trees-geo1.j3tt  citadel-trees-geo2.j3tt
python3 validate_trees.py            # gates/validate.log — VALIDATION PASS
python3 ../vis/audit_vis_bundle.py <lod.bin> /tmp/<lod>-novis.bin   # x4, see below
```

### Flag note (important)

The task shorthand listed the gate args as `... <out> --vis --trees <t>`.
That literal form cannot reproduce the shipped bundles: the shipped
files have J3DL header `ntex=0` and their gate logs end
`textures=0 ... tex_bytes=0`, which only happens when `--no-textures`
is argv[5] (the converter checks exactly argv[5] for it and skips the
texture encode). The reproducing flag set is therefore
`--no-textures --vis --trees <t>` with the DEFAULT split-big-draws
behaviour. For citadel specifically, `--no-split-big-draws` does NOT
reproduce `citadel-vis.bin` (it yields 17 chunks vs the shipped 19;
that variant matches the separate historical `citadel-nosplit` run).

## Byte gates — PASS (both)

| level | produced md5 | shipped md5 (`phase1/vis/bundles/`) | cmp |
|---|---|---|---|
| village1 geo0 | `e1c233c4e82e75d4299b40fa49b854d2` | `e1c233c4e82e75d4299b40fa49b854d2` (`village1-vis.bin`) | byte-identical |
| citadel geo0 | `0c91e502785a81e323eef8578f13d0ff` | `0c91e502785a81e323eef8578f13d0ff` (`citadel-vis.bin`) | byte-identical |

The `--trees` patch therefore provably does not change output bytes.

## Bundle totals

| bundle | chunks (body = VIS trailer) | verts | tris | draws | file bytes | md5 |
|---|---|---|---|---|---|---|
| village1 geo0 (`village1-geo0-gate.bin`) | 17 | 650,215 | 508,695 | 265 | 23,998,842 | e1c233c4e82e75d4299b40fa49b854d2 |
| village1 lod1 (tfrag 1 / tie 2) | 14 | 540,417 | 413,027 | 262 | 19,908,962 | 45a4492a45930287272da6885796801b |
| village1 lod2 (tfrag 2 / tie 3) | 10 | 286,511 | 196,385 | 251 | 10,466,102 | 2d734b3bf0aaea25bf18e531beff218d |
| citadel geo0 (`citadel-geo0-gate.bin`) | 19 | 832,706 | 666,996 | 290 | 30,858,504 | 0c91e502785a81e323eef8578f13d0ff |
| citadel lod1 (tfrag 1 / tie 2) | 14 | 587,546 | 454,584 | 279 | 21,728,944 | 72d890c5c8b587d953b03dce7d36352d |
| citadel lod2 (tfrag 2 / tie 3) | 9 | 283,420 | 192,784 | 256 | 10,408,240 | 62762de6d16913884a0daab5f50f6250 |

VIS trailers: village1 geo0 spheres=4226 segments=4227 groups=4393;
lod1 spheres=4156 segments=4157 groups=4323; lod2 spheres=3601
segments=3601 groups=3751. Citadel geo0 spheres=6404 segments=6406
groups=6404; lod1 spheres=6101 segments=6102 groups=6101; lod2
spheres=5557 segments=5557 groups=5557. `fallback_draws=0` everywhere.

## Tree tables (J3TT per geo; merged J3TL in `<level>-trees.bin`)

Record layout (both formats): `u8 category (0=tfrag,1=tie,2=shrub),
u8 reserved[3], u32 first_chunk, u32 chunk_count, u32 tris` (16 B).
J3TT: `'J3TT', u32 ver=1, u32 tree_count`. J3TL: `'J3TL', u32 ver=1,
u32 ngeo=3`, then per geo `u32 tree_count` + records.
`village1-trees.bin` = 408 B (md5 871f6fb8bbbe77909a34a09a3118573a);
`citadel-trees.bin` = 312 B (md5 3d8860b1f9285e1c52dea266c55a0895).

### village1 — 8 trees per geo, categories identical in order across geos

geo0 (gate bundle, 17 chunks):

| # | cat | first_chunk | chunk_count | tris |
|---|---|---|---|---|
| 0 | tfrag | 0 | 2 | 62,284 |
| 1 | tfrag | 2 | 1 | 80 |
| 2 | tfrag | 3 | 1 | 1,900 |
| 3 | tfrag | 4 | 1 | 140 |
| 4 | tie | 5 | 7 | 258,282 |
| 5 | tie | 12 | 2 | 84,590 |
| 6 | tie | 14 | 0 | 0 |
| 7 | shrub | 14 | 3 | 101,419 |

geo1 / lod1 (14 chunks):

| # | cat | first_chunk | chunk_count | tris |
|---|---|---|---|---|
| 0 | tfrag | 0 | 1 | 41,732 |
| 1 | tfrag | 1 | 1 | 80 |
| 2 | tfrag | 2 | 1 | 1,900 |
| 3 | tfrag | 3 | 1 | 140 |
| 4 | tie | 4 | 6 | 233,086 |
| 5 | tie | 10 | 1 | 34,670 |
| 6 | tie | 11 | 0 | 0 |
| 7 | shrub | 11 | 3 | 101,419 |

geo2 / lod2 (10 chunks):

| # | cat | first_chunk | chunk_count | tris |
|---|---|---|---|---|
| 0 | tfrag | 0 | 1 | 11,862 |
| 1 | tfrag | 1 | 1 | 20 |
| 2 | tfrag | 2 | 1 | 1,900 |
| 3 | tfrag | 3 | 1 | 140 |
| 4 | tie | 4 | 2 | 69,740 |
| 5 | tie | 6 | 1 | 11,304 |
| 6 | tie | 7 | 0 | 0 |
| 7 | shrub | 7 | 3 | 101,419 |

### citadel — 6 trees per geo, categories identical in order across geos

geo0 (gate bundle, 19 chunks):

| # | cat | first_chunk | chunk_count | tris |
|---|---|---|---|---|
| 0 | tfrag | 0 | 1 | 2,186 |
| 1 | tie | 1 | 4 | 177,694 |
| 2 | tie | 5 | 8 | 336,576 |
| 3 | tie | 13 | 3 | 103,216 |
| 4 | tie | 16 | 1 | 3,280 |
| 5 | shrub | 17 | 2 | 44,044 |

geo1 / lod1 (14 chunks):

| # | cat | first_chunk | chunk_count | tris |
|---|---|---|---|---|
| 0 | tfrag | 0 | 1 | 2,090 |
| 1 | tie | 1 | 3 | 129,182 |
| 2 | tie | 4 | 5 | 197,768 |
| 3 | tie | 9 | 2 | 80,676 |
| 4 | tie | 11 | 1 | 824 |
| 5 | shrub | 12 | 2 | 44,044 |

geo2 / lod2 (9 chunks):

| # | cat | first_chunk | chunk_count | tris |
|---|---|---|---|---|
| 0 | tfrag | 0 | 1 | 1,154 |
| 1 | tie | 1 | 2 | 44,656 |
| 2 | tie | 3 | 2 | 63,530 |
| 3 | tie | 5 | 1 | 39,192 |
| 4 | tie | 6 | 1 | 208 |
| 5 | shrub | 7 | 2 | 44,044 |

## Validation (`validate_trees.py` — PASS)

- Tree counts equal across the 3 geos per level (village1 8, citadel 6);
  category sequences identical in order across geos.
- Shrub chunk_counts identical across geos (village1: 3/3/3;
  citadel: 2/2/2). Shrub tris also identical (101,419 / 44,044).
- Per geo, tree `[first_chunk, first_chunk+chunk_count)` ranges
  partition `[0, bundle chunk count)` exactly, with no gaps/overlaps
  (the rolled-back village1 tie tree contributes a zero-width range).
- Per geo, sum of tree tris == bundle tris parsed from the J3DL body.
- VIS trailer chunk count == J3DL body chunk count for every bundle.
- Merged J3TL sidecars re-parsed and verified record-for-record
  against the J3TT inputs.

## Partition proof (`audit_vis_bundle.py`) — PASS x4

| bundle | result | spheres | segments | covered tris | uncovered (shrub) tris |
|---|---|---|---|---|---|
| village1-lod1.bin | AUDIT PASS | 4,156 | 4,157 | 311,608 | 101,419 |
| village1-lod2.bin | AUDIT PASS | 3,601 | 3,601 | 94,966 | 101,419 |
| citadel-lod1.bin | AUDIT PASS | 6,101 | 6,102 | 410,540 | 44,044 |
| citadel-lod2.bin | AUDIT PASS | 5,557 | 5,557 | 148,740 | 44,044 |

(Audit logs in `gates/audit-*.log`; uncovered tris match the shrub
tree tris exactly, as expected — shrub draws carry no VIS segments.)

## Anomalies

- **Tie rollback: NO cross-geo divergence.** Village1 tie tree #2
  (global tree 6, the sky/far tree) is rolled back in ALL THREE geos
  (geo0 frac1200=0.9253, geo1 0.9008, geo2 0.7941 — all < 0.99), giving
  chunk_count=0 / tris=0 consistently. Citadel has no rollback in any
  geo. Tree alignment across LOD geos holds.
- Flag shorthand discrepancy (see Flag note above): the shipped geo0
  bundles only reproduce with `--no-textures` as argv[5]; recorded
  here so nobody re-derives it.
- No other anomalies: fallback_draws=0 in all six runs, no shrub
  tris mismatches reported by the converter.

## Outputs (all in `phase1/vis-lod-b31/`)

- `fr3_to_j3d_vis_b31.cpp`, `fr3_to_j3d_vis_b31` (patched converter + binary)
- `village1-lod1.bin`, `village1-lod2.bin`, `citadel-lod1.bin`, `citadel-lod2.bin`
- `village1-geo0-gate.bin`, `citadel-geo0-gate.bin` (byte-identical geo0 reproductions)
- `village1-trees-geo{0,1,2}.j3tt`, `citadel-trees-geo{0,1,2}.j3tt`
- `village1-trees.bin`, `citadel-trees.bin` (merged J3TL sidecars)
- `merge_trees.py`, `validate_trees.py`, `gates/` (all run + audit logs)
