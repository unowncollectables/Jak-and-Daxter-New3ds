# JAK BUILD 84 — LANE 4: VU1 MICROPROGRAM CENSUS

**Lane:** 4 (research, read-only). **Date:** Dec 10, 2026.
**Purpose:** raw material for the recognition table of the future PS2→3DS
graphics translator, which follows the zero3ds strategy (dossier
`~/workspace/jak-3ds-port/research/zero3ds-comparison.md` §2.1): never run the
VU1 microprograms — recognise each at upload/MSCAL, decode its UNPACK input
into untransformed vertices + a uniform block mirroring VU data-memory
layout, transliterate transform/lighting into PICA vertex shaders, keep our
software interpreter as fallback/oracle.

**Sources read:** game source `~/jak-toolchain/jak-project/goal_src/jak1/`
(VU1 program defines, upload/init code, constants structures), the OpenGOAL
PC renderer `~/jak-toolchain/jak-project/game/graphics/opengl_renderer/`
(the contract reference — including three full **vu2c transcriptions** of VU1
programs shipped in that tree), and our harness's current stream
interpretation `~/workspace/jak-proper-work/phase1/spike2-b83/source/gs_ps2.c`.

---

## 0. How identification works in this engine (read this first)

Every VU1 program is a static GOAL `vu-function` object uploaded by one
shared helper, `dma-buffer-add-vu-function` (`engine/dma/dma-buffer.gc:158`):

- It emits a **ref DMA tag** whose VIF codes are `FLUSHA` (flush-path-3 = 1
  for VU1; `FLUSHE`/0 is the VU0 path) followed by **MPG with imm = the
  block's origin** in VU instruction memory.
- The transfer is chunked at **127 quadwords** per ref; origin advances by
  `2 × qwc` per chunk. MPG's `num` field counts 64-bit units = **VU
  instructions**, so a program's total instruction count is directly
  recoverable from the stream as Σ MPG num across its chunks.
- **Every VU1 block in the tree is defined with no `:origin`** (default 0;
  the only explicit origin anywhere is a VU0 block at 0). All programs load
  at VU address **0** and evict each other — at any MSCAL, the resident
  program is *the last MPG upload in stream order*. Recognition state must
  track uploads sequentially, exactly as in zero3ds.
- `vu-function` `:length` is in **instructions** (8-byte units) and
  `:qlength` in quadwords (⌈length/2⌉) — verified arithmetically at every
  define site where both survive (tie-near 1784/892, shadow 740/370,
  ocean-mid 1175/588, …).

### The one structural caveat that shapes our recognition design

In the OpenGOAL source, most `vu-function` bodies are **stripped
placeholders** (`:length #x0 :qlength #x0` — the decomp never carried the
microcode; comments at several define sites preserve the retail lengths).
Worse for stream-side recognition: `dma-buffer-add-vu-function` contains
`(qlen (#if PC_PORT 0 (-> vu-func qlength)))` with the comment *"we rely on
the vu functions being empty on pc"* — **in a PC_PORT build (which is what
our recompiled game is), the MPG upload carries num = 0 and no payload at
all.** Consequences:

1. On a **retail PS2 stream**, recognition-by-size works for the seven
   programs whose lengths survive (all seven are mutually distinct — §3).
2. In **our own stream**, there is no payload to size or hash. Recognition
   must key on the *surrounding signature*: which bucket is open, the empty
   FLUSHA+MPG at origin 0, the renderer's characteristic constants UNPACK
   that immediately follows (each renderer has a distinct address/format —
   tabulated per program below), and the MSCAL entry pattern.
3. Alternatively the coordinator may choose to **restore real vu-function
   data in our build** (we own the build; the retail microcode is
   extractable — §6). That is a build-side decision, flagged, not assumed.

### What our harness sees today

`gs_ps2.c` (B83) treats the VU1 stream as bookkeeping only: MPG (VIF cmd
0x4A) is skipped (`vif.skip_words = num × 2`, counted in `vif_mpg`), MSCAL /
MSCALF / MSCNT (0x14/0x15/0x17) are counted (`vif_mscal`), UNPACK is counted
and skipped. **The VU1 never executes**, so the only GIF output that exists
to rasterise is what EE code emits via DIRECT — font/HUD text, sky-tng
quads, GS-set clears. That is exactly consistent with the B83 gate evidence
(HUD text draws, no 3D world). The translator is what changes this.

---

## 1. Census table — the VU1 programs

