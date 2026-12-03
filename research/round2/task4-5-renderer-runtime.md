# Round 2, Tasks 4+5 — Renderer Numbers from the Codebase & Runtime Footprint

**Scope:** Jak 1 (OpenGOAL / jak-project) → New 3DS port investigation, Round 2.
Task 4 extracts everything countable about the FR3 / tfrag / tie pipeline from
source, with no ISO. Task 5 attempts to build and run the OpenGOAL runtime
(`gk`) on this VM without an ISO and documents exactly where the ISO becomes
mandatory.

**Source tree:** `~/workspace/research_notes/jak-deep/downloads/jak-project`,
git HEAD `acf0c392` ("decompx: more files and fixes (#4488)"). Unlike Round 1,
the clone is fully checked out this run, so every claim below is read from the
local tree and cited by repo path + line-level location. No ISO exists on this
machine, none was fetched, and the extractor was not run — village1-specific
counts therefore remain bounded, exactly as in Round 1; what changed is that
the *renderer-side* claims are now code-verified instead of inferred from the
format header.

Inputs read first: `stream3-renderer-data.md`, `stream5-60fps.md`.

---

# TASK 4 — RENDERER NUMBERS FROM THE CODEBASE

## 4.1 The draw loop, read line by line

The three background renderers share one shape. Verified in
`game/graphics/opengl_renderer/background/TFragment.cpp` (`render_tree`),
`background/Tie3.cpp` (`setup_tree` + `draw_matching_draws_for_tree` +
`render_tree_wind` + `envmap_second_pass_draw`), and `background/Shrub.cpp`
(`render_tree`):

1. **Per tree, per frame, before any draw:** interpolate time-of-day colours
   (§4.4), sphere-test **every** BVH node (§4.2.3), and build the per-draw
   visible-run tables on CPU (`make_multidraws_from_vis_string` or the
   `make_index_list_*` family in `background/background_common.cpp`).
2. **Per StripDraw, exactly one loop iteration:**
   - bind the draw's texture (`TFragment` binds unconditionally every draw;
     `Tie3`/`Shrub` cache `last_texture` and bind only on change);
   - `setup_tfrag_shader()` — a full `DrawMode`→GL-state translation
     (`setup_opengl_from_draw_mode`: depth func, blend equation/factors,
     wrap/filter params, alpha-test handling) **plus two
     `glGetUniformLocation` calls per draw** — upstream pays a
     uniform-location lookup per draw per frame;
   - `prof.add_draw_call()` **once**;
   - then either **one** `glDrawElements` (the `no_multidraw` path, over a
     CPU-filtered combined index buffer re-uploaded with `GL_STREAM_DRAW`
     every tree every frame), or **one** `glMultiDrawElements` (the default
     path) whose sub-draw count is the number of *visible runs* the CPU
     builder produced for that StripDraw (§4.2.2).
3. **Double-draw:** if the DrawMode's alpha test is `GEQUAL` with alpha-fail
   `FB_ONLY` and depth-write on, the StripDraw is drawn **twice** (second
   pass with depth mask off and a widened alpha range) — `DoubleDrawKind::
   AFAIL_NO_DEPTH_WRITE` in `TFragment` and `Shrub`. In `Tie3` the same
   branch contains `ASSERT(false)`: tie draws are assumed never to use that
   mode (a latent landmine if a tie DrawMode ever does).

### 4.1.1 What one "draw call" actually is, per category

| Source | API calls / frame | GPU sub-draws / frame | Notes |
|---|---|---|---|
| tfrag tree (per level, per tree kind) | = #StripDraws with ≥1 visible group (+1 per AFAIL double-draw) | = Σ visible **runs** across StripDraws | multidraw default; runs coalesce consecutive visible VisGroups |
| tie static (per category) | = #StripDraws in that category with ≥1 visible run | = Σ visible runs | 9 categories are separate bucket passes over the same `static_draws` array, sliced by `category_draw_indices` |
| tie envmap | base pass + **second full pass** (`envmap_second_pass_draw`, `ETIE` shader) over the `*_SECOND_DRAW` category slice | 2× the envmapped StripDraws | envmapped tie costs double, as Round 1 said |
| tie wind | **one `glDrawElements` per visible instance group** + one `glUniformMatrix4fv` per group | same | NOT instanced GL — see §4.2.1 |
| shrub tree | = #ShrubDraws whose proto is visible | 1 per ShrubDraw (multidraw of 1) | **no BVH culling at all** — §4.2.4 |
| hfrag | **one `glDrawElements` per visible corner** (`Hfragment.cpp:426`) + montage/debug passes | same | corners are the vis unit |
| merc (per model effect) | = #MercDraws drawn (envmap effects counted ×2, `Merc2.cpp:1324` `add_draw_call(2)`) | same | modifiable (blerc) draws re-upload their vertex buffer every frame (`glBufferData(GL_DYNAMIC_DRAW)`, `Merc2.cpp:207,385`) |
| sprite3 | per sprite group/bucket, after a full CPU quad-build + `GL_STREAM_DRAW` re-upload of all sprite vertices+indices every frame (`Sprite3.cpp:592,605`) | same | |
| ocean | a handful: `CommonOceanRenderer` one strip draw per bucket segment; `OceanTexture_PC` one draw for the whole ocean texture pass | same | cheapest bucket in the game |

### 4.1.2 The profiler's own counting is an undercount in multidraw mode

`ProfilerNode::add_draw_call()` (`Profiler.h`) is called **once per
StripDraw iteration**, but a `glMultiDrawElements` with *k* runs performs
*k* GL draws. Upstream's headline "draw calls" statistic therefore counts
*API calls*, not GPU draws, whenever multidraw is on (the default). The two
numbers a 3DS porter cares about are both derivable, but they are different:

- **API/submission calls** (what citro3d CPU cost scales with) = StripDraw
  iterations + wind instance groups + hfrag corners + merc draws + misc.
