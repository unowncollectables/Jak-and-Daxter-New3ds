# Build 21 lane — linear-pool telemetry + the lavatube residency problem

Opened Dec 4, 2026 from the Build 20 hardware verdict
(`hardware-verdict-build5.md`, Build 20 section). Source tree:
`phase1/spike2-b21/` (copied from spike2-b20; compiles clean,
heap patch step fires, BUILD_NUM 21). This lane has three parts:
two convicted code fixes (done in the tree), one measurement
build (the tree IS that build), and one design problem (open).

## What Build 20 proved

1. Village2 cast is 6/9 with the 48 MiB heap. warrior / gambler /
   geologist still fail at the combined alloc stage; sharkey
   (a Build 19 failure) now loads. Failing requests are
   78–92 KB of linear memory; later 43 KB and ~0 KB requests in
   the same load succeed.
2. Lavatube's geometry load fails at chunk 21/34 with
   29.91 MiB cumulative. Its bundle is host-verified perfect
   and its total geometry footprint is 48.43 MiB of linear
   memory — larger than the whole heap.
3. Both failures sit just under a ~30–32 MiB effective ceiling.
   The 48 MiB figure is verified only as a word in the .3dsx
   header; the runtime grant under the .3dsx loader has never
   been measured. The Build 19 theory ("32 MiB heap too small,
   raise it") is therefore revised: either the grant is capped
   near the old size, or the pool's free space fragments below
   ~78 KB largest-block by the time a second level loads, or
   both. The leak plugs (which freed the failures' partial
   allocations before sharkey's attempt) are a sufficient
   explanation for the one-character improvement on their own.

## Done in the spike2-b21 tree

- **Split stage names** in loadMercFor: the combined
  `alloc-pos-sbuf` check is now three sequential stages —
  `alloc-pos` (linearAlloc, 12 B/vert), `alloc-sbuf`
  (linearAlloc, 20 B/vert), `alloc-newslot` (malloc,
  4 B/vert) — each with cleanup identical in effect to the
  Build 20 combined branch. Build 20's log could not say which
  pool failed; Build 21's will.
- **lfree telemetry**: `linearSpaceFree()` is logged at every
  level entry (`HEAP level=<id> lfree=<bytes>`), appended to
  every merc LOADFAIL line (`lfree=`), and on geometry failure
  (`GEOFAIL after <n> chunks lfree=`).
- **Fail-path leak plugged** in loadRealData: the in-flight
  chunk's verts/indices/draws are freed before returning false
  (pre-21, `num_chunks` never covered the failing chunk, so
  unloadLevel skipped it — up to ~2 MiB leaked per failed
  load, straight into the next level's pool).

## The Build 21 test (for the card)

Cold boot, in this order — order is the experiment:

1. **Village2 FIRST** (before any other level). Read the HEAP
   line at entry and any LOADFAIL lfree values.
   - 9/9 cold → the ceiling is session residue/fragmentation;
     the fix direction is pool hygiene (or loading the cast
     before geometry), not size.
   - Same three failing cold, with lfree large → fragmentation
     inside village2's own load, or the failing pool is not
     the one lfree measures (the split stage names say which).
   - Same three failing cold, with lfree small (<1 MiB) → the
     runtime grant really is ~32 MiB class; the header patch
     is not taking effect under this loader and the fix moves
     to the packaging/loader layer.
2. **Lavatube** (any position). The GEOFAIL line gives the
   chunk count and lfree at the wall — it sizes the residency
   redesign's starting conditions. It will still fail; the
   failure is now instrumented, which is the point.
3. Citadel re-fly with the log allowed to close (Build 20's
   capture truncated mid-cast-load; no verdict exists).

## Open design problem — lavatube residency

Lavatube cannot be made loadable by pool tuning: 48.43 MiB of
geometry vs a 48 MiB heap that must also hold the batch VBO
(~0.9 MiB), the character set, and allocator overhead. Options,
in rough order of fit with the existing harness:

- **Chunk streaming window**: keep only chunks within a radius
  of the camera resident (the level already loads chunk-wise;
  the orbit camera's position is known per frame). Needs an
  eviction + reload path and a hysteresis band; the texcache
  is the in-tree precedent for budgeted residency.
- **Vertex footprint cut**: the 32 B vertex (pos 12 + uv 8 +
  colour 12) could pack colour to 4 B and uv to 4 B halfs —
  ~20 B/vert would take lavatube to ~30 MiB. Touches every
  bundle and the shader input layout; bigger blast radius.
- **Split the level bundle** into two half-levels at the
  converter (the .wld census already splits at 65,536-vert
  boundaries for chunks; a coarser split is a converter-only
  change, but the selector then shows two lavatubes — ugly).

Recommendation: prototype the streaming window; it is also
the shape the real game needs (no shipping level can assume
full residency on this hardware), and the culling A/B — blocked
on lavatube loading at all — rides on it.

## Also still on the board (unchanged by this lane)

- Skinning: the bucket stage still dominates every hero call
  (sub_bucket 0.43–0.78 ms of each ~0.9–1.3 ms in both
  villages' Build 20 FINALs). Named next skinning target.
- tfragment VIS and geo2/geo3 LOD bundles: unbuilt lanes.
- Bucket-1 asm qemu bit-exact re-run: still owed (qemu-arm
  absent from the VM).
- Eyes items: foliage alpha, citadel cast, half-rate motion.
- Phase 0 exit gate: Nate's GO / REDEFINE / PARK call.
