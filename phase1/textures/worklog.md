# Texture lane worklog — Jak 1 New 3DS port, Phase 1 (Spike 2 support)

## Deliverables (this directory)

- `fr3_to_tex.cpp` — standalone FR3→J3DT texture converter (sibling of
  `phase0/tools/fr3_to_j3d.cpp`; does not touch Lane B's files).
- `village1.j3dt` — texture bundle, 2,684,640 B. **Workspace only, never
  pushed** (derived from Nate's own disc).
- `manifest.csv` — per-texture manifest (667 rows).
- `TEXTURE-SPEC.md` — bundle format spec for Lane B.

## Results (village1: 667 textures, 10,994,048 B source RGBA)

| format | count | bytes |
|---|---|---|
| ETC1 | 412 | 1,107,392 |
| ETC1A4 | 220 | 1,397,376 |
| RGB565 (fallback) | 25 | 69,760 |
| RGBA5551 (fallback) | 2 | 32,768 |
| RGBA8 (fallback) | 8 | 26,624 |
| **payload total** | **667** | **2,633,920 (24.0% of source, incl. full mip chains)** |

Fallbacks: 35 textures (5.2%) exceeded the ETC RMSE threshold of 10.0
(per-channel RMSE of the decoded ETC vs source; ≈28 dB PSNR). Worst
offenders are tiny high-frequency textures (8×8 `common` at RMSE 43.4;
several 16×16/32×32 `village1-vis-pris` at 15–19) — the escape working
as designed: bytes instead of mush.

## Build & run

```sh
JAK=~/workspace/research_notes/jak-deep/downloads/jak-project
BL=~/workspace/research_notes/jak-deep/round2/work/build-fast
g++ -std=c++20 -O2 -I$JAK -I$JAK/third-party/fmt/include \
  fr3_to_tex.cpp -o fr3_to_tex -L$BL/common -lcommon -Wl,-rpath,$BL/common
./fr3_to_tex <level.fr3> <out.j3dt> <manifest.csv>   # ~2 min for village1
```

## Findings / walls

1. **Task-brief correction:** the FR3 textures are NOT raw paletted PS2
   CLUT data — the extractor already baked them to RGBA8888
   (`tfrag3::Texture` comment + `LoaderStages.cpp` uploads them as GL
   RGBA directly). The CLUT bake this lane was asked to do had already
   happened upstream; the remaining bake is PS2-alpha normalisation
   (next point) + format conversion. IndexTextures would still need the
   table bake — village1 has zero; the code path exists and is unit-
   consistent with the spec (rule T2).
2. **Channel-order trap (caught by histogram, not by eye):** FR3 words
   are GL `8_8_8_8_REV` — R in the LOW byte, A in the HIGH byte. My
   first run had R↔A swapped and reported 550 "graded-alpha" textures;
   the giveaway was a constant `0x80` byte in the true alpha position.
   True alpha: PS2 GS scale, 128 = opaque, max observed exactly 128;
   437 textures constant-128, 2 binary, 228 graded. Converter normalises
   alpha ×2 → 255 = opaque in the bundle. Both facts are nailed down in
   TEXTURE-SPEC.md §Provenance so Lane B doesn't re-derive them.
3. **ETC1 encoder:** no tex3ds/PVRTexTool/etc1tool/libetc1 exists on
   this VM (checked PATH, /opt/hatch/bin, filesystem search), so per
   the task's option (b) I wrote a per-block encoder in the tool
   (differential + individual modes, both flips, all 8 modifier
   tables). Quality tradeoff stated in the spec; the RMSE escape list
   is the safety net. Round-trip verified: the manifest RMSE is
   computed by decoding the encoder's own output.
4. **Bundle verified independently:** a Python re-parse of
   `village1.j3dt` confirms header totals (2,684,640 B = file size),
   667 × 76 B records, all payload offsets monotonic, 8-aligned and
   in-range, format counts matching the converter's stdout.
5. **Open item for hardware (flagged in spec):** ETC1A4 alpha-block
   byte order is implemented per the documented PICA layout but is
   unconfirmed on hardware — Build 4's first textured frame is the
   check. ETC1 colour path is standard Khronos blocks + the same
   Morton tiling spike2 already uses for its checker texture.
6. Non-power-of-two source dims: none in village1 beyond sub-8 axes
   (e.g. 8×2, 32×4) — all padded to ≥8 / next pow2 with edge clamping,
   recorded per texture in the manifest (`pad_w/pad_h`).
