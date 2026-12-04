# Village1 (Sandover) re-issue — u16 index-wraparound fix

Dec 4, 2026. Re-issue of the shipped village1 geometry bundle with
the converter's `--split-big-draws` fix (proven by the lavatube lane,
`phase1/lavatube/conversion.md` §3), approved by Nate. The original
shipped bundle is untouched. **Workspace only — ISO-derived bundle,
never GitHub.**

## Deliverable

| file | bytes | md5 |
|---|---|---|
| `village1-full-shrub-geo0.bin` (this directory) | 23,863,510 | `7e59751201f233f9a3dad0a8a556b5df` |
| shipped original (`phase1/shrub/village1-full-shrub-geo0.bin`) | 23,863,482 | `ade23f3a967b78f9239e9a4c83d47db7` |

File-size delta is **+28 bytes exactly** = one added chunk header
(12 B) + one added draw record (16 B). Total vertex count is
unchanged (650,215): the split partitioned the big draw's vertices
across the chunk boundary and the repack of the following draws in
the same tree netted out — no net duplication, measured in the parse
below (tie tree 0 verts: 319,546 before and after).

## Exact commands run

```sh
cd ~/workspace/jak-3ds-port/phase1/shrub
# 1. regression gate (NO split flag) — must reproduce the shipped md5
./fr3_to_j3d_v4 ../../phase0/extracted/village1.fr3 0 0 /tmp/v1-gate.bin --no-textures
md5sum /tmp/v1-gate.bin
#    -> ade23f3a967b78f9239e9a4c83d47db7  (GATE PASS, byte-identical)
# 2. split run
./fr3_to_j3d_v4 ../../phase0/extracted/village1.fr3 0 0 \
  ~/workspace/jak-3ds-port/phase1/reissue/village1-full-shrub-geo0.bin \
  --no-textures --split-big-draws
#    -> chunks=17 verts=650215 tris=508695 draws=265
# 3. independent census proof (loader-logic parse, this directory)
python3 ~/workspace/jak-3ds-port/phase1/reissue/census_village1.py
#    -> CENSUS PASS (full output: census-run.log)
```

No converter source was edited; the shipped binary in
`phase1/shrub/` was used as-is.

## Before / after census (independent parse, `census_village1.py`)

Layer assignment is by chunk index from the converter's emission
order (tfrag trees → tie trees → shrub tree; each tree starts a fresh
chunk), cross-checked in the script against the converter's own
per-tree tri totals (tfrag 62,284+80+1,900+140; tie 258,282+84,590;
shrub 101,419).

| layer | tris old | tris new | draws old | draws new | verts old | verts new | chunks old | chunks new |
|---|---|---|---|---|---|---|---|---|
| tfrag | 64,404 | 64,404 | 102 | 102 | 79,278 | 79,278 | 5 (0–4) | 5 (0–4) |
| tie | 342,872 | 342,872 | 141 | **142** | 424,998 | 424,998 | 8 (5–12) | 9 (5–13) |
| shrub | 101,419 | 101,419 | 21 | 21 | 145,939 | 145,939 | 3 (13–15) | 3 (14–16) |
| **total** | **508,695** | **508,695** | **264** | **265** | **650,215** | **650,215** | **16** | **17** |

The only delta in the whole bundle is inside tie tree 0: **+1 draw
record, +1 chunk**, from the single split below. A draw-by-draw
sequence alignment of all 264 old draws against the 265 new draws
(script proof 1b) matches every draw 1:1 on (tris, tex_id, flags)
except the one split — every added record is accounted for.

### Old chunk 8 → after

Old chunk 8 (tie tree 0, the corrupt chunk): 97,586 verts, 1 draw:

| record | tris | tex_id | flags |
|---|---|---|---|
| old chunk 8, draw 0 | 79,672 | 0 | 0xff05 |

It becomes, in original tri order:

| record | tris | tex_id | flags | chunk verts |
|---|---|---|---|---|
| new chunk 8, draw 0 | 49,240 | 0 | 0xff05 | 59,998 |
| new chunk 9, draw 0 | 30,432 | 0 | 0xff05 | (chunk 9 total 54,838) |

49,240 + 30,432 = 79,672 tris, same tex/flags. Knock-on repack,
still inside tie tree 0 only: old chunk 9's 20 draws now sit as new
chunk 9 draws 1–4 plus new chunk 10's 16 draws; old chunk 10 becomes
new chunk 11 with identical records and verts. Tie tree 1 and shrub
shift by one chunk index (12→13, 13–15→14–16), content unchanged.

## Proof results

**Proof 1 — tri counts.** Total tris identical (508,695) and
per-layer tris identical (table above), each matching the converter's
per-tree totals. **PASS**

**Proof 1b — added records accounted.** Draw-sequence alignment:
exactly 1 split, +1 record (above). **PASS**

