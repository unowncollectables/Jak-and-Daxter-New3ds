# Lane B (Spike 2 — renderer) worklog — Phase 1 / Build 4

Dec 3, 2026. Brief: grow the flight build from terrain-only toward the
real scene (tie conversion, textures, Build 4, hitch diagnosis).
Mid-run scope change from coordination: hitch split to a dedicated
lane (apply their patch if it lands before freeze — it did), textures
split to a sibling lane (consume their bundle per
`phase1/textures/TEXTURE-SPEC.md` when it lands; checker stand-in
otherwise, wiring point left clean).

## Done

- **Tie conversion (item 1) — DONE.** New sibling converter
  `phase0/tools/fr3_to_j3d_v3.cpp` (v2 left untouched as the Build 2
  record). It runs upstream `TieTree::unpack()` — the deinstancing is
  upstream's own load-time algorithm (spec rule B2): the 3,774
  instance matrices are applied to prototype vertices at convert
  time, producing world-baked buffers, chunked ≤60k verts with 16-bit
  indices exactly like the tfrag path. Output format bumped to
  **J3DL v3** (draw records gain a DrawMode flags word: bit0 blend,
  bit1 depth-write-off, bit2 alpha-test GEQUAL, bits 8–15 alpha ref;
  header gains a texture section the loader can skip). Renderer
  loader kept in sync.
  - Tie geo0 result: trees 0+1 emitted (319,546 + 109,512 unpacked
    verts), tree 2 SKIPPED by a bounds rule (centre ~3.5 km away,
    radius ~8.2 km — the sky shell; logged by the converter).
  - Wind draws NOT emitted: 3,024 tris in tree 1 (rule B5 — wind stays
    per-instance upstream; deferred, not dropped silently).
  - Bundle totals (tfrag geo0 + tie geo0): **504,276 verts,
    407,276 tris, 243 draws, 13 chunks, 18,584,548 B** — host-side
    parse validated byte-exact (consumed == file size; 113 distinct
    texture ids referenced, all within the 667-texture table).
  - Note vs census: census counted 161 tie static draws; 141 emitted
    (+102 tfrag = 243). The gap is draws whose strips expand to zero
    triangles plus the skipped sky tree's draws.

- **Renderer (item 3) — DONE.** `phase1/spike2-b4/` (copy of spike2,
  BUILD_NUM 4). Changes vs Build 2: v3 loader; per-draw render state
  from the flags word (alpha blend SRC_ALPHA/INV_SRC_ALPHA or
  ONE/ZERO, depth-write via C3D_DepthTest writemask, alpha test with
  the packed ref); depth state pinned explicitly at init
  (GPU_GREATER / WRITE_ALL) since per-draw writemask changes need a
  known baseline; `bindDrawTexture(tex_id)` as the single texture
  wiring point (binds the checker until the sibling lane's bundle
  lands; early-outs when the id is unchanged). Same 75 s route, same
  house logging, config `repeat=` ladder kept, default data file is
  now `village1-full-geo0.bin`.
  - Builds clean with devkitARM (one pre-existing strncpy warning
    carried from Build 2). `.3dsx` only, as briefed for spike stage.

- **Hitch (was item 4) — patch APPLIED.** The dedicated lane's
  diagnosis (`phase1/hitch/diagnosis.md`) identifies the cause
  exactly: `logLine()`'s per-line `fflush` — a flush crossing a
  512-byte FatFs sector boundary did a physical SD write on the
  render thread, charged to the next frame, costing exactly one
  33.4 ms frame (model predicts 50/50 steady-state hitch windows).
  Their `fix.patch` applied to Build 4's source: fflush removed,
  `setvbuf(..., _IOFBF, 32768)` at fopen so the whole 90 s log
  (~28 KB) stays in RAM until fclose at exit. Trade-off (theirs,
  endorsed): a hard crash loses the SD log; bottom-screen stats are
  the backup. Stated on the test card.

## Textures (was item 2) — handed off mid-run, status reported honestly

