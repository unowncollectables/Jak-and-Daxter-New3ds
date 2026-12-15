# Cache immutable opaque draw bounds for Geyser Rock and Sandover

On top of the existing native Geyser and Sandover culling checkpoints,
copy the three replacement headers/includes from this directory into
source/. Keep all existing camera and residency guards. At scene load,
validate the existing immutable authored opaque draw boxes once and
calculate their absolute envelopes. At frame setup, precompute absolute
plane coefficients once per camera. Ordinary calls with mutable or
unowned bounds still use the fail-open checked path. The support corner,
outward tolerance, material order, and the original rendered pass are
unchanged.

Across 4,212,000 host decisions (702 boxes, 6,000 synthetic rotating
camera views), the old and replacement cullers returned identical
decisions for every box. Three optimized host trials took 112–121 ms
for the old culling function and 71–74 ms for the cached one. These
numbers measure only the culling loop on the host, not whole-game
performance or New 3DS FPS. Sanitizers passed for equivalence and the
Geyser fixture. ARM test compilation passed. The existing Sandover
fixture passed with offscreen, malformed, blended and stale data, and
the Geyser fixture exercised the same protections and counters.
Before packaging, spot-check both live scenes using identical camera
and asset data, and compare full frame timing on the exact candidate.
