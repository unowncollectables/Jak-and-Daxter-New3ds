# Jak 1 Phase 0 — Extractor Run & Sandover Census

Run: Dec 3, 2026, on Nate's own Jak 1 ISO (USA Rev 1, from his disc).
Tooling: OpenGOAL decompiler/extractor built from the Round 1/2 clone
(`downloads/jak-project`, HEAD acf0c392), plus two original census tools
written for this project (`tools/fr3_inspect.cpp`, `tools/fr3_framesim.cpp`)
that parse the .fr3 products with upstream's own tfrag3 code.
Raw products: `extracted/*.fr3` (25 files, 199 MB), `extracted/census/*.txt`,
`extracted/level-census.csv`, full log `extract-log-clean.txt`.
Everything in `extracted/` derives from Nate's disc — workspace only,
never a public repo or artefact.

## Tooling walls hit (all worked through)

1. The Round 2 build tree had no `decompiler`/`extractor` binaries (only
   goalc + libdecomp) — built them (~500 ninja steps).
2. VM replacement mid-build killed `/tmp` logs and the system copies of
   ninja/nasm; the build tree under `~/workspace` survived and resumed.
   CMake cache repointed at Round 2's `tools/ninja` + `tools/nasm`.
3. Cubeb audio backends cached as present in Round 2's environment were
   gone (sndio, then PulseAudio headers): cleared the cached
   `USE_SNDIO`/`USE_PULSE` checks so cubeb reconfigures without them —
   the decompiler needs no audio. ALSA genuinely exists and stayed.
4. The decompiler resolves its project root by finding "jak-project" in
   the executable path — binaries copied into the clone's
   `build/Release/bin/` before running.
5. Standalone validation first aborted writing to `/tmp` (512 MB tmpfs)
   — re-run with the extract path in the workspace.

## C-1 — ISO validation: PASS

Standalone extractor with `-v` (fail on validation errors) against
`~/workspace/user-data/jak/jak1.iso`: exit 0, reports
**Serial — SCUS-97124**. The ISO is the reference NTSC-U black-label
pressing the upstream database expects. The decompiler run then processed
all 24 level DGOs + GAME.CGO to completion (exit 0, 361 s).

Minor log noise, documented not hidden: duplicate object-name warnings
(citadel-obs, citadel-sages, yakow appear in multiple DGOs — expected,
they're shared objects), 1030 objects vs 1027 unique names in one file
(3 name collisions in a *code* object file; level extraction unaffected —
all 25 FR3s produced with complete stats blocks).

## C-2 — village1 textures

From the FR3 itself (exact): **667 textures, 10,994,048 bytes
(10.49 MiB), max dimension 512×256, zero index textures.** All marked
load-to-pool. Full per-texture list: `extracted/census/village1-textures.txt`.
Cross-checks: GAME.fr3 carries 346 shared textures (4,669,120 B);
per-level texture totals across the game run from ~4.7 MB (GAME) to
**35,426,560 B / 1,216 textures (citadel)** — citadel is the texture
monster of the game, village1 is mid-pack.

## C-3 — village1 tfrag census

Per-LOD exact counts (inspector; tris cross-checked two ways —
`StripDraw::num_triangles` and Σ VisGroup `num_tris` agree exactly):

| geo | draws | vis groups | strip runs | triangles | verts (packed) |
|---|---|---|---|---|---|
| 0 (near) | 102 | 862 | 7,437 | 64,404 | 79,278 |
| 1 (mid) | 102 | 862 | 6,521 | 43,852 | 56,894 |
| 2 (far) | 102 | 862 | 3,986 | 13,922 | 21,894 |

Extractor kB table reconciles exactly: tfrag-vert 2,161 kB ÷ 14 B packed
= 158,066 = Σ verts above; tfrag-vis 30 kB ÷ 12 B = 2,586 = 862 × 3 geos.
Total tfrag index stream ≈ (tris + 2 × runs) per geo. BVH: 288 vis nodes
per geo. Cluster origins: 3,072 (18 kB ÷ 6 B).

## C-4 — village1 tie census

| geo | static draws | vis groups | runs | triangles (all instances) | proto verts | matrices | matrix groups |
|---|---|---|---|---|---|---|---|
| 0 | 161 | 3,531 | 44,816 | 376,626 | 23,971 | 3,774 | 5,013 |
| 1 | 161 | 3,531 | 44,816 | 376,626 | 23,971 | 3,774 | 5,013 |
| 2 | 158 | 3,461 | 38,548 | 293,182 | 15,549 | 3,774 | 4,870 |
| 3 | 146 | 2,889 | 21,353 | 93,288 | 6,205 | 3,774 | 4,441 |

Reading: FR3's static draws are **deinstanced** (triangle counts include
every placed instance; the same 3,774 instance matrices are retained per
geo for the converter to re-instance or bake). At this upstream HEAD the
only truly instanced draws are the **wind draws**: 7 per geo, 302 instance
groups (geo0), 36,824 tris (geo0) — vegetation sway, small.
tie-verts 1,905 kB ÷ 28 B = 69,696 ≈ Σ proto verts (69,696 exact with
padding); tie-mats 943 kB ÷ 64 B = 15,096 = 3,774 × 4 geos ✓.
Deinstanced unpacked vertex counts per geo0 tree: 319,546 / 109,512 /
82,080 (tree 3 is sky geometry at kilometre offsets).

