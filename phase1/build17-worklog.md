# Build 17 worklog — the harness picks the level; the loads show a bar

Dec 4, 2026. Nate's two pieces of Build 16 feedback become the
whole payload: (1) no config swapping — the build selects the level
itself; (2) a startup loading bar instead of black-screen loads.
Design: phase1/build17/selector-and-loading-bar.md.

## Lane A — self-selecting levels (spike2-b17/source/main.c)

- Level table (`LEVELS[]`) + card scan: a level is offered iff its
  geometry bundle exists in sdmc:/jakp0/. Entries: Sandover
  (village1, legacy texture chain, 13-char cast, 5-shot tour),
  Rock Village (village2, texcache, 9-char cast, Build 16 orbit
  verbatim), Lavatube and The Citadel (texcache, no cast yet —
  named as such in the selector; orbits are first approximations
  from the bundles' vertex bounds, level-bounds.md), plus the
  synthetic test scene as the always-available fallback.
- Session loop: selector → load (bar live) → flight → unload →
  selector. START ends a flight and returns to the menu; START in
  the menu exits. One launch, one log, both villages (and the two
  new levels) visitable with zero file operations.
- `applyLevel()` writes the table row into the cfg_* globals, so
  the loaders/renderers are untouched in shape; config.txt is now
  defaults-only (repeat / bench_seconds) and its level keys are
  parsed-but-overridden. The package ships ONE config.txt and no
  config-village2.txt.
- Load/unload split: bootGfxInit (program/target/UI, once),
  sceneInitFlight (per-flight state), unloadLevel (per-level
  frees + global resets). App-lifetime objects survive across
  levels; per-level objects are all freed and re-created.

## Lane B — the loading bar

- `loadProgress(stage, done, total)` is the single entry point;
  units are real: geometry chunks (per chunk in loadRealData),
  legacy textures (per texture in loadTextureBundle), texcache
  entries (Lane B's `texcache_set_progress_cb()`, fired inside
  texcache_preload — throttle 1-per-8 + guaranteed final
  (total,total); host test proves stats/returns unchanged with and
  without a callback, phase1/build17/texcache-progress.md), and
  characters (between each model+clip load in both cast setups).
- Presentation: top-screen panel + bar filled by exactly
  done/total + 20-cell coarse readout (flight shader, identity
  matrices, TEV REPLACE vertex colour); bottom console prints
  `stage done/total (pct%)`. Presents throttled to ~120 ms plus
  stage first/final. Every presented update is logged as a
  LOADPROGRESS line. The selector's sweeping block is the idle
  state only — never shown during a load.

## Package

`builds/jakp0-build17-sdcard.zip` — Build 16's full data set
(re-issued bundles, both casts) PLUS lavatube + citadel geometry
and texture bundles (first flights; no casts), one defaults-only
config.txt, `3ds/JakP0-Build17.3dsx`. BUILD_NUM=17 in source; the
build compiles clean (only the pre-existing strncpy warning class
from earlier builds). Card: builds/TEST-CARD-BUILD17.md.

## Named leftovers

- Lavatube/citadel camera framing is bounds-derived, unflown —
  Nate's eyes verdict tunes the table.
- Lavatube/citadel casts remain unintegrated (their merc bundles
  and placements exist from the extra lanes; the cast tables are
  the next integration rock, same shape as village2's).
- The loading bar covers the harness's own loads. The same
  treatment for Sam/JK is Nate's standing rule for those ports,
  not this build.
