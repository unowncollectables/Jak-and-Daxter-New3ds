# ETC1A4 alpha byte-order audit — Lane F, night shift 1 (Dec 4, 2026)

**VERDICT: SWAPPED.** The converter's ETC1A4 alpha packing does not match
the PICA200's hardware alpha layout. Every ETC1A4 texture shipped to date
has its alpha permuted inside each 4×4 block (transpose + adjacent-pair
swap — mechanism proven byte-exact below). Colour (ETC1) is unaffected.
Analysis only: nothing was modified or re-issued tonight; fix + bundle
re-issue is a convergence item.

This closes the question carried on the Build 5/8/9/10/11/13/16 cards:
Nate's future eyes answer is no longer needed to decide — the data and
the hardware spec agree. (His eyes can still confirm the *fix* once it
ships: fades and foliage cutouts should visibly clean up.)

## 1. What the converter does today

`phase1/textures/fr3_to_tex.cpp`, `encode_level()`, ETC1A4 branch
(lines ~481–488; applied identically at every mip level):

- Per 4×4 block: 8 alpha bytes first, then the 8-byte ETC1 colour block.
  (This part — alpha half first — is correct.)
- Alpha byte `i/2` packs source pixels `i` and `i+1`, where `i` is the
  **row-major** pixel index (`i = y*4 + x`), the even pixel in the
  **high** nibble, the odd pixel in the **low** nibble:
  `dst[i/2] = (hi << 4) | lo` with `hi = ablk[i] >> 4`.
- Source alpha itself is handled correctly upstream of the packing:
  FR3 word = GL `8_8_8_8_REV`, `A = word >> 24`, PS2 GS scale
  normalised `min(255, raw*2)`, quantised `>> 4`. The intended decode
  of the shipped bytes reproduces the FR3 source alpha exactly on the
  binary witnesses (100.0% pixel-exact, RMSE 0.0 — §3), so the *only*
  defect is the nibble placement below.

## 2. What the hardware actually expects

Azahar/Citra's hardware-validated PICA texture decoder
(`src/video_core/texture/texture_decode.cpp`, ETC1A4 case — the same
semantics real PICA200 silicon implements, and what citro3d's
`GPU_ETC1A4` upload is decoded by):

```cpp
u64_le packed_alpha;  // the 8 alpha bytes, little-endian
alpha = Convert4To8((packed_alpha >> (4 * (x * 4 + y))) & 0xF);
```

i.e. the nibble for pixel `(x, y)` sits at sequence index
**`n = x*4 + y` (column-major)**, and nibble `n` occupies bits
`4n..4n+3` of the little-endian u64 — so within each byte, the **even
sequence index is the LOW nibble**, the odd index the HIGH nibble.

Versus the converter, that is wrong in two compounding ways:

1. **Transpose:** hardware sequence index is `x*4 + y`; converter wrote
   row-major `y*4 + x`.
2. **Nibble polarity / pairing:** hardware reads low-nibble-first per
   byte; converter wrote high-nibble-first.

Net effect on hardware: `alpha_hw(x,y) = src_alpha` of the block-local
pixel whose row-major index is `(x*4 + y) XOR 1`. Verified byte-exact:
the hardware-semantics decode of every witness equals this permutation
of the intended decode at **100.0% of pixels (65,536/65,536 across the
six witnesses)** — there is no other corruption; alpha values
themselves (the nibble multiset per block) are intact, just placed on
the wrong pixels.

## 3. Per-witness evidence

Method: witnesses extracted from the on-disk `village1.j3dt`; alpha
decoded (a) as the converter intended and (b) under hardware semantics
above; both compared against **ground truth** — the FR3 source alpha
dumped from `phase0/extracted/village1.fr3` with a throwaway dumper
linking the same upstream libcommon the converter uses (converter's own
normalisation rule). RMSE is vs source on the 0–255 scale over the
source rectangle; "off >2 nib" = pixels wrong by more than 34 alpha
levels. Intended-decode error is pure 4-bit quantisation (never >2
nibbles anywhere); hardware-decode error is the permutation.

| Witness | Class | Intended: RMSE vs src / exact | Hardware: RMSE vs src / exact | Hardware: % off >2 nib | Neighbour \|Δ\| mean (intended → hardware) |
|---|---|---|---|---|---|
| Tex 4, `village1-vis-tfrag` 256×128 | graded | 5.57 / — (nibbles only {4,5,7}) | 6.02 | 0.02% | 0.118 → 0.129 |
| Tex 13, `village1-vis-tfrag` 128×128 | graded | 7.11 / 13.6% | **30.22** | **21.6%** | 0.969 → 1.234 |
| Tex 38, `village1-vis-tfrag` 128×16 | binary | **0.00 / 100.0%** | **103.29** | **16.4%** (full 0↔255 flips) | 1.488 → 2.160 |
| Tex 293, `environment-generic` 64×64 | binary | **0.00 / 100.0%** | **66.67** | **6.8%** (full flips) | 0.461 → 0.951 |
| Tex 107, `village1-vis-shrub` 32×64 | graded foliage | 3.33 / 76.0% | **60.02** | **15.6%** | 0.879 → 1.446 |
| Tex 112, `village1-vis-shrub` 64×128 | binary foliage | **0.00 / 100.0%** | **73.58** | **8.3%** (full flips) | 0.633 → 1.252 |

