# Merc conversion — village1 → J3DM v1 (Phase 1, animation lane)

Dec 3, 2026. Converter: `fr3_to_j3dm.cpp` (this folder; build line at
the bottom). Input: `phase0/extracted/village1.fr3`. Output:
`village1-merc.j3dm` (workspace/SD only — ISO-derived, never
committed). Host validation: `validate_j3dm.py` (loader-logic parse:
all counts, index ranges, weight sums, tex ids, mats ≤ max_bones;
consumed == file size).

## The format in one paragraph

J3DM v1 keeps everything skinning needs and nothing else: per model —
name, `max_bones`, a private vertex buffer (pos in metres, normal,
UV, RGBA, `mats[3]`, `weights[3]`; 52 B/vert), a private u16 index
buffer (**triangle lists**), and draw records in the J3DL v3 shape
(index range, tex_id, DrawMode flags) plus the upstream `eye_id`.
The static-layer converters could bake and forget; merc vertices are
re-skinned every frame, so the bundle is the *input* to a per-frame
CPU pass, not a static VBO.

## Three format facts the conversion had to get right

1. **Draws are strips.** All merc draws in the FR3 are triangle
   strips with `UINT32_MAX` restart markers (the census's
   `tris=34015` is just `102047/3` truncated — a file stat, not a
   triangle count). Expansion mirrors upstream's own
   `unstrip_merc_draws` (`fr3_to_gltf.cpp`): window (a,b,c) with
   alternating order, toggle reset per strip run, and a per-run
   winding test (geometric normal vs summed vertex normals) that
   flips the run if it disagrees.
2. **Mod effects split their draws — and the two halves index
   different vertex arrays.** Following `Merc2`'s rule
   (`has_mod_draw` → fix+mod, else all): *fix* draws index the
   model-group vertex array; *mod* draws index the effect's own
   `mod.vertices` (extractor's construction, extract_merc.cpp's
   second pass). The converter appends each mod effect's vertices to
   the model's buffer once and offsets its mod draws accordingly.
   (First version of this converter indexed fix draws into the mod
   array and died on an out-of-range index within the first model —
   the check is now structural, not hopeful.)
3. **`max_bones` is a maximum index, not a count.** The extractor
   derives it as `max(mats[])`; upstream allocates `max_bones + 1`
   bone slots (`Merc2::alloc_bones`). The device loader does the
   same. Sage: field 74, palette 75, 69 distinct indices actually
   used by its vertices.

## Reconciliation against the phase0 census (exact, every delta named)

Census (`phase0/extracted/census/village1.txt`) is FR3 *file* stats:
models=50, verts=50764 (group array size), indices=102047 (shared
index array size), tris=34015 (= 102047/3 truncated), effects_draws
=333 (= `all_draws` count over all effects). The probe
(`merc_account.cpp`) and the converter agree on the geometric truth:

| quantity | census | converted | reconciliation |
|---|---|---|---|
| models | 50 | 50 | exact |
| source draws | 333 (all_draws) | 345 device draws | mod-effect all_draws are *replaced* by fix+mod splits under Merc2's rule: +12 net |
| triangles | 34015 (indices/3) | **44,082** strip windows, of which 2 degenerate → 44,080 real | sum of `num_triangles` over all_draws = 44,082 = strip-window count over the chosen draws; the field is authoritative, the census figure is arithmetic on the raw array |
| indices out | 102047 (source array) | 132,246 | = 44,082 × 3 (expanded lists) |
| vertices | 50,764 (group array) | 50,752 emitted | 5,902 group verts are not referenced by any chosen draw: 5,890 of them are the mod-effect verts, emitted instead as their mod-array copies; the remaining **12 are referenced by nothing in the FR3 at all** (extractor orphans, also unreferenced by all_draws) |
| weight sums | — | 50,752 checked, **max error 0.0000**, 0 bad | the 3 stored weights sum to exactly 1.0 — no hidden 4th influence |
| per-draw strip check | — | 24 draws (in assistant/explorer/farmer/sage) where expansion ≠ the draw's `num_triangles` field | all are split fix/mod draws: the extractor leaves the *unsplit* draw's count in the field; the index data itself partitions cleanly (totals above), so the field — not the data — is wrong there |

Other layer facts the converter reports: 7 eye draws (all bind their
`tree_tex_id` normally in Build 9), 0 draws with a negative tex_id,
24 effects carry envmap (base draws only in Build 9 — the envmap
pass is a named fidelity cut, as is blerc: faces stay neutral).

Bundle: 2,912,293 bytes for the whole layer. Sage-lod0 alone:
75-slot palette, 4,156 verts, 5,163 tris, 32 draws, influence
histogram 61% / 37% / 2% for 1 / 2 / 3 matrices.

## Build & run

```sh
JAK=~/workspace/research_notes/jak-deep/downloads/jak-project
BL=~/workspace/research_notes/jak-deep/round2/work/build-fast
g++ -std=c++20 -O2 -I$JAK -I$JAK/third-party/fmt/include \
  fr3_to_j3dm.cpp -o fr3_to_j3dm -L$BL/common -lcommon -Wl,-rpath,$BL/common
./fr3_to_j3dm ../../phase0/extracted/village1.fr3 village1-merc.j3dm
python3 validate_j3dm.py village1-merc.j3dm 667
```
