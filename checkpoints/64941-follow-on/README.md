# Jak follow-on asset research (source only)

The [verified 64940 source stack](../64940-follow-on/README.md) remains the release baseline. There is no installer or game-data download here.

`extract-draw38.cpp` reads an owner-local originally extracted Beach FR3 with matching OpenGOAL libraries, and retains 11 authentic visibility groups from one opaque Beach ground draw. Give it a new private raw-output filename. `build-ground38-sidecar.py` validates that extract against the already verified resident Beach bundle. Give it the raw extract, the existing original resident J3DL, and a new private output filename. It checks the existing texture byte for byte and writes no texture.

The resulting textureless sidecar is 47,412 bytes; it contains 1,004 original triangles in one draw. A fixed-authored-camera comparison in Azahar restored roughly 4,900–5,300 formerly clear foreground pixels in the late Beach shot, without altering the sky, the distant cliff, the Power Cell, or the Field Journal. The early and return cameras remained unchanged. This identifies missing foreground ground; it does not fix or verify every water effect. Timing validation of the pending runtime change and the exact-package route are not yet a release claim. No derived asset or original game screenshot is committed.
