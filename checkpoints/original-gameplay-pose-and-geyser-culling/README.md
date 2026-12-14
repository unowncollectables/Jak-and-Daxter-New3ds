# Integrated Geyser Rock gameplay pose and visibility
Apply after the cumulative title, original opening, and D2 face checkpoint.
Copy the two native includes into source/, then apply the source patch with
patch -p1. The test builds on a host with no game assets. The runner source
is optional for private Azahar QA and needs the existing EGL adapter.

The previous gameplay renderer loaded only the standing clips. The change
uses the original target joint controller and its live authored clip frame.
When every visibly used world joint is valid, the direct palette can be
used without a second placement transform. When it is not, the checked
resident clips supply poses with no asset reads at input transitions.

For the exact Geyser asset packet, the existing chunk rejection is followed
by conservative off-screen rejection of indexed opaque draws only. Alpha,
water, dynamic objects, physics and original game-state updates are
unchanged. Frame timing separates native simulation, GPU acquire and scene
submission. Each window is summarized once instead of logging every frame.

A local devkitARM build and ASan/UBSan contract test passed. In Azahar the
integrated executable used the actual title's Load Game with an isolated
test save. Native Circle Pad movement switched both Jak and Daxter from
the original standing clips to the original walk clips and back; live
frames show different poses and positions. The direct matrix path was not
observed in that replay. About 130 additional off-screen draws per frame
were rejected in the starting Geyser view. Neither these counts nor the
measured emulator frame time establish the physical New 3DS frame rate.
Jump/landing coverage and first-area parity are not yet verified.

No converted retail game data, original executable, frames, save, or
build binary is included in this checkpoint.
