# Jak New 3DS performance handoff (2026-12-20)

Start here for Claude or anyone auditing the current FPS work. This is one
source checkpoint on the same cumulative development line, not another
game build. No installer, retail game data, derived game assets, screenshots,
captures or saves are included. The product branch is unchanged.

## Cumulative Dot candidate

Apply these three patches, in order, to the exact owner-local 64945 source
tree. The public checkpoint history documents the earlier patches; do not
assume this directory alone reconstructs the local build or its data.

1. `dot/geyser-endpoint-normal.patch`: skip proven offscreen endpoint ranges
   only in the native sparse Geyser route; keep the draw, state and camera input.
2. `dot/journal-bottom-only.patch`: use a bottom-only cache flush on eligible
   hardware-rendered Journal repaints; preserve normal fallback paths.
3. `dot/native-opaque-fps.patch`: opt-in candidate
   (`JAK_NATIVE_OPAQUE_FPS=1`), removing an alpha test only for compatible
   resident opaque RGB8 terrain. Cutouts, water and effects are unaffected.

The stacked candidate linked for ARM, and targeted Azahar gameplay showed
249–255 automatically admitted opaque draws per sampled frame. That's
activation evidence, not measured hardware speed. Full visual equivalence
for the stacked live path is not established. See package-independent test
receipts beside the code. The winding model ruled out blanket face culling.

## Astra's source and checks

Keep `astra/` separate from the applied patch stack. It archives the endpoint
trim and refinement experiments, fetch/layout studies, observer and decoder,
and the graphics-queue lifecycle/display-owner prototypes. The lifecycle
prototype remains off. It passed 44 linked-ARM interruption cases and matched
six normal-route command hashes but still lacks hardware completion proof.
Some reproduction scripts reference a local SDK, the owner's rebuilt 64945
inputs or private capture fixtures, which this public checkpoint does not
contain. Read the associated evidence and limitations before running them.

A physical 64945 log for 720 moving Geyser Rock frames measured 5.129 FPS
(194.954 ms average cadence), including 167.708 ms residual frame acquisition
after separating 8.245 ms of VBlank/API sync. It does not separate renderer
execution from transfer or relay cost. No verified 2x gain, no change in
fidelity target, and no build or hardware testing request from this checkpoint.

