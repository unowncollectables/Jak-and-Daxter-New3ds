# Restore the native entity retirement callback

The ordinary Azahar Geyser Rock route reached the actual Blue Eco vent
with two earned Cells and all seven Flies. The original vent was in
the active visibility set, yet its process was absent. The scheduler
had a limit of 25 actor operations per update, with 53 retirement
candidates before this actor; 46 were invalid or no longer owned their
entity. The active entity retirement callback resolved to the kernel
nothing stub. Retrying the same obsolete links could consume the
budget on every update.

Restore the original callback's contract: only unlink the same process
still named by the same entity record, preserving all but the two
native transient flags. Never dereference or alter a recycled process,
force an actor to spawn, bypass original culling, refill Eco, or change
training tasks. Apply the source patch and add the small header to
the matching integrated M3 build.

The [OpenGOAL entity source](https://raw.githubusercontent.com/open-goal/jak-project/master/goal_src/jak1/engine/entity/entity.gc)
documents the original ownership and flag behavior. The matching,
mismatched and reused-slot checks, flag-retention tests, and a
bounded retirement-budget fixture pass on the host. A native ARM
candidate builds as M4 with 3DSX SHA-256
c96308b6cccb755821d1ffada26960db9b9df239f05650d460b25455b736815d.
This is a development checkpoint: gameplay verification, the normal
door and end-of-training handoff still need to pass. Keep old-code
emulator states separate; use only a native game save across candidates.

This checkpoint contains authored source only, no ROM or game media,
save, emulator snapshot, screenshots, installer, or executable.
