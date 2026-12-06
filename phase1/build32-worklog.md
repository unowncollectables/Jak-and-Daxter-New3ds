# Build 32 worklog — the B31 verdict's fix build: the taxes come out

Tree: `phase1/spike2-b32/` (full copy of spike2-b31,
rebuilt). Identity frozen as ever: title
0x0004000004A4D000, CTR-P-JAK1, CIA version **32.0.0**
(parse-back verified with a parser calibrated on B31's
CIA first: ticket TID == TMD TID == 0x0004000004A4D000,
TMD version 32768 = 32.0.0 at the calibrated offset,
product CTR-P-JAK1, jak.icn md5
16e1c36b34ea75f5aee79b2bff5612d7 — the carried icon,
byte-identical to B31's). B31's trio machinery
(vstream, LOD, texmip, SELFLOG) all stays; this build
removes the taxes that hid its wins. Scope and
acceptance numbers: the Build 31 hardware verdict
(phase1/hardware-verdict-build5.md), whose budgets are
this build's card.

## Item 1 — THE LOG TAX (headline)

The B28 log-writer's load regime synced on
`log_bytes_total` — a counter of ALL logged bytes —
while `log_ring_out` advances only over RING bytes.
The first direct-written load line diverged the two
counters permanently; every later load line (and
every `logFlush()`) waited on an unreachable target
and burned the full 1.000 s bounded wait. B31 paid
it 2,534 times (~39.4 min of its session: village
tex stage 1.020 s/texture, citadel's 1.157 s/texture).

**Fix (the accounting, not the discipline):** every
sync target is now expressed in ring-byte space — a
snapshot of `log_ring_in`, the total bytes the ring
has ever taken:

- `logLine()` load regime: `logSyncBytes(log_ring_in)`
  (was `log_bytes_total - len`). The ordering guard's
  semantics are unchanged — a direct line still waits
  until everything the ring took *before* it is on the
  card, then writes directly + fflushes under the file
  lock. Class-67 durability is untouched: loads and
  FINAL still land per line before `logLine` returns.
- `logFlush()`: `logSyncBytes(log_ring_in)` (was
  `log_bytes_total`).

**The new invariant, stated once:** sync targets live
in ring space only; direct-written bytes are never
part of a target. Since the writer monotonically
advances `log_ring_out` toward `log_ring_in`, every
target is reachable by construction, a load line's
wait is bounded by real drain time (~ms), and
`sync_timeouts` becomes a regression counter. The
`LOGWRITER stop` line now prints **unconditionally**
so the counter is on every run's record (B29's 2,114
timeouts were filed as weather precisely because the
line only spoke when something else also failed).

**Acceptance (hardware, the card reads them):**
sync_timeouts = 0; LOADTIME village1 entry ≤ 20 s,
lavatube ≤ 30 s, citadel ≤ 45 s. The verdict's own
recovery arithmetic (village tex 546.61 → ≈ 5–15 s of
real memcpy + TexInit work) is what the budgets are
priced against; the remaining real load work (scan/
partition ≈ 10 s village geo, cast loads) is inside
the same totals and is NOT hidden by this fix.

## Item 2 — GRIDREBUILD: incremental grid

B31: 49 full-resident rescans (~458k tris), 777–1,739
ms each, 65.2 s of the walk, ≈ +6.0 ms/frame — it
spent LOD's entire frame win (walk total_AVG 36.59
vs B30's 28.99).

**Design:** per-cell linked lists over a growable ref
pool (entries recycled through a free list). The
extent is fixed once at build from ALL chunks' AABBs
(the vs_slots carry them even for non-resident
chunks; the preload path's resident set is complete
by construction), so a late install can never outgrow
the grid.

- Install completes (vsServiceFrame) →
  `walkGridAddChunk(c)` links only that chunk's
  triangles.
- Chunk freed (chunkFreePayload — the single free
  path, LOD swaps included) → `walkGridRemoveChunk(c)`
  unlinks exactly its own, while its verts/indices are
  still valid. The first tri touching a cell unlinks
  all of the chunk's entries there, so removal cost is
  bounded by the chunk's own footprint.
- `walkSupport` is rule-identical (same triangle set
  per cell; it takes the max valid y, so list order is
  immaterial) — the host walk gate stays byte-exact
  (below).

**Host proof (new, `spike2-b32/grid_host_test.c`):**
the grid section compiled verbatim against stub types;
300 randomised install/free steps over synthetic
chunks, per-cell triangle SET compared against a
brute-force reference build after every step —
**ALL SETS EQUAL**, ref counts consistent throughout.
Per-op cost on hardware is read from WALK FINAL's new
counters (`grid_adds/grid_removes/grid_ms_sum/
grid_ms_max/grid_refs`): budget ≤ 0.5 ms/frame
amortised, no op slice > 50 ms (a whole village chunk
is ~30k tris; the B31 rebuild it replaces scanned
458k).

## Item 3 — Citadel LOD swaps sliced + dwell floor

- **Sliced swaps (preload path):** `lodSwapTree` on
  citadel no longer `vsSyncInstall`s every slot. It
  marks slots `lod_pending`; `lodPreloadServiceFrame`
  (flight loop, beside lodServiceFrame) pumps one
  slot at `VS_SLICE_BYTES`/frame through the same
  `vsPumpInstall` the village path uses. Entry swaps
  in `lodAttachPreload` keep the preload contract —
  synchronous — bracketed by `lod_entry_sync`.
  sceneRender gains the matching skip: a non-resident
  chunk under LOD is a hole for a few frames, never a
  NULL-verts draw (the village discipline, extended).
- **Dwell floor:** a tree that swapped < 10 s ago
  (`LOD_DWELL_TICKS`, stamped in lodSwapTree) holds
  its geo regardless of band arithmetic.
- **Minimum-tri floor:** a tree under `LOD_MIN_TRIS`
  (256) tris at BOTH geos never swaps — B31's trees
  1/3 (20–140 tris) fluttered geo1↔geo2 four times
  each for nothing. Tree-4's 11 MB re-installs ×3 are
  what the dwell is really for (B31 install bytes
  65.7 MB against a 21.6 MB entry set).

## Item 4 — Lighting / vertex colour: carriage PROVEN CLEAN; brightness is the stand-in

Host check first, as the verdict ordered
(`spike2-b32/vcol_check.py`, run against the shipped
B31/B32 bundles — the data files are byte-identical):

- **Preload vs vstream (geo0): identical by
  construction.** Both readers move the same file's
  bytes verbatim — `loadRealData` freads into
  `ch->verts`; `vsFinalizeChunk` memcpys from the
  staged file bytes. No colour transform exists in
  either loader (grep-verified: the only `->color`
  writes in main.c are the merc path's rgba/255 and
  the UI/probe quads).
- **LOD geos carry the bake:** village1 geo0 mean
  colour (0.1467, 0.1446, 0.2048) over 650,215 verts;
  lod1 (0.1404, 0.1391, 0.1966), lod2 (0.1203, 0.1208,
  0.1668); matched-chunk mean deltas +0.004/+0.004/
  +0.011 (lod1) and −0.006/−0.006/−0.003 (lod2) —
  decimation noise, no systematic lift. **Zero**
  verts at (1,1,1) and zero ≥ 0.999 in all three
  bundles (1,477,143 verts). Citadel: same picture
  (deltas ≤ 0.003, zero white).

So no path ships unbaked/white colours. The
brightness Nate sees is therefore the palette
stand-in itself: the world renders TEV MODULATE of
texture × the converter's baked per-vertex colour,
and the bake is Build 2's **midday palette-4**
stand-in (`kPalette = 4` in the converter's tfrag
and tie paths) — a fixed noon that has ridden every
build. There is no dynamic lighting model anywhere
in the harness (no light source, no per-frame
time-of-day, no material response beyond the bake).

**Scoped, NOT built (the named next item):** the
real lighting step is a converter+harness pair —
(1) converter: emit the vertex colour UNBAKED
(base rgba) alongside the palette index (or a second
colour stream), so time-of-day becomes a runtime
choice instead of a convert-time one; (2) harness:
a time-of-day uniform (palette select + ambient
scale) applied where the bake is currently implicit,
with the game's own palette for the visit's hour as
the reference; (3) the discriminator is a host
side-by-side (same chunk, palette-4 noon vs the
game's Sandover morning) before any hardware minute
is spent. Until then, B32's card judges brightness
as a known stand-in, not a defect under test.

## Item 5 — Probe hardening: the instruments fire on their own

- **FB geometry:** `probeSampleFramebuffer` accepts
  both reported geometries — 400x240 (flight) and
  240x400 (walk; B31's village visit was skipped on
  exactly this). The store is one portrait buffer
  either way; the BGR8-rotated mapping is a property
  of the store and is unchanged. The header line now
  logs the reported dims.
- **Frame-counted visits:** the visit clock is
  presented overlay frames. Arm flip requires the
  ship arm's FB sample + `PROBE_ARM_FRAMES` (40)
  presented frames; the visit completes the same way
  on the lvl0 arm (`reason=done`). The only
  wall-clock left is a 900 s anti-wedge backstop.
  B31's flight visits died at frames=2 under an 8 s
  timeout inside ~5 s frames; that failure mode is
  gone by construction.
- **The visit runs the world arm itself:** at the
  flip it calls `texmipApply(true)` (world textures
  clamp to level 0 for the lvl0 sample); at visit
  begin it forces the ship arm if the session was
  clamped; at visit end (any reason) it restores the
  session arm recorded at begin. Y remains a free
  bonus toggle in both loops.
- SELF discipline unchanged — 16/16 again expected.

## Item 6 — Coverage: visibility-ordered installs

B31's walk ended chunks=15/17 with GEOMISS 1,080
tiles: the service picked by AABB distance, which
**saturates** on village1 — the host census (this
build) shows 15 of 17 chunks' AABBs contain the
spawn (distance 0.0), so the pick was effectively
chunk-index order and the world arrived behind the
player's eyes.

- **Pick key:** chunk CENTROID distance, discounted
  up to 45% by alignment with the view direction the
  loops publish per frame (`vs_view_*`: walk =
  camera eye→target; flight = eye→level centre).
  The visible set now completes first. Membership —
  what counts as wanted, and what GEOMISS counts —
  stays AABB distance ≤ VS_D_LOAD.
- **Entry radius arithmetic (host census, village1
  geo0, from spawn (0,−30)):** 16 of 17 chunks sit
  ≤ 35 m AABB distance; chunk 3's AABB reaches to
  13.5 m (its centroid is the sky, at (−1689,−2592)
  — centroid ordering deprioritises it, AABB
  membership keeps it wanted); the one true outlier
  is **chunk 2 at 97.1 m, 3,568 B** — 7.1 m outside
  B31's 90 m radius, i.e. the named hole. Raising
  `VS_D_LOAD` 90 → 110 m costs exactly those 3,568 B
  of extra entry work and closes the class; total
  geometry is 23,863,290 B and the entry set was
  already 21.6 MB of it, so the raise is ~free. The
  card's residency target: chunks 17/17 on the
  walked route.

## Host gates (all re-run on the B32 tree)

- Walk gate (ground_walk_test.py): output
  **byte-identical to B30's** (routes + the case-4
  swept-xz landing) — the sampler rules are
  untouched; only the grid container changed.
- Grid host test (new): ALL SETS EQUAL over 300
  randomised add/remove steps (above).
- Skinning gate (hostgate_r3.c): byte-identical to
  B30's shipped bucket-off output (zero value
  failures; the "GATE: FAIL (1674)" tail is B30's
  own by-design presence-assertion count).
