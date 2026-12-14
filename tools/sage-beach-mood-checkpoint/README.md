# Match restored Sentinel Beach cliffs to the existing terrain lighting

The standard OpenGOAL v0.3.6 background GLB exports only snapshot 0 in
COLOR_0. The original Beach stage in this port already uses snapshot 4
for the terrain. Applying snapshot 0 on new cliffs produced an orange
mismatch. This change uses the actual snapshot 4 data for the original
cliffs, not a guessed tint. It is a static palette match, not yet a
dynamic time-of-day or exact frame-for-frame PS2 renderer.

Run `verify_stage_mood.py ORIGINAL_GLB ORIGINAL_FR3 WALL_STAGE` to confirm
the snapshot using vertex positions, UVs and colors. On the paired
original data, 29,152 of 29,774 terrain vertices aligned. Snapshot 4
matched 98.8% of those exactly; no other snapshot matched more than 2%.
The independent TIE binding verifies all 342,314 RGB rows of the
authoritative LOD0 GLB against the FR3's snapshot 0, preserving source
index order before changing the snapshot.

Run `relight_original_walls.py COLLECTOR_STAGE WALL_STAGE ORIGINAL_GLB
ORIGINAL_FR3 PRIVATE_OUTPUT --snapshot 4`. The unchanged export first has
to reproduce the qualified wall stage byte-for-byte. Then validate that
only restored-cliff RGB changes. This changed 13,769 rows, with no
changes to indices, vertex positions or UVs, draw order or textures.
Private output SHA-256:
`84465c2fc130c89c156a12488f535e09392006ea57d91affb24f189a8aa20a0d`.

The isolated Azahar runner reached normal movement after all 13 authored
cutscene chunks from the earned save, with the collector shot and
bottom-screen Field Journal intact. The START hold did not quit.
The same native CXI is retained; the only input change is the J3DL palette.
No physical console verification; some other coast faces, dynamic sky,
and ocean motion remain incomplete. Assets, binary and saves stay private.

Format references: [pinned FR3 reader](https://github.com/open-goal/jak-project/blob/v0.3.6/common/custom_data/TFrag3Data.cpp)
and [pinned GLB exporter](https://github.com/open-goal/jak-project/blob/v0.3.6/decompiler/level_extractor/fr3_to_gltf.cpp).
