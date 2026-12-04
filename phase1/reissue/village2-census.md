# Village2 (Rock Village) re-issue — u16 index-wraparound fix

Dec 4, 2026. Re-issue of the shipped village2 geometry bundle with the
lavatube lane's `--split-big-draws` converter fix
(`phase1/lavatube/conversion.md` §3), on Nate's approval. **ISO-derived
bundle — workspace / SD only, never GitHub.** The original shipped
bundle is untouched.

## Deliverable

| file | bytes | md5 |
|---|---|---|
| `village2-full-shrub-geo0.bin` (NEW, this directory) | 27,847,078 | `b00d325e3ed66daa832b6ccd3585dbd9` |
| `../village2/village2-full-shrub-geo0.bin` (OLD, shipped, untouched) | 27,847,018 | `ef53237f41da98bb095ca08b7e41f503` |

Size delta +60 B, fully accounted: +1 chunk header (12 B) + 3 added
draw records (3 × 16 B). Vertex and index payloads are byte-count
identical in total (759,371 verts, 1,771,311 indices both bundles).

## Exact commands run

```sh
cd ~/workspace/jak-3ds-port/phase1/shrub
# 1. REGRESSION GATE (no split flag) — must reproduce the shipped bundle
./fr3_to_j3d_v4 ../../phase0/extracted/village2.fr3 0 0 /tmp/v2-gate.bin --no-textures
#    -> md5 ef53237f41da98bb095ca08b7e41f503  == shipped. GATE PASS.
# 2. SPLIT RUN
./fr3_to_j3d_v4 ../../phase0/extracted/village2.fr3 0 0 \
  ~/workspace/jak-3ds-port/phase1/reissue/village2-full-shrub-geo0.bin \
  --no-textures --split-big-draws
#    -> chunks=18 verts=759371 tris=590437 draws=272 (converter stdout)
# 3. INDEPENDENT CENSUS PROOF (this directory)
python3 validate_reissue.py   # -> VALIDATION PASS (validate_reissue.log)
```

No converter source edited, no harness touched, nothing pushed.

## Before / after census (independent parse, `validate_reissue.py`)

| quantity | OLD (shipped) | NEW (re-issue) |
|---|---|---|
| chunks | 17 | 18 |
| verts | 759,371 | 759,371 |
| tris | 590,437 | 590,437 |
| draws / records | 269 | 272 (+3, all accounted below) |
| bytes | 27,847,018 | 27,847,078 |

Per layer (old layer by the shipped conversion record's chunk ranges;
new layer by sequential draw-group matching, §Proof 2):

| layer | tris old → new | draws old → new |
|---|---|---|
| tfrag | 37,864 → 37,864 | 98 → 98 |
| tie | 338,344 → 338,344 | 136 → 138 (+2 split records) |
| shrub | 214,229 → 214,229 | 35 → 36 (+1 split record) |
| **total** | **590,437 → 590,437** | **269 → 272** |

The three corrupt draws, before and after (each was a single draw in a
single over-65,536-vert chunk; each is now two records with the same
tex_id/flags, tris in original order):

| old | draw | new records |
|---|---|---|
| chunk 4 [tie], 98,242 v / 80,868 tris, tex 0, flags 0xff05 | 1 draw | new chunk 4 draw 0: 49,240 tris / 60,000 distinct verts + new chunk 5 draw 0: 31,628 tris / 38,242 distinct verts |
| chunk 6 [tie], 86,188 v / 71,064 tris, tex 0, flags 0xff05 | 1 draw | new chunk 7 draw 0: 49,056 tris / 60,000 distinct verts + new chunk 8 draw 0: 22,008 tris / 26,188 distinct verts |
| chunk 13 [shrub], 69,660 v / 58,320 tris, tex 115, flags 0x2605 | 1 draw | new chunk 14 draw 0: 50,232 tris / 60,000 distinct verts + new chunk 15 draw 0: 8,088 tris / 9,660 distinct verts |

Boundary duplication: **zero**. Each split's record vert counts sum
exactly to the old draw's vert count (60,000+38,242 = 98,242;
60,000+26,188 = 86,188; 60,000+9,660 = 69,660) — every split point
fell on a tri whose verts were all fresh to the new chunk, so no
vertex is carried twice. All other old draws map 1:1 to new records,
in order; downstream draws shift chunk numbers only (old chunk 7's
draws land in new chunks 8–9, old 11–12 in new 12–13, old 14–16 in
new 15–17) because the split chunks inserted ahead of them.

## Proof results (`validate_reissue.py`, loader-logic parse)

1. **Parse**: both bundles consumed bytes == file size exactly; every
   draw's `index_count % 3 == 0`, ranges in-bounds.
2. **Draw-group accounting: PASS.** Walking the new draw list in
   order, all 269 old draws are matched by 272 new records with
   identical tex_id/flags whose tri counts sum exactly to each old
   draw's tri count. Added records = 3, exactly the three splits
   tabled above. No draw dropped, merged, or retextured.
3. **New-bundle chunk audit: PASS.** Every one of the 18 new chunks:
   verts ≤ 60,000 (three chunks sit exactly at the cap: 4, 7, 14),
   `distinct_indices == vcount`, `max_index == vcount − 1`. No
   wrapped index, no orphan vert, anywhere. (Old bundle, for the
   record: chunks 4/6/13 each have exactly 65,536 distinct indices —
   the wrap signature; all other old chunks were already clean.)
