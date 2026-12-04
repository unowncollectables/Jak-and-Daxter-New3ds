# ETC1A4 alpha fix + full texture-bundle re-issue — Lane G, night shift 1 (Dec 4, 2026)

Executes the fix prescribed by `etc1a4-alpha-audit.md` (Lane F, verdict
SWAPPED) and re-issues every bundle the defective converter produced.
Authority: Nate's standing ruling on the identical geometry split-fix
pattern ("do what you must to make it right"); bundles are
workspace/SD artefacts, never git.

## 1. Converter fix

One site: `phase1/textures/fr3_to_tex.cpp`, `encode_level()`, the
`FMT_ETC1A4` branch. Pre-fix source kept alongside as
`fr3_to_tex.cpp.prefix` (the `.cpp` + `.prefix` + this doc +
`TEXTURE-SPEC.md` are the pushable items; bundles are not).

```diff
-          // alpha first: 16 nibbles, pixel i (row-major) -> nibble i,
-          // high nibble first within each byte (PICA ETC1A4 layout).
-          for (int i = 0; i < 16; i += 2) {
-            uint8_t hi = (uint8_t)(ablk[i] >> 4), lo = (uint8_t)(ablk[i + 1] >> 4);
-            dst[i / 2] = (uint8_t)((hi << 4) | lo);
-          }
+          // alpha first: 16 nibbles in the PICA hardware sequence —
+          // pixel (x,y) -> sequence index n = x*4 + y (column-major),
+          // byte n/2, LOW nibble if n is even, high if odd (Azahar/
+          // PICA200 ETC1A4 decode: nibble n = bits 4n..4n+3 of the
+          // little-endian alpha u64). Fixed per etc1a4-alpha-audit.md
+          // (Lane F): the previous row-major, high-nibble-first packing
+          // permuted alpha inside every block on hardware.
+          for (int n = 0; n < 16; n++) {
+            int x = n / 4, y = n % 4;  // column-major sequence
+            uint8_t nib = (uint8_t)(ablk[y * 4 + x] >> 4);
+            if (n & 1)
+              dst[n / 2] |= (uint8_t)(nib << 4);
+            else
+              dst[n / 2] = nib;  // low nibble first
+          }
```

Exactly the audit §4 formulation; fixes all mip levels at once (all
flow through `encode_level`). `TEXTURE-SPEC.md`'s ETC1A4 tiling
paragraph updated in the same change (column-major, low-nibble-first)
and its ⚠️ hardware-verification warning closed.

Converter rebuilt with the worklog build line (g++ -std=c++20 -O2,
libcommon from the OpenGOAL build tree); `phase1/textures/fr3_to_tex`
binary refreshed in place.

## 2. Re-issue

Same pipelines as the original conversions, same FR3 sources
(`phase0/extracted/`), manifests regenerated and verified
**byte-identical** to the shipped manifests (format decisions, RMSEs,
offsets unchanged — originals left untouched):

| Bundle | Command (cwd `phase1/textures/`) | Textures | File bytes |
|---|---|---|---|
| village1 | `fr3_to_tex ../../phase0/extracted/village1.fr3 village1.j3dt` | 667 | 2,684,640 |
| game | `fr3_to_tex ../../phase0/extracted/GAME.fr3 game.j3dt` | 346 | 1,640,720 |
| combined | `merge_j3dt.py village1.j3dt game.j3dt combined.j3dt` (MERGE VERIFY: PASS) | 1,013 | 4,325,336 |
| village2 | `fr3_to_tex ../../phase0/extracted/village2.fr3 ../village2/village2.j3dt` | 737 | 3,164,584 |
| citadel | `fr3_to_tex ../../phase0/extracted/citadel.fr3 ../citadel/citadel.j3dt` | 1,216 | 8,891,384 |
| lavatube | `fr3_to_tex ../../phase0/extracted/lavatube.fr3 ../lavatube/lavatube.j3dt` | 268 | 1,379,336 |

File sizes and texture/format counts identical to the pre-fix bundles
in every case.

## 3. Verification

### 3a. Scope — byte-diffs confined to ETC1A4 alpha payloads ✓ (all six)

Old vs new compared record-by-record and payload-by-payload:
header + every 76 B record byte-identical; every non-ETC1A4 payload
byte-identical; inside ETC1A4 payloads, diffs occur **only** in the
alpha half (bytes 0–7) of each 16 B block — colour halves identical,
and each block's alpha nibble multiset is preserved (pure permutation,
as the audit's mechanism predicts). No bundle escaped scope; nothing
stopped.

