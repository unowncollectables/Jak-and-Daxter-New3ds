# Training vent: candidate repair for a recycled actor link

Reproduced on the integrated Azahar build with the player standing on
the original visible vent. The entity's in-memory process link pointed
to an unrelated money process slot, not to a live vent. The slot had no
matching entity owner and the Blue Eco timer remained zero despite
normal approach and attack inputs.

This candidate drops only that original Training vent's proven stale
link on the normal native actors-update path. It matches the authored
level, actor record, expected vent type, and active player approach.
It does not change the recycled process, disabled/dead flags,
visibility policy, or pickup logic. The game scheduler remains the
only owner of spawning, and the original vent owns the charge.
The patch includes no warp or test-facing game command.

Reference ARM build and focused host checks compile. Native vent
charging, door traversal, and the subsequent portal still need to
be verified. Separate warp-assisted isolation is not proof of
ordinary progression.
