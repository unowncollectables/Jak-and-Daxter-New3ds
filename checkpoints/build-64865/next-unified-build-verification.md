# Follow-up to the physical 64865 test

The owner reached playable Geyser Rock on a New 3DS. The test still found an
incorrect boot picture, choppy story playback, and a missing Beach cutaway.
Keep one eventual installer; accumulated changes below are not a release.

- The hardware log shows the first `logo-intro-2` transition waiting for
  part 1 even after the original part was read and linked. The matching
  queue repair candidate changes only the original typed, same-owner,
  equal-priority active/locked pair, extending the existing 7-to-8 repair
  to 0-to-1. Both fixtures pass; eight mismatches stay untouched.
  Hardware has not yet verified the predicate or fix.
- The prior owner-local original Beach cut matches the exact D2 camera
  and original ocean. The candidate retains 18,644 terrain faces and
  177 ocean faces. At eight camera samples from frames 1246 to 1368,
  144-by-86 depth comparisons match the source scenery exactly. That is
  an offline geometry check. The native stage hook still needs a real
  visible result, original live actors/effects, and its return replay.
- Only Misty B/C used the projection-correct original camera culling
  gate. Geyser already has separate authored static chunk culling.
  The precombined side planes matched the baseline decisions on a
  2,640,000-box host benchmark, with 262,144 additional conservative
  comparisons and sanitizer coverage. This is CPU culler work, not
  a New 3DS FPS result.
- The exact Sandover opening pack had 252 existing draws. Read-only
  authored camera samples showed that the middle D1 test could drop
  139 opaque draws (47,863 triangles). The guarded per-draw path is
  compiled and fixture-tested. It preserves transparent/global layers,
  stale/unknown inputs, existing material state and draw order, and
  does not create extra draw calls. The actual game timing and pixels
  still need an A/B; don't infer a percentage FPS gain from these counts.
- D2's camera-trimmed pack did not benefit from splitting further: nine
  authored camera samples retained all 57 existing draws, while a naive
  split could raise submissions to 184. Keep its original compact runs.

The recovery build was compiled privately against devkitARM with Witness
stubbed; no network Witness symbols linked. It is a rebuild of an earlier
source checkpoint plus these changes, not the final merged successor to
64865. Reapply and verify intervening gameplay/audio fixes, actual boot
title art, the cutscene path and normal training progression before
packaging anything new.
