# Build 17 design — self-selecting levels + the loading bar

Dec 4, 2026. Both pieces are Nate feedback, verbatim in substance:
(1) "i dont like swaping configs it should have done it itself" —
Build 16's two-run test made him rename config files between
Sandover and Rock Village; (2) "can the ports have a start up
loading bar or something lol" — the long loads were black screens.
Nate's standing rules (MEMORY.md, Dec 4, 2026) now ban manual
config swapping in the harnesses and require a visible load pulse.

## Lane A — the selector

**Design chosen: a boot-time selector that owns the whole session,
not a one-shot boot pick and not an in-flight switch.**

- At boot the harness scans `sdmc:/jakp0/` for the geometry bundle
  of each known level (table in main.c, `LEVELS[]`). A level is
  offered **iff its bundle file is actually present** — the list is
  the card's contents, not a compiled-in promise. The synthetic
  test scene is always listed last (the dev fallback: the build is
  never a black screen, even on an empty card).
- The selector is a bottom-screen list (D-Pad Up/Down, A = load,
  START = exit the app) with the top screen showing the bar panel
  in its idle pulse state, so neither screen is black at any point
  in the app's life.
- After a flight ends (START, or the bench timer), control returns
  to the selector instead of exiting. Both villages — and lavatube
  / citadel when present — are visitable in **one launch, one log
  file, zero file operations**.
- Why not an in-flight switch (e.g. SELECT mid-flight)? The load is
  the expensive, stateful part (geometry buffers, texture residency,
  cast setup all tear down and rebuild); a mid-flight trigger would
  still have to stop the world, show the load, and restart — the
  selector return IS that flow, with an explicit menu instead of a
  hidden key. It also keeps frame timing clean: loads never happen
  inside the measured loop.
- The level table carries everything a level needs — geometry
  bundle, texture route (legacy combined chain for village1,
  texcache + own J3DT for the rest), cast (village1 / village2 /
  none-yet, named in the selector title for the two cast-less
  levels), and camera (village1's 5-shot tour; generic orbits for
  the others). `applyLevel()` writes the table row into the cfg_*
  globals the existing loaders already read, so **no loader or
  renderer code changed shape** — the config-file parser still runs
  (defaults: repeat / bench_seconds / draws) and its data= /
  texbundle= / cast= / cam* keys are still parsed, but the
  selector's choice always overrides them. Level truth has exactly
  one source now.
- Per-level load/unload: `loadLevelData()` (geometry → textures →
  cast, with progress) and `unloadLevel()` (texcache purge/close,
  texture deletes, chunk frees, char frees, global resets) bracket
  each flight. App-lifetime objects (shader program, render target,
  checker texture, synthetic VBO, UI buffer) are created once in
  `bootGfxInit()` / `sceneInitFlight()` and survive across levels.
- Camera orbits for lavatube/citadel are first approximations from
  the bundles' own vertex bounds (level-bounds.md in this folder):
  centres are the bounds centres; radius = 0.62 × the xz
  half-diagonal (a framing orbit — the camera circles inside the
  level's footprint with most of the core in view, the right
  default for first-look footage of an unseen level); heights come
  from the bundles' vertex-y percentiles. Lavatube: centre
  (2075, −3928), r=619, eyeY=10, lookY=−6. Citadel: centre
  (2556, −4712), r=324, eyeY=−14, lookY=−30. The formula's centre
  was validated against village2 (bounds centre (333, −1631) vs
  the hand-tuned flown (300, −1640)). These exist to be tuned by
  Nate's eyes verdict.

## Lane B — the loading bar

**One entry point, real units, throttled presents.**

- Every load stage reports through `loadProgress(stage, done,
  total)` in main.c, where done/total are **work actually
  completed**:
  - *Geometry*: chunks read / chunk count (from `loadRealData`,
    per chunk).
  - *Textures (legacy)*: textures converted / bundle count (from
    `loadTextureBundle`, per texture).
  - *Textures (texcache)*: entries processed / bundle count, via
    Lane B's new `texcache_set_progress_cb()` — the callback fires
    inside `texcache_preload()` (including during
    `texcache_activate()`), counts resident skips as processed, is
    throttled inside the cache to one call per 8 entries plus a
    guaranteed final (total, total), and is host-verified
    (phase1/build17/texcache-progress.md: return values and stats
    identical with and without a callback).
  - *Characters*: characters loaded / cast size (13 village1,
    9 village2), reported between each character's model+clip load.
- Presentation: `uiPresent()` draws on the top screen — a panel, a
  bar whose filled width is **exactly** done/total, and a 20-cell
  coarse readout under it — using the flight shader with identity
  matrices and TEV REPLACE vertex colour (no texture, no font
  needed); the bottom console shows `stage done/total (pct%)`.
  `sceneInitFlight()` restores the flight TEV/depth state, so the
  UI never contaminates a flight frame.
- Presents are throttled to ~120 ms plus each stage's first and
  final update: the bar is a readout, not a bottleneck, and its
  fraction is never interpolated, animated, or estimated. (The
  selector's sweeping block is a separate, clearly idle state —
  shown only while waiting for input, never during a load.)
- Every presented update is also written to the SD log as
  `LOADPROGRESS <stage> <done>/<total>`, so the log proves the bar
  reached 100% on every stage of every level visit.
- Boot order change that makes it possible: `bootGfxInit()` (shader
  program, attribute layout, projection, render target, UI buffer)
  now runs **before** the first load; previously the program and
  target were created after loading, which is precisely why the
  loads were black.

## What did not change

Flight rendering, cameras, casts, skinning, texcache policy, log
formats (config line, merc lines, STAT/FINAL lines are byte-for-
byte the pre-17 formats; SELECT / LOADPROGRESS / the selector
header are additive), and the bundles themselves (Build 16's
re-issued geometry, unchanged file names).
