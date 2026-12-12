# Original Geyser Rock background and opening checkpoint

Source only. This overlays the existing unified New 3DS source checkpoint; it is not a separate game build or a ready-to-test package. The tool inputs must come from a privately supplied, appropriately owned original game extract. No game ROM, textures, scenes, streams, saves, generated bundles, or executables are included here.

## Apply and reproduce

1. Begin with the unified source at the previous Training-authored-visuals step, including the native scene fence and native opening camera includes.
2. Run `enable-authored-geyser-background.py v116-main.c v116-native-source-world.inc rebuilt-main.c rebuilt-native-source-world.inc`. Stage the generated files and the five native `.inc` and `.h` inputs alongside the corresponding existing source includes; replace the earlier Training effects include at that step.
3. Use the original OpenGOAL Training background export and the already authenticated seven-layer Training pack to run `pack-authored-geyser-background.py original-training-background.glb v116-training.j3dl private-full-training.j3dl`. Keep the output private, stage it as `training-full-tfrag.j3dl` on a disposable test setup, and keep the Village, Beach, and player resources on the same integrated target.
4. `cc -std=c11 -Wall -Wextra -Werror test-gk-training-ripple.c -lm -o ripple-test && ./ripple-test` checks the independent original cosine expression and distance amplitude without game assets. `read-original-training-ripple.py` checks the authored ripple descriptor in a caller-supplied local original DGO.

The full original static background contains all five original geometry roots: 28,296 normal terrain, 1,732 far terrain, 311,932 primary static-scene, 1,536 secondary static-scene, and 50,368 shrub triangles. The private package retains the full-resolution 69 unique original base images for these passes and the existing sky, clouds and pond. It uses spatial bounds to avoid submitting invisible full chunks. Static geometry and base material coverage are not equivalent to every dynamic effect; original reflections, light and wind material stages still need checking and implementation.

## Bounded validation

- The source overlay reproduced the tested local files byte-for-byte. ARM build and host ripple arithmetic passed.
- On exact emulator v119 the authentic static scene cold-loaded, rendered, and supported about 4.2 m of ordinary walking plus jump and grounded landing. This brought more actual gate props, terrain and foliage into view. It also exposed a TIE rock face that the earlier partial camera blocker set did not cover; v120 extends camera obstruction checks to those original faces and is an in-progress candidate.
- A fresh-start v118 emulator sweep reached all eleven original B animation chunks and original dialogue after A. The native C actor was admitted and its first original animation data linked, but original clone-anim playback then stalled while the native target requested the death scene. B/C camera presentation and successful C-through-Training progression are not established by that test.
- The ripple code is designed from the original mesh effect descriptor, three authored wave coefficients, clock, and distance fade. Verified arithmetic is not yet a gameplay or visual proof. No physical New 3DS claim.

## Verified pond and cliff pass

The final v122 Azahar run finished 0/0 with normal walk/jump/land past
the gate and a disposable authorized warp to the dry original pond
bank. Solid original TIE rock faces now participate in camera
clearance; no change to Jak's collision on that route. The original
pond mesh now deforms across successive native frames and uses the
original translucent draw color multiplier. Original integral time
wins when it advances; the 3DS rendering path counts actual new
simulation submissions with the original pause predicate if that
counter is standing still. Recorded phase samples advanced
61733/42845/31221, 58746/38640/22550, 55553/34145/13281.
The physical handheld, full original pond reflection pass, and
unassisted end-to-end progression are still unverified.

## Original material range

Original Geyser GLB metadata specifies the PS2-style doubled base
RGB on 128 of its 129 materials. Preserve this after modulation in
the New 3DS texture engine instead of adding a screen-wide brightness
setting. The original mask boundary maps to the GPU's greater-than
comparison. Exact integrated v123 repeated the walk, jump and warded
pond isolation QA 0/0, with an unchanged native Journal image. The
camera held and the pond clock advanced in all three samples; the
shoreline's native RGB was restored rather than dimmed by a missing
material stage. This is not a full lighting parity or real hardware
test.
