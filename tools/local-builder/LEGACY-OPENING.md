# Rebuild compatibility models, poses, and facial data

This code rebuilds 38 private legacy inputs of Build 64864. It keeps all
original textures, models, audio, and exports on the computer where the
owned disc is extracted. It is not an installer.

Use the port checkout containing these scripts, Python 3.11+, NumPy and
Pillow, and the pinned OpenGOAL source/build
`acf0c39262c03b9df5f4e2b7ff377c593cd2ae88`. Compile the two small C++20
helpers against that OpenGOAL build's `libcommon` with the OpenGOAL root
and `third-party/fmt/include` on the include path; the library must be
available to the loader on the local host. The verified execution used
the pinned Linux x86-64 toolchain. Windows-native linkage is not verified.

1. Use the owned original Jak 1 disc to make the `GAME.fr3`,
   `village1.fr3`, and `misty.fr3` files and the matching LOD0 GLBs.
   Generate the original STR linked annotations with the port's existing
   annotation-envelope recipe. Put the extracted STRs and the matching
   modern locally rebuilt opening poses in separate private directories.
2. For each local input FR3 run `Extract-Original-Merc-Tables IN.fr3
   PRIVATE_TABLES/NAME.j3mr`, with names GAME, village1 and misty.
3. Run the private roster tool for `eichar-lod0` and `sidekick-lod0`
   in GAME, and `sage-lod0` and `assistant-lod0` in village1:
   `Extract-Original-Face-Roster IN.fr3 NAME-lod0
   PRIVATE_TABLES/NAME-face-roster.txt`.
4. From this directory, run:

```text
python Build-Original-Legacy-Models.py PRIVATE_TABLES NEW_MODELS
python Build-Original-Legacy-Opening-Poses.py ORIGINAL_STRS ANNOTATIONS MODERN_POSES PORT_CHECKOUT NEW_POSES
python Build-Original-Legacy-Face-Tracks.py ORIGINAL_STRS ANNOTATIONS PRIVATE_TABLES OPENGOAL_JAK1_EXPORT PORT_CHECKOUT NEW_FACE_TRACKS
python Build-Original-Legacy-Eye-Tracks.py ORIGINAL_STRS ANNOTATIONS OPENGOAL_JAK1_EXPORT/textures PORT_CHECKOUT NEW_EYE_TRACKS
```

Use `--check-only` on the Python commands to keep only the verification
receipt. Every generated file must match the checked build's SHA-256.
The newer eye tracks do not use these legacy float and alpha conventions.