**Proof 2 — triangle soup.** Stated carefully, because the naive
form of this check cannot hold and the reason is the bug itself:

- The old chunk 8's indices are stored as u16 *in the file* — they
  were already wrapped at write time. Expanding the old bundle's soup
  therefore reproduces the corruption, not the source geometry, so a
  whole-bundle soup equality against the old file is impossible by
  construction (sorted-soup sha256: old
  `3653ac046292c724587cfc22da1b8d614b1158dbe3745584310f9908fec0e930`,
  new `f5c4145074aac8e7289babbe191797b45ae87999be2fe12a01ef2f3174acd24c`).
- **2a.** Excluding the split draw, the soup is **exactly the same
  multiset** in both bundles: 429,023 tris across 263 draws, no tri
  lost, duplicated, or moved. **PASS**
- **2b.** For the split draw, in original tri order: the first
  **53,810** tris are byte-identical between old and new; from tri
  53,810 on, the old file's tris are the wrapped ones. Every one of
  the 79,672 new tris matches the old tri at the same sequence
  position after unwrapping each stored index `i` to a vertex in
  `{i, i+65536}` — the only two pre-wrap locals that write as `i` in
  a 97,586-vert chunk (79,672/79,672 corners checked per-corner).
  So the new geometry is exactly the old draw unwrapped: no tri
  lost, duplicated, or moved relative to the source, and the
  **25,862 tris (32.5% of the draw) that differ from the old file's
  soup are precisely its corruption**. **PASS**

**Proof 3 — new-bundle chunk invariants.** Every one of the 17 new
chunks: verts ≤ 60,000 (largest: chunk 8 at 59,998),
`distinct_indices == vcount`, `max_index == vcount − 1` — no wrapped
index, no orphan vert. In the old bundle only chunk 8 fails this
(97,586 verts, distinct_idx = 65,536, max_idx = 65,535); all other
old chunks pass, and their content is unchanged (proof 2a). **PASS**

Loader-logic parse of both bundles: header/version OK, consumed
bytes == file size exactly, every draw's `index_count % 3 == 0`,
ranges in-bounds, all tex_ids in [0, 667).

## Location report — old chunk 8 (for the test card)

Chunk 8 is **not a single place**. It is one TIE draw — a single
instanced prototype family on texture page 0 (tex_id 0 for all
79,672 tris; texture record 0 in `village1.j3dt`'s manifest is the
512×256 `village1-vis-tfrag` page) — whose instances are scattered
across essentially the whole of Sandover:

- **Vertex bounds:** x [−196.88, 214.48], y [−22.48, 92.02],
  z [−192.77, 232.63] — a ~411 m × ~425 m footprint, i.e. the full
  village extent, not a neighbourhood.
- **Centroid:** (25.96, 19.68, −42.74) — south of the village centre
  (negative z, the beach/shore side of the village per the level's
  layout), at ordinary ground height.
- **Where its verts actually sit** (97,586 verts, 100 m grid):
  ~65% in the negative-z half of the map (densest cells: x −100…0 /
  z −200…−100 at 14.4%, x 100…200 / z −200…−100 at 13.1%,
  x 100…200 / z −100…0 at 12.2%); 33% at x > 100 (eastern side);
  only 3.3% within 40 m of the village centre (origin) and 3.9%
  within 40 m (xz) of Samos's hut at (−133, 46, 213) — and the verts
  near the hut sit low (y mean 7.2, range −14.9…34.2), i.e. at the
  shore/path foot of the hut hill, not up at the hut itself.
- **Height band:** 14.8% of verts below y = 0 (shore / below
  sea-level band), 55.9% in y 0–30 (village ground and roof level),
  29.1% in y 30–80 (elevated ground — cliffs and high paths; the
  negative-z third averages y 32.2 and reaches the map max 92.0),
  0.2% above y = 80.

**Plain terms for the test card:** the wrapped chunk was one
widely-instanced piece of village dressing/structure geometry, on
the main village texture page, placed all over Sandover — heaviest
across the southern (beach-side) and eastern parts of the village,
from below shore level up through the cliff heights. On the shipped
bundle, the first 53,810 tris of it rendered correctly and the
remaining 25,862 tris (32.5%) were scrambled onto wrong vertices of
the same draw — same texture, same general neighbourhood, which is
why it read as plausible-but-wrong geometry rather than a hole.
After this re-issue the whole draw renders from its true vertices;
a reflight should look for formerly-scrambled instances of this
prototype right across the village, most noticeably in the
beach-side / eastern areas and on elevated ground, rather than at
any one landmark.

## Files in this directory

- `village1-full-shrub-geo0.bin` — the re-issued bundle (above).
- `census_village1.py` — the independent parser/proof script.
- `census-run.log` — its full output (`CENSUS PASS`).
- `village1-census.md` — this report.
