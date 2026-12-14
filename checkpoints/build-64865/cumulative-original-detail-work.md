# Cumulative original presentation checkpoint (native validation pending)

This extends the original title/menu checkpoint. It is source-only work
under test, not a handheld installer or a claim of completed parity.

1. Copy `native-title-wave.inc` and `native-original-cinematic-face.inc` into
   the native source folder. Apply `native-cumulative-original-detail.patch`
   after the localized title and native menu change. Exact zero-fuzz replay
   and ARM compile/link passed.
2. `append-owner-title-waves.py ORIGINAL_TITLE_SCENERY LOCAL_OCEAN_SOURCE
   NEW_GEOMETRY NEW_BINDINGS` derives the optional wave title pack locally.
   Stage geometry as `jak3ds/title-village1-water.j3dl` and bindings as
   `jak3ds/title-village1-waves.j3tw`. In four verified original coastal
   grid cells, 297 vertices interpolate the adjacent actual original
   height keys against the engine's own ocean clock. The rest of the sky,
   water, land, actors, and camera are untouched. Host sanitizer checks
   verified interpolation, wrap, and fixed outer seams; no wave effects
   (foam/normal/environment replay) or handheld pacing claim.
3. The exact four locally built `*-d2-3.j3bf` face tracks from the 64864
   input set are required for the one restored D2 facial segment. The live
   renderer maps their original face vertices through the actual skin
   permutation and updates the bind-space positions before skeletal
   skinning. Host checked the exact model and corresponding original
   atlas digests and frame differences. This does not certify lip sync,
   every scene's morphs, or a physical replay.
4. The narrator's first upward shot can use the same original Village
   roof in camera-relative space without reshooting or altering the lens.
   Bottom screen stays quiet behind the real startup and cinematic path
   instead of leaving the obsolete debug loading card. The real native
   progress panels and live Field Journal draw independently as before.

No original assets or binaries are stored here. Verify a cold boot, original
title input, meaningful mouth differences on native playback, and the
normal New Game/Training route before giving anyone an installer.
