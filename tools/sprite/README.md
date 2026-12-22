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

Nothing here runs on the 3DS. The renderer itself (`native-sprite.inc`)
is compile-checked only.
