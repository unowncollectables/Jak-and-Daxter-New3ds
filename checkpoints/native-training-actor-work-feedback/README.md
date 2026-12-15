# Restore Geyser Rock actor-load feedback

The PC compatibility build writes zero to the original display-frame
run-time field. The original actor scheduler interprets this as spare
frame time and steadily raises the distant-actor pause radius to 220 m,
even when game logic is already over budget.

For the original Training actor-update call only, pass the previous
frame's measured native dispatch and command-submission work in the
original timer's units. Wait-for-vblank is not counted. The staged
sample replaces only a zero in a validated original frame and is restored
immediately; normal gameplay clock, original actor policy, VIS and
collision remain under the original logic. No code assumes a physical
New 3DS frame-rate result.

Checks: ASan/UBSan timer-scale contract (NTSC, PAL, bounds and monotonicity);
ARM translation of the clean wired source; matching ordinary-input
Azahar Training replay with the original action animations. Along
the matched path, mean native dispatch in four 60-frame windows fell
from 47.64 ms to 33.23 ms, and two 120-frame overall interval windows
fell from 66.85/66.84 ms to 50.13 ms. Both runs still recorded 15
finite original active punch volumes. This does not measure handheld FPS. No new
installer, original game files, private telemetry, or save files included.

Run `python install-training-work-feedback.py /path/to/runtime/source --check`
and repeat without `--check` for the exact supported private reconstruction
anchors.
