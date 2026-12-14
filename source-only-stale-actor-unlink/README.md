# Native actor unlink ownership check
This game-state cleanup guard follows the native entity / process ownership
pair. A normal on-foot Blue Eco approach passed the previously failing math
call. A second fault occurred in actor culling while deactivating a stale
Training crate process. A same-executable replay observed the crate's entity
link pointing to a dormant process (zero PID and no corresponding entity).
The live Blue Eco actors retained their properly typed particle controls.
This is not proof that Blue Eco has been collected.

Before retiring an actor, the original generated method now checks the
process address, PID and entity identity. If the link does not name the live
owner, the game uses its existing entity-deactivation handler to remove just
that link. Valid live actors keep the native virtual cleanup for particles,
audio and process state. This does not force an actor, modify a save,
grant Eco, or suppress the cleanup of valid particles.

A synthetic test executed the exact assembled ARM dispatcher and verified
both live and stale cases. The native cumulative Azahar replay is the
remaining gate: collect original Blue Eco with ordinary controls; then
verify the door, timer and save. New 3DS hardware is unverified.