4. **Split-draw vertex sets: IDENTICAL (index-free).** For each split
   draw, the old chunk's vertex-position multiset vs the combined
   distinct-vertex position multisets of its two new records:
   98,242 / 86,188 / 69,660 verts, exactly equal each time. This
   check uses no index arithmetic on either side.
5. **Triangle soup: IDENTICAL.** Every draw's triangles expanded to
   world-space vertex positions in both bundles, as multisets:
   590,437 tris, 577,028 distinct position-triangles — exactly equal,
   in both the unordered-corner comparison and the ordered
   (winding-sensitive) comparison. No tri lost, duplicated, or moved.
   Method note for the old side: chunks 4/6/13 store indices modulo
   65,536 by construction, so their intended indices were first
   recovered from the bundle alone under the converter's first-use
   invariant (chunk-local ids are assigned 0,1,2,… in first-reference
   order; `emit_one` in `fr3_to_j3d_v4.cpp`). Ambiguous slots
   (stored value = both an old vert and the next unassigned vert,
   27,154 / 17,528 / 3,454 tris in chunks 4/6/13) were resolved by
   existence in the new bundle's soup with remaining multiplicity,
   then spatial coherence. The completed unwrap is itself checked:
   it covers every vert of each chunk as a first use exactly once
   (M ends at exactly 98,242 / 86,188 / 69,660), zero chosen
   triangles fell outside the new soup, and no stall-backtracking
   was needed. A wrong assignment would break the coverage or the
   soup equality; the two together are the verdict.

**Overall: VALIDATION PASS.**

## Location report — old chunks 4, 6, 13 (for the test card)

None of the three is a single building. Each is **one village-wide
instanced draw** whose instances cover essentially the whole of Rock
Village (whole-level bounds: x [100, 566], z [−1843, −1420]), so on
the test card the fix shows up as correct geometry *everywhere in
the village* for these two texture pages, not at one landmark. The
corruption being fixed was scrambled-but-plausible geometry (wrapped
indices landing on other verts of the same draw), so the visible
change is local surface detail snapping back to the right shapes
across the village, most densely wherever these draws are densest.

| | chunk 4 | chunk 6 | chunk 13 |
|---|---|---|---|
| layer / tex | tie, tex 0 (`village2-vis-tfrag`, 512×256) | tie, tex 0 (same page) | shrub, tex 115 (`village2-vis-shrub`, 64×64) |
| tris | 80,868 | 71,064 | 58,320 |
| bounds x | [133.0, 535.2] | [134.9, 534.4] | [157.2, 526.5] |
| bounds y | [−22.4, 142.7] | [−23.7, 156.5] | [8.2, 92.7] |
| bounds z | [−1843.1, −1421.4] | [−1822.6, −1419.8] | [−1787.9, −1463.6] |
| centroid | (317.8, 22.5, −1621.9) | (313.2, 27.6, −1625.5) | (304.0, 40.9, −1603.3) |
| y median / % above y=50 | 19.2 / 9.9% | 22.0 / 14.6% | 39.6 / 31.9% |
| z spread (N / mid / S thirds) | 36% / 37% / 27% | 31% / 42% / 27% | 42% / 43% / 16% |

In plain terms:

- **Chunk 4 (tie, tex 0):** the first of tie tree 0's two giant
  shared-texture structure draws — the deinstanced static-structure
  geometry (rock faces, platforms, built structures) instanced over
  the entire village. Its centroid (317.8, 22.5, −1621.9) sits
  ~8 m (xz) from the warrior/gambler spot (317, 9, −1630) and
  ~21 m from village centre (334, −1635): the middle of the village, at
  ground-to-roof height (median y ≈ 19). It reaches every corner:
  north to the blue-hut rise (8.2% of its verts within 50 m of the
  blue hut at (387, 22, −1550)) and south to z = −1843, the far end
  of the village.
- **Chunk 6 (tie, tex 0):** the second giant structure draw of the
  same texture page, same village-wide footprint. Centroid
  (313.2, 27.6, −1625.5) is again village centre, a few metres from
  chunk 4's; it skews slightly more central (42% of verts in the
  middle z-third, 16.2% within 50 m of the warrior/gambler spot —
  the densest landmark reading of the three) and slightly higher
  (14.6% of verts above y = 50, max y 156.5 — the tallest structures
  / cliff tops in the village).
- **Chunk 13 (shrub, tex 115):** one vegetation prototype page
  instanced across the whole village — the shrub/foliage layer, not
  structures. It sits noticeably higher than the tie draws (median
  y ≈ 40, 31.9% of verts above y = 50, nothing below y = 8.2):
  foliage/canopy-height greenery rather than ground cover. Centroid
  (304.0, 40.9, −1603.3) is north-of-centre, and its spread is
  weighted to the northern and middle village (42% / 43%) with the
  least far-south presence of the three (16%, reaching only
  z = −1787.9) — i.e. densest around the blue-hut side and the
  village centre, thinning toward the southern end.

Test-card summary: fly the whole village. Chunks 4+6 are the main
structure geometry on the shared vis page — check rock/structure
surfaces centre-village (warrior/gambler area) and at the extremes
(blue-hut rise, far south end); chunk 13 is the elevated foliage —
check the greenery canopy, especially north/centre village.
