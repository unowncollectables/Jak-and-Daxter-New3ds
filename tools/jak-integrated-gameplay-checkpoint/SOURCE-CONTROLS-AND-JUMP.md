# Native ground controls and particle cull in the combined source build

Circle Pad heading is in GOAL rotation units (65536 per turn), not radians.
The original circular dead zone and digital/history paths are unchanged; full
neutral writes zero heading and magnitude. Native readback in the combined
build verified opposite side headings and release, with a diagonal input
moving Jak approximately 2.85 metres across original Sandover terrain.

The original compiled sphere-in-view-frustum? routine loses ARM stack space
inside its translated packed-vector sequence. A separate C implementation
uses the original four transposed camera planes and original sphere radius.
It replaces only the known compiled routine in this smoke checkout. It does
not force visibility, hide particles or alter the world/game camera.

Exact Azahar test (both normal Load Game inputs and disposable save): jump
entered its gameplay state, did not crash, and simulation continued through
landing-state transitions and a later move. At the sampled times there was
no meaningful vertical jump: do not call jumping fully restored. Left/right
stick headings are verified, but those particular movements remained mostly
a slow drift. The moving-sphere triangle fallback and full progression remain
open, along with visual integration and all physical hardware verification.
Source and mock fixtures only, no original media or saved game data.
