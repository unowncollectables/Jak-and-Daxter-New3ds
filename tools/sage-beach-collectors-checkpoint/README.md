# Original Sentinel Beach collector cue in Scene E

Add the actual five Green Eco collectors and five vent rocks from the
original Beach art and original entity poses. Harvesters use their first
authored inflate pose, as the original idle state does before vent recovery.
The prop suffix is visible only on artist frames 938–1161, the original
alive/dead cutaway cue. Original ground, static sea and sky, terrain draws
and the incoming camera parameters are unchanged. This does not implement
the vents' later gameplay, wave movement or explosion particles.

Use the owner's original BEA.DGO, SHA-256
`8c6aee6d751b1fb04264b68845ec4ea289db936ffa9a413e2629b3657b818acb`
with the OpenGOAL v0.3.6 extractor and the exact original matching stage.
Supply its private resulting ecoventrock/harvester LOD0 GLBs and Beach
actor JSON to `bake_collectors.py`. The exporter rejects mismatched sources
and keeps the original stage prefixes and all original positions and materials
used by the new prop suffix. Private output J3DL:
`2628ad09f4717fa03b8f1af8ece3434311bf0ed80d3b90ef67234b8029f7b678`.

Build the ARM cue gate via `bash build_collector_cue.sh [arm-none-eabi-prefix]`.
Use `test_collector_cue_arm.py .` with Unicorn, then
`make_collector_cue_cxi.py VOICE96_CXI collector_cue.bin OUTPUT_CXI`.
It applies only to the dedicated Beach context and falls back safely for a
stage without the full draw list. Native half-open window tests cover both
boundaries, other contexts and intact draw ABI. Stage the exact private
J3DL as beach-original-cut.j3dl only in the isolated test copy.

Exact candidate CXI:
`e4e37842484766ede12fd4c9566d60f39238e49bf667c007d88473292eccd73e`.
One full Azahar pass verified the original portal, animated cast, all 13
voice-scene chunks and the return to playable Sandover. The five collectors
and rocks appear in the center of the original coastal cutaway, and the
full original dialogue consumed 2,501 blocks with zero reported underruns.
Only authored source is committed. No physical New 3DS claim.