Before the scope split arrived I had built and run a full texture
stage inside the v3 converter (ETC1 encoder with decode-verified
error metric, ETC1A4, RGB565/RGBA5551 escapes, convert-time mip
chains, PICA Morton tiling). Its measured results on village1, for
the sibling lane's benefit: 667 textures; alpha is PS2-style
(global max byte = 128 → ×2 scale); alpha classes opaque 443 /
binary 66 / gradated 158; at an MSE>200 escape threshold the split
was **ETC1 439, ETC1A4 222, RGB565 4, RGBA5551 2** (2 gradated
high-error textures kept ETC1A4); total 2,528,304 B with mips.
Per the scope change this is **not** Build 4's texture path and the
shipped bundle is geometry-only (`--no-textures`, num_textures=0);
the code remains in `fr3_to_j3d_v3.cpp` for the texture lane to mine
(ETC1 block packing and the PICA tiling are the fiddly parts; the
alpha-nibble order in ETC1A4 is my best-recollection layout and is
flagged as unverified in the source lane notes). The sibling lane's
`phase1/textures/` was still empty at Build 4 freeze time, so Build 4
ships the checker stand-in, stated plainly on the test card.

## Deferred (explicit, per brief)

- **Shrub / merc: DEFERRED.** Tie landed cleanly but the texture
  lane split consumed the integration window; shrub (21 draws,
  101,419 tris) and merc (50 models) are the next build's work, not
  silently dropped. Also deferred: wind tie (B5 per-instance path),
  sky tree, LOD selection/culling (bundle is everything-visible —
  frame rate will read as a floor), DrawMode bucket sorting.

## Deliverables

- `builds/JakP0-Build4.3dsx`
- `builds/sdcard-b4/` — `3ds/JakP0-Build4.3dsx`,
  `jakp0/config.txt`, `jakp0/village1-full-geo0.bin` (workspace only —
  ISO-derived, never committed)
- `builds/TEST-CARD-BUILD4.md` (also `phase1/TEST-CARD-BUILD4.md` for
  the repo)

## Walls / risks for the hardware run

- RAM: 504k verts × 32 B ≈ 16.1 MB linear + 2.4 MB indices, allocated
  per chunk at load. Expected to fit the New 3DS .3dsx heap; if load
  fails the build falls back to synthetic ribbons (bottom screen says
  so) — that outcome would be visible in the log header.
- No culling: 407k tris/frame unculled is ~3.6× the census mean view;
  a sub-60 number at repeat=1 is expected and is a floor, not a gate
  failure.
- First frame-rate read on per-draw state changes (≤243 draws, state
  deduped by flags word) — if state changes cost more than modelled,
  repeat=1 vs Build 2's repeat=3 (~44 fps) brackets it.

---

# Lane B (Spike 2 — renderer) worklog — Phase 1 / Build 5

Dec 3, 2026. Brief: wire the sibling lane's J3DT texture bundle
(`phase1/textures/village1.j3dt`, 667 textures, spec in
`phase1/textures/TEXTURE-SPEC.md`) into the Build 4 flight build.

## Done

- **Renderer (Build 5)** — `phase1/spike2-b5/` (copy of spike2-b4,
  BUILD_NUM 5). Changes vs Build 4:
  - New J3DT loader (`loadTextureBundle()`): reads
    `sdmc:/jakp0/village1.j3dt` from SD at boot (NOT embedded in the
    .3dsx), validates the 24-byte header (magic/version/count),
    parses the 76-byte records, and creates one `C3D_Tex` per texture
    in a static array (667 × C3D_Tex, heap/static — not stack).
    Payloads are pre-tiled for the PICA, uploaded verbatim.
  - Mips: `C3D_TexInitMipmap` where the record has >1 level; levels
    are copied while the bundle's stored-dims size math and
    citro3d's own level-size math agree (in practice every level up
    to citro3d's maxLevel; the bundle's extra sub-8px tail levels are
    skipped), with `GPU_LINEAR` + mipmap-linear filtering when any
    mip landed. Host-side check: the spec's per-level size formula
    reproduces every record's `data_bytes` exactly (667/667).
  - `bindDrawTexture(tex_id)`: binds the real bundle texture when
    the id is in range and the bundle loaded; otherwise the checker
    stand-in (bad id or missing bundle — never a crash, never a
    black screen). Per-draw blend/depth/alpha-test behaviour from
    Build 4 untouched; Build 4's log-flush hitch fix kept as-is.
  - Log: line 1 = build 5; the config line reports
    `bundle_textures=667` (the real loaded count; the geometry
    loader's J3DL texture count no longer feeds it). A failed bundle
    load adds an explicit `textures FALLBACK:` line and the bottom
    screen shows `CHECKER fallback`.

## Deliverables

- `builds/JakP0-Build5.3dsx` (builds clean with devkitARM; only
  warning is the pre-existing strncpy one carried since Build 2)
- `builds/sdcard-b5/` — `3ds/JakP0-Build5.3dsx`,
  `jakp0/config.txt` (same format as b4: data=village1-full-geo0.bin,
  repeat=1, bench_seconds=90), `jakp0/village1-full-geo0.bin`
  (copied from sdcard-b4), `jakp0/village1.j3dt` (workspace/SD only —
  ISO-derived, never committed)
- `builds/TEST-CARD-BUILD5.md` (also `phase1/TEST-CARD-BUILD5.md`
  for the repo)

## Open hardware question (on the test card)

- **ETC1A4 alpha byte order — still UNCONFIRMED on hardware** (the
  spec's flagged item). The card asks Nate to judge 4 specific
  ETC1A4 textures that the geometry actually references: #4
  (256×128 graded, 12 draws / ~52k tris — the big soft terrain
  detail sheets), #38 (128×16 binary — long thin cutout strip, the
  crispest verdict), #293 (environment-generic 64×64 binary, tie
  layer), #13 (128×128 graded). Correct = smooth fades / clean
  cutouts; swapped = colours right but transparency scrambled in
  blocky 4×4 patches. His one-line verdict settles it for the
  texture lane.

