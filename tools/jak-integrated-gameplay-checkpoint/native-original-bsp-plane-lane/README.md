# Original camera BSP plane on ARM32

In the original camera BSP traversal, the complete signed plane expression
is `(Y*camY + X*camX) + Z*camZ - W`. The port computes that scalar in
the vector's Y lane (`s9`) but copies X (`s8`) into the branch-test
register. Y- or Z-facing partitions cannot react to the camera correctly
with that choice. This kept Geyser Rock on the same compressed visibility
record throughout the original normal-control route, leaving nearby actors
out of the authored visibility set.

The repair keeps the original tree traversal, leaf and flag selection,
compressed visibility data, actor update, and culling. It changes only
the lane moved to the ARM sign-test register. Apply to the v217 cumulative
ARM source with the included script. The script validates its exact site
and refuses to overwrite an existing output.

The stock and corrected linked 3DSX files have identical layout and differ
by exactly one byte: ARM instruction `ee143a10` becomes `ee143a90`.
The source rewrite, signed-plane fixtures, and linked byte comparison passed.
With the corrected executable, Azahar reaches the title, loads the earned
slot intact (2 Power Cells, 5 Orbs, 7 Scout Flies), and selects a different
original Geyser visibility record at that same starting location. Completion
of the Blue Eco route, lifecycle checks beyond the load, and a physical
handheld run are separate checks. This checkpoint contains no data, save or
executable.
