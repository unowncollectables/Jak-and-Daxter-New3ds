# Two original rope bridge traversals in one Azahar run

The first native cache prototype worked. This next private trial reuses
that adapter and applies the stock collider initialization to the two
original authored AIDs 765 and 764, not to every mesh actor. Both retain
their own placement, the original terrain, original plank mesh and
surface tags. This is an exact guarded QA executable, not a release patch.

The obvious straight path after the first bridge runs into a tall stock
support post. Original geometry explains the repeatable stop near
z=145.36 m; the attempted normal hop did not move through it. The new
route goes around the east side without removing the post. An offline
clearance fixture rejected 35 direct samples and found 87 valid
supported samples on that detour. The actual stock Sandover cold-start
run then crossed both original bridges on normal Circle Pad input. The
second was held at y=12.64 m in its middle (z=112.85 m), and continued
onto the subsequent terrain below z=90. No warps or target-coordinate
writes were used in this proof. The images are evidence of the renderer,
not by themselves evidence of physical traversal.

To recreate the private two-bridge diagnostic, assemble
`ropebridge-two-compact-qa.S` using the existing
`ropebridge-native-validate-qa.ld`. Extract `.text` and `.gate`, then
pass the earlier private cache diagnostic and both old/new raw sections
to `build-two-ropebridge-qa.py`. No extra sections or title changes.
Verify a real log with `check-two-ropebridge-crossings.py`. The
read-only route input remains local; `village_cold_two_ropebridges.py`
uses that route from the stock continue through the emulator control
input and samples the emulator's resulting player position.

`foreground-cache.c` is a separate portable native layout reference,
not linked to the above test executable. Its bounded append function
preserves native vertex words and surface tags while building cache
references independently of pointer width or diagnostic addresses.
Its host test exercised multi-board append, capacity, and unchanged
buffers on invalid input. It was also compiled for ARM, and host
AddressSanitizer/UndefinedBehaviorSanitizer passed with leak checking
off (the sandbox does not support the leak checker).

No hardware playtest, complete Beach transition, installer, full spring
simulation, or general-purpose engine integration is claimed here.

Follow-through in this run: Jak continued down the coast toward the
Beach border until the route driver stalled at about x=-94.66/z=47.21 m.
The test stopped cleanly without reaching Sentinel Beach. Verify this
last coastline segment and activate the original level boundary
before treating this as playable from Village to Beach.