---

# Lane B addendum — Shrub conversion (post-Build 5)

Dec 3, 2026. The deferred shrub layer is now converted:
`phase1/shrub/` holds `fr3_to_j3d_v4.cpp` (v3 + a shrub stage),
the combined bundle `village1-full-shrub-geo0.bin` (tfrag+tie+shrub,
264 draws / 508,695 tris / 650,215 verts / 16 chunks — Build 5's
243 / 407,276 / 504,276 plus shrub's 21 / 101,419 / 145,939, with
the tfrag+tie chunks byte-identical to the Build 5 bundle), a host
validator, and `shrub-conversion.md` with the full account (shrub
has no visgroups — explicit strip ranges + restarts instead; UVs
are 4096-fixed-point, unlike tfrag; all 21 draws are alpha-test
GEQUAL aref=38 with blend on). No loader change is needed: a future
build just ships the new bundle and points config `data=` at it.
**Merc/characters remain parked for the animation lane** — not
attempted here.

---

# Lane B addendum — Build 8: the full-vegetation flight

Dec 3, 2026. Both spikes closed (Spike 1: Build 7 ARMV6 ALL-PASS on
hardware; Spike 2: Build 5's numbers stand), so the flight line takes
the converted shrub layer up:

- `phase1/spike2-b8/` — Build 5's harness copied verbatim; the ONLY
  source changes are `BUILD_NUM` 5→8 and the header comment (Build 8
  block added, stale "Shrub NOT in this build" line corrected). No
  loader change, per the shrub conversion's assessment (J3DL v3
  unchanged, MAX_CHUNKS 40 ≥ 16).
- Verified in the compiled artefact: `mov r3, #8` feeds main's
  log-header snprintf, `mov r1, #8` the console banner. Build is
  clean (only the pre-existing strncpy warning carried since Build 2).
- `builds/JakP0-Build8.3dsx`; `builds/sdcard-b8/` — `3ds/` 3dsx,
  `jakp0/config.txt` (data=village1-full-shrub-geo0.bin, repeat=1,
  bench_seconds=90), the combined bundle (md5 matches
  `phase1/shrub/`'s validated copy), `village1.j3dt` carried over
  from sdcard-b5 unchanged.
- `builds/TEST-CARD-BUILD8.md` (also `phase1/TEST-CARD-BUILD8.md`).
  The card states the expectation honestly: +101,419 tris (+24.9%)
  and +145,939 verts (+28.9%) of alpha-tested, blended vegetation,
  drawn unculled — a real dip from Build 5's ~35 fps is expected,
  plausibly high-20s fps; the log prices it exactly. The ETC1A4
  alpha verdict is re-asked with the shrub foliage (all cutout)
  as fresh witnesses.
- `phase1/phase1-status.md` written alongside: spike closures and
  Phase 1's remaining big rocks (merc+animation, texture streaming,
  the 2 stubbed 128-bit IR ops, carried debts) in one page.
