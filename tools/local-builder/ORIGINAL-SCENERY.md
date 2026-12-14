# Rebuild original scenery for Build 64864

These Python tools build private input data for the same integrated Build 64864.
They are not an installer or a complete ISO-to-SD package. Do not check the
original ISO, extracted assets, or packed scenery into source control.

Use Python 3.11 or later with NumPy and Pillow. The matching source tables
were verified using OpenGOAL commit `acf0c39262c03b9df5f4e2b7ff377c593cd2ae88`.
Use the matching private OpenGOAL `decompiler_out/jak1` exports from an owned
disc: its `levels` folder has the Misty, Intro, Village1, and Beach background
GLBs; its `textures/village1-vis-alpha` folder has the eight Village snapshots.
The matched `sihis-b-camera.j3ca` and `sihis-c-camera.j3ca` are separate outputs
of the original-camera recipe. Let `GFX` mean `goal_src/jak1/engine/gfx` in
the pinned OpenGOAL checkout, and `PORT` mean this port's checkout root.

Run each converter against a separate, new output path on the computer
holding your original data. The output paths are examples, not SD paths.

```text
python Build-Original-Mid-Ocean.py GFX/ocean/ocean-tables.gc beach-original-ocean-mid.j3dl
python Build-Original-Village-Sky.py EXPORT/textures/village1-vis-alpha GFX/mood/mood-tables.gc GFX/sky/sky-tng.gc private-village-sky
python Build-Original-Opening-Scenery.py EXPORT/levels PORT CAMERAS beach-original-ocean-mid.j3dl private-opening
python Build-Original-Coast-Stages.py PORT EXPORT/levels private-village-sky/beach-original-sky-roof.j3dl beach-original-ocean-mid.j3dl GFX/ocean/ocean-frames.gc private-coast
```

Pass `--check-only` to validate the conversion without publishing its results.
The two stage converters use temporary working space next to the proposed
output, then remove it. Each converter checks the SHA-256 hash of every
final output against the already-tested build and refuses a mismatch. This
rebuilds the shared sea, five sky files, three original opening stage
files, and both live coastal areas; other game inputs are still required.