| Bundle | ETC1A4 textures | …with byte changes | Alpha bytes changed |
|---|---|---|---|
| village1 | 220 | 201 | 215,638 |
| game | 225 | 209 | 196,960 |
| combined | 445 (220+225 inherited) | 410 | 412,598 (= village1 + game) |
| village2 | 244 | 223 | 417,815 |
| citadel | 516 | 456 | 1,333,854 |
| lavatube | 70 | 62 | 64,308 |
| **Standalone total** | **1,275** | 1,151 | 2,228,575 |

(ETC1A4 textures with zero byte changes have per-block-constant alpha
nibbles — the permutation is the identity there. ETC1A4 counts match
the audit §5 table exactly.)

### 3b. Witnesses — hardware-semantics decode vs FR3 source ✓

Audit's own method: level-0 alpha of the re-issued `village1.j3dt`
decoded under PICA hardware semantics (`n = x*4 + y`, nibble = bits
4n..4n+3 of the LE alpha u64, ×17) vs FR3 ground truth dumped from
`phase0/extracted/village1.fr3` with the converter's own alpha rule.
Control: the same decoder on the OLD bundle reproduces the audit's
hardware RMSEs to the digit, validating the chain end-to-end.

| Witness | Audit intended RMSE | Audit hardware RMSE (old) | OLD bundle, hw decode | **NEW bundle, hw decode** | NEW exact |
|---|---|---|---|---|---|
| Tex 38, village1-vis-tfrag 128×16 (binary) | 0.00 | 103.29 | 103.29 | **0.00** | 100.0% |
| Tex 293, environment-generic 64×64 (binary) | 0.00 | 66.67 | 66.67 | **0.00** | 100.0% |
| Tex 13, village1-vis-tfrag 128×128 (graded) | 7.11 | 30.22 | 30.22 | **7.11** | 13.6% |
| Tex 112, village1-vis-shrub 64×128 (binary) | 0.00 | 73.58 | 73.58 | **0.00** | 100.0% |
| Tex 107, village1-vis-shrub 32×64 (graded) | 3.33 | 60.02 | 60.02 | **3.33** | 76.0% |

Every witness now sits exactly on the audit's INTENDED column:
binary witnesses pixel-exact, graded witnesses at quantisation-only
error. The fix is proven host-side; Nate's eyes on fades/foliage
cutouts in the next build are the hardware confirmation.

## 4. Files replaced (old md5 → new md5)

Canonical bundles:

| Path | Old md5 | New md5 |
|---|---|---|
| `phase1/textures/village1.j3dt` | `01c070f6c2cf4ca38b5e4d7d882fc976` | `f942d4f755c91aa2f038e0d290d5363e` |
| `phase1/textures/game.j3dt` | `5138145616e9c08423531960a8a9ba08` | `0b35ff1a8e532e11a687b95d346f35f5` |
| `phase1/textures/combined.j3dt` | `ab10fe992aff4ac46f1899ca1a33d387` | `bd9f3fdeabd9b019c4fc5fe9ba989276` |
| `phase1/village2/village2.j3dt` | `bd33f35fcc60033b5c0d6b243e6ec936` | `21b0b22f621f96de35cb76471a2bb99d` |
| `phase1/citadel/citadel.j3dt` | `22cacceac4ae73655f0c89d86ca9563c` | `ac32b7042b7cde605f181f67c13c4e39` |
| `phase1/lavatube/lavatube.j3dt` | `2362405e9b4e0873ec7932ebf0bbd09a` | `0a2914a4eeaa31d52d2a496ae85504f3` |

Staging copies (same five bundles the card packages carry — no
standalone `game.j3dt` on card; it ships inside `combined.j3dt`) —
replaced in both current staging trees, md5s identical to canonical:

- `builds/sdcard-b17/jakp0/{village1,combined,village2,citadel,lavatube}.j3dt`
- `builds/sdcard-b18/jakp0/{village1,combined,village2,citadel,lavatube}.j3dt`

(Staging copies pre-fix were byte-identical to the old canonical
bundles, md5s as in the table's Old column.) Historical staging trees
b5–b16 and all shipped zips were **not** touched — they are the frozen
record of already-shipped builds. No package was built by this lane:
the Build 19 convergence lane packages from the staging trees above.

## 5. Pushable items (code + docs only — no game data)

- `phase1/textures/fr3_to_tex.cpp` (the fix)
- `phase1/textures/fr3_to_tex.cpp.prefix` (pre-fix source, audit trail)
- `phase1/textures/TEXTURE-SPEC.md` (ETC1A4 paragraph + warning closed)
- `phase1/textures/etc1a4-reissue.md` (this file)
- `phase1/night-shift-1.md` (Lane G entry)
