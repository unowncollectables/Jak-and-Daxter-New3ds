# Authored crate-contents transition

The cumulative build reached the first Geyser Rock Scout Fly crate in Azahar by crossing the original channel with normal controls, starting from an earned cold-loaded save. The original hit event reached the iron crate on a crouch attack. The baseline then faulted as it entered the authored `special-contents-die` state, before a Scout Fly was obtained.

This transition explicitly reuses `crate.die.trans` in the original GOAL source. In the ARM slice, `special-contents-die` (method 22) initializes before `crate.die` (method 21), so the early copy reads an invalid transition pointer. Relink the one callback after all generated top-level definitions. The patch verifies both authored state objects and state names, checks that the parent transition and child handlers are actual linked functions, and preserves the child's authored code and event handlers. It does not open crates, award items, change input, touch saves or suppress cutscenes.

The cumulative patched executable was built. Asset-free compiled-C checks passed for the match, idempotent registration, untouched callbacks, and fail-closed handling of malformed states. The normal-input Azahar replay is pending at this checkpoint. It is not a claim of successful Scout Fly collection, a test installer, or physical New 3DS validation.

Apply the patch at the root of the matching source overlay. Run `python3 test-crate-contents-transition.py source/gklite.c` against the patched source. A runtime test must traverse the original course, land across the channel, open the original iron crate with a normal attack and confirm the fly count and actor state.
