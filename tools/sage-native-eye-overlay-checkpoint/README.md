# Original Scene E eyes in Azahar

The three native Scene E actor draws bind independent animated eye materials
to the original artist frame. Bone-segment aliases, the Beach camera/terrain
window, and the Field Journal are preserved. This is not a full facial-morph,
audio-continuity, physical-hardware, or complete-game result.

- Exact private test executable SHA-256:
  `c7bba102a61df8c711cfaf67da3954f667cfbdea41c4535c3f018ec640c87a16`.
- The exporter needs the owner's SAISE.STR, its linked annotations, and the
  privately extracted PS2 maps. It verifies each linked sector and clamps each
  actor's eye samples to its own original frame count.
- The four ordered layers use original colors and alpha: clear iris corner,
  scaled iris, blended pupil, and translated opaque eyelid. Integer-frame
  calibration against the previous D2 native eye palette, without reusing its
  pixels or frame timing, gave mean RGB differences below 0.04 on all actors.
  Half-frame interpolation and blink behavior controlled outside this sequence
  are not implemented.
- ROM-free tests exercise the actual patched ARM wrapper and loader. The old D2
  header/state and dispatch window were checked with synthetic fixtures; a
  complete D2 native playthrough has not been repeated with the new loader.
- Exact isolated playthrough from a genuine earned checkpoint reached the original
  portal, loaded all 13 original Scene E chunks, rendered visible moving eyes,
  and returned to playable Sandover. No changes to source saves. Native START
  hold stayed alive. Nine recoverable audio underruns remain.
- Build via `build_scene_eyes.sh [arm-none-eabi-prefix]`. Run
  `python test_scene_e_wrapper.py .` and `python test_eye_overlay_arm.py .` with
  Unicorn. Use `make_scene_e_actor.py BASE_CXI . OUTPUT_CXI` with the exact
  private Field Journal V3 baseline, and stage the privately generated J3EY
  files only in the emulator's isolated `jak3ds` folder.
- This checkpoint contains only authored source, tests, and notes. Do not
  commit game data, textures, videos, screenshots, saves, outputs, or logs.
