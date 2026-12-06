# Build 36 worklog — stale-LOD + FB source identification (the B34 verdict's items 1–2)

Tree: `phase1/spike2-b36/` (full copy of spike2-b34,
rebuilt). Identity frozen as ever: title
0x0004000004A4D000, CTR-P-JAK1, CIA version **36.0.0**
(parse-back verified with the parser calibrated on
B34's CIA first: ticket TID == TMD TID ==
0x0004000004A4D000 at file offsets 11292/12108 in
both files; TMD version at the calibrated offset
reads 34816 = 34.0.0 in B34's CIA and **36864 =
36.0.0** in this one; jak.icn found verbatim in the
CIA at offset 243456).

**Why 36:** 35.0.0 is PROPER-1 (the kernel line, its
own tree). This build is the B34 line's next step and
does not rebase onto PROPER-1's tree.

Scope: the Build 34 hardware verdict
(phase1/hardware-verdict-build5.md), next steps (1)
and (2), plus (3) carry the B34 set whole. The
palette/lighting real step stays scoped-not-built
(build32-worklog.md); nothing here touches the
vertex-colour bake.

## Item 1 — STALE-LOD: the old geo stays drawable until the new geo is resident

### The conviction it answers

B34: GEOMISS was 0 in every STAT until the first LOD
swap (village line 1955, tree5 → geo2) and accumulated
only around the walk's four swaps → 716 tiles / 195
frames; citadel ran 20 swaps under the same
discipline; lavatube's form was horizon pop-in
(322 tiles / 303 frames, final window 1/1). The
mechanism: B32's rule — sceneRender skips
non-resident LOD chunks, and lodSwapTree freed the
old payload at swap time — charges a terrain hole
for each swapped tree's sliced-install duration.

### The mechanism as shipped

