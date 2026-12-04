# Merc conversion — GAME.fr3 → J3DM v1 (Lane A, Jak/Daxter flight lane)

Dec 3, 2026. Converter: `fr3_to_j3dm.cpp` (this folder), now with
`--tex-offset N`. Input: `phase0/extracted/GAME.fr3`. Outputs:
`game-merc.j3dm` (574,881 B, tex_ids rebased +667 into the merged
texture bundle) and `phase1/textures/game.j3dt` +
`phase1/textures/combined.j3dt`. Host validation:
`validate_j3dm.py game-merc.j3dm 1013` — **all checks green**
(counts, index ranges, weight sums, mats ≤ max_bones, tex ids
< 1013, consumed == file size). Per-effect accounting probe:
`merc_effect_probe.cpp` (this folder; like `merc_account` but
per-effect and index-space-correct — see the bbox section).

## Converter change: `--tex-offset N`

`s32 tex_offset` (default 0) parsed after the two positional args and
added to every emitted draw's `tex_id`. **Regression gate: PASS** —
reconverting `village1.fr3` with the option absent reproduces
`village1-merc.j3dm` byte-for-byte (md5
`8278f32b1d85f8531f98af6bac81a5f8` both sides, `cmp` clean).

## GAME.fr3 reconciliation (census vs converted, every delta named)

Census (`phase0/extracted/census/GAME.txt`) is FR3 *file* stats:
models=27, verts=9942 (group array size), indices=23496 (shared
index array size), tris=7832 (= 23496/3 truncated), effects_draws
=107 (= `all_draws` count). Probe/converter geometric truth:

