# J3DT Texture Bundle — Format Spec v1 (for Lane B / renderer integration)

Producer: `fr3_to_tex.cpp` (this directory). Consumer: the citro3d renderer
(Spike 2 / JakP0 Build 4+). This spec is complete enough to wire the bundle
into the renderer without talking to the texture lane.

## Headline numbers (village1, this build)

| | |
|---|---|
| Textures | 667 (FR3 `lev.textures`; 0 IndexTextures in village1) |
| Source size (RGBA8) | 10,994,048 B |
| Bundle payload (all mips) | 2,633,920 B (24.0% of source, 4.18× smaller) |
| Bundle file (`village1.j3dt`) | 2,684,640 B |
| ETC1 | 412 textures, 1,107,392 B |
| ETC1A4 | 220 textures, 1,397,376 B |
| RGB565 (fallback) | 25 textures, 69,760 B |
| RGBA5551 (fallback) | 2 textures, 32,768 B |
| RGBA8 (fallback) | 8 textures, 26,624 B |
| Total fallbacks | **35** (5.2% of textures, 4.8% of payload bytes) |

## Provenance / policy decisions (read before integrating)

1. **FR3 textures are already CLUT-baked.** Upstream `tfrag3::Texture.data`
   is RGBA8888 produced by the extractor from the PS2 tpages/CLUTs — there
   is no palette left to bake at this stage. IndexTextures (none in
   village1) ARE baked through their 256-entry colour table by this tool
   (spec rule T2) and appended after the regular textures.
2. **Word layout is GL `8_8_8_8_REV`:** `R = word & 0xFF`, `G = byte 1`,
   `B = byte 2`, `A = word >> 24`. (Getting this backwards swaps R↔A and
   makes every texture look alpha-graded; the first village1 texture's
   constant `0x80` alpha byte is the tell.)
3. **Alpha is PS2 GS scale in the FR3: 128 = fully opaque** (max value in
   village1 is exactly 128; 437 textures are constant-128). The converter
   normalises alpha ×2, clamped to 255, so in the bundle **255 = opaque**.
   Classification was done on the raw scale: opaque = all 128; binary =
   values ⊆ {0,128}; graded = anything else. Village1: 437 opaque,
   2 binary, 228 graded.
4. **Format policy** (renderer spec §4.5 T1, with the error escape):
   opaque → ETC1; any real alpha → ETC1A4; if the decoded-ETC RMSE
   (per-channel, 0–255, RGB + alpha for A4) exceeds **10.0** the texture
   falls back to RGB565 (opaque), RGBA5551 (binary alpha), or RGBA8
   (graded alpha — 5551's 1-bit alpha cannot hold gradation, so this is
   the one place a 32-bit format is used). RMSE 10.0 ≈ 28 dB PSNR: below
   it ETC1 artefacts are sub-pixel at 400×240; the escapes are the
   predicted smooth/high-frequency cases (worst: an 8×8 `common` texture
   at RMSE 43.4, several 16×16/32×32 `village1-vis-pris` at 15–19).
   Every texture's RMSE and chosen format are in `manifest.csv`.
5. **The ETC1 encoder is ours, and it is simple** (per-4×4 block: both
   flips × {differential 5-5-5, individual 4-4-4} × all 8 modifier
   tables, per-pixel best modifier; no PCA/cluster-fit, no dithering).
   It is weaker than etc2comp/rg-etc1 on noisy blocks — that weakness is
   *measured*, per texture, by the RMSE escape above, so bad blocks cost
   bytes (fallback), not silent quality. Swapping in a better encoder
   later changes only the producer, not this format.

## File layout

All integers little-endian. File = header, record array, then payloads.

### Header (24 bytes)

```c
struct BundleHeader {          // offset  size
  char     magic[4];           //  0      4   "J3DT"
  uint32_t version;            //  4      4   = 1
  uint32_t tex_count;          //  8      4   number of TexRecords
  uint32_t index_tex_count;    // 12      4   how many of tex_count are
                               //             baked IndexTextures (they are
                               //             the LAST records; 0 in village1)
  uint32_t total_bytes;        // 16      4   whole file size
  uint32_t reserved;           // 20      4   = 0
};
```

### Per-texture record (76 bytes, packed, in FR3 texture order)

**Record index `i` is the FR3 texture index** — the same index geometry
draws carry as `tree_tex_id` / `tex_id` in the J3DL geometry bundle.
Lane B can index this array directly with a draw's tex_id.

```c
struct TexRecord {             // offset  size
  uint32_t src_w, src_h;       //  0      8   original FR3 dims
  uint32_t pad_w, pad_h;       //  8      8   level-0 storage dims:
                               //             next_pow2(src), min 8, and
                               //             therefore multiples of 8
  uint32_t format;             // 16      4   TexFmt (below)
  uint32_t flags;              // 20      4   bit0 load_to_pool (FR3 flag,
                               //             spec T4) · bit1 has_alpha ·
                               //             bit2 is_fallback (16/32-bit escape)
  uint32_t mip_levels;         // 24      4   incl. level 0
  uint32_t data_offset;        // 28      4   from file start, 8-aligned
  uint32_t data_bytes;         // 32      4   all mip levels concatenated
  float    rmse;               // 36      4   ETC RMSE that decided format
  uint32_t combo_id;           // 40      4   FR3 combo_id, verbatim
  char     name[32];           // 44     32   debug_tpage_name, NUL-padded
};                             // total 76 bytes
```

### Format enum → citro3d

