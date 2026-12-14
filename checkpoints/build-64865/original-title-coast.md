# Title flyover coast and horizon

This source-only increment is for the stock title flyover (LOINTRO, LOI2 and LOLOOP), not the Naughty Dog intro, story cutscenes, or gameplay. The baseline title used a finite sky roof fixed to a story scene, plus an ocean mesh with flat UVs and a neutral material. The sweeping camera exposed black beyond the roof and an untextured sea.

Copy `native-startup-coast.inc` into the startup-enabled source tree and apply `native-startup-title-coast.patch` there with `patch -p1 --fuzz=0` after the Sandover culling and original startup layers. The source patch works with or without the experimental glyph layer. No game media is in the checkpoint.

Generate the optional title-side pack locally using your original data:

```sh
python checkpoints/build-64865/build-owner-title-coast.py \
  /private/village1-opening.j3dl \
  /private/environment-ocean.png \
  /private/environment-ocean-alphamod.png \
  /private/title-village1-water.j3dl
```

Stage only the generated `title-village1-water.j3dl` in the ordinary private `jak3ds` content directory. A missing title-side pack keeps the prior opening pack. The builder pins all three input hashes; it verifies that no authored terrain position, existing texture, index, or non-water/non-sky draw has been changed. It maps only the original 2,133 mid-ocean vertices to a reflection field from the original ocean textures. A camera-centered version of the original textured roof and a matching lower cap close the black gap. The near plane, title camera orientation, lens, authored animation, actors and cue timings are unchanged.

Verification on December 14, 2026:
- Clean ARM compile/link. Patch replay passed at zero fuzz on both startup-source variants.
- Pack reproduced byte-for-byte, SHA-256 `ff455fa48a743e41e78572c202971f51bd5345885433ee9c29b833a61b36db51`.
- From a real cold boot in Azahar, live title flyover frames show textured ocean and no black sky/sea gap. The visual test did not enable the unfinished stock glyph overlay.
- This is a single-pass reflection material, not a port of the original animated wave, foam, or dynamic reflection renderer. Distant scenery completeness, stock menu presentation, and physical New 3DS testing are not certified by this change.
