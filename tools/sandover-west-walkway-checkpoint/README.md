# Ordinary Sandover west walkway QA

This checkpoint adds a test, not a new build or gameplay change. The
isolated lens witness reads the stock Sandover eye/focus pair at the native
render call, touches only private QA telemetry, and restores the exact
draw ABI. The original simulation, input settings, art, sound, and saves
are untouched. Four ARM fixture cases verify correct context and no
changes on unrelated draws.

Start a private combined Azahar lane using the existing earned, disposable
Training bank. Finish the original Sage scene, then steer with ordinary
controller inputs using the observed live camera direction, not hard-coded
directions from the older route. Those old inputs can reach the wrong side
of the hut in the combined render build. `route_closed_loop.py` depends on
the existing bank checker and a compatible QA front end. The camera witness
is for the identified emulator-only image and is not a release patch.

Verified: normal switch and portal into Sandover, all 13 original Sage
chunks, dialogue completed with no runtime underrun or restart, normal
movement through the west doorway and down the exterior wood walkway.
Final settled native point was (-164.014, 42.356, 209.562) metres, about
4.86 m west of the previous spot. Seven checkpoints drew normally and
matched the privately exported original floor within 0.033 m. No
disposable save changed. Azahar closed 0/0.

The settled camera still frames Jak poorly on parts of the west walkway;
the sea in gameplay Sandover is the existing static test surface. This
is not a camera fix, a general level completion result, or physical
hardware verification. No original asset, derived binary, save, log or
capture is included in this repository checkpoint.