| value | name | citro3d `GPU_TEXCOLOR` | bytes/px (level 0) |
|---|---|---|---|
| 0 | ETC1 | `GPU_ETC1` | 0.5 |
| 1 | ETC1A4 | `GPU_ETC1A4` | 1.0 |
| 2 | RGB565 | `GPU_RGB565` | 2 |
| 3 | RGBA5551 | `GPU_RGBA5551` | 2 |
| 4 | RGBA8 | `GPU_RGBA8` | 4 |

## Payload layout (per texture, at `data_offset`, length `data_bytes`)

Mip levels stored consecutively, level 0 first, no padding between
levels. Level dims: `w0 = pad_w`, `h0 = pad_h`; each next level
`w = max(1, w/2)`, `h = max(1, h/2)`, stopping after the level where
both dims ≤ 8 (that level is included; `mip_levels` in the record is
authoritative). Each level is *stored* padded to `sw = max(8, w)`
rounded up to a multiple of 8 (same for `sh`) with edge-clamped texels —
for levels ≥ 1 this only matters once a dim drops below 8.

Per-level byte size from stored dims `(sw, sh)`:

- ETC1: `(sw/4) * (sh/4) * 8`
- ETC1A4: `(sw/4) * (sh/4) * 16`
- RGB565 / RGBA5551: `sw * sh * 2`
- RGBA8: `sw * sh * 4`

A loader can walk levels with just the record: start at `data_offset`,
for each level compute its size from the current dims, advance.

### Tiling (PICA-ready, upload verbatim — no on-device transcode)

- **Uncompressed formats (RGB565/RGBA5551/RGBA8):** 8×8 Morton tiling,
  byte-for-byte the layout spike2's `main.c` already writes for its
  checker texture: pixel `(x,y)` lives at element index
  `tileOffset(x, y, sw)` where `tileOffset` interleaves the low 3 bits
  of x/y (Morton within the tile) and adds `((x>>3) + (y>>3)*(sw>>3))*64`.
  RGB565/RGBA5551 elements are little-endian u16
  (`R5 G6 B5` / `R5 G5 B5 A1`, MSB→LSB). RGBA8 elements are 4 bytes in
  PICA memory order **A,B,G,R** (same as the checker's u32 writes).
- **ETC1:** the level is a grid of 4×4 blocks. Blocks are grouped into
  8×8-pixel tiles (2×2 blocks); tiles are in raster (row-major) order;
  blocks within a tile are in Morton order `bx + 2*by` (for a 2×2 grid
  this equals row-major: TL, TR, BL, BR). Each block is a standard
  8-byte ETC1 block (Khronos bit layout, big-endian bit order within
  the block).
- **ETC1A4:** same block tiling as ETC1; each block is 16 bytes =
  **8 bytes alpha first, then the 8-byte ETC1 colour block**. Alpha
  bytes hold 16 4-bit values in the PICA hardware sequence: pixel
  `(x, y)` sits at sequence index `n = x*4 + y` (**column-major**),
  in byte `n/2`, **low nibble if `n` is even, high nibble if odd**
  (equivalently nibble `n` = bits `4n..4n+3` of the little-endian
  alpha u64); decoded alpha = `nibble * 17` (alpha was normalised
  to 0–255 by the converter, §3 above).

> ✅ **Hardware-verification item CLOSED (Dec 4, 2026, Lane F audit +
> Lane G fix):** the original packing (alpha-half first, nibbles
> row-major, high nibble first) was proven WRONG against Azahar's
> hardware-validated PICA decoder and FR3 ground truth — hardware
> decoded shipped alpha as a per-block permutation (transpose +
> adjacent-pair swap), binary witnesses at RMSE 67–103 vs source.
> The converter now packs column-major, low-nibble-first as above,
> and all six bundles were re-issued. Full evidence:
> `etc1a4-alpha-audit.md`; re-issue record: `etc1a4-reissue.md`.
> Colour-only (ETC1) textures were never affected.

## Loading recipe (citro3d)

```c
// per texture i:
C3D_Tex tex;
C3D_TexInit(&tex, rec.pad_w, rec.pad_h, gpu_format(rec.format));
// if your citro3d has C3D_TexInitMipmap, prefer it and copy all levels;
// otherwise copy level 0 only (its size is the level-0 formula above)
// and let the rest of data_bytes go unused for now.
memcpy(tex.data, file_base + rec.data_offset, level0_bytes);
// level k>0 (mipmap path): destination is tex.data + cumulative sizes
// computed with the same per-level size formula on the STORAGE dims
// your C3D_Tex was initialised with — verify against rec.data_bytes.
C3D_TexSetWrap(&tex, GPU_REPEAT, GPU_REPEAT);   // FR3 UVs are pre-scaled
C3D_TexSetFilter(&tex, GPU_LINEAR, GPU_LINEAR); // use _MIP_LINEAR_LINEAR
                                                // once mips are uploaded
C3D_TexBind(0, &tex);
```

Notes: source UVs in the geometry bundle are already in 0..1 tpage
space (converter rule B3 de-scales them), so no per-texture UV rescale
is needed; padding texels are edge-clamped, so sampling slightly
outside `src_w × src_h` inside the padded area smears the edge texel
rather than wrapping garbage. Textures flagged `load_to_pool` are the
dynamic set (spec T4) — for Jak 1 they are resident like everything
else; the flag is preserved for later streaming policy.

## Files

- `fr3_to_tex.cpp` — the converter (build line in `worklog.md`).
- `village1.j3dt` — the bundle. **Workspace only — derived from Nate's
  own disc; never committed to GitHub or anywhere public.**
- `manifest.csv` — per texture: index, name, src/padded dims, format,
  alpha class (0 opaque / 1 binary / 2 graded), RMSE, fallback flag,
  mip levels, output bytes, data offset, load_to_pool, combo_id.