**12 VU1 programs are actually uploaded** in Jak 1, plus 1 defined-but-dead
block (old sky). All upload at origin 0 via `dma-buffer-add-vu-function`
with flush-path-3 = 1 (FLUSHA), once per bucket-init per frame (programs are
re-uploaded every frame, not cached resident).

| # | Program (block symbol) | Renderer class | Instructions | Quadwords | Source define | Upload site |
|---|---|---|---|---|---|---|
| 1 | `ocean-mid-block` | ocean mid/far | **1175** | 588 | `gfx/ocean/ocean-mid.gc:11` | `ocean-mid.gc:816` |
| 2 | `tfrag-vu1-block` | tfrag (terrain) | stripped | stripped | `gfx/tfrag/tfrag.gc:150` | `tfrag.gc:342` |
| 3 | `tnear-vu1-block` | tfrag-near | stripped | stripped | `gfx/tfrag/tfrag-near.gc:8` | `tfrag.gc:413` |
| 4 | `tie-vu1-block` | tie (instanced statics) | **993** ("was") | 497 | `gfx/tie/tie.gc:227` | `tie.gc:308` |
| 5 | `tie-near-vu1-block` | tie-near (clipping) | **1784** | 892 | `gfx/tie/tie-near.gc:34` | via tie-near init (`tie-near.gc`) |
| 6 | `shrub-vu1-block` | shrubbery | **618** | 309 | `gfx/shrub/shrubbery.gc:168` | `shrubbery.gc:247` |
| 7 | `merc-vu1-block` | merc (skinned models) | stripped | stripped | `gfx/merc/merc-vu1.gc:7` | `merc.gc:274` (helper `:255`) |
| 8 | `generic-vu1-block` | generic (catch-all) | stripped | stripped | `gfx/generic/generic-vu1.gc:9` | `generic-vu1.gc:48` |
| 9 | `sprite-vu1-block` | sprite (2D/3D particles) | stripped | stripped | `gfx/sprite/sprite.gc:322` | `sprite.gc:736` |
| 10 | `sprite-distort-vu1-block` | sprite distort | stripped | stripped | `gfx/sprite/sprite-distort.gc:93` | `sprite-distort.gc:134` |
| 11 | `ocean-texture-vu1-block` | ocean texture gen | **146** | 73 | `gfx/ocean/ocean-texture.gc:75` | `ocean-texture.gc:189` |
| 12 | `ocean-near-block` | ocean near | **988** | 494 | `gfx/ocean/ocean-near.gc:8` | `ocean-near.gc:539` |
| 13 | `shadow-vu1-block` | shadow | **740** | 370 | `gfx/shadow/shadow-vu1.gc:90` | `shadow-vu1.gc:168` |
| — | `sky-vu1-block` | old sky — **DEAD** | — | — | `gfx/sky/sky.gc:84` | **never uploaded** (grep: define site only) |

Not VU1 (for the avoidance of doubt): six **VU0** blocks ride the same
helper with flush-path-3 = 0 — `generic-vu0-block`, `mercneric-vu0-block`
(generic-merc skinning assist), `bones-vu0-block`, `shadow-vu0-block`,
`ocean-vu0-block`, `collide-vu0-block`. VU0 runs in EE macro mode inside
recompiled game code; the translator does not need them and they must not
be mistaken for VU1 census entries.

Also not VU1, and important for the translator's DIRECT path: **sky**
(shipping renderer is sky-tng — EE-built DIRECT GIF quads drawing a
previous-frame-generated sky texture, `gfx/sky/sky-tng.gc`; plus a
screen-gradient fallback in `engine/draw/drawable.gc:809`), **depth-cue**
(fullscreen GS-set/DIRECT pass, `gfx/depth-cue.gc` — no VU code despite
having a renderer-mask bit), **font / HUD / subtitle / progress menu**
(DIRECT GIF). The old-sky comment in `sky.gc` is explicit: *"this stuff
seems to only be used by the 'old' sky renderer, which is never used."*

---

## 2. Per-program contracts

Bucket ids below are the Jak 1 `bucket-id` enum (mirrored in PC
`buckets.h`); bucket order is stream order within a frame.

### 2.1 tfrag — `tfrag-vu1-block`
- **Buckets:** TFRAG_TEX/TFRAG (6, 13), TFRAG_TRANS (32, 39), TFRAG_DIRT
  (34, 41), TFRAG_ICE (36, 43) — one program, four data flavours (§4).
