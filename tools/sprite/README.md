# Sprite renderer checks (JAK_SPRITE)

`check.sh` builds and runs two host tests for the port's sprite path in
`source-64966/source`:

- `vif_capture_test.c` runs the port's own `gs_ps2.c` on the DMA chain the
  game's `sprite-draw` builds (frame data, BASE/OFFSET double buffering,
  matrix uploads, 2d/3d/HUD chunks) and checks every captured sprite,
  buffer half and matrix snapshot, including VU1 memory that carries over
  between frames and STCYCL write skipping.
- `sprite_math_test.c` checks `sprite_math.h`: 2d corners rebuilt in the
  world project back to the screen pixels the sprite VU1 program gives
  (OpenGOAL's `sprite3_3d.vert` is the model), 3d corners follow the
  sprite's quaternion, and the fade, scale clamp and HUD hvdf choice.
- `tex_upload_test.c` runs `gs_ps2.c` with `JAK_TEX_UPLOAD` on chains of
  the draw hook's pc-port texture packets and checks that VRAM ends up
  holding the last upload of each region, that an upload a later one
  overwrites is skipped, and that unchanged uploads are not copied again.
- `eye_upload_test.c` runs `gs_ps2.c` with `JAK_TEX_UPLOAD` on chains
  where eye sprites sit between two uploads into the same VRAM, as a
  level's eyes do in its pris-tex bucket, and checks that the eye row comes
  out as the VRAM stood at the eye sprites: also when a later upload covers
  the earlier one and when the upload list is the same as last frame's. It
  runs again with the sky and ocean draws into VRAM in the same replay.
- `generic_capture_test.c` runs `gs_ps2.c` with `JAK_GENERIC` on a generic
  bucket: generic-init-buf's constants, an ordinary fragment, a fragment
  whose positions come in the next transfer after its colours and texture
  coordinates, and one that never gets its MSCAL, and checks every kept
  fragment, adgif and vertex.

Nothing here runs on the 3DS. The renderer itself (`native-sprite.inc`)
and the draw-tail steps are compile-checked only.
