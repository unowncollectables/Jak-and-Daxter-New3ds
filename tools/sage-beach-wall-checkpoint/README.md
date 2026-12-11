# Restore marked Sentinel Beach rock faces

The authored camera has a rock wall at the reported upper sky gap, and
near cliff faces at the lower shelf. The upper original wall was absent from
all six selected camera samples. At the lower shelf, the older stage
used coarser TFrag first and missed the nearer TIE face in later samples.
The restored stage matches the original wall depths at all six upper marks
and all three lower camera samples where a TIE is the closest face.

The original Beach TIE source covers the two selected hit volumes. The
exporter appends 11,052 original triangles, without moving existing
vertices, replacing textures, inventing meshes, or editing the screenshot.
It checks source SHA, unchanged terrain and collector draws, the texture
and geometry budgets, and preserves the existing collector cue. This is
not a complete Beach rendering or a lighting fix.

- Full original beach-background.glb SHA:
  d9d3dc97304301c0001e762b38edfbd3174e718800382f61b76bcf4a2ceae242.
- Run append_original_walls.py COLLECTOR_STAGE FULL_BACKGROUND OUTPUT
  with private matching originals. Qualified private stage SHA:
  fb7a467455735813894a668bb2ec982a252afec794ef78c2756bee81c9127432.
- Rebuild collector_cue.S with build_collector_cue.sh. The ROM-free
  test_wall_cue_arm.py uses Unicorn to run the compiled ARM code. It
  verifies both cue variants, untouched older inputs, and exact 938–1161
  collector visibility with walls retained.
- Reuse the exact Voice96 baseline and preceding collector checkpoint's
  make_collector_cue_cxi.py against this assembled cue. Qualified private
  CXI SHA 63bd3d74947c97471c8cda22816bc06dd470f5aac180ebac42e6ce6ca664cef2.
- Run check_beach_mark.py CAMERA FULL_BACKGROUND STAGE --stage-base-draws 64
  to compare marks with the matching camera and geometry. Synthetic
  test_ray.py verifies ray ordering and depth without game data.

Azahar verified the rock faces in the original shot, original face/eye
animation and collector visibility, all 13 cutscene chunks, dialogue to
completion with zero reported underruns, movement after the cutscene,
and no forced exit on a 460-frame START hold. Physical console, exact
cliff lighting, moving water, and other Beach areas remain unverified.
