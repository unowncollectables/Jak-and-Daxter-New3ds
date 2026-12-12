# Sample the gameplay viewport for the original level boundaries

Normal Circle Pad movement ran all the way from Sandover across both
authored bridge decks and onto the coastal path. The native camera
translation and the camera position used by the original boundary
system remained frozen while the visible camera and player moved.
That matters because the original coastline has camera-sensitive
boundaries in addition to earlier player-sensitive loading triggers.

Use one typed camera selection for the renderer and for boundary
sampling. When the authored camera is valid, keep it unchanged. While
playing an active Sandover or Beach level, if the renderer selects its
existing follow camera instead, expose that exact eye position only
for the duration of the stock boundary check. Resolve that position
through the original camera-pos selector, which can choose the camera
combiner rather than the math camera. Restore the selected native
translation immediately. Preserve its other fields and the original
rotation, input, position, collision, boundary commands and data,
checkpoint and level assignment.

The path does not choose a target level, execute a warp, or fire a
made-up transition at a coordinate. Original residency, border, and
continue-point logic still decides when ownership can change.

Run enable-visible-boundary-eye.py on the qualified live-world include
and main source. Put the generated versions in the normal source paths
and include the two small source files beside them. The ROM-free camera
test covers a credible native camera, the captured stale-eye case,
and invalid or vertical direction handling.


## Qualification

The normal-input Azahar run started at a disposable Sandover hut
continue point. It crossed both original rope bridges, followed the
coastal path, and reached the original camera boundary without a warp.
The boundary selected the original Beach VIS nickname and native
continue point. The very same target acquired actual Beach ownership
at (-123.8324, 2.7172, -70.6898), and the Beach asset loader completed.

Post-handoff play is not yet qualified: the first Beach draw had not
completed and the player position was unchanged on the next input
sample. The separate audit distinguishes a confirmed native handoff
from a successful first Beach draw and subsequent movement.
This is not physical New 3DS evidence.