Each `vs_slot` gains a **shadow chunk** and swap
state (`shadow`, `shadow_live`, `swap_owing`,
`install_shadow`, `draw_geo` — the geo of the payload
currently in `chunks[c]`, which during a swap is no
longer the slot's assigned geo):

- `lodSwapTree` no longer frees anything drawn. Per
  slot: an in-flight install at the old target is
  cancelled (its staging is old-target bytes); an
  uncommitted shadow is discarded. A slot resident at
  another geo is marked `swap_owing` +
  `install_shadow` and keeps drawing its old geo. A
  slot void at the target geo owes nothing to
  install; its old payload stays until the tree
  settles (below). A slot not resident installs
  directly, exactly as B34.
- `vsFinalizeChunk` is parameterised
  (`vsFinalizeChunkInto(c, ch)`): a swap install
  finalizes into the shadow — linear copies, per-geo
  draws/segs, VIS index, cell partition, texture
  demand — while `chunks[c]` renders untouched.
- `vsCommitSwap(c)` is the only place a drawn payload
  is replaced: `chunkFreePayload` (which unlinks the
  old payload from the walk grid first), the LOD
  draws copy freed, the shadow struct moved in. It
  runs only inside service steps (pre-frame), so the
  renderer sees old geo on one frame and new geo on
  the next — never a half-swapped chunk. Both
  services call it the moment a shadow pump completes
  (`vsServiceFrame` village, `lodPreloadServiceFrame`
  citadel), and `vsSyncInstall` commits after its
  pump loop, preserving the entry/preload contract
  (entry swaps are still fully synchronous before
  play; citadel's attach path is unchanged in shape).
- **Void settle** (`lodSettleTree`): a slot void at
  the target geo has no payload of its own there —
  its region rides a merged sibling. Dropping its
  stale payload at swap time would hole the region
  until the sibling commits, so the drop waits until
  every non-void sibling of the tree has committed;
  then the payload is freed and a `LOD settle` line
  names it. (B34's chunk 13 is exactly this case at
  geo1/geo2.)
- Service pickup: `vsServiceFrame`'s wanted set is
  now "not resident at the assigned geo" — a
  mid-swap slot is picked by the same
  view-discounted distance order, still gated by the
  VS_D_LOAD membership AABB test (a swapped tree
  beyond the load radius keeps its old geo until
  approached; `lodServiceFrame` won't re-trigger it,
  its `tr->geo` already equals the target).
  `lodPreloadServiceFrame`'s first-pending order is
  unchanged.
- Accounting: GEOMISS's rule is untouched (it counts
  non-resident wanted slots), so a mid-swap slot
  structurally cannot appear in it. The LOD
  STAT/FINAL line gains `stale_commits=` and
  `stale_frames=` (frames with ≥ 1 tree mid-swap,
  ticked by both services) beside `swaps=` — the
  acceptance pair: **swaps unchanged, GEOMISS ≈ 0,
  stale_frames > 0 across swap country**.

### The grid interaction (the brief's watch item)

B34's grid amortised rose to 1.73 ms/frame on the
swap-heavy route (B32: 0.448) because a swap made the
grid drop a tree's chunks at swap time and re-add
them at install. Stale-LOD does not add grid work:
the commit performs exactly the unlink B34's
swap-time free performed, and the service performs
exactly the link B34's install performed — one
unlink + one link per swapped chunk, as before, just
both at completion instead of split across the
window. During the window the OLD triangles stay in
the grid, so walk support never drops mid-swap
(B34's grid lost the tree's support for the whole
install). What to compare on hardware: `grid_ms`
(village WALK FINAL) and VSINSTALL churn
(`vs_install_bytes` total) against B34's 1.73
ms/frame and 46.5 MB. The install bytes themselves
are unchanged — the same payloads install; only
their visibility timing moved.

### Lavatube: the horizon ride-along

The window system is a different mechanism
(`win_tiles`, no LOD slots) and has no stale copy to
draw — a tile is resident or it isn't. The shared
principle (the old view must survive until the new
one is resident) is served there by arriving
earlier: `win_horizon`'s floor rises **4 → 6 s**
(static init, winOpen reset, adaptation floor, and
the install-cap tier threshold keyed off it; the
+2-per-missed-window climb to 8 s and the cap tiers
themselves are unchanged). The WINDOW open line
prints the live horizon, so the run self-reports
the arm.

## Item 2 — FBSIG: which store actually contains the presented frame

### The conviction it answers

B34's FBMAP: all 8 candidate mappings tie
(blocks=1/6, ramp=0/2) in every visit, and the six
centre reads at six known colours return ONE
identical value (0B0E14 — the loadProgress render
target's clear colour; B32's was 203040, the other
clear colour). The sampled memory does not contain
the presented pattern in any orientation:
`probeSampleFramebuffer` reads the **wrong buffer**.

### The instrument as shipped

At calibration time (the slot `fbCalScore` always
ran in — post-FrameEnd of the second presented
calibration frame), `fbSigDump()` scores **every
CPU-visible candidate store** against the pattern's
known signature:

- the pattern model is exact: `fbcalExpected(sx,sy)`
  reproduces fbcalBuildVbo's construction (four pure
  quadrant blocks + two corner markers over the
  R = x, G = 1−y ramp);