- **Identification signature (our stream):** bucket init = a DIRECT-2 packet
  (the PC renderer's `looks_like_tfrag_init`: vif0 NOP + vif1 DIRECT imm 2),
  then MPG, then constants.
- **Constants / uniform block:** three UNPACK V4-32 uploads in
  `tfrag.gc` — at VU data addr **5**, **0x14d (333)**, and **0x290 (656)**;
  the last is `add-tfrag-data`: 14 quadwords of `tfrag-data` built by
  `tfrag-data-setup` from `*math-camera*` (camera-temp matrix, fog
  pfog0/min/max, hvdf-off, hmge scales, embedded GIF tags).
- **Entry points:** MSCAL **0** after each constants upload
  (`add-tfrag-data`, `tfrag.gc:258`); thereafter the level's own tfrag DMA
  chains (stored in level data, ref'd in, STCYCL-led — the PC renderer's
  `looks_like_tfragment_dma` keys on STCYCL) feed fragment batches to the
  resident program.
- **Input:** untransformed fragment vertices from level tfrag data
  (positions, ST, per-vertex time-of-day colour indices), culled per
  draw-node by EE code before upload.
- **Output:** GIF tri-strips, regs ST / RGBAQ / XYZF2 (per the constants'
  giftags), transformed + fogged.
- **PC treatment:** `background/TFragment.cpp` (+ tfrag3 loader format):
  geometry is pre-converted offline to the tfrag3 format at level load;
  `shaders/tfrag3.vert` does camera transform + fog — the transliteration
  reference. Tree kinds include a NEAR kind handled by the same renderer.

### 2.2 tfrag-near — `tnear-vu1-block`
- **Buckets:** TFRAG_NEAR (7, 14). Uploaded inside the tfrag bucket family
  (`tfrag.gc:413`), after the regular tfrag program in the same init flow.
- **Contract:** same constants family as tfrag; the near variant adds
  guard-band clipping for fragments crossing the near plane (the reason a
  separate program exists). Entry MSCAL 0 pattern as tfrag.
- **PC treatment:** TFragment with the NEAR tree kind; no separate PC
  renderer. **Conflation risk: high in our zero-length stream** — separated
  from tfrag only by bucket id and upload order (§4).

### 2.3 tie — `tie-vu1-block` (993 instr)
- **Buckets:** TIE (9, 16); also routed through generic in
  GENERIC_TFRAG_TEX buckets (11, 18) via the generic program instead (§4).
- **Constants / uniform block:** `tie-near-consts`-shaped block (adgif,
  strgif = tri-strip giftag ST/RGBAQ/XYZF2 with IIP/TME/FGE, fangif =
  tri-fan, hvdfoffs, invhscale, guard, atest pair). Per-frame **time-of-day
  colour palette: 128 entries uploaded as UNPACK V4-8** (tie-work
  `upload-palette-1`: num 0x80; the imm 0x4346 packs STMOD/address bits —
  raw address bits need care when decoding) plus per-instance colours
  (UNPACK V4-8 in `upload-color-*` templates, `gfx/tie/tie-work.gc`).
- **Entry points:** MSCALF **8** and MSCALF **4** in `tie.gc` (:340, :398 —
  init/draw phases); MSCAL **0** in the tie-work colour-upload templates
  (their vif1 is rewritten by EE prototype-drawing code, so the source
  imm-0 is a floor, not a guarantee — §6).
- **Input:** prototype geometry (level data, ref DMA chains in tie-work
  templates: upload-model / upload-palette / upload-color) + one matrix
  per visible instance + wind data for the wind/envmap categories.
- **Output:** GIF tri-strips and tri-fans of transformed, ToD-lit
  instances.
- **PC treatment:** `background/Tie3.cpp`; shaders `etie` (envmap),
  `tie_wind`, `tfrag3` base. Time-of-day colours are computed on the CPU
  (`TIME_OF_DAY_COLOR_COUNT` palette interpolation) — on PC the palette
  upload is consumed as data, not executed.


### 2.4 tie-near — `tie-near-vu1-block` (1784 instr — largest known)
- **Buckets:** TIE_NEAR (8, 15). Constants type `tie-near-consts`
  (`tie-near.gc:20-31`): extra/gifbufs/clrbufs quadwords, adgif, strgif
  (tri-strip), fangif (tri-fan), hvdfoffs, invhscale, guard, atest pair
  (transparent vs default alpha-test values set in `tie-near-init-consts`).
- **Contract:** tie's instanced contract plus full near-plane clipping —
  nearly double the code of plain tie, which is the size signature that
  separates the two on a retail stream.
- **PC treatment:** Tie3 near category (same renderer/shaders as tie).

### 2.5 shrub — `shrub-vu1-block` (618 instr)
- **Buckets:** SHRUB_TEX/NORMAL/BILLBOARD/TRANS/GENERIC (19-30, two level
  slots) — one program, several modes.
- **Init signature:** upload (`shrub-do-init-frame`, `shrubbery.gc:247`),
  then constants UNPACK **V4-32 × 3 quadwords at VU addr 0**
  (`shrub-upload-view-data`: texture giftag, fog-0/fog-1/fog-min/fog-max,
  VU buffer pointers), then **MSCALF 0** (init).
- **Entry points:** MSCAL **0xa (10)** per instance group — the
  `mscal-tmpl`/`mscalf-tmpl` templates baked into `*shrub-work*`
  (`gfx/shrub/shrub-work.gc`); MSCAL **0x11 (17)** / **0x15 (21)** selected
  by a mode argument in `shrubbery.gc` (~:337-350, the second draw phase).
- **Input:** per-instance data built on EE into shrub-work templates:
  perspective matrix from `shrub-make-perspective-matrix` (camera-temp
  with the w-row scaled by 1/pfog0 and hvdf-off folded in — i.e. fog is
  baked into the matrix the program receives), prototype geometry + STQ
  data from level shrubbery objects.
- **Output:** GIF strips (billboards as fans via `billboard-tmpl`).
- **PC treatment:** `background/Shrub.cpp`, `shaders/shrub.vert`; ToD
  colours on CPU as with tie.

### 2.6 merc — `merc-vu1-block` (size stripped)
- **Buckets:** MERC_TFRAG_TEX (10, 17), MERC_AFTER_ALPHA (45),
  MERC_PRIS (49, 52), MERC_EYES_AFTER_PRIS (54), MERC_AFTER_PRIS (55),
  MERC_WATER (58, 61) — the same program serves every foreground phase.
- **Upload:** `merc-vu1-add-vu-function` (`merc.gc:255`, flush 1) once per
  merc bucket init; **entry MSCAL 0 per fragment** (`merc.gc:306`).
- **Input:** per-fragment vertex data from the model's merc-ctrl
  (positions, normals, ST, matrix/bone indices), the effect's bone
  matrices, and the foreground light group (directional + ambient from
  mood/time-of-day; at title, the dedicated `title-light-group`,
  `levels/title/title-obs.gc:425`). Fragmentation is dictated by VU
  data-memory fit — the PC renderer notes fragments "correspond to how
  much data can be uploaded to VU1 memory."
- **Output:** GIF tri-strips ST/RGBAQ/XYZF2, skinned + lit + fogged.
- **PC treatment:** `foreground/Merc2.cpp` — deliberately *not* a stream
  transliteration: models are pre-converted to FR3 files at load, skinning
  is done on CPU, `shaders/merc2.vert` finishes the transform. Eyes are a
  merc effect with a dedicated `EyeRenderer`. **For our translator the
  stream contract above (not Merc2's file contract) is the input spec;**
  Merc2 + `merc2.vert` remain the math reference.

### 2.7 generic — `generic-vu1-block` (size stripped)
- **Buckets:** GENERIC_TFRAG_TEX (11, 18), GENERIC_ALPHA (46),
  GENERIC_PRIS (50, 53, 56), GENERIC_WATER (59, 62), SHRUB_GENERIC
  (24, 30).
- **Constants signature:** `generic-add-constants` — UNPACK **V4-32 × 10
  quadwords at VU addr 0x381 (897)** of `generic-constants`
  (`generic-vu1.gc`, `generic-vu1-h.gc`): fog vector (pfog0, fog-min,
  fog-max, 3071.0), adgif tag, giftag (tri-strip, ST/RGBAQ/XYZF2, ABE set
  per bucket), hvdf-offset, hmge-scale, invh-scale, guard.
- **Entry points:** MSCALF **0** at bucket init (`generic-vu1.gc:97`);
  **per work item MSCAL 6** — the `mscal-tag #x14000006` constant in
  `generic-effect.gc:59`, whose low bits are patched per item type
  (`generic-tie.gc:75-76`).
- **Input:** the EE-built generic work buffer: `gsf-vertex` strips
  (xyz/ST/RGBA + fx-vertex variant) with interleaved adgif packets
  (`generic-h.gc`: gsf-header, generic-frag, generic-strip). Producers:
  generic-tie, generic-merc, generic-effect (ripples, warps, misc
  foreground), i.e. **anything that didn't fit a dedicated renderer**.
- **Output:** GIF tri-strips.
- **PC treatment:** `foreground/Generic2*.cpp` — `Generic2_Build` parses
  the EE generic buffer into verts/indices/adgifs; `shaders/generic.vert`.
  This is the closest PC analogue to the translator's generic case:
  parse the work buffer, don't emulate.

### 2.8 sprite — `sprite-vu1-block` (size stripped)
- **Bucket:** SPRITE (66) — but the bucket hosts **two programs in
  sequence** (§2.9 runs first).
- **Frame signature:** upload (`sprite.gc:736`), `sprite-add-frame-data`
  (frame constants incl. sprite-2d/3d giftags), **MSCALF 0** (init), then
  VIF BASE 0 / OFFSET 400 — the program double-buffers sprite batches at
  VU data addresses 0 and 400.
- **Entry points:** 2D chunks — MSCAL **3** for the first chunk of a group,
  MSCAL **109** for continuation chunks (`sprite-add-2d-chunk`'s
  `mscal-addr` parameter, chunks of 48 sprites); 3D chunks — MSCAL **211
  (0xd3)** (two call sites, `sprite.gc:628` and `:699` — the 3D-chunk and
  fake-shadow-chunk paths).
- **Input:** chunked UNPACK **V4-32 with STCYCL 4,4** — a 1-quadword header
  (sprite count) at `SpriteDataMem::Header`, then per-sprite records (2D:
  screen pos/size/UV/colour; 3D: oriented quads in world space), ≤48 per
  chunk call.
- **Output:** GIF quads emitted as tri-strips (ST/RGBAQ/XYZF2), 2D in
  screen space, 3D transformed by the matrix data uploaded per group
  (`sprite-add-matrix-data`); group 1 = screen-space sprites.
- **PC treatment:** `sprite/Sprite3.cpp` — its
  `process_sprite_chunk_header` *verifies* the UNPACK V4-32/STCYCL 4,4
  signature in-stream, the exact recognition pattern to copy; shaders
  `sprite_3d`/`sprite3_3d`. Glow is a separate PC renderer
  (`Sprite3_Glow`) fed from the same bucket data.

### 2.9 sprite-distort — `sprite-distort-vu1-block` (size stripped)
- **Bucket:** SPRITE (66), executed **before** the sprite program upload
  (`sprite-draw` calls `sprite-init-distorter`/`sprite-draw-distorters`
  first).
- **Constants signature:** UNPACK **V4-32 × 0x8b (139) quadwords at VU
  addr 0x160 (352)** — distortion tables built by
  `sprite-distorter-generate-tables`.
- **Entry points:** MSCALF **0** per distorter group (two call sites,
  `sprite-distort.gc:251` and `:288`).
- **Input:** per-distorter vertex grids — UNPACK V4-32 at computed VU addr
  `512 + 3×idx`, count `3×n`, plus a 1-quadword upload at 0x1ff.
- **Output:** GIF textured strips that sample the framebuffer (screen-space
  refraction sprites).
- **PC treatment:** `sprite/Sprite3_Distort.cpp`, `sprite_distort`
  shaders.

### 2.10 ocean-texture — `ocean-texture-vu1-block` (146 instr)
- **Bucket:** none of its own — runs inside the ocean/texture phase to
  *generate* the ocean surface texture in GS memory.
- **Constants signature:** 7 quadwords of `ocean-texture-constants`:
  giftag (tri-strip, nloop 0x42, ST/RGBAQ/XYZ2), VU buffer/dest address
  vectors (384/583 → 782/881), start/offsets/constants vectors, camera
  normal from `*math-camera*` inv-camera-rot.
- **Entry points:** MSCALF **0**, **2**, **4** — three phases
  (`ocean-texture.gc:156/165/174`).
- **Output:** GIF strips drawn into a GS texture buffer, not the screen.
- **PC treatment:** `ocean/OceanTexture_PC.cpp` (recomputed on PC);
  `OceanTexture.cpp` holds the shared logic.

### 2.11 ocean-mid — `ocean-mid-block` (1175 instr)
- **Bucket:** OCEAN_MID_AND_FAR (4) — **second bucket of the frame**.
- **Constants:** `ocean-mid-constants` (`ocean-mid-setup-constants`):
  hmge-scale, inv-hmge-scale, hvdf-offset from math-camera, drw-fan giftag
  variants.
- **Entry points** (all via `ocean-mid-add-call`, `ocean-mid.gc:403`):
  **0** = init (`:827`); **46** and **73** = draw phases (`:867`, `:862`);
  **107 vs 275** = two draw variants selected by a boolean (`:599`);
  `ocean-mid-add-call-flush` (MSCALF) **41** and **43** = flush/finish
  calls (`:894-898`).
- **Input:** ocean heightfield data + `ocean-mid-indices`/mask tables
  (which grid cells are water, per level ocean map) uploaded from EE;
  camera constants per frame.
- **Output:** GIF tri-fans/strips — the mid/far ocean surface.
- **PC treatment:** `ocean/OceanMid.cpp` dispatches on the MSCAL immediate
  to **`ocean/OceanMid_PS2.cpp` — a complete vu2c transcription of this
  program** (`run_callNN_vu2c`). This file is the single best
  transliteration oracle in the tree: it *is* the microprogram, in C++,
  with VU data-memory addresses preserved.

### 2.12 ocean-near — `ocean-near-block` (988 instr)
- **Bucket:** OCEAN_NEAR (63).
- **Entry points:** **0** and **39** only — proven by the PC dispatch
  switch (`OceanNear.cpp`: `case 0`, `case 39` →
  `run_call0_vu2c`/`run_call39_vu2c`).
- **Input:** near-shore vertex grid generated on EE each frame
  (`ocean-generate-verts` over `*ocean-heights*` interp) and uploaded; the
  transcription shows the program reading VU data addresses ~531-975
  (constants at 951-956: five vectors loaded first in call 0).
- **Output:** GIF strips — near ocean with animated waves.
- **PC treatment:** `ocean/OceanNear_PS2.cpp`, another complete vu2c
  transcription (Jak 1 variants at file lines 3 and 113; Jak 2 variants
  follow in the same file — do not confuse them).

### 2.13 shadow — `shadow-vu1-block` (740 instr)
- **Bucket:** SHADOW (47).
- **Constants signature:** `shadow-vu1-add-constants` — UNPACK **V4-32 ×
  13 quadwords at VU addr 0x370 (880)** of `shadow-vu1-constants`:
  hmgescale, invhscale, texoffset, texscale, hvdfoff, fog, 2 colours,
  adgif/texflush/flush commands, tri + quad giftags (both **tri-fan**,
  RGBAQ/ST/XYZF2).
- **Entry point:** MSCALF **0xa (10)** — the only entry (`shadow-vu1.gc:174`,
  right after the constants upload at `:168`).
- **Input:** shadow volume geometry built on EE by `shadow-cpu` (which
  itself uses the VU0 shadow block) per shadow-casting model, uploaded
  per shadow.
- **Output:** GIF tri-fans/quads rendered into the shadow texture buffer.
- **PC treatment:** `Shadow2.cpp` (CPU geometry, `shadow2` shaders);
  `Shadow_PS2.cpp` is a third vu2c transcription kept as reference.

---

## 3. Identification summary (the recognition table seed)

Retail-stream key = total MPG instruction count at origin 0 (all distinct):

| Instructions | Program |
|---|---|
| 146 | ocean-texture |
| 618 | shrub |
| 740 | shadow |
| 988 | ocean-near |
| 993 | tie |
| 1175 | ocean-mid |
| 1784 | tie-near |
| ? | tfrag, tfrag-near, generic, merc, sprite, sprite-distort (stripped) |

Our-stream key (zero-length MPG) = bucket + post-MPG signature:

| Program | Signature after the empty MPG |
|---|---|
| tfrag | DIRECT-2 init packet precedes; UNPACK V4-32 @5 / @333 / @656 (14 qw last) |
| generic | UNPACK V4-32 ×10 @897 |
| shadow | UNPACK V4-32 ×13 @880, then MSCALF 10 |
| shrub | UNPACK V4-32 ×3 @0, then MSCALF 0 |
| sprite-distort | UNPACK V4-32 ×139 @352 |
| sprite | frame-data upload, MSCALF 0, then BASE 0 / OFFSET 400 |
| merc | per-bucket upload via merc init; MSCAL 0 per fragment |
| ocean-texture | 7-qw constants; MSCALF 0/2/4 sequence |
| ocean-mid / ocean-near | ocean bucket context; MSCAL imm ∈ {0,41,43,46,73,107,275} / {0,39} |
| tie / tie-near | TIE vs TIE_NEAR bucket; V4-8 palette upload (128 entries) |

---

## 4. Data-driven variants — same code, different data (do not conflate)

1. **tfrag program × 4 flavours:** normal / trans / dirt / ice buckets run
   the *same* program; the difference is bucket context and texture state.
   Recognition-by-program is correct; output interpretation must carry the
   bucket flavour.
2. **tie vs tie-near:** *different* programs with near-identical data
   contracts. Retail sizes separate them trivially (993 vs 1784); in our
   zero-length stream only the bucket (TIE vs TIE_NEAR) and upload order
   do. This is the census's sharpest conflation risk.
3. **tfrag vs tfrag-near:** same relationship, and both sizes are stripped
   — even a retail stream cannot separate them by size until §6 is done;
   bucket id can.
4. **generic program × many contracts:** generic-tie, generic-merc and
   generic-effect data all run on the one generic program. Dispatch must
   follow the generic work buffer's own item structure, not the program
   identity. Conversely **merc models arrive via two programs**: the merc
   program in MERC buckets, the generic program in GENERIC_PRIS /
   GENERIC_WATER buckets. Model identity ≠ program identity.
5. **shrub program × modes:** normal / trans / billboard / generic buckets
   share the program; entries 0xa vs 0x11 vs 0x15 and the billboard
   template carry the mode.
6. **sprite bucket × 2 programs:** distort uploads and runs *before* the
   sprite program in the same bucket. Recognition is per-upload, never
   per-bucket.
7. **ocean-mid entries 107 vs 275:** one program, two draw variants chosen
   by an EE-side flag — entry-point recognition must include both.
8. **sprite 2D entries 3 vs 109:** first-chunk vs continuation of the same
   2D path — a recogniser that only knows 3 will drop every sprite group
   larger than 48.
9. **Level-slot duplication:** almost every background program runs twice
   per frame (level 0 and level 1 slots) with different level data. Same
   program, same entries — the uniform block differs (level mood/itimes).

---

## 5. Title-screen path — translator's first recognition targets

Boot state (evidence: `engine/level/level-info.gc`): the game initialises
to continue point **"title-start"** in the dedicated `title` level
(index 24), whose load info is: lev0 = title (display `special`), **lev1 =
village1**, mood = `*village1-mood*`, music village1, `:sky #f` and
`:ocean #f` *for the title level itself* — but village1's own entry has
`:sky #t` and `:ocean '*ocean-map-village1*`, and village1 is the visible
backdrop world. The title screen is therefore: **Sandover Village rendered
live behind the menu**, with a dedicated `logo` process (skeletal model,
`*logo-sg*`, `levels/title/title-obs.gc:43`) lit by a dedicated
`title-light-group`.

Per frame at title, in bucket (stream) order:

| Priority | Target | Why / evidence |
|---|---|---|
| 0 (not VU1) | sky-tng DIRECT quads + gradient fallback | Bucket 3 SKY_DRAW; village1 `:sky #t`, `*time-of-day-context* sky` path in `drawable.gc:824`. First pixels of the backdrop, but **no VU1** — belongs to the translator's DIRECT path, already partially exercised by our harness. |
| **1** | **ocean-mid** (entries 0, 46/73, 107/275, flush 41/43) | Bucket 4 OCEAN_MID_AND_FAR — the *first VU1 program in the frame*. village1 has a real ocean map and the title camera (level-info title-start camera-trans) overlooks the bay. Ocean-near (bucket 63) is a far-camera no-op here. |
| **2** | **tfrag** (village1, level-1 slot buckets) | The village terrain itself; the backdrop's bulk geometry. |
| **3** | **tie** (village1 instances: huts, trees, structures) | Same slot family, immediately after tfrag. tie-near joins only if instances cross the near plane at the title camera distance — unlikely but unproven. |
| **4** | **shrub** (village1 foliage) | SHRUB buckets follow tie in the level slot. |
| **5** | **merc** (the logo) | The `logo` process-drawable is a merc skelgroup — the title screen's centrepiece is a merc draw, lit by `title-light-group`. Whether the player target (Jak) is also spawned/drawn at title-start is indeterminate from source (§6) — if he is, he is the same program. |
| 6 | sprite | Ambient village1 particles (sparticle emitters) are plausible at title; per-emitter, not provable from source alone. |
| 7 | generic | The progress menu itself is font = DIRECT (no VU1). Generic fires only if a foreground effect producer runs at title — none identified in source. |
| — | shadow, ocean-near, ocean-texture, sprite-distort, tfrag-near | No title-path evidence: shadows need casters in range, near-ocean needs a near camera, ocean-texture generation is a level-load/first-frame affair for village1's ocean (may fire during the boot load rather than per title frame — worth one stream check). |

**First-recognition-target order for the translator: ocean-mid → tfrag →
tie → shrub → merc (logo)**, with the sky-tng DIRECT path in parallel
(priority 0, not a VU1 target). This is also a friendly order: ocean-mid is
the one title-path program with a complete vu2c transcription already in
the tree to transliterate from.

---

## 6. Indeterminate from source alone — and what settles each

1. **Instruction counts (and bytes) of the 6 stripped programs** — tfrag,
   tfrag-near, generic, merc, sprite, sprite-distort. The GOAL source
   carries `:length #x0` placeholders; nothing in the tree recovers them.
   *Settles it:* extract the `vu-function` objects from the **retail**
   ENGINE.CGO / GAME.CGO in Nate's BYO disc data (the blocks are static
   objects in those compiled files), or dump one frame's MPG payloads from
   PCSX2 / real hardware. The same extraction yields the actual microcode
   bytes — the transliteration source for the 9 programs that have no
   vu2c transcription.
2. **Whether our own build's stream really carries zero-length MPGs.**
   Inferred from the `PC_PORT` conditional in
   `dma-buffer-add-vu-function`; our build's exact defines were not
   re-verified in this lane. *Settles it:* one recorded frame from the B83
   harness with MPG num logged (gs_ps2.c already counts MPG events — it
   needs the num field logged), or a grep of the build's goalc flags.
3. **tie's full entry set.** The tie-work templates' MSCAL vif1 words are
   rewritten by EE prototype-drawing code (partly asm), so source-level
   imm values (0 in templates; 4 and 8 in tie.gc) are a floor.
   *Settles it:* a stream capture of a tie-heavy frame, or reading the
   prototype draw asm in `engine/draw/drawable` + tie EE code paths.
4. **Whether Jak (target) is drawn at the title screen**, and which
   ambient sprite emitters are live there. *Settles it:* one title-screen
   stream capture from our harness (bucket census per frame) — cheap, and
   it simultaneously verifies the whole §5 priority order empirically.
5. **Exact VU data-memory layouts** (the uniform-block maps) for the 9
   non-transcribed programs. Source gives constants blocks and upload
   addresses (tabulated above) but not the programs' internal buffer
   partitioning (e.g. sprite's is partially known: header + double buffer
   at 0/400; ocean-near's is visible in its transcription: buffers around
   531-975). *Settles it:* the extracted microcode (item 1) read against
   the upload signatures — the layouts are recoverable from the code's own
   load/store addresses, as the vu2c files demonstrate.
6. **Retail origin fields.** All defines omit `:origin` (default 0) and
   all observed MSCAL entries are consistent with origin 0, but the
   retail objects' origin fields are part of the stripped data.
   *Settles it:* the same CGO extraction (item 1). Risk if wrong is low:
   a non-zero origin would show up as MPG imm ≠ 0 in any retail capture.

---

## 7. Census size — headline numbers

- **12 VU1 programs uploaded** (+1 dead define, old sky), **7 with known
  instruction counts** (146 / 618 / 740 / 988 / 993 / 1175 / 1784 — all
  distinct), **6 stripped** (tfrag, tfrag-near, generic, merc, sprite,
  sprite-distort).
- **Entry points catalogued:** ocean-mid 7 (0, 41, 43, 46, 73, 107, 275);
  ocean-near 2 (0, 39); ocean-texture 3 (0, 2, 4); shadow 1 (10); shrub 4
  (0, 0xa, 0x11, 0x15); sprite 4 (0, 3, 109, 211); sprite-distort 1 (0);
  generic 2 (0, 6); merc 1 (0); tie ≥3 (0, 4, 8); tfrag/tfrag-near 1 each
  (0).
- **Title path (§5):** ocean-mid first, then tfrag, tie, shrub, merc
  (logo); sky is DIRECT, not VU1.
