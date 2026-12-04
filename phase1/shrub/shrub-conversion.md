# Shrub conversion — village1 (Sandover) → J3DL v3 full-scene bundle

Dec 3, 2026. Lane B follow-on to Build 5: the SHRUB layer (bushes /
grass / vegetation cards) is now converted and appended to the
tfrag+tie bundle, in the exact Build 5 bundle format. **Workspace
only — the bundle is ISO-derived and must never go to GitHub or any
repo** (same rule as every other bundle).

## Deliverables (this directory)

- `village1-full-shrub-geo0.bin` — combined tfrag geo0 + tie geo0 +
  shrub bundle, J3DL v3, geometry-only (`num_textures=0`, textures
  come from the sibling `village1.j3dt` at runtime, as Build 5).
  23,863,482 B.
- `fr3_to_j3d_v4.cpp` (+ built binary `fr3_to_j3d_v4`) — v3 copied
  verbatim plus one new stage, `emit_shrub_tree()`. v3 in
  `phase0/tools/` is untouched. One incidental v4 change: with
  `--no-textures` the (discarded) texture encode is skipped — a pure
  speed fix; geometry output is unaffected (see Validation).
- `validate_bundle.py` — independent host parser used for validation
  (loader-logic parse + FR3 cross-checks; see below).

Build & run (same line as the texture lane's worklog, libcommon from
the OpenGOAL build tree):

```sh
JAK=~/workspace/research_notes/jak-deep/downloads/jak-project
BL=~/workspace/research_notes/jak-deep/round2/work/build-fast
g++ -std=c++20 -O2 -I$JAK -I$JAK/third-party/fmt/include \
  fr3_to_j3d_v4.cpp -o fr3_to_j3d_v4 -L$BL/common -lcommon -Wl,-rpath,$BL/common
./fr3_to_j3d_v4 ../../phase0/extracted/village1.fr3 0 0 \
  village1-full-shrub-geo0.bin --no-textures
```

## Counts (all host-verified)

| | draws | tris | verts | chunks |
|---|---|---|---|---|
| Build 5 bundle (tfrag+tie) | 243 | 407,276 | 504,276 | 13 |
| **shrub (added)** | **21** | **101,419** | **145,939** | **+3** |
| **combined bundle** | **264** | **508,695** | **650,215** | **16** |

No delta to explain away: chunking did **not** split or drop a single
shrub draw (21 in → 21 out), so combined = Build 5 + census shrub
exactly. Shrub chunks: 57,556 v / 6 draws / 40,116 tris; 51,127 v /
6 draws / 38,055 tris; 37,256 v / 9 draws / 23,248 tris — all under
the 60k-vert chunk cap, draws never span chunks (the existing rule).
Shrub added exactly 145,939 verts with zero chunk-boundary
duplication: shrub draws partition the unpacked vertices (each
deinstanced vertex belongs to exactly one draw).

## Why shrub is NOT the tfrag path (the visgroups=0 question)

The census line (`draws=21, visgroups=0, runs=0`) is literal:
`tfrag3::ShrubDraw` is a different struct from `StripDraw`. It has
**no vis_groups and no runs** — instead each draw is an explicit
range `[first_index_index, +num_indices)` into one tree-wide strip
index buffer (`ShrubTree::indices`, 168,178 entries for village1),
with `UINT32_MAX` primitive restarts inside the range (22,239 of
them). There is no BVH/visibility structure for shrub at all
("todo some visibility structure" in upstream), which is harmless
here: the Build 4/5 loader does no culling either — it draws
everything — so the whole range is expanded, exactly as upstream's
own all-visible path does. Expansion uses the same strip rule as
`emit_tree` (segments split on restart, odd triangles swap the first
two indices); upstream's glTF exporter unstrips shrub with a
different per-triangle order, but the triangle *set and count* are
identical, and the strip rule keeps winding consistent with the
tfrag/tie draws already in the bundle (the renderer does no backface
culling, so this is a consistency choice, not a correctness gate).

Deinstancing is upstream `ShrubTree::unpack()` — the same
convert-time bake as tie (rule B2). The census's `verts=1057` is
only the packed prototype count: 3,489 instance matrices / 5,064
instance groups bake out to **145,939 world vertices**. 19 named
prototypes (riceplant, grass, bamboo, cattail, leafy-plant,
bushpalm, palmplant-top, …).

## Per-draw state, textures, colour

- **DrawMode → flags:** identical decode to tfrag/tie (bit0 blend
  on, bit1 depth-write off, bit2 alpha-test GEQUAL, bits 8–15 aref).
  All 21 shrub draws decode the same: blend = `SRC_DST_SRC_DST`
  (≠ DISABLED → bit0 set), depth-write = on (bit1 clear), alpha
  test = GEQUAL, **aref = 38** → every shrub draw carries
  `flags = 0x2605`. This is the cutout-vegetation state the brief
  predicted: alpha-tested foliage with blending on. The raw modes
  differ in bits the bundle format doesn't carry (decal/fog/etc.,
  `0xf98e…` vs `0xf90e…`) — same lossy-by-design mapping tie already
  shipped with, not a new one.