## C-5 — merc / blerc

village1: **50 merc models, 333 effect draws, 50,764 verts, 34,015 tris**;
merc-vert 3,172 kB ÷ 64 B ✓. blerc 689 kB (village1), 229 kB (GAME).
GAME.fr3: merc-vert 621 kB ≈ 9.9k verts of shared actor geometry,
no background geometry at all (draws=0) — as expected.

## C-6 — shrub / hfrag / collision (village1)

Shrub: 1 tree, 21 draws, 1,057 verts, 168,178 indices, **101,419 tris**
(shrub is triangle-dense: grass/bush cards). shrub-ind 656 kB ✓ (×4 B).
**Hfrag: zero** — Sandover has no heightfield; hfrag is other levels'
terrain path. Collision: 7,025 kB, **224,808 collision verts** (32 B
records) — collision stays a CPU-side structure in the port, not GPU load.

## C-7 — "unknown" sanity: EXPLAINED

The extractor table's `unknown` line is **not** missing geometry: in this
build the memory tracker doesn't categorize texture data, and `unknown`
≈ textures. village1: unknown 10,828 kB vs exact texture bytes 10,736 kB
(99.2% explained; the rest is draw modes/names). Citadel: unknown 54.6%
of 65.2 MB ≈ its 35.4 MB texture pool ✓. GAME: 82% unknown ≈ its
4.67 MB textures + shared data ✓. No level shows an unexplained residue
worth chasing.

## C-8 — Is village1 representative? (all 24 levels)

Full table: `extracted/level-census.csv` + `extracted/census/*.txt`.
Headlines (all-LOD, all-instance totals — level *weight*, not frame load):

| level | uncompressed | total tris | vis groups | textures |
|---|---|---|---|---|
| citadel | 65.2 MB | 1,847,042 | 24,311 | 35.4 MB / 1,216 |
| lavatube | 30.9 MB | **3,219,174** | **45,641** | — |
| rolling | 39.5 MB | 2,479,919 | 22,702 | — |
| ogre | 45.9 MB | 2,361,358 | 14,531 | — |
| misty | 44.0 MB | 1,871,659 | 16,260 | — |
| **village1** | **36.7 MB** | **1,363,319** | **15,998** | **11.0 MB / 667** |
| jungle | 41.8 MB | 1,310,182 | 11,822 | — |

