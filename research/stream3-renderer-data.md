# Stream 3 — Renderer & Data: FR3, the render buckets, and village1 (Sandover Village)

Deep-research dossier, stream 3 of 6. Target: PICA200 @ 268 MHz (programmable
vertex only, fixed-function fragment / ≤6 TEV stages, 3 usable texture units,
max texture 1024×1024, 6 MB VRAM, ~6.4 GB/s shared FCRAM bandwidth, citro3d),
400×240 mono. Inputs read first: `~/workspace/jak-phase0-scope.md` §0.3 + §2 and
`~/workspace/research_notes/jak1-new3ds-fit-deep-dive-20261203-0505/report.md` §3.

**Method / provenance note.** The local clone at
`~/workspace/research_notes/jak-deep/downloads/jak-project` is an *empty,
incomplete* download (no commits checked out) and could not be used as a source
tree in this run. All code-level claims below were instead read as plain text
from the same upstream files via the public GitHub web view / DeepWiki /
opengoal.dev porting docs, and are cited by repo path + URL so they can be
re-checked against a real checkout. No ISO was available, none was downloaded,
and no extractor was run — see "What I could not verify" for exactly which
numbers that gap blocks.

Labels: **[VERIFIED]** = read in a cited source this run. **[ESTIMATE]** =
my calculation/bound from verified inputs; the inputs and arithmetic are shown.
**[UNVERIFIED]** = plausible, commonly repeated, but not confirmed in a source
read this run.

---

## 1. FR3 format in depth

### 1.1 What FR3 is, and the pipeline that produces it