- **GPU draw segments** = Σ visible runs. Fragmented visibility (visible and
  invisible VisGroups interleaved) inflates this without adding a single API
  call on PC — but on citro3d, where there is no multidraw, **each run
  becomes its own `C3D_DrawElements`**, so the run count, not the API
  count, is the number that must fit the 3DS submission budget. This is a
  refinement Round 1 did not have: the converter spec (§4.5, rule B7) must
  therefore also bound *runs*, e.g. by merging VisGroups at convert time
  where the BVH leaves are spatially adjacent.

## 4.2 Verdict on Round 1's draw-call claim

Round 1 claimed: *converter preserving FR3 StripDraw batching → ~200–600
draws/frame; naive per-tfragment → 500–2,000+.*

**The claim SURVIVES, with three code-level corrections that change its
meaning slightly:**

1. **Static tie is not instanced — on PC either.** Round 1 (following the
   format) described tie as "GL instanced rendering + primitive restart."
   The code says otherwise: `TieTree::unpack()`
   (`common/custom_data/TFrag3Data.cpp:234`) **deinstances static tie at
   load time** — it walks `packed_vertices.matrix_groups`, applies each
   instance matrix to the prototype vertices (SSE), and produces ordinary
   world-space `PreloadedVertex` data drawn through the same `StripDraw`
   mechanism as tfrag. The memory-usage categories in the format already
   hinted at this (`TIE_DEINST_VIS/INDEX` vs `TIE_INST_VIS/INDEX`).
   `InstancedStripDraw` survives only for **wind** draws, and even those
   are drawn **per instance group** with a per-group uniform matrix
   (`Tie3::render_tree_wind`) — there is exactly **one**
   `glDraw*Instanced` call in the entire renderer, in
   `sprite/Sprite3_Distort.cpp:584`, unrelated to tie. Consequence for the
   port: the Phase-0 decision "bake tie instances at build time" is not a
   3DS compromise — **it is what upstream itself does**; the converter just
   moves `unpack()` from load time to build time. The RAM cost Round 1
   assigned to "the PICA gap" was already paid by the PC renderer.