- each hypothesis is scored on the six known solid
  centres (fbCalScore's set) plus a coarse 10×6 grid
  against the full model (60 points, ±28/channel);
- stores: **gfx top-left** and **gfx top-right**
  (the 8 established orientation hypotheses each),
  **gfx bottom** (raw signature only — FNV-1a over a
  strided sample + distinct-byte count; the pattern
  is never presented there, logged as identification
  evidence), and the **render target's own colour
  buffer**, captured from `C3D_GetFrameBuf()` inside
  `fbcalDraw` while the calibration frame draws on
  it (16 hypotheses: {PICA-tiled Morton, linear} ×
  4 screen→native transforms × 2 channel orders,
  incl. the PICA RGBA8 A,B,G,R memory order);
- every store is **cache-invalidated before
  scoring** (`GSPGPU_InvalidateDataCache`) — the
  presented frame is GPU/DMA-written, and a stale
  CPU cache view is itself a live suspect for the
  uniform clear-colour reads B32/B34 saw.

Adoption is strict: a store wins only at centres
6/6 AND grid ≥ 54/60. The winner is recorded
(`fb_src` + its layout), the FBMAP receipt line
gains `src=`, and `probeSampleFramebuffer` reads
**that** store (invalidating it per sample), for
both arms. `proven=` stays 0 until a store wins.

If no store wins, the dump logs the retirement with
the best score as evidence — *"the presented frame
is unreachable from CPU in this architecture"* —
names the alternative (**a GPU-side copy of the
presented frame into a CPU-readable buffer at visit
time**), and the arm lines print `TEXPROBE-FB
retired` instead of numbers. The GX copy is NOT
implemented blind: if the verdict comes back
retired, that copy is the next build's item, aimed
by the signature evidence.

**Honest scope note:** the identification itself
executes on device — it is a runtime property of
the console's memory map, not something the host
gates can decide. What ships here is the instrument
plus the sampler rewired to obey it; Nate's run is
the identification. Class 42's Jak cell is
therefore unchanged by this build until the
hardware log lands.

## Item 3 — the B34 set, carried whole

- Texture flush, sampling-state unification, LOD,
  streaming, incremental grid, log discipline: all
  carried; the B34→B36 `main.c` diff is confined to
  the BUILD_NUM line, the horizon block, the LOD
  section, the LOD stats line, and the TEXPROBE-FB
  section (hunk list verified against the plan).
  `texcache.c/.h`, `skin_opt.h`, `skin_asm.s` are
  byte-identical to B34's (md5-verified).
- Budgets stand as the card's reads: village ≤ 20 s,
  lavatube ≤ 30 s, citadel ≤ 45 s entry;
  `sync_timeouts=0` on the LOGWRITER stop line.

## Gates

- Device build: clean link; warnings are B34's
  pre-existing strncpy set only. CIA parse-back
  above (36.0.0, frozen TID); SMDH reads Build 36.
- Grid host test: **ALL SETS EQUAL** (as B32–B34).
- Skinning gate (hostgate_r3.c): output identical
  to the B34 tree's run modulo the embedded
  source-path/line references the test prints
  (same checks, same by-design `GATE: FAIL (1674)`
  presence-assertion tail as B30–B34).
- Coalescing partition proof (host_coal.cpp):
  village1 **PASS** — 353 submissions/frame, merge
  6.08×, 0 violations / 15,300 chunk-frames,
  identical to the B31/B32 gate numbers.
- Statedump (`--fixed`): output byte-identical to
  B34's `statedump-after.out` — 0 divergences, the
  flush present on every path (item 3's no-touch
  receipt for the colour lane).
- Texcache: `texcache.c` byte-identical to B34's
  (md5 80784612f6f9c699f56976d65b440fa7 both trees);
  the B34 host-test record carries.
- Walk gate (ground_walk_test.py): runs clean; the
  case-4 swept-xz discrimination intact (the
  sampler is untouched by this build).
- Azahar smoke: attempted once (azahar-b36.sh,
  autofirst + autowalk village1, 240 s wall,
  evidence in spike2-b36/azahar-run/
  evidence-walk-20261205-194526). **STARVED — no
  harness log produced**, the B23–B34 pattern on
  this shared host. The build ships on the host
  gates above; hardware is the verdict, as ever.

## Package

builds/jakp0-build36-sdcard.zip (79,783,377 B):
B34's sdcard contents with CIA + .3dsx replaced by
B36's and config.txt rewritten for B36 (defaults
only; the Build 36 section documents both items).
Every data bundle byte-identical to B34's
(`diff -rq` clean over jak3ds/). Card:
builds/TEST-CARD-BUILD36.md. Push paths staged at
repo-push/jak-build36.paths-nul (25 paths) — NOT
pushed.
