# Original Jak 1 ocean keyframe preflight

`decode_original_ocean_waves.py` reproduces the 64-key signed-data height
interpolation described by the original GOAL ocean tables and the
[OpenGOAL v0.3.6 wave interpolation](https://github.com/open-goal/jak-project/blob/v0.3.6/game/mips2c/jak1_functions/ocean_vu0.cpp).
The old version uses 32 phase ticks per keyframe, the signed PS2 fixed-point
scale, the original 0.333 gain and 4,096 game units per world metre.
The original checked input yielded a decoded envelope of about -1.33 to
+1.29 metres and a continuous 2,048-tick cycle. The generated 64-KiB table
is private and not bundled.

The synthetic test covers negative packed samples, interpolation, periodic
closure and malformed input. This does not yet put waves on the 3DS: use
the real near/mid ocean tile mapping, phase and shading rather than
disturbing the qualified static stage or calling a rough approximation the
original renderer. Reflection, sky-to-water lighting and physical timing
remain unverified.