2. **Batching granularity is exactly (tree, texture, DrawMode), and nothing
   in the runtime ever re-splits below a StripDraw except at VisGroup
   boundaries.** The `StripDraw` header comment ("You can just memcpy the
   entire list to draw everything, or iterate through visgroups and check
   visibility") is literally how both index builders work. So the
   200–600 figure stands as an **API-call** estimate for a village1-class
   frame (tfrag trees × 2 resident levels + tie's category passes + shrub
   + merc + sky/ocean/sprite/misc), and the naive 500–2,000+ counterfactual
   also stands — VisGroups are BVH-leaf-granularity, i.e. roughly the
   tfragment granularity the naive design would draw at.
3. **The culling walk is dumber — and therefore cheaper to port — than
   Round 1 assumed.** `cull_check_all_slow()` (background_common.cpp)
   does not traverse the BVH hierarchy at all: it sphere-tests **every**
   VisNode in the tree against the 4 frustum planes (optionally ANDed with
   the PS2 occlusion string bit for that node id), writing one bool per
   node. The source comment: *"this isn't super efficient, but we spend so
   little time here it's not worth it to go faster."* Per-frame CPU cost
   is O(#VisNodes) per tree with a tiny constant — the exact algorithm is
   portable to ARM11 as-is, and Spike 2 does not need a smarter traverser
   to match PC behaviour.

### 4.2.3 Per-category granularity summary (countable from code)

- **tfrag:** trees per level = `tfrag_trees[geom]` for geom ∈ 3 LOD geos;
  Jak 1 registers TFragment bucket renderers for kinds {NORMAL, LOWRES}
  (bucket 6/13), {TRANS} (inside the sky-blend bucket 32/39), {DIRT}
  (34/41), {ICE} (36/43), {WATER} (in the jak1 water buckets) — i.e. up to
  5 TFragment renderer instances × 2 levels, each iterating its matching
  trees' `draws` vectors.
- **tie:** one `Tie3` per level; its `static_draws` are partitioned into
  the 9 `TieCategory` slices; separate bucket renderers
  (`Tie3AnotherCategory`) re-enter the same Tie3 for TRANS, WATER, and the
  envmap categories, so a tree's draws are walked up to 4 times per frame
  (once per non-empty category) plus the envmap second pass.
- **shrub:** one `ShrubDraw` per (proto, texture, mode); visibility is a
  per-proto bool mask supplied by GOAL (`proto_vis_mask`), updated from
  DMA data — no spatial culling whatsoever in the PC renderer.
- **merc:** `MercModel::max_draws` is stored per model in FR3; draws are
  per-effect `MercDraw` ranges into one shared level index buffer.

## 4.3 The render bucket list, from code

Jak 1 has **70 buckets** (`jak1::BucketId`, `MAX_BUCKETS = 70`,
`game/graphics/opengl_renderer/buckets.h:6–77`). `OpenGLRenderer::
init_bucket_renderers_jak1()` (`OpenGLRenderer.cpp:653`) assigns a renderer
class to each; unset buckets get an `EmptyBucketRenderer`. Execution order
is bucket order: `dispatch_buckets_jak1()` walks `m_bucket_renderers` in
index order over the GOAL-built DMA chain, one `ScopedProfilerNode` per
bucket. The 9 profiler categories (`BucketCategory`, buckets.h:1075) are:
**tfrag, tie, shrub, tex, merc, generic, sprite, ocean, other**.

| Buckets (Jak 1) | Renderer | Category | Draws | Data source | Texture pattern |
|---|---|---|---|---|---|
| 3 SKY_DRAW | `SkyRenderer` (+ `SkyBlendGPU/CPU`) | other | sky dome/sun/moon | GOAL DMA + mood tables | pool textures, resident |
| 4 OCEAN_MID_AND_FAR | `OceanMidAndFar` | ocean | mid/far sea | DMA-built geometry | envmap texture generated per frame (`OceanTexture_PC`: 1 draw) |
| 5, 12 TFRAG_TEX_L0/L1 | `TextureUploadHandler` | tex | nothing | DMA chain | **per-frame uploads** into `TexturePool` from EE memory + texture animator + eye DMA |
| 6, 13 TFRAG_L0/L1 | `TFragment` {NORMAL, LOWRES} | tfrag | background | **FR3** (`Loader`) | FR3 textures **resident** (uploaded once at level load) |
| 7, 14 TFRAG_NEAR_* | — (empty) | other | nothing on PC | — | near-tfrag VU programme never ported |
| 8, 15 TIE_NEAR_* | — (empty) | other | nothing on PC | — | same |
| 9, 16 TIE_L0/L1 | `Tie3WithEnvmapJak1` | tie | static tie NORMAL + envmap base + wind | **FR3** | resident |
| 10, 17 MERC_TFRAG_TEX_* | `Merc2BucketRenderer` | merc | merc in tfrag pass | FR3 merc + DMA bone data | pool (per-frame upload path) |
| 11, 18 GENERIC_TFRAG_TEX_* | `Generic2BucketRenderer` | generic | generic merc/prims | raw DMA/GIF interpretation | pool |
| 19, 25 SHRUB_TEX_* | `TextureUploadHandler` | tex | — | DMA | per-frame pool uploads |
| 20, 26 SHRUB_NORMAL_* | `Shrub` | shrub | shrub trees | **FR3** | resident |
| 22, 28 SHRUB_BILLBOARD_* | — (empty) | other | nothing on PC | — | billboarding folded into Shrub |
| 23, 29 SHRUB_TRANS_* | — (empty) | other | nothing on PC | — | trans shrubs ride the normal shrub pass |
| 24, 30 SHRUB_GENERIC_* | `Generic2BucketRenderer` | generic | | DMA | pool |
| 31, 38 ALPHA_TEX_* | `TextureUploadHandler` | tex | — | DMA | per-frame pool uploads |
| 32, 39 TFRAG_TRANS*_AND_SKY_BLEND_* | `SkyBlendHandler` (wraps a child `TFragment` {TRANS}) | other/tfrag | trans tfrag + sky blend | **FR3** + DMA | resident |
| 34, 41 TFRAG_DIRT_* | `TFragment` {DIRT} | tfrag | dirt trees | FR3 | resident |
| 36, 43 TFRAG_ICE_* | `TFragment` {ICE} | tfrag | ice trees | FR3 | resident |
| 45 MERC_AFTER_ALPHA | `Merc2BucketRenderer` | merc | merc alpha pass | FR3+DMA | pool |
| 46 GENERIC_ALPHA | `Generic2BucketRenderer` | generic | | DMA | pool |
| 47 SHADOW | `ShadowRenderer` | other | projected shadows | DMA | pool |
| 48, 51 PRIS_TEX_* | `TextureUploadHandler` | tex | — | DMA | per-frame pool uploads |
| 49, 52 MERC_PRIS_* | `Merc2BucketRenderer` | merc | character merc | FR3+DMA | pool |
| 50, 53 GENERIC_PRIS_* | `Generic2BucketRenderer` | generic | | DMA | pool |
| 54 MERC_EYES_AFTER_PRIS | `EyeRenderer` | other | eyes | DMA (eye textures arrive via TEX buckets) | pool |
| 55 MERC_AFTER_PRIS | `Merc2BucketRenderer` | merc | | FR3+DMA | pool |
| 56 GENERIC_PRIS | `Generic2BucketRenderer` | generic | | DMA | pool |
| 57, 60 WATER_TEX_* | `TextureUploadHandler` | tex | — | DMA | per-frame pool uploads |
| 58, 61 MERC_WATER_* | `Merc2BucketRenderer` | merc | merc in water pass | FR3+DMA | pool |
| 59, 62 GENERIC_WATER_* | `Generic2BucketRenderer` | generic | | DMA | pool |
| 63 OCEAN_NEAR | `OceanNear` | ocean | near sea | DMA | generated envmap |
| 64 DEPTH_CUE | `DepthCue` | other | fullscreen depth-cue pass | — | — |
| 65 PRE_SPRITE_TEX | `TextureUploadHandler` | tex | — | DMA | per-frame pool uploads |
| 66 SPRITE | `Sprite3` | sprite | particles/sprites | CPU-built quads from DMA | pool |
| 67, 68 DEBUG(_NO_ZBUF) | `DirectRenderer` | other | debug text/prims | DMA/GIF | pool |
| 69 SUBTITLE | `DirectRenderer` | other | subtitles | DMA/GIF | pool |

### 4.3.1 Texture upload patterns — the two regimes, precisely

- **FR3 background textures (tfrag/tie/shrub/hfrag): resident, zero
  per-frame uploads.** At level load, the `Loader`'s stages upload each
  `tfrag3::Texture` once via `add_texture()` (`loader/LoaderStages.cpp:12`:
  `glTexImage2D` RGBA + `glGenerateMipmap` + max anisotropy), throttled to
  a **4.5 ms / 1 MiB-per-frame load budget** (`LOAD_BUDGET`,
  `MAX_TEX_BYTES_PER_FRAME = 1024*1024`, LoaderStages.cpp:7,43) so loads
  stream in over several frames instead of hitching. Vertex buffers are
  likewise uploaded once (`TFragment::update_load`); the only per-frame
  GPU uploads in the FR3 path are (a) the time-of-day 1D texture
  (§4.4, ≤32 KB/tree) and (b) in `no_multidraw` mode only, the filtered
  index buffer.
- **Pool textures (merc/generic/sprite/eyes/common): per-frame,
  DMA-driven uploads — the PS2 tpage-streaming model, emulated.**
  GOAL code emits texture-upload requests in the TEX buckets;
  `TextureUploadHandler` collects `TextureUpload` records from the DMA
  chain and calls `TexturePool::handle_upload_now()` from EE memory, and
  also drives the `TextureAnimator` (animated textures — the negative
  `tree_tex_id` "anim slots" that FR3 draws reference) and eye-texture
  DMA. Upload count per frame is tracked (`m_upload_count`, shown in the
  debug window). **Design consequence:** a 3DS port cannot simply declare
  "all textures resident, zero uploads" for the whole frame — that is true
  for the FR3 background (the Spike-2 scope) but the merc/sprite/common
  set is architecturally streaming. For Jak 1's small character texture
  set, residency is still the right 3DS policy (Round 1 §4.2's resident
  set estimate covers it), but it is a *policy change vs upstream*, not a
  property inherited from upstream, and animated textures need their slot
  mechanism preserved or pre-baked per slot.

### 4.3.2 Per-bucket cost structure visible in code

- **Engine profiler (primary):** `Profiler`/`ProfilerNode`
  (`Profiler.h/.cpp`): a per-frame tree; every bucket gets a scoped child
  node carrying **duration (wall Timer), draw_calls, triangles**;
  `ProfilerSort` can sort by any of the three; `SmallProfiler` aggregates
  **time per BucketCategory** into 300-frame plots. This is exactly the
  attribution Spike 2's harness needs to mirror on 3DS hardware:
  per-bucket {ms, API draws, tris} is the engine's own native accounting.
- **Counting caveats found in code:** (a) multidraw undercount, §4.1.2;
  (b) `TFragment`'s debug-window per-tree `tris_this_frame` sums
  `draw.num_triangles` for **every** draw in the tree whether visible or
  not (`TFragment.cpp`, in the draw loop) — it overcounts vs the
  profiler's `add_tri(total_tris)`, which uses the visible-only total
  returned by the index builders. Trust the profiler number, not the
  debug window. (c) `Shrub` counts `draw.num_triangles` in full for every
  proto-visible draw (correct, since shrub does no spatial culling).
- **Renderer-local perf structs:** `Shrub` keeps its own `perf`
  accumulators — `tod_time` (interp + upload), `index_time`, `draw_time`,
  `tree_time`, `draws`, `wind_draws` (`Shrub.h:56`, populated in
  `render_tree`) — the only background renderer with built-in sub-phase
  timing; it confirms upstream itself treats **ToD interp, index building,
  and drawing as the three separable costs** of a background tree.
- **Global profiler events:** `scoped_prof()` markers wrap the expensive
  sub-steps (`"texture-animator"`, `"flush-uploads"`, `"tie-unpack"`,
  `"tfrag-unpack"`, loader stages…), exportable via the runtime's
  profiling support — the cheapest way to get a PC per-phase baseline
  before Spike 2 is to run the PC build with profiling on (Task 5 shows
  why that still needs game data for real levels).
- **Load-time accounting:** `tfrag3::print_memory_usage()`
  (`common/custom_data/TFrag3Data.cpp:793`) prints the 38
  `MemoryUsageCategory` buckets in kB/% per level at extraction time —
  still the single most valuable village1 number source, and still gated
  on an extractor run (Task 5, §5.4).

## 4.4 Time-of-day lighting — the real flow, traced end to end

Round 1 described the mechanism from docs. The full code trace is:

1. **GOAL mood system** (`goal_src/jak1/engine/gfx/mood/mood.gc`):
   `update-mood-palette` interpolates the level's mood tables by hour of
   day into `mood-context.times[8]` — **8 palette weight vectors**
   (RGBA floats each). `update-mood-flames`, `update-mood-lightning`,
   and `*palette-fade-controls*` (`time-of-day.gc`) perturb the same
   context dynamically.
2. **`update-mood-itimes`** (mood.gc:30) converts `times` to the packed
   integer form: it multiplies each palette's xyz by its own w
   (`.mul.w.vf.xyz`), converts to 12-bit fixed (`vftoi12`), shifts and
   packs — producing `itimes[4]`, i.e. **8 palettes × 4 channels of
   byte weights**. This is VU-shaped GOAL asm on PS2; in OpenGOAL it is
   recompiled GOAL code running on the EE thread.
3. **Transport:** `itimes` rides to the renderer inside the per-level
   PC-port DMA data (`GoalBackgroundCameraData.itimes`,
   `background_common.h:9`) — per level bucket, so two resident levels
   can carry different itimes (interior vs exterior moods).
4. **C++ interpolation** (`interp_time_of_day`, background_common.cpp):
   for each colour in the tree's `PackedTimeOfDay` table:
   `out = saturate( Σ_palette weight[palette][ch] × table[color][palette][ch] >> 6 )`,
   RGB clamped to 255, **alpha clamped to 128**. The production version
   is hand-written SSE2; a scalar reference (`interp_time_of_day_slow`)
   sits directly above it in the same file — a gift for an ARM11 port:
   the scalar version *is* the specification. Performed **per tree, per
   frame, unconditionally** — unlike the PS2 original, the FR3 path has
   **no "palette unchanged" skip**: every rendered tfrag/tie/shrub/hfrag
   tree re-interpolates and re-uploads every frame.
5. **Delivery to GPU:** `glTexSubImage1D` into a per-tree
   `GL_TEXTURE_1D` of **8192 RGBA entries** (the hard cap
   `TIME_OF_DAY_COLOR_COUNT = 8192`, TFragment.h:173 / Tie3.h:150),
   bound at texture unit 10. Upload size per tree per frame =
   `color_count × 4 B` (≤32 KB).
6. **Consumption:** the vertex shader does
   `texelFetch(tex_T10, time_of_day_index, 0)` (`shaders/tfrag3.vert`) —
   a **vertex-shader texture fetch**, then `fragment_color *= 2`
   (alpha also ×2). The per-vertex input is just the u16 `color_index`
   already in `PreloadedVertex`.

### 4.4.1 Judgement: Round 1's "pre-bake 8–16 lighting slices" proposal

**Verdict: the proposal is sound, and the code trace makes it *more*
necessary, not less — but it should be upgraded from "nearest slice" to
"two-slice lerp", and it has one real blind spot (dynamic mood events).**

- **Why baking is forced, not optional:** the PC delivery mechanism
  itself (step 5–6) is the unportable part. PICA200 vertex shaders have
  no texture fetch, and the colour table (up to 8192 entries) exceeds
  PICA vertex-uniform space by ~two orders of magnitude. Round 1's
  option-2 (dynamic table delivery) is dead on this evidence; option-3
  (rewrite all vertex colours per frame) remains the only dynamic
  alternative. Baking is the design.
- **Slice cost is trivially small:** one slice = `color_count × 4 B`
  per tree ≤ 32 KB at the 8192 cap; at the documented typical
  1,024–2,048 colours/tree it is 4–8 KB. Sixteen slices × ~10 trees ×
  2 resident levels ≈ **0.6–10 MB** depending on actual colour counts —
  and slices share all other vertex data, so this is a colour-stream
  cost only, exactly as Round 1 estimated (+~25–30% geometry bytes at
  8 slices on a 24 B converted vertex; less if slices are stored as a
  separate colour stream indexed by the same index buffer).
- **Upgrade — lerp, don't step:** store **two** slices per vertex
  (the pair bracketing the current time) as two RGBA8 attributes and
  blend them in the PICA vertex program with a single uniform mix
  factor. Vertex programs can do a 4-wide lerp trivially; cost is
  +4 B/vertex and one uniform update per tree per frame. The converter
  emits all K slices; the device picks the bracketing pair at load or
  per frame by re-pointing attribute buffers (citro3d allows the same
  vertex buffer layout with a per-slice base offset — the colour stream
  is a separate buffer precisely to make this free). This removes
  Round 1's "visible stepping / fog-tint fade" compromise entirely.
- **The blind spot:** slices keyed on *hour* freeze everything in the
  mood context that is **not** hour: palette-fade controls (scripted
  lighting fades), lightning flashes (`update-mood-lightning`), and
  per-area mood overrides. Those effects modify `times` *before*
  itimes are computed, so an hour-slice cannot reproduce them.
  Mitigation that fits the hardware: apply a **single global RGB
  multiplier** (TEV constant colour / fog colour path) driven by the
  runtime's current fade/lightning state on top of the lerped slice —
  fades and lightning are, visually, near-global brightness/colour
  shifts, so a global multiplier is a close approximation at 400×240.
  This must be recorded as a known fidelity debt, not silently dropped.
- **Where slices come from:** the converter cannot invent itimes. The
  slice set must be **sampled from the real mood system**: run the PC
  build (or a small GOAL harness) for the target level, record
  `itimes[4]` at K hour points, and feed that capture file to the
  converter (§4.5, input I4). K=16 over 24 h = one slice per 1.5 h of
  game time; the mood tables are smooth in hour, so lerp error at K=16
  is small; K=8 is the floor worth testing.

## 4.5 CONVERTER SPECIFICATION (Spike 2 deliverable definition)

The converter is a host-side tool in the patch-builder pattern: it
consumes extractor outputs produced from the user's own ISO and emits
citro3d-ready level bundles. It reuses upstream code paths wherever they
exist (`tfrag3::Level` deserialisation, the `unpack()` algorithms) so the
3DS data is bit-derived from the same source the PC renderer consumes.

### Inputs (named)

| ID | Input | Producer | Notes |
|---|---|---|---|
| I1 | `out/jak1/fr3/<level>.fr3` — e.g. `village1.fr3` | decompiler level extractor (`extract_from_level` → `extract_level.cpp:385`) | zstd-compressed serialised `tfrag3::Level`, `TFRAG3_VERSION = 43`; converter must reject other versions |
| I2 | `out/jak1/fr3/GAME.fr3` | extractor (`extract_common`) | common textures + merc models shared across levels |
| I3 | the neighbour level's `.fr3` (e.g. `beach.fr3`) | extractor | Jak 1 keeps 2 levels resident; bundles are produced per level but validated in resident pairs |
| I4 | `tod_slices.json` — per level, K captures of `itimes[4]` (8 palettes × 4 ch) at K hour points, plus the fade/lightning policy flag | PC-runtime capture harness (new, small) | without I4, converter emits the single fixed slice only (Spike-2 minimum) |
| I5 | extractor stdout log (`print_memory_usage` per-category kB + compressed/uncompressed sizes) | extractor run | validation baseline, §V below |
| I6 | `decompiler_out/jak1/entities/<level>-actors.json` | extractor (`extract_level.cpp:404`) | merc/actor placement; reserved — Spike 2 may ignore contents but the converter must not choke on its absence |

### Outputs (per level: `<level>.j3d`, one file, sections in order)

| Section | Contents |
|---|---|
| O1 Header | magic, format version, level name, section offsets/sizes, per-section checksums, totals (verts, indices, draws, runs, textures) for the on-device loader to sanity-check against |
| O2 Textures | per texture: w, h, format tag (ETC1 / ETC1A4 / RGB565), mip chain (full, generated at convert time), Morton-tiled texel data — device uploads verbatim, no on-device transcode |
| O3 Vertices | **one combined vertex buffer per level** in the Phase-0 24 B layout (pos 3×f32, normal 3×s8+pad, uv 2×f16, colour RGBA8) **plus a separate colour-stream buffer per ToD slice** (RGBA8 × vert_count × K slices) so slice pairs can be selected by buffer offset |
| O4 Indices | u32 index buffer per tree (u16 permitted per-tree when vert_count < 65,536, flagged in O5), strips preserved as runs (rule B6) |
| O5 Draw table | per tree, per category: entries {tex_id, tev_config_id (decoded from DrawMode), colour_slice_pair_offset, list of (vis_id, first_index, index_count)} — i.e. one entry per StripDraw with its VisGroup list intact |
| O6 BVH | `VisNode` array verbatim (bsphere f32×4, child_id, my_id, num_kids, flags) + first_root/num_roots/first_leaf metadata |
| O7 ToD raw | `PackedTimeOfDay` tables verbatim per tree (for a future dynamic path / debugging) + the baked slice colour streams live in O3 |
| O8 Wind instances | per wind draw: index stream + per-instance {matrix, wind_idx, stiffness} (mirrors `InstancedStripDraw` + `TieWindInstance`) |
| O9 Merc (reserved) | `MercModelGroup` converted but unskinned: per-effect `MercDraw` list {mode→tev id, tree_tex_id, first_index, index_count} + 64 B `MercVertex` data re-packed to the device skinned layout — format defined now so Spike 3+ does not need a format break |
| O10 Collision | `CollisionMesh` verbatim (32 B verts) — not rendered; carried because the same bundle is the level's single source on SD |

### Batching-preservation rules (normative)

- **B1.** Never split a `StripDraw` except at its `VisGroup` boundaries;
  never merge two StripDraws. (Texture, DrawMode) per tree is the batch
  key — this is the rule the whole draw-call budget rests on (§4.2).
- **B2.** Tie static geometry is **deinstanced at convert time** by
  running the `TieTree::unpack()` algorithm (matrix_groups applied to
  prototype vertices, normals via `tie_normal_transform_v2`) — the
  converter mirrors upstream load-time behaviour, it does not invent a
  new transform. Shrub likewise (`ShrubTree::unpack()`).
- **B3.** Tfrag positions are de-clustered at convert time by the
  `TfragTree::unpack()` algorithm (cluster origin + u16 offsets ×
  `kClusterSize/UINT16_MAX`); UVs de-scaled (÷1024). No runtime
  unpacking on device.
- **B4.** Envmap tie categories keep their base/second-draw pairing:
  the second draw is emitted as a separate O5 entry flagged
  `ENVMAP_SECOND` immediately after its base entry, so the device can
  implement it as a TEV approximation or drop it by policy without
  re-converting.
- **B5.** Wind tie is **not** deinstanced: it is the one genuinely
  per-instance path in the engine (§4.1.1) and stays per-instance on
  device (one draw per visible instance group, per-instance matrix
  uniform — PICA vertex uniforms can carry one matrix per draw).
- **B6.** Strips: FR3 index runs already encode strip structure with
  `UINT32_MAX` restart markers in the unpacked stream. The converter
  emits each maximal run as a separate (first, count) range in O5 —
  restart semantics become separate citro3d strip draws. Degenerate-
  triangle stitching into a single list is **forbidden** for TRANS /
  WATER trees (draw order and winding are load-bearing for blending)
  and permitted for opaque trees only if triangle order is unchanged.
- **B7.** Run-count guard: the converter reports, per StripDraw, its
  VisGroup count (the worst-case run count). If a single StripDraw has
  >64 VisGroups, the converter *may* merge spatially-adjacent groups
  sharing a BVH parent into one group (trading culling granularity for
  submission count) and must log every such merge. This is the only
  permitted deviation from B1.
- **B8.** Shrub: no BVH exists to preserve. Emit `ShrubDraw` list +
  proto names verbatim; per-proto visibility remains a runtime input
  from the game logic, as on PC.
- **B9.** Hfrag: XZ is implicit in the grid on PC — the converter
  materialises full positions, and keeps per-corner index ranges as
  the visibility units (mirrors `Hfragment.cpp:426`).
- **B10.** Draw order: O5 entries are emitted in bucket order (sky →
  ocean-mid/far → tfrag/tie per level → trans/sky-blend → dirt/ice →
  merc-alpha → shadow → pris merc → water → ocean-near → sprite), i.e.
  the `dispatch_buckets_jak1` order, because transparent categories
  depend on it. Within an opaque tree, entries may be sorted by
  (tex_id, tev_config_id) to minimise state changes — FR3 already
  groups by texture within a tree, so this sort is expected to be a
  no-op and the converter asserts that.

### Texture policy

- **T1.** Every FR3 `Texture` in I1+I2 is converted once, at build
  time: opaque → ETC1, alpha-bearing → ETC1A4. Per-texture block-error
  metric with an RGB565 escape list (the converter prints the escape
  list and its byte cost; escapes are expected on smooth-gradient
  textures — sky-adjacent and water-adjacent art first).
- **T2.** `IndexTexture`s are expanded through their 256-entry colour
  table at convert time, then treated as T1. No CLUT exists on device.
- **T3.** Full mip chains are generated at convert time (PC generates
  them at upload via `glGenerateMipmap`; the device must never pay
  this). Max dimension 1024, power-of-two — the converter asserts both
  (PS2 origin guarantees them; an assert failure means a corrupt
  extract, and failing loudly is correct).
- **T4.** Textures flagged `load_to_pool` in FR3 (the merc/sprite/
  common dynamic set, §4.3.1) go into a separately-flagged O2 subsection.
  Device policy for Jak 1: also resident (the set is small), but the
  flag is preserved so a later game/level can switch that subsection
  to streaming without a format change.
- **T5.** Animated textures: FR3 draws reference them by negative
  `tree_tex_id` (anim slot). The converter emits the slot table
  (slot → list of frame textures) verbatim; Spike 2 may pin slot 0.
- **T6.** Residency assertion: the converter computes total O2 bytes
  (+mips) per resident level pair and fails the build if the pair
  exceeds the VRAM texture budget from the Phase-0 scope, rather
  than letting the device discover it.

### Validation (converter must print, per level)

- **V1.** Recomputed `MemoryUsageTracker` categories from the parsed
  `.fr3`, diffed against I5 (the extractor's own printout): any
  category differing by >1% fails validation.
- **V2.** Per tree: StripDraw count, VisGroup count, Σ
  `StripDraw::num_triangles`, vertex count, colour count — the exact
  baseline Spike 2's hardware log will be compared against.
- **V3.** Per category: draw-table entry count (the predicted API-draw
  count if everything is visible) — this is the number that turns
  Round 1's 200–600 *estimate* into a *computed bound* the moment an
  extractor run exists.

---

# TASK 5 — RUNTIME FOOTPRINT (build & run without an ISO)

**Result: the runtime built successfully (`BUILD_EXIT=0`) and was run
three times without any game data. The ISO wall was located exactly, and
then stepped over one directory at a time to find the second wall behind
it. All logs in `logs-task5/` (see §5.6).**

## 5.1 Thread model (from code, before any run)

`game/runtime.cpp::exec_runtime` + `game/main.cpp`:

| Thread | Function | Role |
|---|---|---|
| main | `Gfx::Loop` | window, GL context, per-frame DMA dispatch to `OpenGLRenderer`, `Loader::update` |
| EE | `ee_runner` | the game: mmaps **128 MiB** of EE main memory (`EE_MAIN_MEM_SIZE = 128 MiB`, "same as PS2 TOOL", `common/goal_constants.h:109`; Linux low-map path uses `MAP_POPULATE`), zeroes it, then runs `jak1::goal_main` (the recompiled GOAL kernel + game) |
| IOP | `iop_runner` | emulated PS2 IOP: overlord, ISO/fake-ISO filesystem, sound (SPU) RPC, streaming |
| DMP | `deci2_runner` | DECI2 server for the GOAL compiler REPL (TCP, port 8112 for Jak 1) |
| EE-Worker | `ee_worker_runner` | background queue for EE-offloaded tasks (50 ms poll) |
| Loader | `Loader::loader_thread` | FR3 file I/O, zstd decompression, deserialisation, `unpack()` — woken by condition variable when a level is requested |
| (library) | SDL / OpenAL internals | audio mixing and GL presentation threads owned by SDL/OpenAL |

So the runtime is **6 first-party threads + library threads**, with all
rendering on the main thread and all game logic on the EE thread — a
clean two-thread split that maps naturally onto separate ARM11 cores in
a port, with IOP/loader work as the obvious candidates for the
remaining cores.

## 5.2 Build — what it took on this VM

Environment: 4 vCPU (shared-cell, ~1.5 effective CPUs shared with sibling
agents), 7.7 GiB RAM, Ubuntu 24.04, cmake 3.28.3, g++ 13.3, HEAD
`acf0c392`. Only the `gk` target was built (1,099 ninja steps: vendored
SDL3, curl, fmt, zstd-class deps, `libcommon`, the full `runtime` static
library, `gk`).

Documented failures on the way (all in `logs-task5/configure*.log`):

1. `cmake --preset base-linux-release` — hidden presets can't be used
   directly; the usable one is `Release-linux-gcc`.
2. Stock preset configure fails in vendored SDL3: missing X11 dev
   packages (`XCURSOR`, then `XINPUT`, …). Worked around by configuring
   manually with `-DSDL_X11_XCURSOR=OFF -DSDL_X11_XINERAMA=OFF
   -DSDL_X11_XRANDR=OFF -DSDL_X11_XSCRNSAVER=OFF -DSDL_X11_XSHAPE=OFF
   -DSDL_X11_XSYNC=OFF -DSDL_X11_XTEST=OFF -DSDL_X11_XFIXES=OFF
   -DSDL_X11_XINPUT=OFF` (the runs are headless/`--no-display` anyway, so
   nothing measured depends on those extensions).
3. `game/CMakeLists.txt` requires a **NASM** assembler
   (`asm_funcs_x86_64.asm`); none was installed and the system apt was
   locked by sibling agents for ~an hour. NASM 2.16.01 was obtained by
   `apt-get download nasm` + `dpkg -x` into `round2/tools/` (no system
   install).
4. **Mid-build, the VM was replaced** (runtime restart): the background
   build was killed at ~step 680/1,098 and `/usr/bin/ninja` vanished
   with the old image. Ninja 1.12.1 was fetched from the ninja-build
   GitHub release into `round2/tools/`, the cache's
   `CMAKE_MAKE_PROGRAM` repointed at it — which invalidated most objects,
   so the build effectively restarted and completed from there
   (final session: 4,522 s wall under contention; cumulative wall across
   all sessions ≈ 2.5 h, almost all of it shared-CPU contention with two
   sibling `goalc` builds, not compile difficulty).
5. Final link warning worth recording: `ld: warning:
   asm_funcs_x86_64.asm.o: missing .note.GNU-stack section implies
   executable stack` — upstream's hand-written asm makes the binary
   request an executable stack on modern binutils. Harmless here;
   on a hardened target (3DS included) that class of requirement is
   exactly what a port must design out.

### Binary size (measured)

| Artifact | Bytes | Note |
|---|---|---|
| `out/build/task5/game/gk` as built | **150,218,872** (143.3 MiB) | Release + `-ggdb` debug info, not stripped |
| `gk` stripped (measured via `strip` to a copy) | **6,238,160** (5.95 MiB) | text 6,193,560 + data 35,984 + bss 1,553,232 |
| `game/libruntime.a` | 433,154,642 | static archive incl. debug info — build artefact, not a deployable |
| `common/libcommon.so` | 62,931,600 | also debug-laden; stripped would be a few MiB |
| whole build tree | 1.6 GiB | objects + vendored shared libs (SDL3, curl, fmt, draco, imgui…) |

**The honest deployable number is the stripped one: the entire OpenGOAL
runtime — EE/IOP emulation, renderer, sound, REPL server — is a
~6 MB x86-64 text segment.** For the 3DS question this is the relevant
scale: code size is a non-issue; the runtime's *data* appetite (next
section) is the story.

`gk --version` runs and prints the build revision (`acf0c392`).

## 5.3 Run measurements (no game data anywhere)

Method: Python harness spawning `gk --no-display -g jak1 -v -- -boot`
from the repo root (so `setup_project_path` finds the dev repo),
sampling `/proc/<pid>/status` every 50 ms (`run3-measured.log`,
`run4-emptyiso.log`).

| Measurement | Run 3 (pristine tree) | Run 4 (`out/jak1/iso/` created empty) |
|---|---|---|
| Wall time to exit | **0.48 s** | **0.43 s** |
| Exit | **SIGABRT (signal 6)** | **exit 1 (graceful)** |
| Peak RSS | **200,916 kB (~196 MiB)** | **221,972 kB (~217 MiB)** |
| Peak threads | **10** | **10** |

Boot sequence observed in the log (both runs): CPU check (AVX/AVX2
present; *"AVX2 mode disabled"* — this build was compiled without
`-mavx2` for the runtime, so `main.cpp` forces the non-AVX2 code paths;
a build-flag artefact, not a machine limit) → project path = dev repo →
threads created and initialised in order IOP, DMP, EE-Worker, EE → EE
mmaps main memory at `0x2123000000`, **128.000 MB** → GOAL heap
initialised (**global heap 61.470 MB** inside that mapping) → CD/ISO
init in `ISO_CD` mode → overlord started on the IOP thread with args
`fakeiso`, `SCREEN1.USA` → **wall** (§5.4). Also logged, non-fatally:
`Cubeb init failed` (no audio device in the VM) and, in run 4,
`InitVideo: splash screen not found!` (a warning; the splash is an
iso_data asset).

RSS anatomy: the ~196–217 MiB peak is dominated by the 128 MiB EE
mapping, which `ee_runner` memsets in full at startup (so it is resident,
not just reserved), plus the GOAL heap structures, the runtime's own
~6 MB text + shared libraries, and thread stacks. **Port-relevant
translation:** OpenGOAL's *minimum* footprint before a single byte of
game data loads is already ~200 MB on a 64-bit host — of which 128 MB
is a deliberate design choice (TOOL-sized EE RAM; retail PS2 was
32 MB). A 3DS port budgets from the 32 MB retail figure, not from
anything the PC runtime does; nothing in the PC runtime's memory model
transfers directly.

Thread count in practice: **10 threads** at the wall — main, EE, IOP,
DMP, EE-Worker, plus SDL/cubeb/discord/library threads (the FR3
`Loader` thread only exists when the display/GL path is enabled, so
`--no-display` undercounts by design; with display the code creates it
unconditionally in `GraphicsData`). This matches the code-level model in
§5.1.

## 5.4 THE ISO WALL — exact location, and the one behind it

**Wall 1 (directory):** `game/overlord/common/fake_iso.cpp`,
`fake_iso_FS_Init()` — called by the overlord on the IOP thread during
boot — executes `fs::directory_iterator(<project>/out/jak1/iso)`. The
directory does not exist in a fresh clone, the `ghc::filesystem`
exception is **uncaught**, and the process dies:

```
terminate called after throwing an instance of 'ghc::filesystem::filesystem_error'
  what():  No such file or directory:
         '/home/hatch/workspace/research_notes/jak-deep/downloads/jak-project/out/jak1/iso'
```

→ SIGABRT, 0.48 s after spawn, before any game file is even named.
In the supported workflow this directory is populated by the
extraction/setup step with the ISO's files (8.3 names; the code asserts
`file_name.length() < 16`).

**Wall 2 (first file):** with `out/jak1/iso/` created **empty**, FS_Init
succeeds (0 files registered), the IOP reports `InitIOP OK`, the EE
kernel finishes its C-side init and issues its first DGO load
(`game/kernel/jak1/kscheme.cpp`, `load_and_link_dgo_from_c("kernel", …)`):

```
[Load and Link DGO From C] kernel
[Begin Loading DGO RPC] KERNEL.CGO, 0x36b82c0, 0x3ab82c0, 0x1c1f40
[error] [FAKEISO] failed to find KERNEL  CGO
[error] Kernel version mismatch! Compiled C kernel version is 2.0
        but the goal kernel is 0.0
InitMachine failed
```

→ graceful shutdown, exit 1. **So the first ISO-derived file the
runtime demands is `KERNEL.CGO`** (the GOAL kernel, an original disc
file), and the second would be `GAME.CGO` (kmachine.cpp:615,
`load_and_link_dgo_from_c("game", …)` in the DiskBoot path). Everything
before that point — the entire C++ runtime, EE/IOP emulation, heap,
thread model — runs with **zero** game data; everything after it is
game data all the way down (CGO/DGO files from `out/jak1/iso/`, FR3
files from `out/jak1/fr3/`).

Note for completeness: a sibling agent's `goalc` build left per-file
GOAL objects in `out/jak1/obj/` (`gkernel.o`, `gstring.o`, …) during
this run. They change nothing above: the boot path never reads
`obj/` — DGOs are loaded exclusively through the fake-ISO layer —
and no assembled `KERNEL.CGO`/`GAME.CGO` existed at any point.

## 5.5 What this means for the port investigation

- The runtime is **not** a monolith that needs the game to start: it
  boots, initialises all emulation threads, allocates its memory model
  and reaches a clean, diagnosable stop in under half a second. The
  "ISO mandatory" boundary is a *filesystem scan on the IOP thread*,
  not a deep coupling — consistent with the converter-first strategy:
  everything the 3DS needs can in principle be produced offline, and
  the runtime proves it consumes data through exactly two doors
  (`out/<game>/iso/` for CGO/DGO, `out/<game>/fr3/` for levels).
- The 128 MiB EE RAM + 61.5 MiB GOAL global heap are PC-side choices
  (PS2 TOOL configuration). The retail game's real working set is the
  32 MB EE configuration — Round 1's RAM verdict (fits New 3DS) is
  unaffected, but nobody should quote the PC runtime's ~200 MB RSS as
  evidence about the game's appetite, in either direction.
- The one number that *does* transfer: **stripped runtime text
  ≈ 6 MB** for a full x86-64 reimplementation of the EE/IOP/renderer
  stack. An ARM11 reimplementation of the *subset* a Jak 1 port needs
  (no REPL, no Jak 2/3/X code, no debug GUI) will be smaller. Code
  size is not a constraint on this port; it never was.

## 5.6 Logs and artefacts

All under `~/workspace/research_notes/jak-deep/round2/logs-task5/`:

| File | Contents |
|---|---|
| `configure.log` … `configure4.log` | the four failed configure attempts (hidden preset, SDL XCURSOR, SDL XINPUT, NASM) |
| `configure5.log` | reconfigure after VM replacement (local ninja) |
| `apt.log` | the failed apt attempts (dpkg lock held by sibling agents) |
| `build-gk.log` | full build log, all sessions, ending `BUILD_EXIT=0` (7.7 MB) |
| `run-nodisplay-boot.log` / `run2.log` | first boot attempts (verbose) — the filesystem_error abort |
| `run3-measured.log` | measured run 3 (pristine tree) + harness output in §5.3 |
| `run4-emptyiso.log` | measured run 4 (empty `iso/` dir) — the KERNEL.CGO wall |
| `run1-samples.txt`, `run2-samples.txt` | early /proc samples (wrong-PID artefacts of the pgrep method; superseded by the Python harness, kept for honesty) |

Tools fetched locally (no system installs): `round2/tools/nasm`
(2.16.01, from the Ubuntu .deb), `round2/tools/ninja` (1.12.1, from
the ninja-build GitHub release). Build tree:
`downloads/jak-project/out/build/task5/` (1.6 GiB, includes the
working `gk`). The empty `out/jak1/iso/` directory created for run 4
was removed afterwards; the tree is back to its post-clone state
except for build output and the sibling agent's `out/jak1/obj/`.