- **Texture ids:** `ShrubDraw::tree_tex_id` is the same FR3 texture
  index space as `StripDraw::tree_tex_id` — record index into
  `village1.j3dt` (667 textures), no remapping. Shrub references ids
  106–129 (21 draws, all in range; per-draw list verified against
  the FR3 in order: 106, 110, 111, 129, 112, 113, 114, 107, 108,
  109, 118, 120, 121, 122, 123, 124, 125, 126, 127, 128, 116).
- **UVs are PS2 fixed point for shrub** — the one real trap.
  `ShrubGpuVertex::s/t` are scaled so 4096 = 1.0 (upstream
  `shrub.vert` divides tex_coord by 4096; FR3 range here is
  s ∈ [−8192, 24576], t ∈ [−12288, 4096]). The converter emits
  `s/4096, t/4096` → u ∈ [−2, 6], v ∈ [−3, 1], relying on the
  loader's `GPU_REPEAT` wrap, same as out-of-range tfrag UVs.
  (tfrag/tie `PreloadedVertex` UVs are already 0..1-ish and are NOT
  rescaled — copying that path blindly would have broken shrub.)
- **Colour bake:** shrub's shader computes
  `fragment = rgba_base × time-of-day` — shrub vertices carry a
  per-vertex base colour (`rgba_base`, village1 range 7..128) that
  tfrag/tie vertices don't have. Bake =
  `(rgba_base/255) × (tod palette-4 read /255)`, using the shrub
  tree's own `time_of_day_colors` table (1,024 colours) and the
  same midday palette-4 convention as the rest of the bundle.
  Known presentation delta, stated plainly: upstream's shader also
  applies a ×4 tod gain that the shipped tfrag/tie bake likewise
  does not reproduce; shrub follows the bundle's existing
  convention so all three layers grade the same way on hardware.

## Validation (byte-exact standard, same as Build 4)

1. **v3 reproduction:** the pre-existing `fr3_to_j3d_v3` binary,
   re-run on village1, reproduces the Build 5 bundle **byte-exact**
   (md5 `1408dda6bde70617a1e352bc8a5d8e83`, 18,584,548 B) — so the
   v4 baseline is the shipped data, not a recollection of it.
2. **Prefix check:** in the new bundle, every byte of the tfrag+tie
   data (all 13 chunks) is byte-identical to the Build 5 bundle;
   only the header's `num_chunks` word changed (13 → 16) and the 3
   shrub chunks are appended. Shrub cannot have perturbed the
   hardware-proven layers.
3. **Loader-logic parse** (`validate_bundle.py`, mirrors
   `loadRealData()` in spike2-b5 `main.c`): header/version OK,
   texture section skipped as the loader skips it, all 16 chunks
   parse, **consumed bytes == file size exactly**; every draw's
   `index_count % 3 == 0`, ranges in-bounds, all indices < chunk
   vcount, all tex_ids in [0, 667).
4. **Census reconciliation:** shrub draws 21 = census 21; shrub
   tris 101,419 = census 101,419; per-draw expanded tris match each
   `ShrubDraw::num_triangles` 21/21 (also asserted inside the
   converter at convert time — no mismatch lines); 0 degenerate
   triangles skipped during expansion.
5. **Vertex sanity:** all shrub positions finite; UVs inside the
   FR3-derived range above; baked rgb within [0, 1].

## Loader change needed for a future build: NONE (code)

`phase1/spike2-b5/source/main.c` loads the combined bundle as-is:

- format is unchanged J3DL v3 (magic/version/texture-section skip
  all as Build 5); `MAX_CHUNKS` is 40 ≥ 16; draw/state/texture
  handling is fully generic over chunks and draws.
- The only step is data plumbing: copy
  `village1-full-shrub-geo0.bin` into the SD package's `jakp0/`
  folder and set `data=village1-full-shrub-geo0.bin` in
  `config.txt` (the loader's existing config key). `BUILD_NUM`
  bump + test card are the future build's own business, as usual.
- Cost to note for that build: +145,939 verts ≈ +4.67 MB vertex +
  ≈ +0.61 MB index linear memory, +101,419 tris/frame unculled,
  +21 draws/frame. RAM headroom was already flagged in Build 4's
  worklog; the loader's fallback (synthetic ribbons + bottom-screen
  notice) covers a failed load exactly as before.

## Walls hit

None in the conversion itself. The two near-misses worth recording:
the UV scale (above — would have silently smeared every bush if the
tfrag path had been copied blindly) and the census's `verts=1057`
(packed prototypes, not the 145,939 deinstanced verts the bundle
actually carries — anyone budgeting RAM from the census line alone
would be ~4.7 MB short). Merc/characters remain parked for the
animation lane, untouched by this work.