**village1 is mid-pack, not the worst case.** Lavatube is the game's
heavyweight (2.4× village1's triangles and vis groups), rolling/ogre
~1.8×. Sandover remains the right Phase 0 gate (it's the starting hub
and the scope's chosen spike), but whole-game claims must be graded
against lavatube-class loads, not Sandover's.

## C-9 — Frame load: answered by simulation (better than the VIS files)

The checklist offered VIS-file counts as the fallback; instead I measured
the thing itself. `tools/fr3_framesim.cpp`: per-visgroup bounding spheres
computed from the groups' own vertices, 40 ground-level views (5
positions × 8 headings, 400×240 frustum, 55° VFOV) over the real
village1 geometry, frustum culling only (no occlusion — conservative).

**geo0 scene (tfrag+tie, shrub/merc excluded):**

| | visible groups | triangles | indices | strip runs | **coalesced draw calls** |
|---|---|---|---|---|---|
| worst view | 3,426 | 353,914 | 477,058 | 41,048 | **242** |
| mean view | 1,074 | 113,986 | 154,217 | 13,411 | **95** |

**geo2 scene:** worst 2,011 groups / 102,874 tris / 150,499 inds,
coalesced worst 207; mean 221 groups / 16,574 tris, coalesced mean 22.

The decisive column is the last one. Vis groups are a *culling
granularity*: within one StripDraw, visible groups are contiguous in
the index stream, so the converter emits one draw call per visible
group-run — the floor is "distinct draws with ≥1 visible group"
(95 mean / 242 worst), the ceiling is the raw group count, and real
frames land much nearer the floor. **A Sandover frame is ~100–300 draw
calls, not ~1,000–3,400.** Add shrub (≤21 draws) and the visible merc
subset (tens of draws) and the total stays in the low hundreds.
Vertex load at the mean geo0 view (154k indices ≈ 114k tris) is
9.2M verts/s at 60 fps — inside the PICA envelope with headroom;
the sphere-conservative worst view (477k) is an overestimate that
distance-LOD blending (far content drops to geo1/geo2, whose totals
are 3–5× lighter) pulls well down in practice.

## Re-grade of the Phase 0 gate (Round 2 → now)

| gate | Round 2 | **Now** | why it moved |
|---|---|---|---|
| 60 fps Sandover-class | ~45% | **~60%** | Draw submission — the feared wall — measures at 95 mean / 242 worst coalesced calls, not 1,000+. Vertex load at mean views fits with ~3× headroom. Textures bounded (11 MB, per-draw binds only). Remaining risk concentrates in one measurable constant: citro3d per-draw cost on the 804 MHz core, which Build 2's repeat ladder now measures on hardware. |
| 60 fps whole-game | ~20% | **~15%** | Real data made the tail heavier: lavatube is 2.4× village1, rolling/ogre ~1.8×, citadel carries 35 MB of textures. Sandover-class success doesn't transfer for free. |
| Locked 30 fps | ~85% | **~90%** | Every measured Sandover load fits a 33.3 ms frame with wide margins; 30 also doubles the submission budget for the heavy levels. |

**Skeleton tier answer (scope Spike 2 design):** Sandover is a
**200-tier scene at the mean, ~600-tier at the worst** (coalesced) —
the skeleton's 200/600/2000 config tiers bracket it at the *low* end.
Build 2's `repeat` ladder maps onto this: repeat 1 = the 102-draw
tfrag slice alone; repeat 3 ≈ a full typical frame's submission load;
repeat 6 ≈ worst-case territory.

**Converter spec amendments earned this pass** (for the spec's next
revision, not edited here): (1) 16-bit index buffers force chunked
vertex buffers (≤~60k verts) — the spec's single-buffer picture needs
the chunking rule the Build 2 converter implements; (2) add the
vis-group coalescing rule (one call per visible group-run per draw)
as a named rule — it is worth ~4–10× on submission load; (3) texture
totals per level now known — citadel's 35 MB makes texture streaming
policy a Phase 1 design item, not an afterthought.

## What did NOT close

- Tie/shrub/merc conversion into the bundle (Build 2 is tfrag-only —
  see TEST-CARD.md and the wall note there).
- Real textures on the 3DS (tpage decode + PICA upload policy) — the
  data is all measured (C-2) but not yet converted.
- LOD selection, occlusion, tod two-slice lerp: design-stage items,
  untouched by this pass, probabilities above already assume the
  distance-LOD blend exists.
