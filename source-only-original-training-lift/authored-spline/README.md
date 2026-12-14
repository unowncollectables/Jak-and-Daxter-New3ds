# Geyser Rock lift: preserve the original cubic path

The original moving lift's published collision root and rider transport now work.
Comparing the emulator trajectory to the original route revealed a separate
error. The linked routine extrapolated its first cubic span after crossing
the first interior knot. A recorded high point was 24.08 m from the nearest
possible point on the correct curve but within 0.003 m of first-span
extrapolation of the same source points. The correct path ends beside the
return-side grass rather than turning in the air. This is a game navigation
and rendering regression, not a missing floor mesh.

This candidate changes only curve-control eval-path-curve! for the typed
Geyser Rock lift's live six-point, ten-knot curve. The evaluator advances to
the correct cubic span, blends the actual runtime points and preserves exact
start and endpoint positions. The incoming original phase/mirror, timing,
actor state, spline data, original artist models, world collision, and
stock rider transport remain authoritative. All other callers continue
to use the original evaluator. There are no new waypoints, teleports,
pads, assets or save files here.

The independent host cubic-basis fixture passed 10,001 synthesized phases,
including repeated end knots and exact endpoints. Invalid finite/range inputs
are guarded. The integrated ARM candidate compiled. In an isolated Azahar lift test Jak
remained grounded on the moving platform through the descent, including the
three original spline spans. The independent curve check measured a maximum
root error of 0.113 mm over 25 distinct observations. Dismount was not tested
after the art-draw check failed, and hardware remains unverified.
