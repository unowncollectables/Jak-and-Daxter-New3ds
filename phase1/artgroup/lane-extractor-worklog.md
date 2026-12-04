# Lane: extractor-build (artdump) — work log

Date: Dec 3–4, 2026. Tool: `decompiler/artdump_main.cpp` + `artdump` target
in `decompiler/CMakeLists.txt` (clone at
`~/workspace/research_notes/jak-deep/downloads/jak-project`, HEAD acf0c39;
nothing committed or pushed — lead handles GitHub).

## What built

- `artdump` links `decomp, common, lzokay, fmt, stb_image, tiny_gltf, sound`
  (extractor's set minus `compiler`); no link trims needed.
- main() replicates `run_decompilation_process`'s minimal-for-extractor DB
  setup, runs `db.process_link_data(config)`, then for `VI1.DGO` and
  `GAME.CGO` feeds every `-ag` object file through upstream
  `extract_joint_group` + `extract_animations` into an ArtData map.
- Outputs (all in `~/workspace/jak-3ds-port/phase1/artgroup/`):
  `census.txt`, `reconciliation.txt`, `J3DA-FORMAT.md`, and 55 `.j3da`
  files (61 art groups found; 6 are anim-only with no joint group, so no
  .j3da per spec). Total output ~11 MB. Binary at
  `build/Release/bin/artdump` (copy of `build/Release/bin/decompiler/artdump`).

## Walls hit

1. **Build tree layout**: the real CMake binary dir is `build/Release/bin`
   itself, and `build.ninja` had been cleaned from it. Re-running cmake
   there initially failed because the loose `decompiler`/`extractor`
   executable *files* sitting in that dir (copies placed there by the
   Phase 0 run) blocked creation of the `decompiler/` target subdir.
   Fix: moved both files aside, reconfigured clean (no cubeb cache wall
   this time), built. Afterwards: `extractor` file restored to
   `build/Release/bin/extractor`; the `decompiler` file cannot coexist
   with the new `decompiler/` directory, so it is preserved as
   `build/Release/bin/decompiler-orig-copy` (and `extractor-orig-copy`
   alongside). First full build: 349 ninja steps, ~36 min on the
   throttled VM; incremental rebuilds ~30 s.
2. **data16 reconciliation**: first pass showed data64/data32 byte-exact
   everywhere but data16 short by 2–14 bytes per block, and no K±1/K±2
   reconciled. Root cause (verified, not assumed): data16 is the last
   stream in each qwc-sized block and upstream computes its size as the
   block remainder, so the block's quadword tail padding (0–15 B) lands
   entirely in data16. The game's own decompressor
   (`goal_src/jak1/engine/anim/joint.gc`, `decomp-fixed`/`decomp-frame`)
   consumes data16 exactly as simulated. Verified across all 3,578
   initially-flagged blocks: max data16 delta 14, zero anomalies.
   Final rule: data64/data32 exact + data16 residual < 16 B ⇒ reconciled.
3. **Breathe anim name**: the pilot clip's extracted object name is
   `sage-idle-ecorocks-breathe` — the `-ja` suffix exists only in the
   GOAL art-element name (`art-elts.gc`: `def-art-elt sage-ag
   sage-idle-ecorocks-breathe-ja 4`). The sanity check matches either.

## Headline census numbers — sage (sage-ag, VI1.DGO, key `sage-lod0`)

- **Joints: 74** (positions 0–73; 0=`align` parent −1, 1=`prejoint`
  parent −1, 2=`main` parent 1, … 73=`belly`). Matches the lead's
  expectation (74 joints; K = hdr num_joints = 72 transformq joints).
- **Anims: 5** — sage-idle-cannon (23 f), sage-idle-ecorocks-breathe
  (7 f), sage-idle-ecorocks-peer (13 f), sage-idle-levitate (8 f),
  sage-idle-levitate-backward (8 f, 272 blerc bytes; all others 0).
- **Breathe idle**: 7 frames, speed 0.0625 → framerate 3.75 fps →
  **duration 1.867 s**; compressed **2,736 bytes** control
  (fixed_qwc 94 + 7 × frame_qwc 11, ×16), 2,544 stream bytes.
  Sanity: quat lengths [0.9999, 1.0000]; scales [0.667, 1.724]; trans
  magnitudes [0.058, 170.36] m — the max is joint `cameraB` (jg 40), a
  camera helper with a large constant authored offset, not a body bone.
- `sage-lod0.j3da`: 200,428 bytes. Largest dump: `sidekick-lod0.j3da`
  (GAME.CGO, Jak himself) 2,878,636 bytes.

## Reconciliation verdict

**EXACT — 4162/4162 blocks reconciled** across all 61 art groups (fixed
block + every frame of every anim simulated): data64 and data32 consumed
byte-exactly with K = hdr num_joints; data16 exact up to the <16 B
quadword tail padding described above. No K-offset interpretation was
needed anywhere.

## Frame matrices (added at the playback-design lane's request)

For **all five sage anims**: `matrix_bits = 0`, so M0 and M1 both come
from the **fixed** block (not per-frame). Both are
**diag(1.5, 1.5, 1.5, 1)** — a constant uniform 1.5× scale, zero rotation,
zero translation (|trans| = 0.0000 m, dev3x3 = 0.5, entirely from the
1.5 diagonal). So for the breathe pilot the align/prejoint matrix path
is a constant scale, not identity and not animated. (Contrast
`sagesail-idle`: M0/M1 are exact identity.) Full per-anim table in
`reconciliation.txt`, section "frame matrices M0/M1".