- **[VERIFIED]** FR3 is the baked, PC-consumable level format produced offline
  by the decompiler's level extractor from the ISO's DGO/CGO files. The PC
  runtime loads `.fr3` files; renderers never touch raw PS2 DMA data at
  runtime. Extractors (repo paths): `decompiler/level_extractor/extract_tfrag.cpp`
  (`extract_tfrag()`), `extract_tie.cpp` (`extract_tie()`), `extract_merc.cpp`
  (`extract_merc()`), and in `extract_level.cpp`: `extract_shrub()`,
  `extract_hfrag()`, `extract_collide_frags()`,
  `add_all_textures_from_level()`, `extract_actors_to_json()`.
  (DeepWiki, Asset Processing Tools:
  https://deepwiki.com/open-goal/jak-project/5.3-asset-processing-tools)
- **[VERIFIED]** A decompiler/extractor change is inert until extraction is
  re-run — the game loads baked `.fr3` + `.go` files
  (modding KB, https://github.com/whozghiar/opengoal-modding-kb/blob/HEAD/engine-internals/SKILL.md).
  This is the precedent the Phase-0 scope already relies on: a "FR3-derived
  3DS bake" is the same move, one step further.
- **[VERIFIED]** FR3 files are ZSTD-compressed on disk (DeepWiki, same page,
  "Performance Considerations"). **[ESTIMATE]** So on-disk `.fr3` size
  understates resident size; the 3DS converter should budget the
  *uncompressed* `tfrag3::Level` (below), not the `.fr3` file size.

### 1.2 The actual FR3 in-memory/on-disk structure — `tfrag3::Level`

Read directly from `common/custom_data/Tfrag3Data.h` (commit `c61a69d7`,
`TFRAG3_VERSION = 43`):
https://github.com/open-goal/jak-project/blob/c61a69d7/common/custom_data/Tfrag3Data.h

**[VERIFIED]** Top level:

```cpp
struct tfrag3::Level {
  u16 version = TFRAG3_VERSION;
  std::string level_name;
  std::vector<Texture> textures;              // RGBA8888, see §4
  std::vector<IndexTexture> index_textures;   // indexed + 256-entry colour table
  std::array<std::vector<TfragTree>, 3> tfrag_trees;   // TFRAG_GEOS = 3
  std::array<std::vector<TieTree>,   4> tie_trees;     // TIE_GEOS = 4
  std::vector<ShrubTree> shrub_trees;
  Hfragment hfrag;
  CollisionMesh collision;
  MercModelGroup merc_data;
  u16 version2 = TFRAG3_VERSION;
};
```

**[VERIFIED]** Per-category memory accounting exists in the format itself:
`MemoryUsageCategory` enumerates TEXTURE, SPECIAL_TEXTURE, TIE_DEINST_VIS /
INDEX / VERTS / TIME_OF_DAY / WIND_INSTANCE_INFO / MATRICES / GRPS,
TFRAG_VIS / INDEX / VERTS / CLUSTER / TIME_OF_DAY / BVH, SHRUB_*,
MERC_VERT / INDEX / DRAW / MOD_*, BLERC, HFRAG_VERTS / INDEX / TIME_OF_DAY /
CORNERS, COLLISION — and `extract_level` prints it per level. **This is the
single most useful fact for Spike 2 work item 2.1.1: one extractor run on
Nate's ISO prints an exact per-category byte breakdown for village1. No
public source publishes that printout for village1 (see §6).**

**[VERIFIED]** Key sub-structures (sizes are `static_assert`-checked in source):

| Structure | Layout (verified) | Bytes/vertex |
|---|---|---|
| `PreloadedVertex` (unpacked tfrag/tie/shrub GPU vertex) | f32 x,y,z; u8 r,g,b,a (envmap tint); f32 s,t; u32 packed normal (10-bit ×3); u16 colour-index | **32 B** (asserted) |
| `PackedTfragVertices::Vertex` (as stored in FR3) | u16 xoff,yoff,zoff (cluster-relative); u16 cluster_idx; s16 s,t; u16 colour_index; plus per-cluster f32×3 origins | **14 B** |
| `PackedTieVertices::Vertex` | f32 x,y,z; f32 s,t; s8 nx,ny,nz; u8 r,g,b,a; plus separate `color_indices[]`, `matrices[]` (4×Vector4f per instance), `matrix_groups[]` | ~27 B + indices |
| `ShrubGpuVertex` | f32 x,y,z; f32 s,t; pad; u16 colour_index; u8 rgba_base[3] | **32 B** (asserted) |
| `HfragmentVertex` | f32 height; u32 vi; u16 colour_index; u8 u,v; pad — i.e. heightfield vertices store *only a height*, XZ is implicit in the grid | 16 B |
| `MercVertex` | pos[3]+pad, normal[3]+pad, weights[3]+pad, st[2], u8 rgba[4], u8 mats[3] (≤3 bone matrices/vertex) | **64 B** (asserted, alignas 32) |
| `CollisionMesh::Vertex` | f32 x,y,z; flags; s16 nx,ny,nz; pat | **32 B** (asserted) |

**[VERIFIED]** Draw organisation inside FR3 — this is what determines draw
calls (§3):

- `StripDraw` (tfrag + static tie): a `DrawMode` (GL blend/test/texture
  settings), one `tree_tex_id`, a list of `VertexRun`s / plain indices into a
  shared preloaded vertex buffer, and `VisGroup`s (each: num_inds, num_tris,
  `vis_idx_in_pc_bvh`, tie proto idx). Comment in source: *"You can just
  memcpy the entire list to draw everything, or iterate through visgroups and
  check visibility."* I.e. **geometry is pre-grouped by (texture, mode), and
  visibility is a filter over index ranges within a draw — not a per-fragment
  draw list.**
- `InstancedStripDraw` (tie wind draws, and tie instancing generally):
  one index stream with `UINT32_MAX` strip-restart codes, segmented by
  `InstanceGroup {num, instance_idx, vis_idx}` — i.e. the PC renderer uses
  **GL instanced rendering + primitive restart** for tie.
- `BVH`: `VisNode { Vector4f bsphere (units: 4096 = 1 m), u16 child_id,
  u16 my_id, u8 num_kids, u8 flags }`, children consecutive; roots/leaves
  indexed by ID ranges. This is a *frustum-culling* BVH rebuilt by the
  extractor — it is **not** the PS2 VIS occlusion data (see §2.3).
- `PackedTimeOfDay`: per-vertex lighting is *not* stored per vertex. Vertices
  store a u16 `color_index`; the tree stores a colour table laid out as
  `[colour-quad][palette][colour-in-quad][channel]`, 8 palettes × 4 channels,
  i.e. **32 bytes per colour entry** (index arithmetic in source:
  `color_quad*128 + palette*16 + in_quad*4 + channel`). Interpolation across
  the 8 palettes happens at render time (§4.3).
- Tie is split into **9 draw categories** (`TieCategory`, `kNumTieCategories=9`):
  NORMAL, TRANS, WATER, and envmap first/second draws for each
  (NORMAL/TRANS/WATER_ENVMAP + *_SECOND_DRAW). Envmap tie therefore costs
  **two draws per envmapped group** on PC.
- Tfrag tree kinds (`TFragmentTreeKind`): NORMAL, TRANS, DIRT, ICE, LOWRES,
  LOWRES_TRANS, WATER — 7 kinds, matching the PS2 drawable trees.

### 1.3 How the PC renderer consumes FR3

- **[VERIFIED]** At level load, vertices are unpacked
  (`TfragTree::unpack()`, `TieTree::unpack()`) into `PreloadedVertex` arrays
  and uploaded to GPU buffers once ("These vertices should be uploaded to the
  GPU at load time and don't change" — source comment). Per frame the
  renderer walks the BVH, builds a filtered index buffer from the visible
  VisGroups of each StripDraw, re-interpolates time-of-day colours (§4.3),
  and issues one indexed GL draw per (StripDraw × texture/mode state).
- **[VERIFIED]** Two different consumption paths coexist in the runtime:
  (a) the *bucket/DMA path* — GOAL code builds a DMA chain in **69 buckets**
  (Jak 1), `OpenGLRenderer::init_bucket_renderers()` assigns a BucketRenderer
  per bucket (https://opengoal.dev/docs/porting-info/graphics/); and
  (b) the *FR3 path* — tfrag3/tie3/shrub/merc2 renderers that bypass DMA
  emulation and draw the baked FR3 data directly. Only path (b) is relevant
  to a 3DS port; path (a) is what "DirectRenderer" (GIF-interpreting,
  debug/font/menu) still serves.
- **[VERIFIED]** Bucket categories in `game/graphics/opengl_renderer/buckets.h`
  / `OpenGLRenderer.cpp`: TFRAG, TIE, MERC, SPRITE, OCEAN, TEX (texture
  uploads), GENERIC, OTHER (sky, shadow) (DeepWiki Graphics Rendering System:
  https://deepwiki.com/open-goal/jak-project/4.2-graphics-rendering-system).

### 1.4 Per-bucket inventory — what a PICA re-implementation must do

Legend: S = static geometry, D = dynamic per frame. "PICA verdict" is my
engineering assessment **[ESTIMATE/judgement]**, grounded in the verified
feature lists.

| Bucket | What it draws | Geometry / texture format (verified basis) | S/D | PICA must reproduce | Can simplify / drop on 3DS |
|---|---|---|---|---|---|
| **tfrag** | Non-instanced background: floors, unique walls, cliffs — the bulk of a level | Packed cluster-relative u16 positions + s16 UV + colour-index (§1.2); strips; LOD near/far + lowres trees; per-fragment `adgif-shader` = one texture per shader, a tfragment may have several shaders | S geometry; D colour table interp | Texture×vertex-colour, fog, alpha/z-test modes per DrawMode; BVH/VIS culling; LOD group selection | Near/far VU subdivision & LOD-boundary vertex interpolation (the porting doc notes even the PC port skipped most of `tfrag-near`); per-vertex colour *indexing* (bake or palette-as-uniforms, §4.3) |
| **tie** | Instanced static environment: houses, trees, props — prototypes (≤43/tree, §2) instanced by 4×4 matrices | PackedTieVertices + per-prototype index streams; 9 categories incl. envmap 2nd draw; *wind* instances bend in vertex shader (`tie_wind.vert/frag`, `TieWindInstance {matrix, wind_idx, stiffness}`) | S; wind D in shader | Per-instance transform (bake at build time — Phase-0 scope §2.2 already decides this); envmap tint colour is in the vertex | True GL instancing (bake instead); wind vertex bending can become a small PICA vertex-shader sway or be dropped for most protos; envmap second draw → single TEV stage approximation or drop |
| **shrub** | Small instanced foliage/scenery (grass tufts, small rocks, plants) | ShrubGpuVertex 32 B, per-instance groups with matrices + colour index; billboarding in original | S | Texture×colour, alpha-test cutout look | Billboard math in vertex shader is cheap; density is the risk — LOD/distance cull shrubs first, they are the most droppable triangles in the scene |
| **merc** | Skinned foreground models: Jak, Daxter, NPCs, enemies, movables | MercVertex 64 B, ≤3 matrices/vertex, per-effect `MercDraw` list, envmap effects, **blerc** blend-shape (facial) data: vertex = base + Σ target·weight | D (skinning + blend shapes every frame) | Skinning — on PICA this must be CPU (ARM11) or a vertex-shader with matrices as uniforms (uniform count limits matrices/ draw to a handful); ≤3 weights/vertex helps | Blerc facial blend shapes (drop or CPU-update only Jak's face); envmap effects → TEV approximation; this bucket is *reserved-for*, not rendered, in Spike 2 |
| **sky** | Sky dome, sun/moon, clouds — drawn first, no depth | Small textured dome + mood/sky colour tables (`mood-sky-table`, `sky-color-day` interp in GOAL mood code) | S geometry; D colours | A textured dome/gradient that follows time-of-day colours | Almost everything: a single dome (or even a clear colour + sun sprite) at 400×240 reads fine; cloud layers droppable |
| **ocean** | Sea surface: near/mid/far passes (`OCEAN_NEAR`, `OCEAN_MID_AND_FAR` buckets) | Heightfield-style animated surface, envmap/sky reflection colour, time-of-day tint | D (wave animation per frame) | A large alpha/reflective plane at Sandover's shore — fill-rate is the cost, not vertices | Wave vertex animation → static plane + scrolling texture offset (TEV/UV anim); reflection → tint; far ocean = fog-coloured plane. Ocean is the worst overdraw risk in the village1 overlook (§2.4) |
| **hfrag** | Heightfield terrain (used heavily in some levels for large smooth ground) | HfragmentVertex stores *height only* (16 B), corners carry bsphere + vis_id + index ranges, 16-entry montage table for texture tiling, wang-tree texture ids | S; D colour interp | Grid expansion at build time (XZ implicit → must be materialised for PICA), texture montage tiling | Materialise once in the converter; per-corner VIS maps cleanly onto draw-range culling |
| **generic** | Fallback renderer for anything the specialised paths can't do: some merc (eyes, ripple, texscroll, blerc in Jak 1 per PR #2147), generic-tfrag, misc foreground | Interprets raw GIF/VU-style data streams (DirectRenderer-like) | D | Nothing as a *system* — each generic-drawn effect is a one-off | This is the bucket a 3DS port should **not** re-implement generically; enumerate the handful of village1-visible effects and hand-port or drop each (eyes → merc path, ripple/texscroll → drop/approximate) |
| **sprites / particles** | Billboarded particles, eco effects, HUD-ish 3D sprites (`SPRITE`, `PARTICLES` buckets) | CPU-built quad streams per frame on PS2/PC | D | Alpha-blended billboards, additive eco glow — TEV can do the blending; CPU quad generation is the cost | Cap particle counts; PICA has no geometry shader, billboarding is CPU or vertex-shader-with-corner-id |
| **shadow** | Blob/projected shadows for actors (`SHADOW`, `SHADOW2` buckets) | Projected geometry onto ground, dark alpha polygon | D | One dark translucent polygon per actor | Bake to a circular blob texture quad — at 400×240 indistinguishable; cheapest bucket to fake |

**[VERIFIED] cross-check:** Citadel (iOS/Metal) lists exactly the buckets it
had to port: "TFrag, TIE, Shrub, Merc, Generic, sprites, ocean, shadows, sky"
(https://github.com/soreySr/Citadel). Precursor (Android) ported only
tfrag/tie/shrub/merc/ocean to GLES 3.2 and is still alpha with shader bugs
(https://droidports.com/games/jak-and-daxter/) — i.e. even on phone hardware,
generic/sprites/shadow/sky were the long tail, not the core five.

---

## 2. village1 / Sandover Village specifics

### 2.1 Identity and neighbours **[VERIFIED]**

- Internal name `village1` = Sandover Village; checkpoints `village1-hut`,
  `village1-warp`, `village1-far`; neighbours `training` (Geyser Rock),
  `beach` (Sentinel Beach), `jungle`/`jungleb` (Forbidden Jungle) via tunnel.
  (Phase-0 scope §0.3; checkpoint-randomizer source; Discord RPC level table
  in jak-project PR #2714.)
- Jak 1 keeps exactly **2 levels resident** (`LEVEL_COUNT 2`,
  `goal_src/jak1/engine/level/level-h.gc`), one common heap + two level heaps,
  bump-allocated and discarded wholesale (deep-dive report §2).

### 2.2 Hard numbers from the retail disc file listing **[VERIFIED]**

From the published file listing of the NTSC-U disc image (Internet Archive
item listing, crawled 2026-01-16; **listing only — no disc content was
downloaded or used in this run**):
https://ia801909.us.archive.org/view_archive.php?archive=/15/items/jak-and-daxter-the-precursor-legacy-usa-en-fr-de-es-it/Jak%20and%20Daxter%20-%20The%20Precursor%20Legacy%20%28USA%29%20%28En%2CFr%2CDe%2CEs%2CIt%29.iso

| File | Bytes | Note |
|---|---|---|
| `DGO/VI1.DGO` | **11,330,928** (10.81 MiB) | village1 level DGO — the extractor's input for everything in §1 |
| `VIS/VI1.VIS` | **617,696** (0.59 MiB) | village1's large VIS file (see §2.3) |
| `CGO/VILLAGEP.CGO` | 34,144 | village "player"/common object file |
| `MUS/VILLAGE1.MUS` | 563,344 | (audio stream's territory; listed for completeness) |
| `SBK/VILLAGE1.SBK` | 294,336 | sound bank |

Context anchors from the same listing **[VERIFIED]**: VI1.DGO is one of the
*largest* DGOs on the disc — cf. BEA.DGO 10,502,288; JUN.DGO 10,314,784;
TRA.DGO (Geyser Rock) 6,771,264; MIS.DGO 11,312,432; ROL.DGO 11,313,104.
**[ESTIMATE]** Sandover is a hub, not a small level: anyone budgeting
"village1 is tiny" from its gameplay footprint is wrong by the only hard
number available — its DGO is ~68% larger than the tutorial level's and in
the top tier by size. (DGO size includes GOAL code, entities, textures and
geometry, so it is an upper bound on, not a measure of, render data.)

### 2.3 VIS data — size and structure

- **[VERIFIED]** `VI1.VIS` = 617,696 B on disc (above). In-engine: each BSP
  leaf has a visibility bit-string of **up to 16,384 bits (2 KiB)**
  (`level-h.gc` header comment); strings are stored compressed in the .VIS
  file, the large .VIS lives on the IOP on PS2 and is fetched with a delay,
  and only **one level's .VIS is resident at a time** — border visibility for
  neighbours is duplicated into each file (village1↔beach visibility exists
  in both BEA.VIS and VI1.VIS) (`level-h.gc`, via
  https://github.com/open-goal/jak-project/blob/b130b2eac27966c43f6816ee604a3a93a67e82fa/goal_src/jak1/engine/level/level-h.gc).
- **[VERIFIED]** Draw-node/tfragments share the VIS numbering: IDs are handed
  out consecutively from the roots, aligned to 32 between depths, and the ID
  *is* the bit index in the visibility string (porting_tfrag doc,
  https://www.opengoal.dev/docs/porting-info/drawable_and_tfrag/porting_tfrag/).
- **[ESTIMATE — bound]** If village1 has *D* drawable IDs, one uncompressed
  vis string is *D*/8 bytes. For *D* in the plausible 2,000–8,000 range
  (thousands of tfragments per level is verified generically, §2.4), a string
  is 250–1,000 B; 617,696 B of compressed strings then implies on the order
  of **10³ BSP leaves** (hundreds to a few thousand). This is a bound from
  two verified numbers, not a measured leaf count.
- **[VERIFIED, design-relevant]** The PC FR3 path does **not** use the PS2
  VIS strings for tfrag3: the extractor builds its own frustum-culling BVH
  (§1.2). A 3DS port has the same choice, and Phase-0's knob 1 (traversal
  depth) is effectively "how much of the BVH do we walk". The PS2 VIS data's
  value on 3DS would be *occlusion* culling (frustum BVH cannot cull a
  house behind a cliff inside the frustum) — at 618 KB for village1 it is
  cheap to keep on SD and worth one experiment, but it is not in FR3 and
  would have to be carried through the converter separately.

### 2.4 Drawable tree / tfragment / tie counts for village1

What is verified generically (applies to every level incl. village1):

- **[VERIFIED]** `bsp-header` → `drawable-tree-array` of typically **5–10
  trees** (porting doc) / "1 to 15?" (drawable page); tfrag trees come in up
  to 7 kinds (§1.2); each tfrag tree is stored as **1–6
  `drawable-inline-array`s** = the same tfragment set re-indexed at each
  depth; `draw-node`s have **≤8 children**, max depth seen **~6**; leaf
  draw-nodes parent 1–8 tfragments.
  (https://www.opengoal.dev/docs/porting-info/drawable_and_tfrag/ and
  .../porting_tfrag/)
- **[VERIFIED]** "There are **thousands** of these fragments. They tend to be
  **~a few kB** each" (tfragments, per level; porting_tfrag doc).
- **[VERIFIED]** A `drawable-tree-instance-tie` holds **at most 43
  prototypes**, so levels commonly have several tie trees (drawable page).
  village1's built environment (mayor's/sculptor's/farmer's/fisherman's/
  birdwatcher's houses, Samos's hut, windmill, bridges, Oracle statues) is
  exactly the tie-heavy content this cap multiplies.
- **[ESTIMATE — village1 tfragment bound]** Combining "thousands, a few kB
  each" with the DGO ceiling: if tfrag DMA data were *all* of VI1.DGO it
  would cap at ~11 MB / ~3 kB ≈ 3,700 fragments; tfrag is only one of
  several DGO consumers (tie, textures, code, entities, collision), so a
  defensible planning band is **~1,000–3,500 tfragments total across all
  village1 tfrag trees** (normal + trans + lowres + …), with the *normal*
  tree the large majority. Treat the top of the band as a hard-ish bound
  and the bottom as soft. **The exact count is one extractor run away
  (§6) and no public source states it.**
- **[ESTIMATE — triangles]** Contemporary claim for the whole game:
  ~10M polys/s at 60 fps ≈ 167k tris/frame *drawn* (deep-dive §3, labelled
  marketing-era). For village1's worst viewpoint (hut overlook → village
  centre → ocean/beach), planning should assume the drawn-triangle count is
  in the **tens of thousands per frame after VIS/frustum culling**, with
  total resident level triangles several× that. No village1-specific
  triangle count is published.

### 2.5 What village1 contains, renderer-wise (qualitative, **[VERIFIED]** by level content)

Sandover is a worst-case *mix* in miniature: tfrag cliffs/beach/paths, dense
tie housing, shrub foliage, a large ocean view (ocean bucket + overdraw),
sky, several merc NPCs (mayor, farmer, fisherman, sculptor, birdwatcher,
Samos, Keira) plus Jak/Daxter, sprites (eco, chimney smoke, seagulls are
actor/merc). That is why the Phase-0 scope chose it: every bucket except
hfrag-heavy terrain appears, but Spike 2 scopes only tfrag+tie.

---

## 3. Draw-call structure and citro3d submission cost

### 3.1 PS2 original

- **[VERIFIED]** Per frame, GOAL code traverses trees, uploads VIS bits,
  interpolates time-of-day colours, and `draw-inline-array-tfrag` (hand asm)
  builds DMA lists choosing LOD per fragment; VU1 then draws. Tfragments are
  *not* individually `draw`-called — they are DMA data references batched
  into the chain (porting basics doc,
  https://opengoal.dev/docs/porting-info/drawable_and_tfrag/basics/).
  Near and far tfrag are separate VU1 programmes; a tfragment's data has up
  to 4 DMA sub-chains (base, common, level0, level1).

### 3.2 PC FR3 renderer

- **[VERIFIED, from §1.2 structures]** Draw calls are per **StripDraw**, not
  per tfragment and not per draw-node: one StripDraw = one texture + one
  DrawMode + a visibility-filtered index range set. Tie adds per-category
  StripDraws (×9 categories, envmap groups ×2 draws) plus instanced draws.
  Per frame the CPU work is: BVH walk → for each draw, append visible
  VisGroups' indices to a dynamic index buffer → one `glDrawElements`-class
  call per draw (plus texture/state binds).
- **[ESTIMATE — village1-class draw count]** StripDraw count scales with
  (distinct textures × modes) per tree, not with fragment count. With a
  per-level texture inventory in the low hundreds (§4.2) split across
  tfrag-normal/trans/lowres + tie categories, a village1 frame plausibly
  issues **~100–400 GL draws for tfrag+tie+shrub** before merc/sky/ocean/
  sprites, and **~200–600 total**. The hard floor is set by texture count
  (can't batch across textures without atlasing); the hard ceiling, if a
  naive porter drew per-visible-tfragment instead, would be
  **~500–2,000+** (visible subset of §2.4's band) — that naive design is
  the failure mode to avoid, and it is *not* what FR3 forces: FR3's
  StripDraw/VisGroup split exists precisely to pre-batch.

### 3.3 What that implies for citro3d / ARM11 **[ESTIMATE, with verified anchors]**

- **[VERIFIED]** citro3d submission is command-buffer based:
  `C3D_DrawElements` / `C3D_DrawArrays` append to a command buffer whose
  default size is `C3D_DEFAULT_CMDBUF_SIZE = 0x40000` (256 KiB)
  (citro3d `c3d/base.h` docs, https://oreo639.github.io/citro3d/base_8h.html).
  Every texture bind (`C3D_BindTex` equivalent state), TEV setup change and
  uniform upload also consumes command-buffer space and CPU time — on PICA,
  a "draw call" is really a *state-change + draw* pair, and TEV reprogramming
  is the expensive part.
- **[ESTIMATE]** At 804 MHz, budget ~1–3 µs of ARM11 time per well-batched
  citro3d draw (state cached, only index range + a bind changes) and
  several× that when TEV/texture state changes. Then:
  - 200 draws ≈ 0.2–0.6 ms CPU — negligible. **The FR3-batched design fits.**
  - 600 draws ≈ 0.6–1.8 ms — acceptable, visible in the budget.
  - 2,000 per-fragment draws ≈ 2–6+ ms plus command-buffer pressure —
    **this alone could eat Spike 2's entire actor/logic reserve.** This
    quantifies Phase-0 unknown R6: the answer is "submission is fine *iff*
    the converter preserves StripDraw-level batching (tfrag) and
    per-prototype merged buffers (tie, per scope §2.2); it is fatal if
    anyone re-splits by tfragment/draw-node."
- **[ESTIMATE]** Sorting matters more on PICA than on GL: FR3 draws are
  already grouped by texture within a tree; the converter should emit one
  combined vertex buffer per level and sort draws by (texture, TEV mode) so
  consecutive draws share state. Transparent draws (trans tfrag/tie,
  ocean, sprites) still need back-to-front order — keep the bucket order
  for those only.

---

## 4. Textures and time-of-day

### 4.1 The PS2 texture system

- **[VERIFIED]** Textures live in **texture pages (tpages)**, organised per
  level per *category*. (Jak 2 doc, same system family: categories tfrag,
  pris, shrub, alpha, water, warp, pris2, sprite, map, sky — one tpage per
  category per level; https://opengoal.dev/docs/source-docs/jak2/packages/engine/gfx/texture/.)
  Tpages are divided into **3 segments** by mip level: low segments hold the
  high-res mips, high segments the low-res mips, so the engine can skip
  uploading near segments for distant content; some pages have a chunk
  system for finer control (same doc).
- **[VERIFIED]** Source texels are paletted: GS formats PSMT4 (4-bit, 16-colour
  CLUT) and PSMT8 (8-bit, 256-colour CLUT) dominate level art, with direct
  formats for special textures. The PC `TexturePool` converts through the
  CLUT to **RGBA8888** keyed by TBP (texture base pointer)
  (https://opengoal.dev/docs/porting-info/graphics/).
- **[VERIFIED]** FR3 stores the result of that conversion, not the PS2 form:
  `tfrag3::Texture { u16 w, h; std::vector<u32> data; }` — *"A single
  texture. Stored as RGBA8888"* — plus `IndexTexture` (u8 indices +
  256-entry RGBA colour table) for textures kept indexed. **FR3 has
  therefore already paid the CLUT expansion: 4-bit source → 32-bit stored =
  8× texel bytes; 8-bit source → 4×.** Any size quoted from FR3 is a PC
  size, not a 3DS budget number.

### 4.2 Per-level texture volume — bounds

Exact village1 texture count/size is **not published** (§6). Bounds:

- **[ESTIMATE — per-texture]** Jak 1 level textures are PS2-era: mostly
  64×64–256×256, tpage-organised. RGBA8888 in FR3: 256×256 = 256 KiB,
  128×128 = 64 KiB, 64×64 = 16 KiB per texture (no mips stored as separate
  FR3 textures; mip behaviour is a renderer/texture-pool concern).
- **[ESTIMATE — per-level total]** If village1's inventory is in the
  plausible band of ~100–300 textures averaging ~128×128 RGBA, FR3 texture
  payload ≈ **6–20 MB** — consistent with, and bounded above by, the
  11.33 MB DGO (which also contains everything else, so the true figure
  must sit well under the top of that band once geometry/code/texture
  shares are split; treat **~3–10 MB RGBA** as the planning band).
  Cross-check via VRAM-era logic: the PS2 streamed tpages through 4 MB of
  GS memory, so the *resident-at-once* set was ≤ ~2–3 MB of paletted data;
  the full per-level set is larger than the resident set but of that order
  when paletted (≈1–4 MB at 4/8 bpp).
- **[VERIFIED constraint]** PICA: no CLUT hardware, max 1024×1024, PoT,
  8×8-tiled layout, ETC1 (4 bpp) / ETC1A4 (8 bpp) available (Phase-0 scope
  §0.4). Conversion is therefore mandatory and build-time, exactly as
  scope §2.3 plans.

### 4.3 Conversion cost to PICA formats **[ESTIMATE, arithmetic shown]**

Per texel, bytes (base level; add ×1.33 for a full mip chain):

| Source | FR3 RGBA8888 | ETC1 (opaque) | ETC1A4 (alpha) | RGB565 |
|---|---|---|---|---|
| PSMT4 (0.5 B/texel) | 4 B (8× source) | 0.5 B (**= source**) | 1 B | 2 B |
| PSMT8 (1 B/texel) | 4 B (4× source) | 0.5 B (½ source) | 1 B (= source) | 2 B |

- For the §4.2 planning band (~3–10 MB RGBA ≈ 0.75–2.5 Mtexel): ETC1 with
  mips ≈ **0.5–1.7 MB for the whole village1 texture set** — comfortably
  inside 6 MB VRAM alongside two 400×240 frame/depth buffers
  (~0.19 MB colour + ~0.19 MB depth at 16-bit, **[ESTIMATE]**), and small
  enough to be *fully resident*, eliminating per-frame texture uploads
  entirely (the scope §2.5 harness treats any steady-state upload as an
  automatic finding — this says zero is achievable for village1).
- Conversion *compute* cost is PC-side and one-time per texture (CLUT
  expand → ETC1 encode is the slow step, ~ms per texture with a quality
  encoder; ~100–300 textures = seconds-to-a-minute in the patch-builder
  flow). On-device cost is zero if the converter also does the Morton
  tiling (scope §2.3 already requires this).
- ETC1 failure mode to flag (scope unknown R3): Jak's saturated gradients
  and smooth sky/water-adjacent textures are exactly ETC1's weak case
  (block-boundary banding in smooth ramps). The converter's error-metric
  escape hatch to RGB565 costs 4× ETC1's bytes *for those textures only*;
  even if 20% of texels needed RGB565, the set stays ≲2.5 MB **[ESTIMATE]**.

### 4.4 Time-of-day lighting — mechanism and per-frame cost

- **[VERIFIED]** Mechanism (porting_tfrag doc + basics doc): each tfrag/tie/
  shrub tree has a time-of-day palette. Per frame (per tree, skipped if the
  palette pointer is unchanged), `time-of-day-interp-colors-scratch`
  computes, for each colour group, **Σ over 8 precomputed lighting maps of
  weightᵢ × colourᵢ**, with saturation; "there are usually **1024 or 2048
  groups**". The 8 weights are the w-components of the mood system's time
  vectors. Vertices/fragments index into the interpolated result by their
  colour index (base/level0/level1 colour counts per tfragment in the
  original; a single colour-index in FR3). Tie and shrub have their own
  `PackedTimeOfDay` tables in FR3 (§1.2); hfrag too.
- **[VERIFIED]** The PC tfrag3 renderer recomputes this interpolation **in
  C++ in the renderer** (not via the GOAL MIPS2C function) specifically
  because getting scratchpad data across was awkward — i.e. upstream itself
  treats per-frame CPU re-interpolation of a few thousand colours as cheap
  on a desktop CPU.
- **[ESTIMATE — dynamic cost on ARM11]** Per tree per frame: groups
  (1–2k) × 8 maps × 4 channels ≈ 32–64k multiply-adds + saturation ≈
  **<0.1 ms** at 804 MHz — trivial. **The interpolation is not the cost.
  The delivery is.** Three delivery designs, priced:
  1. **Baked single time slice** (Spike 2's choice, scope §2.4 knob 6):
     colours resolved into RGBA8 vertex colours at convert time. Per-frame
     cost **zero**; vertex size +4 B/vertex once. Loses the day cycle.
  2. **Dynamic, colours as a small lookup texture/buffer**: keep u16
     colour-index per vertex, re-upload only the interpolated table
     (1–2k colours × 4 B = **4–8 KB/frame/tree**) and resolve in the
     vertex stage. PICA problem: PICA vertex shaders have **no texture
     fetch** and no SSBO — the table would have to ride in uniforms
     (vertex-shader uniform space is ~96 vec4-class on PICA200
     **[UNVERIFIED exact count — check citro3d/picasso limits]**), enough
     for a *coarse* palette (≤ ~90 colours) but not 1–2k. **Not viable
     at full fidelity on PICA.**
  3. **Dynamic, rewrite vertex colours per frame**: CPU expands
     colour-index → RGBA for every resident vertex and re-uploads the
     colour stream. At **[ESTIMATE]** 100–300k resident background
     vertices × 4 B = 0.4–1.2 MB/frame = **24–72 MB/s at 60 fps** of pure
     colour traffic over the shared 6.4 GB/s bus, plus the CPU expansion
     pass (~0.3–1 ms). Not fatal alone, but it spends the scarcest
     resource (bandwidth) on the least visible feature.
  - **Recommended middle path [judgement]:** quantise time to N slices
    (e.g. 8–16 pre-baked colourings, cross-faded by TEV constant colour /
    two-slice vertex-colour blend is not available — so: pick nearest
    slice, step changes at slice boundaries, or fade via a fullscreen
    TEV/fog tint). Storage cost ×N on the colour stream only (vertices
    share positions/UVs; colours are 4 B of a ~28 B converted vertex, so
    ×8 slices ≈ +25–30% geometry bytes **[ESTIMATE]**), per-frame cost
    zero, visual stepping at 400×240 is minor. This converts a Phase-1
    "debt" (scope §2.4) into a storage line item.

---

## 5. Published profiling, and OpenGL 4.3 dependencies with no PICA equivalent

### 5.1 What profiling exists — and what doesn't

- **[VERIFIED]** The *original game* has an in-engine profiler: profile
  segments per renderer with EE/VU time and counts (fragments, VU calls),
  drawn as bars/tables; the PC port's sync overhead between `sync-path` and
  `syncv` is documented at **~1–2% of a frame**
  (https://opengoal.dev/docs/porting-info/graphics/ and source-docs
  profile-array pages). Jak 2's profiler improved categorisation by
  renderer. These are *tools*, not published results.
- **[VERIFIED — negative finding]** I found **no published per-bucket or
  per-system frame-cost numbers** (ms or % for tfrag vs tie vs merc etc.)
  for Jak 1 from the OpenGOAL team, wiki, blog, or GitHub issues/PRs in
  this run. The closest quantitative items are: (a) the ~1–2% sync figure
  above; (b) a performance *comparison* referenced in PR #2147 (emerc
  support, "most generic-merc heavy spot" in Jak 1) whose numbers were not
  in the retrievable text; (c) the forks' headline claims (Ottsel: M2 iPad
  60 fps; Precursor: Snapdragon 865-class recommended, alpha) — whole-game
  outcomes on hardware 5–10× the 3DS, not per-bucket budgets.
- **Consequence for the dossier [judgement]:** a 3DS frame **cannot be
  pre-priced from published OpenGOAL profiling**. The only honest
  pre-price is the one Spike 2 is designed to produce (scope §2.5:
  CPU/GPU/sync attribution per segment on hardware). Anyone quoting a
  per-bucket ms figure for Jak 1 on any platform is extrapolating,
  including this report (§3.3's draw-call arithmetic is an extrapolation
  and is labelled as such).

### 5.2 OpenGL 4.3 dependencies, per bucket

Upstream requires OpenGL 4.3 (FAQ, deep-dive §4). What that buys the FR3
renderers, and the PICA gap:

| GL 4.3 feature | Used by (basis) | PICA200 equivalent? |
|---|---|---|
| Programmable **fragment** shaders (all buckets' `.frag`: texturing, fog, envmap, tie wind, ocean, sky) | Every renderer — shader library in `game/graphics/opengl_renderer/shaders/` **[VERIFIED exists]** | **No.** Fixed-function TEV (≤6 stages) must express each effect: texture×colour, fog, alpha test/blend are native; envmap needs PICA's fixed envmap/UV-gen support or a TEV approximation; anything multi-pass or procedural in a `.frag` must be baked, approximated, or dropped |
| Programmable vertex shaders with arbitrary attributes/uniforms | All buckets | **Partially yes** — PICA vertex shaders exist (picasso), but attribute/uniform budgets are small; 32 B PreloadedVertex fits, MercVertex's 64 B + ≤3 matrix indices per vertex strains uniform-based skinning |
| **Instanced rendering** (`InstancedStripDraw`, tie) | tie (static + wind) **[VERIFIED in format]** | **No instancing.** Bake instances into merged buffers (scope §2.2) — costs vertex bytes (a prototype instanced 50× becomes 50× the vertices in RAM/VRAM), saves all per-instance CPU work. This is the single largest *storage* consequence of the PICA gap |
| **Primitive restart** (`UINT32_MAX` in index streams) | tfrag/tie strip draws **[VERIFIED in format]** | **No.** Converter must expand strips to indexed triangle lists (scope §2.2 already specifies this); index count grows vs strips (typically +~10–30% indices **[ESTIMATE]**), vertex reuse is preserved via the index buffer |
| **SSBOs / buffer textures** for large per-frame tables (time-of-day colour delivery, merc bone palettes at scale) | tfrag3/merc2-class renderers **[UNVERIFIED in exact mechanism — the format stores the tables; the delivery mechanism was not read line-by-line this run]** | **No.** Uniform-sized tables only → §4.4's conclusion (bake/quantise) and merc bone-count caps per draw |
| **Compute shaders** (GL 4.3's headline feature) | No evidence found that Jak 1 FR3 renderers require compute; skinning/blerc in Merc2 are CPU/vertex-stage in the versions described **[UNVERIFIED — absence of evidence, flagged]** | No — but if a current-upstream Merc2 path uses compute for blerc/skinning, the 3DS answer is CPU skinning for a capped bone/vertex budget, as §1.4 states |
| Texture arrays / bindless / seamless cubemaps | Envmap buckets (tie/merc envmap, ocean reflection) | **No.** One texture per unit, 3 usable units; envmap becomes a single fixed cubemap-ish approximation or a 2D env texture with PICA UV generation |
| MSAA / high-res render targets, post-processing pass (`post_processing.frag` **[VERIFIED exists]**) | PC presentation | PICA supports limited hardware AA modes on 3DS, but at 400×240 mono the PC post chain (and its bandwidth) should simply be dropped |

**[VERIFIED] existence proof that the gap is bridgeable at reduced scope:**
Precursor re-expressed tfrag/tie/shrub/merc/ocean in **OpenGL ES 3.2** —
which still has fragment shaders and instancing — and Citadel in Metal.
**No existing fork targets a fixed-function fragment pipeline.** The 3DS
renderer is therefore not a "port of the PC renderer" in any code sense; it
is a fourth re-implementation whose only reusable assets are FR3's
*data organisation* (batching, BVH, colour-index tables) — which, per §3,
is fortunately the part that determines whether it fits.

---

## 6. What I could not verify

1. **THE ISO-EXTRACTION GAP (explicit, as tasked).** No ISO was available
   and none was downloaded, so the extractor was never run. Every
   village1-*specific* count that only extraction can produce is therefore
   a bound in this report, not a measurement: exact tfragment count per
   tree, exact draw-node/BVH node count, exact tie prototype and instance
   counts per tree, exact texture count and per-texture dimensions, exact
   FR3 (and per-category `MemoryUsageTracker`) byte sizes, exact resident
   triangle/vertex totals. **One run of work item 2.1.1 (scope §2.1) on
   Nate's own ISO closes all of these at once** — the extractor already
   prints per-category memory usage (§1.2). Until then, §2.4/§4.2 bands
   are the honest state of knowledge.
2. **Local clone unusable.** `downloads/jak-project` contains no checked-out
   commits (empty worktree); code claims were read via the public GitHub
   web view of the same files instead (notably `Tfrag3Data.h` at commit
   `c61a69d7`). Files I did *not* read line-by-line this run:
   `extract_tfrag.cpp` / `extract_tie.cpp` internals, `TFrag3Data.cpp`
   serialisation order (so the literal `.fr3` byte layout — header,
   section order, alignment — is described here at the struct level, not
   the byte-offset level), the tfrag3/tie3/merc2 renderer `.cpp` files
   (so per-draw GL call sequences in §3.2 are inferred from the format
   structures + DeepWiki, not traced through renderer code), and
   `buckets.h` in full (bucket count 69 for Jak 1 is from the graphics
   porting doc).
3. **No published per-bucket profiling exists** in the sources searched
   (§5.1) — this is a finding about the literature, but a Discord-only or
   video-only profiling source could exist outside web search's reach.
4. **PICA200 vertex-shader uniform count** used in §4.4 (option 2's
   ceiling) is quoted as "~96 vec4-class" from general knowledge, not
   verified against citro3d/picasso documentation this run; the
   conclusion (1–2k-colour table doesn't fit in uniforms) holds for any
   plausible value.
5. **Whether current upstream Merc2 uses compute shaders** for skinning/
   blerc (§5.2) — flagged UNVERIFIED rather than asserted either way.
6. **VI1.VIS leaf count / drawable-ID total for village1** — bounded in
   §2.3 from the 16,384-bit maximum string length and the 617,696 B file
   size; the actual totals are extraction-only data (gap 1).
7. The Internet Archive disc listing (§2.2) is a third-party listing of
   the NTSC-U disc; file sizes are treated as verified *for that listing*.
   A different regional/black-label pressing could differ in the last
   bytes, though `SCUS-97124` is the reference disc per the Phase-0 scope.

---

## 7. Bottom line for Spike 2

- FR3 is an unusually friendly starting point: geometry is pre-batched by
  texture/mode (`StripDraw`), visibility is pre-grouped (`VisGroup` + BVH),
  vertices exist in a 14 B packed form, and lighting is a colour-*index*
  into a small table. A converter that preserves those four decisions
  yields **[ESTIMATE]** ~200–600 draws/frame for a village1-class scene —
  inside citro3d's submission budget; one that re-splits per tfragment
  does not.
- village1 is **not** a small level by data: VI1.DGO = 11,330,928 B
  **[VERIFIED]**, VI1.VIS = 617,696 B **[VERIFIED]**. Its converted
  texture set plausibly fits VRAM-resident at ETC1 (~0.5–1.7 MB
  **[ESTIMATE]**); its geometry fits the scope's residency budget by the
  same arithmetic that made the deep dive's RAM verdict YES.
- The three real PICA gaps are: no fragment shaders (TEV must carry every
  bucket's look — tfrag/tie/shrub are easy, envmap/ocean/generic are the
  negotiation), no instancing (tie must be baked, trading RAM for CPU),
  and no large dynamic tables (time-of-day must be baked or quantised to
  slices — the interpolation itself is <0.1 ms and was never the problem).
- Nothing published lets us pre-price a village1 frame per bucket. Spike
  2's hardware log remains the first real measurement, exactly as scoped.

## Sources (all read 2026-12-03 unless noted)

- `common/custom_data/Tfrag3Data.h` @ c61a69d7 — FR3 structures, vertex
  sizes, StripDraw/VisGroup/BVH/PackedTimeOfDay/Level —
  https://github.com/open-goal/jak-project/blob/c61a69d7/common/custom_data/Tfrag3Data.h
- Porting Tfrag — tfrag feature set, tfrag3 rationale, draw-node tree,
  VIS IDs, time-of-day interp (8 weights, 1024/2048 groups) —
  https://www.opengoal.dev/docs/porting-info/drawable_and_tfrag/porting_tfrag/
- Drawable and TFrag — tree counts, ≤8 children, depth ~6, tie ≤43
  prototypes/tree, tfragment DMA sub-chains —
  https://www.opengoal.dev/docs/porting-info/drawable_and_tfrag/
- Basic process for drawing — per-frame order (VIS upload → ToD interp →
  draw), near/far programmes —
  https://opengoal.dev/docs/porting-info/drawable_and_tfrag/basics/
- Graphics (porting) — 69 buckets, TexturePool RGBA8888-by-TBP, sync ~1–2% —
  https://opengoal.dev/docs/porting-info/graphics/
- DeepWiki: Asset Processing Tools — extractor inventory, FR3/ZSTD —
  https://deepwiki.com/open-goal/jak-project/5.3-asset-processing-tools
- DeepWiki: Graphics Rendering System — bucket categories, renderer list —
  https://deepwiki.com/open-goal/jak-project/4.2-graphics-rendering-system
- `level-h.gc` @ b130b2e — LEVEL_COUNT 2, VIS strings ≤16,384 bits, one
  .VIS resident, border duplication —
  https://github.com/open-goal/jak-project/blob/b130b2eac27966c43f6816ee604a3a93a67e82fa/goal_src/jak1/engine/level/level-h.gc
- Jak 2 texture source-docs — tpage categories, 3 mip segments, chunking —
  https://opengoal.dev/docs/source-docs/jak2/packages/engine/gfx/texture/
- NTSC-U disc file listing — VI1.DGO 11,330,928 B, VI1.VIS 617,696 B,
  VILLAGEP.CGO 34,144 B (listing crawled 2026-01-16) —
  https://ia801909.us.archive.org/view_archive.php?archive=/15/items/jak-and-daxter-the-precursor-legacy-usa-en-fr-de-es-it/Jak%20and%20Daxter%20-%20The%20Precursor%20Legacy%20%28USA%29%20%28En%2CFr%2CDe%2CEs%2CIt%29.iso
- citro3d `c3d/base.h` — C3D_DEFAULT_CMDBUF_SIZE 0x40000, DrawElements/
  DrawArrays model — https://oreo639.github.io/citro3d/base_8h.html
- Citadel — Metal bucket list (tfrag/tie/shrub/merc/generic/sprites/ocean/
  shadows/sky) — https://github.com/soreySr/Citadel
- Precursor (DroidPorts) — GLES 3.2 port of tfrag/tie/shrub/merc/ocean,
  Snapdragon 865-class, alpha — https://droidports.com/games/jak-and-daxter/
- Internal inputs: `~/workspace/jak-phase0-scope.md` §0.3/§2;
  `~/workspace/research_notes/jak1-new3ds-fit-deep-dive-20261203-0505/report.md` §3.