- Coalescing partition proof (host_coal.cpp): PASS
  — village1 353 submissions/frame, merge 6.08x, 0
  violations / 15,300 chunk-frames; citadel 0 /
  17,100. Identical to B31's gate numbers.
- Texcache host test: output byte-identical to the
  B31 tree's run (texcache.c untouched, md5
  93318364c20e3d78d8d592d0bf530f8a on both trees).
  Both runs show the same 10 pre-existing
  "reopen"-family CHECK failures in the test's
  later stages while its byte-identity sections
  (667/346/1013, slot remaps, purge reload) pass —
  recorded here plainly: the B31 worklog's "ALL
  CHECKS PASSED" does not reproduce in this
  environment on EITHER tree, and B32 changes
  nothing in that file, so the gate reads
  no-regression, not all-pass.
- Vertex-colour check (item 4): carriage clean
  (above); scripts kept in the tree
  (vcol_check.py / vcol_check_citadel.py).
- LOD data gates: not re-run — B32 touches no
  converter output; the package's data files are
  byte-identical to B31's (diff-verified), so
  B31's byte/partition/tree gates stand.
- CIA parse-back: see header.
- Azahar smoke: attempted once (autofirst +
  autowalk village1, 240 s wall, evidence in
  spike2-b32/azahar-run/evidence-walk-20261205-155208).
  **STARVED — no harness log produced**, the
  B23–B31 pattern on this shared host, compounded
  by a missing seed: `$HOME/user/config/qt-config.ini`
  does not exist in this environment, so Azahar
  never received the staged sdmc_directory pointer
  (the failure is in the driver log, not the
  harness). The build ships on the host gates
  above; hardware is the verdict, as ever.

## Package

builds/jakp0-build32-sdcard.zip: B31's sdcard
contents with CIA + .3dsx replaced by B32's and
config.txt rewritten for B32. All data bundles
byte-identical to B31's (diff-verified — B32 is a
code-only build). Card: builds/TEST-CARD-BUILD32.md.
Push paths staged at repo-push/jak-build32.paths-nul
— NOT pushed.
