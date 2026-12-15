# Keep title terrain culling with the original animated shore

The water, distant scenery and shoreline checkpoints expand the title
packet from five to six or seven chunks. An exact-five-packet culler
silently disables its work on those versions. This source-only candidate
admits the exact known packet sizes and flags; unexpected variants fail
open. It never calculates immutable bounds for the animated shore,
camera-centered horizon, blended draws or global layers. The game
continues to render those draw ranges in their prior order.

Use this include in place of the previously verified Sandover cached
bounds include. Keep the existing side-plane C implementation and
native call sites. Build this check on a host with:
```sh
cc -O1 -g -Wall -Wextra -Werror -fsanitize=address,undefined \
  -I../static-draw-cull-precompute test-title-shoreline-cull.c -lm -o /tmp/title-shore-cull
/tmp/title-shore-cull
```

The fixture checks that malformed packets fail open, eligible scenery can
be culled, and the moving shoreline stays in the submission list. Native
ARM linking passed. On offline samples from the original cameras, the
first logo clip rejected no draws; the second logo clip and title loop
can reject many wholly offscreen draw ranges (up to 183/273 and 182/273 in
the samples). Each removed range was checked against all indexed vertices.
Those are offline draw counts, not emulator or handheld FPS. A same-build
live A/B is still needed before turning this into an installable update.
No converted geometry, cinematics, saves or binaries are included.
