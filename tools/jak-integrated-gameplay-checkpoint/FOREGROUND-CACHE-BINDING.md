# Source-level rope collision binder

This is a source integration candidate using normal gk-lite type and
function lookup. It does not rely on fixed diagnostic addresses for
the GOAL types, allocations, function pointers, or linked art.

The binder checks the actual ropebridge class, its stock subtype, the
stock collider and mesh type, mesh index 3, the verified 20/24 mesh
layout, the per-board transform, and the ordinary cache capacities.
Other primitives retain their previous methods. Native transforms
and triangle calculation remain under the original GOAL mesh method.
The binder refuses half-installed methods and rebinds following a
fresh gk initialization even if the heap's address was reused.

Compile `foreground-cache.c` and `gk-rope-foreground.c` with the same
ARM options as the gk-lite source. The hook is intentionally not yet
wired to the project startup. The host runner
`test-gk-rope-foreground.c` simulates the 32-bit GOAL address model in
a non-PIE build; it tests three dispatch methods, surface metadata,
foreign and NaN fallback, and same-address kernel reinitialization.

The reference compiled for ARM with warnings-as-errors. The synthetic
host tests passed. They do not substitute for whole-program Azahar or
New 3DS testing. The separate v87 exact emulator diagnostic, not this
source-layer candidate, is what verified the two bridge crossings.
