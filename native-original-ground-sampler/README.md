# Original Geyser Rock material edge mode

The marked rocks and grass render in the verified native screenshot. The nearby thin purple/peach marks are consistent with garden foliage texture sampling; the original grass-clump image has a colored flower strip, and the original spatial material emits Repeat S / Clamp T. The renderer had been overriding the original texture wrap mode with Repeat S / Repeat T on every draw. Some texture images actually serve draws with conflicting recorded modes, so fixing this globally at texture load would break unrelated materials.

The candidate reads the two authored bits for native Training background draws only. The temporary sampler aliases the original image allocation without rewriting its pixels or the shared texture state. Unflagged, shared repeat, title, water/sky, cast, and non-Training draw paths keep their prior binding. A fresh bind follows each authored sampler use so its wrap mode cannot leak. The source test compiles the exact candidate function and covers both axes, combined clamping, fallback, unchanged ownership, and ordinary repeat rebinding.

The same cumulative 3DSX builds and the asset-free test passes. Native matched-camera verification on the original first-Scout Fly route is running; this is not yet a claim that every purple mark was corrected. Keep the original texture and its intended flowers.
