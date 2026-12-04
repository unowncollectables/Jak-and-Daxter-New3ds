# The bundle re-issue — u16 index wraparound, fixed and shipped (Build 16)

Dec 4, 2026. The lavatube lane found that the geometry converter's
chunker silently wrapped u16 indices in any chunk over 65,536
verts (phase1/lavatube/conversion.md §3): the shipped village1 and
village2 bundles both carried corrupt chunks. Nate approved the
re-issue ("do what you must to make it right"). This directory is
the record. **The bundles themselves are ISO-derived — workspace /
SD only, never GitHub. This doc and the census scripts are the
shareable record.**

## What was wrong

| bundle | corrupt chunks (verts) | tris in them | actually corrupt |
|---|---|---|---|
| village1 (shipped `ade23f3a…`) | chunk 8 (97,586) | 79,672 | **25,862 tris (32.5% of the draw)** — its last tris reference verts past 65,536, stored wrapped |
| village2 (shipped `ef53237f…`) | chunks 4 (98,242), 6 (86,188), 13 (69,660) | 210,252 | every chunk had exactly 65,536 distinct index values; the rest wrapped |

The corruption read as scrambled-but-plausible geometry (wrapped
indices land on other verts of the same draw), which is how it
survived two hardware-flown levels unnoticed.

## The re-issued bundles (this directory)

| bundle | md5 | bytes | chunks | draws | tris |
|---|---|---|---|---|---|
| `village1-full-shrub-geo0.bin` | `7e59751201f233f9a3dad0a8a556b5df` | 23,863,510 | 16→**17** | 264→**265** | 508,695 = |
| `village2-full-shrub-geo0.bin` | `b00d325e3ed66daa832b6ccd3585dbd9` | 27,847,078 | 17→**18** | 269→**272** | 590,437 = |

Byte deltas vs shipped are exactly the split bookkeeping (+28 B /
+60 B = one chunk header + the split draw records). Textures and
merc bundles are untouched — the geometry converter's
`--no-textures` run produces only this file.

**Proof** (per-level census docs: `village1-census.md`,
`village2-census.md`; parsers `census_village1.py`,
`validate_reissue.py`):

- Both lanes first reproduced the shipped bundle byte-for-byte
  with the flag off (regression gate), then converted with
  `--split-big-draws`.
- Every chunk in both new bundles: verts ≤ 60,000,
  `distinct_indices == vcount`, `max_index == vcount − 1`.
- Triangle conservation is exact: totals and per-layer counts are
  identical before/after, and the triangle soup matches the
  original geometry — for village2, multiset-identical outright;
  for village1, identical outside the split draw, and the split
  draw itself matches the old draw per-position under unwrapping
  (the old file's soup *is* the corruption there, so literal soup
  equality cannot hold — the census doc proves the two statements
  that can, and says so plainly).
- Where the corrupt chunks are in view (for the reflight):
  village1 chunk 8 is one village-wide instanced tie draw —
  beach/shore side, east side, elevated ground; village2 chunks
  4/6 are the two village-wide structure draws centred on the
  village, chunk 13 is the elevated foliage/canopy layer.

## Converter default — flipped ON

`fr3_to_j3d_v4.cpp`: `g_split_big_draws` now defaults to **true**;
`--no-split-big-draws` restores the pre-Build-16 behaviour. The
split path only engages on an over-cap draw, so content without
one converts byte-identically under either setting. Gates, all run
Dec 4, 2026 against the rebuilt converter (every one byte-exact):

| run | result |
|---|---|
| village1, default | == re-issued bundle `7e59751201…` |
| village1, `--no-split-big-draws` | == original shipped `ade23f3a96…` |
| village2, default | == re-issued bundle `b00d325e3e…` |
| village2, `--no-split-big-draws` | == original shipped `ef53237f41…` |
| lavatube, default | == its shipped (split) bundle `157a5ed795…` |

## Shipped in

Build 16 (`phase1/spike2-b16/`, package
`builds/jakp0-build16-sdcard.zip`): both re-issued bundles under
their original file names, so each hardware run is a clean A/B
against its previous build (14 for village1, 15 for village2).