| quantity | census | converted | reconciliation |
|---|---|---|---|
| models | 27 | 27 | exact |
| source draws | 107 (all_draws) | 113 device draws | mod-effect all_draws are *replaced* by fix+mod splits under Merc2's rule: +6 net (eichar +3, sidekick +3, all other models 0) |
| triangles | 7832 (indices/3) | **9,124** strip windows, **0 degenerate** → 9,124 real | sum over chosen draws of strip windows (merc_account agrees: 9,124); the census figure is arithmetic on the raw array |
| `num_triangles` field sum (chosen draws) | — | 12,206 vs 9,124 windows | +3,082 field inflation: split fix/mod draws retain the *unsplit* draw's count in the field (eichar +2,464, sidekick +618; 6 draws per character model mismatch, per the converter's notes). The index data partitions cleanly — for both characters the fix+mod window counts sum exactly to the unsplit all_draws window counts (eichar eff0: 2492+449 = 2941; eff2: 209+127 = 336; sidekick eff0: 828+288 = 1116) — so the field, not the data, is wrong there (same defect as village1) |
| indices out | 23496 (source array) | 27,372 | = 9,124 × 3 (expanded lists) |
| vertices | 9,942 (group array) | 9,942 emitted | 9,044 group verts referenced by chosen draws + 898 mod-array verts appended per effect; the 898 group verts referenced *only* by the replaced all_draws are displaced 1:1 by those mod copies (merc_account: unreferenced-by-chosen = 898). **0** group verts are unreferenced by any all_draw — GAME.fr3 has no extractor orphans (contrast village1's 12) |
| weight sums | — | 9,942 checked, **max error 0.0000**, 0 bad | the 3 stored weights sum to exactly 1.0 |
| other | — | 4 eye draws (2 per character), 0 negative tex_ids, 30 envmap effects file-wide | envmap pass and blerc remain the named Build 9 fidelity cuts; base/mod geometry is all converted |

## eichar-lod0 (Jak) — predicted vs converted

Predicted (`merc_inspect` on GAME.fr3): max_bones field 81,
4 effects, 28 draws, 3,728 touched verts, 9,386 field-sum tris,
mats_used 80, raw bbox x[-7127.01..7099.17] y[-1660.05..13293.54]
z[-1934.04..1976.63].

Converted: **3,328 verts, 3,593 tris, 16 device draws**, palette
82 slots (field 81 + 1), mats_used 80, max mats index 81 (= field,
within palette), weight max error 0.0000, influence histogram
1-mat 2,122 (63.8%) / 2-mat 1,201 (36.1%) / 3-mat 5 (0.2%),
emitted bbox (m) x[-1.740..1.733] y[0.000..3.245] z[-0.425..0.483].

Deltas, named:

- **Draws 28 → 16.** merc_inspect scans all_draws *and* fix_draw
  *and* mod_draw for mod effects (13 + 15 = 28); the Merc2 rule
  *replaces* the 13 all_draws with the 15 fix+mod draws and keeps
  effect 3's single all_draw: 16 device draws.
- **Verts 3,728 → 3,328 (−400).** Exact decomposition (probe):
  inspect's touched set = 3,328 group verts referenced by all_draws
  ∪ **400 spurious group verts** — effect 0's mod-space indices
  (0..399) read as group indices, landing on fuel-cell-lod0's group
  verts (see bbox below). The emitted 3,328 is a *different* set of
  the same size: 2,749 group verts referenced by chosen draws +
  579 mod-array verts (400 + 44 + 135); the 579 group verts
  referenced only by the replaced all_draws are displaced 1:1 by
  the mod copies.
- **Tris 9,386 → 3,593.** 9,386 is the `num_triangles` field summed
  over all three draw lists (double-counting every mod effect);
  chosen-rule field sum is 6,057, and the real strip-window count
  is 3,593 (delta 2,464 = field inflation on the 6 split draws:
  eff0 fix +433, eff0 mod +1,695, eff2 fix +127, eff2 mod +209).
  0 degenerate windows.

### The tall bbox — explained, and half of it is a probe artefact

merc_inspect's y-span (-1660.05..13293.54 FR3 = -0.41..3.25 m) has
**two different causes**:

- **y-min −1660.05 (and z-min −1934.04) are not Jak's verts at
  all.** They match fuel-cell-lod0's bbox extremes *exactly* —
  merc_inspect reads eichar's mod-space indices as group indices,
  and indices 0..399 land in the group-vertex region fuel-cell
  occupies. The converted model's true y-min is **0.000 m**
  (feet on the ground) and z-min −0.425 m.
- **y-max 13293.54 (3.245 m) is genuine** and comes from **effect
  3** alone (below): Jak's hair. The body's own top (effect 0) is
  2.868 m; the hair/ear effect spans y 2.426..3.245 m, i.e. it
  starts at the crown and extends ~0.38 m above the head skin —
  Jak's spiked hair in bind pose.

## sidekick-lod0 (Daxter) — predicted vs converted

Predicted (merc_inspect): max_bones field 47, 4 effects, 30 draws,
1,591 touched verts, 3,074 field-sum tris, mats_used 46, raw bbox
y[-1893.69..5853.23] z[-1934.04..1692.28].

Converted: **1,311 verts, 1,296 tris, 17 device draws**, palette
48 slots (field 47 + 1), mats_used 46, max mats index 47 (= field),
weight max error 0.0000, influence histogram 1-mat 735 (56.1%) /
2-mat 360 (27.5%) / 3-mat 216 (16.5%), emitted bbox (m)
x[-0.709..0.709] y[-0.462..1.429] z[-0.144..0.250].

Deltas, named (same mechanisms as eichar):

- **Draws 30 → 17.** Inspect sums all (14) + fix (6) + mod (10);
  chosen rule replaces the 14 all_draws with 13 fix+mod draws and
  keeps effect 3's 1: 17.
- **Verts 1,591 → 1,311 (−280).** Inspect touched = 1,311
  all_draws group refs + **280 spurious** (effect 0's mod indices
  0..279 read as group indices). Emitted = 992 chosen group refs +
  319 mod verts (280 + 13 + 26), displacing 319 all_draws-only
  group verts 1:1.
- **Tris 3,074 → 1,296.** Chosen field sum 1,914; delta 618 is
  field inflation on effect 0's split draws (fix +182, mod +436);
  windows partition exactly (828 + 288 = 1116 = unsplit). 0
  degenerate.
- **BBox:** inspect's z-span (-1934.04..1692.28) is again
  fuel-cell contamination via the same misread; the y-span is
  genuine (effect 0 fix). Converted z is -0.144..0.250 m.

## Per-effect breakdown

The FR3 carries **no effect names** — `MercEffect` has only
`all_draws`, `mod` (fix/mod draws + blerc), `envmap_mode`,
`envmap_texture`, `has_envmap`, `has_mod_draw`. Effects are
identified below by index plus evidence: draw textures (GAME.fr3
texture indices, pre-offset), eye_id flags, blerc payload size, and
the primary bone of their verts (joint names from
`artgroup/eichar-lod0.j3da` / `sidekick-lod0.j3da`; palette index =
joint-group position + 1). Bboxes are per-effect vertex bboxes in
metres (chosen draws, correct index space per draw kind).

### eichar-lod0 (palette: 7=neckB/head, 8=MhairA, 9=MhairB, 12=Rearbase)

| eff | kind | device draws | windows | textures (raw) | envmap tex | per-effect bbox (m) | identification evidence |
|---|---|---|---|---|---|---|---|
| 0 | mod (blerc f=1484, i=1883) | fix 7 + mod 3 = 10 | 2492 + 449 | fix 315–322 (excl. 317), mod 315, 316, 317='effects' | — | fix: x[-1.740..1.733] y[0.000..2.868] z[-0.425..0.483]; mod: x[-0.224..0.224] y[2.127..2.746] z[-0.082..0.364] | main body effect. Mod verts are the blerc face set: primary bones neckB (294/400), mouth (49), browL (16), browR (16), chest (13), neckA (11), Rearbase (1) |
| 1 | mod (blerc f=93, i=137) | mod 3 | 52 | 323, 324 ('common' 4×4), 325 ('eichar' 16×16) | 312 | mod: x[-0.214..0.163] y[2.416..2.739] z[0.231..0.394] | **eyes**: 2 of its 3 draws carry eye_id; all 44 mod verts primary-bone neckB |
| 2 | mod (blerc f=262, i=397) | fix 1 + mod 1 = 2 | 209 + 127 | 326 only ('eichar' 32×32 ETC1A4) | 313 | fix: x[-0.197..1.291] y[1.764..2.399] z[-0.394..0.282]; mod: x[-0.248..0.197] y[2.328..2.763] z[0.037..0.452] | second material group spanning head + left arm: fix primary bones LshoulderPad (65), Lforarm (59), chest (47), upper_body (15), neckB (14), sk_lhand (7); mod verts all neckB (135) |
| 3 | plain | 1 | 264 | 327 only ('eichar' 128×64 ETC1A4) | 314 | x[-0.357..0.353] y[2.426..3.245] z[-0.275..0.340] | **hair + ears**: primary bones MhairA (95), neckB (43), MhairB (26), Rearbase (3) — the tall-bbox source |

### sidekick-lod0 (palette: 9=head, 13=flapMidL, 15=flapMidR)

| eff | kind | device draws | windows | textures (raw) | envmap tex | per-effect bbox (m) | identification evidence |
|---|---|---|---|---|---|---|---|
| 0 | mod (blerc f=4201, i=4473) | fix 6 + mod 7 = 13 | 828 + 288 | fix 331, 332, 334, 338, 339, 340; mod 331–337 | — | fix: x[-0.709..0.709] y[-0.462..1.429] z[-0.144..0.250]; mod: x[-0.177..0.177] y[0.961..1.257] z[-0.099..0.217] | main body effect; mod verts are the blerc face set (269/280 primary-bone head) with the file's largest blerc payload |
| 1 | mod (blerc f=161, i=174) | mod 1 | 14 | 341 ('sidekick-lod0' 8×8) | 328 | x[-0.060..0.060] y[1.064..1.089] z[0.203..0.225] | small head patch: all 13 verts primary-bone head, 0.12 × 0.03 × 0.02 m — face detail (nose/muzzle area by position), no eye_id |
| 2 | mod (blerc f=230, i=256) | mod 2 | 30 | 342, 343 ('common' 4×4) | 329 | x[-0.128..0.128] y[1.076..1.219] z[0.084..0.172] | **eyes**: both draws carry eye_id; all 26 mod verts primary-bone head |
| 3 | plain | 1 | 136 | 344 ('sidekick-lod0' 8×8) | 330 | x[-0.133..0.133] y[0.912..1.303] z[-0.064..0.064] | **head + ear flaps**: primary bones head (110), flapMidL (22), flapMidR (22) |

### Flag assessment — nothing flagged, nothing excluded

No effect in either model is non-body equipment. Every effect's
verts weight to body bones (head/hair/ears/face/arm/torso chains in
the two skeletons above) and sit inside or directly on the body
bbox. The one candidate the brief asked about — eichar effect 3,
the tall-bbox effect — is **Jak's hair and right-ear base**
(MhairA/MhairB/Rearbase bones, 'eichar' 128×64 alpha texture), i.e.
part of the character the default stance *does* draw. All 33
character device draws (16 + 17) are in the bundle, unfiltered.
The only rendering cuts remain the pre-existing named ones from
the village1 lane (envmap pass not rendered; blerc deformations
not applied — the mod/blerc vertex sets themselves are converted
and included as base geometry).

## Textures — GAME.fr3 (`phase1/textures/game.j3dt`)

`fr3_to_tex ../../phase0/extracted/GAME.fr3 game.j3dt
game-manifest.csv` (binary already present in the folder; build
line in `textures/worklog.md`):

- **346 textures** (matches census), **0 IndexTextures**
  (header index_tex_count = 0), source RGBA 4,669,120 B,
  **payload 1,614,400 B** (34.6% of source), file 1,640,720 B.
- Format split: ETC1 102 (65,280 B), ETC1A4 225 (1,379,136 B),
  RGB565 10 (11,008 B), RGBA5551 0, RGBA8 9 (158,976 B).
- **Fallbacks: 19** (10 RGB565 + 9 RGBA8; 5.5% of textures, 10.5%
  of payload bytes — the RGBA8 share is driven by large graded
  textures, unlike village1's tiny-texture escapes).

Character texture sanity: every tex_id referenced by eichar /
sidekick draws (raw, pre-offset) is < 346 — eichar uses raw
315–327, sidekick raw 331–344 (max 344). Distinct records used:

| raw id | name | src dims | format | notes |
|---|---|---|---|---|
| 315 | eichar | 8×8 | ETC1 | |
| 316 | eichar | 32×32 | RGB565 | fallback (RMSE 10.05) |
| 317 | effects | 8×8 | ETC1 | eff0 mod only |
| 318 | eichar | 64×64 | ETC1 | |
| 319 | eichar | 64×64 | ETC1 | |
| 320 | eichar | 32×32 | ETC1 | |
| 321 | eichar | 8×32 | ETC1 | |
| 322 | eichar | 8×32 | ETC1 | |
| 323 | common | 4×4 | ETC1 | eye (eff1) |
| 324 | common | 4×4 | ETC1 | eye (eff1) |
| 325 | eichar | 16×16 | RGBA8 | fallback (RMSE 14.53) |
| 326 | eichar | 32×32 | ETC1A4 | eff2 |
| 327 | eichar | 128×64 | ETC1A4 | eff3 hair, largest eichar texture (10,944 B payload) |
| 331 | sidekick-lod0 | 64×32 | ETC1A4 | |
| 332 | sidekick-lod0 | 64×32 | ETC1A4 | |
| 333 | sidekick-lod0 | 32×32 | ETC1 | |
| 334 | sidekick-lod0 | 32×32 | ETC1 | |
| 335 | sidekick-lod0 | 64×64 | ETC1 | |
| 336 | effects | 8×8 | ETC1 | eff0 mod only |
| 337 | sidekick-lod0 | 8×8 | ETC1 | |
| 338 | eichar | 32×32 | RGB565 | fallback (RMSE 10.05); used by sidekick eff0 fix |
| 339 | sidekick-lod0 | 32×32 | ETC1A4 | |
| 340 | sidekick-lod0 | 64×32 | ETC1A4 | |
| 341 | sidekick-lod0 | 8×8 | ETC1 | eff1 |
| 342 | common | 4×4 | ETC1 | eye (eff2) |
| 343 | common | 4×4 | ETC1 | eye (eff2) |
| 344 | sidekick-lod0 | 8×8 | ETC1 | eff3 |

(Envmap textures 312–314 for eichar and 328–330 for sidekick are
also in the bundle at merged ids 979–981 / 995–997; they are not
referenced by any draw's tex_id — they belong to the unrendered
envmap pass.)

## Merged bundle — `phase1/textures/combined.j3dt`

Tool: `phase1/textures/merge_j3dt.py` (new). Output: header +
all 1,013 records (village1's 667, then GAME's 346) + village1's
payload span verbatim + GAME's payload span verbatim;
**4,325,336 B**, tex_count = 1013, total_bytes = file size.

- **index_tex_count:** village1 = 0 and GAME = 0, so the merged
  field is **0** (set from GAME's value per the merge rule; the
  choice is moot). Verified against `spike2-b11/source/main.c`:
  `loadTextureBundle` reads only header offset 4 (version) and
  offset 8 (count) and per-record fields — offset 12 is never
  read, so the device loader ignores this field.
- **One honest deviation from the merge spec as worded:**
  village1's records could not stay *literally* byte-identical.
  In J3DT layout the record array precedes the payloads; growing
  it by 346 records moves the payload region, so village1's
  data_offsets shift by **+26,296** (= 346 × 76, exactly the
  record-array growth; its first payload moves 50720 → 77016).
  A zero-shift merge is geometrically impossible (50720 < merged
  records end 77012 — the offsets would point into the record
  array). Everything else is preserved exactly: village1 payload
  **bytes byte-identical**, every other village1 record field
  identical; GAME records identical except data_offset
  (+2,684,616), payload bytes byte-identical.
- **Host verification (in the tool, mirroring the device
  loader): PASS.** count 1013 ≤ 1024 (MAX_TEXTURES in main.c);
  every record in bounds, fmt ≤ 4, data_offset 8-aligned,
  data_offset+data_bytes ≤ file size, and per-level size math
  (TEXTURE-SPEC stored-dims formula) reproduces data_bytes for
  all 1,013 records. Equivalence re-parse: the village1 half
  yields the same 667 records (modulo the +26,296 offset) and
  byte-identical payloads as `village1.j3dt`; the GAME half the
  same 346 (modulo +2,684,616) as `game.j3dt`. Independent spot
  checks of payload hashes (village1 tex 0/315/666, GAME tex
  0/315/344/345 at merged ids 667/982/1011/1012) also match.
- Draw-side consistency: `game-merc.j3dm` tex_ids were rebased
  with `--tex-offset 667`, so eichar draws address merged records
  982–994 and sidekick 998–1011 — all < 1013, all landing on the
  GAME-half records listed above.
