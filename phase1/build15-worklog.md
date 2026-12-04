# Build 15 worklog — second level (village2) + texture streaming

Dec 4, 2026. Two parallel lanes, converged into one build.

## Lane A — village2 conversion (phase1/village2/conversion.md)

Rock Village converted end-to-end with the village1 pipeline,
census-exact with zero unexplained deltas: geometry 269 draws /
590,437 tris (tfrag 98/37,864 + tie 136/338,344 + shrub 35/214,229),
textures 737 → village2.j3dt payload 3,108,544 B (+18.0% over
village1's 2,633,920 B), merc 47/47 models. Placements: the retail
entity dump for village2 exists in the workspace (169 actors);
identity transform confirmed (anchors 0.001–0.023 m) — placements.csv
is ready for the cast build, but village2 J3DA clips are NOT
extracted yet, so Build 15 flies the static scene only.

Tool fix: the geometry converter's sky-tree skip anchored on a
hard-coded village1 spot (36.6, 20.8) and silently dropped both of
village2's tie trees (57% of the level — levels share one world
frame; village2 sits ~1.7 km away). Anchor is now the largest tfrag
tree's bounds centre, with a --all-tie override. Regression gate:
village1 reconversion byte-identical (md5 ade23f3a…), and the
computed village1 anchor is exactly (36.6, 20.8).

## Lane B — streaming (phase1/streaming/streaming-design.md)

Census correction first: the level-census.csv counts in the original
brief were the blerc column. True texture counts: citadel 1,216 tex /
35.4 MB source, lavatube 268. Per-level ETC payload estimates
(village1-ratio method, range-bracketed, GAME cross-validated):
citadel ≈8.09 MiB (range to 11.68), whole game ≈56.3 MiB. Platform
fact that kills the naive design: VRAM is 6 MiB total even on New
3DS — citadel alone exceeds it; citro3d textures live in linear
FCRAM. Chosen scheme: per-level J3DT v1 bundles unchanged (no v2),
(bundle slot, local tex_id) → shared 3072-entry pool remap, GAME
pinned + current level full + neighbour mip-0 preload upgraded on
bind, LRU purge under a 16 MiB budget. texcache.{c,h} implements the
full core; the host test byte-verified all 667 village1 + 346 GAME
payloads through three independent paths, plus budget/purge/reload
behaviour. Remaining for the real game (named in the design):
async/DMA loads, crossfade, neighbour prediction, residency classes.

## Integration — spike2-b15

Build 14 harness + config-driven level selection (data=, texbundle=,
chars=, texcache=, generic orbit cam* keys). texcache=1 routes
static binds through the cache (activate = full current-level
preload; FINAL texcache stats line in the log); chars forced off in
texcache mode (merc ids live in combined.j3dt space — logged).
BUILD_NUM=15 verified in the compiled ELF at both banner sites
(mov r3, #15 log header; mov r1, #15 console). Package:
jakp0-build15-sdcard.zip (village2 geo 27.8 MB + j3dt 3.1 MB +
merc 3.5 MB + config + .3dsx).