Notes per witness:

- **Tex 4 is the weak witness the brief predicted might not convict:**
  its alpha is near-constant (nibbles {4,5,7} only), so permuting it
  barely moves the numbers (RMSE 5.57 → 6.02). On its own it would
  have been "both decodes plausible." Tex 13 — the other graded
  witness — convicts decisively (RMSE 7.11 → 30.22, 21.6% of pixels
  off by >2 nibbles).
- **Binary witnesses (Tex 38, Tex 293, shrub Tex 112):** both decodes
  keep nibbles ∈ {0,15} (a permutation can't invent values), so the
  test is spatial. Intended decode = source, pixel-exact. Hardware
  decode flips 6.8–16.4% of pixels fully transparent↔opaque, doubles
  the neighbour-difference mean, and creates isolated single-pixel
  holes that don't exist in the source (Tex 38: 0 → 11 isolated
  zero-alpha pixels; Tex 293: 0 → 3; Tex 112: 0 → 12) — the classic
  speckled-cutout look. Mean RGB inside vs outside the cutout barely
  separates under either decode (the PS2 art doesn't colour-key its
  transparent texels), so colour-alignment was not a usable signal;
  source comparison + fragmentation was.
- **Shrub foliage (Tex 107 graded, Tex 112 binary):** same story —
  hardware decode RMSE 60.0 / 73.6 vs source, 15.6% / 8.3% of pixels
  badly wrong. The foliage speckle Nate would have seen is real.

## 4. The fix (for convergence — NOT applied tonight)

One site: `phase1/textures/fr3_to_tex.cpp`, `encode_level()`, the
`if (fmt == FMT_ETC1A4)` block (lines ~481–488). Replace the packing
loop so the nibble for source pixel `(x, y)` goes to sequence index
`n = x*4 + y`, byte `n/2`, **low nibble if `n` even, high if odd**:

```cpp
for (int n = 0; n < 16; n++) {
  int x = n / 4, y = n % 4;                    // column-major sequence
  uint8_t nib = (uint8_t)(ablk[y * 4 + x] >> 4);
  if (n & 1) dst[n / 2] |= (uint8_t)(nib << 4);
  else       dst[n / 2]  = nib;                // low nibble first
}
```

(with `dst[0..7]` zero-initialised before the loop, as today via the
`blocks` vector.) This fixes all mip levels at once — they all flow
through `encode_level`. `TEXTURE-SPEC.md`'s ETC1A4 tiling paragraph
("high nibble first; row-major") must be updated in the same change,
and the spec's ⚠️ hardware-verification warning can then be closed.

## 5. Re-issue scope (when the fix lands)

Every bundle produced by `fr3_to_tex` carries the defect in all its
ETC1A4 textures (all mip levels):

| Bundle | ETC1A4 textures |
|---|---|
| `phase1/textures/village1.j3dt` (+ its copies in sdcard build zips) | 220 |
| `phase1/textures/game.j3dt` | 225 |
| `phase1/textures/combined.j3dt` (merge of the above — regenerate via `merge_j3dt.py` after re-issuing its inputs) | (inherits) |
| `phase1/village2/village2.j3dt` | 244 |
| `phase1/citadel/citadel.j3dt` | 516 |
| `phase1/lavatube/lavatube.j3dt` | 70 |
| **Total** | **1,275** |

ETC1-only, RGB565, RGBA5551 and RGBA8 textures are unaffected; geometry
bundles are unaffected. Re-issue = re-run the converter per level from
the same FR3s (the split-fix re-issue pattern), no data changes.

## 6. Method / reproducibility

- Bundle parse + both decodes + ETC1 colour decode (ported from the
  converter's own `decode_etc1_block`): throwaway Python, run in /tmp
  (not archived — the numbers above are the record; the permutation
  identity in §2 makes the result checkable from the spec alone).
- Ground truth: `/tmp` dumper over `village1.fr3` via upstream
  libcommon (`tfrag3::Level::serialize`), alpha rule identical to the
  converter's. FR3 is the extractor's bake of the PS2 tpages/CLUTs —
  the same source the converter consumed, so this is a true
  source-vs-shipped comparison, not a re-derivation.
- Hardware semantics: Azahar `texture_decode.cpp` ETC1A4 case (quoted
  in §2), corroborated by Ohana3DS's ETC1A4 description (alpha half
  first, 2 px/byte) — the half-order agrees with the converter; only
  the within-half nibble placement was ever in question.
