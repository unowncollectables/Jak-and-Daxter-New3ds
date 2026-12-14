# Connect the native Training sky to the original game clock

The fixed original morning sky proof is extended by the existing native
day-cycle compositor already used by the port's Beach renderer. All eight
32×32 source palettes and the 24-hour curve were verified against the same
original sky textures in the owner's Training data. The CPU changes only the
qualified 32×32 sky texture after acquiring the current GPU frame, using the
same native update and texture-cache flush as the original Beach port path.
No per-frame allocation is introduced. Rendering and game clock are otherwise
unchanged, and the fixed sample remains the safe fallback when the exact
cliff draw package is absent.

The exact-image adapter accepts only the matching private source image,
curve, original-shape Training roof study and compiled wrapper. It leaves
other sections unchanged and audits the original call/space. The native
wrapper validates actual vertex/index/draw totals, the first sky draw's
index length and material index, and the exact RGBA 32×32 texture storage.
The original draws' arguments and registers are preserved. The independent
11-case ARM fixture covers the valid case and invalid layer, draw and
texture cases.

Same-camera Cold Azahar runs observed native 07:33:15, 07:35:27 and 07:37:08;
the sky compositor keys advanced and the same native texture contents
changed. Across the last two captures, 804 sampled sky pixels changed
while the checked cliff patch and entire Field Journal remained identical.
The written save bank cold-loaded and was byte-identical. This verifies
live transitions in a bounded native Training view, not every hour or area,
not original moving clouds, and not physical New 3DS hardware.

Source only; use private authorized inputs locally. Assemble
`training_sky_live_v2.S`, link with `training_sky_live.ld`, extract its
`.text`, and run the exact patcher with the verified local inputs.
