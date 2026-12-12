# Native load-boundary source integration and stock approach checks

The exact no-warp replay from the Sandover continue crossed the two
stock rope bridges, followed the original lower coastline, and climbed
the last shelf on its east side. It reached x=-108.9761 / y=9.5469 /
z=-6.9043 at the end. The typed original player boundary was 2.3183 m
away. The Beach display request did not fire and the target remained
Sandover. The reproduction code separates geometric intersection,
display activation, actual current-level change, and gameplay entry.

`gk-native-boundaries.c` is an unlinked source integration candidate
for the authored templates. It dynamically resolves the existing
original constructor and level symbols, constructs a new private list
with original ordered values (including the original reversed height
pairs), and publishes only a fully valid chain if no list is present.
It doesn't choose a stage through save edits or create coordinates.
The frame wrapper calls the original update after the live player's
simulation, when integrated by the caller; the caller must avoid
duplicate calls from a separate render hook.

This compiled as an ARM object with warnings-as-errors. The synthetic
host fixture checks constructor argument handling, source order,
bounded shape, reversed heights, unsuccessful allocation preserving
the original head, and a guard for the actual live target. No runtime
source integration/hardware/complete Beach handoff is claimed by this
test. Use the private typed original export to run the approach
distance checker; no game assets or generated coordinates are included.

The extended no-warp run then crossed the authored line between frames
16006 and 16075 (z=-8.1145 m to -9.9415 m). Continued normally to
x=-110.3204 / y=9.5469 / z=-13.054 m, 3.874 m past the line, and both
the route and emulator exited successfully. In that diagnostic the
Beach stayed resident but inactive, and the player remained assigned
to Sandover. Thus the remaining blocker is the runtime handoff, not
reachability of the original border. The route does not use a forced
checkpoint or level override.
