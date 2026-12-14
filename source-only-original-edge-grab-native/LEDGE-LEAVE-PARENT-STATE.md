# Restore the original ledge jump and let-go exit callback

The original collision filter now grabs a Training ledge on a real
normal-control Azahar run. Both the ordinary run and a same-executable
replay of its actual input reached the original target-edge-grab state.
Two authentic faces produced five candidate edges in the replay. The
following ordinary A input entered target-edge-grab-jump. On leaving that
state, enter-state called its unset exit callback. This is distinct from
the earlier byte-shift failure while testing a candidate handhold.

The original two child states explicitly refer to target-edge-grab.exit.
The translated top level assigned them before registering target-edge-grab
itself. A cold observer saw a real linked parent exit and zero on both
children. The source hook reinstates exactly the two written assignments
after registration. For the exact translated test image, the compatibility
builder points the two existing early stores to the original linked code.
Its ARM assembly is PC-relative and not an additional jump or warp in the
game. The audit verifies that no bytes outside the two permitted regions
changed and every linked symbol kept its address.

The new integrated candidate passes a true Azahar cold menu/load/movement
run. Both original child exits now resolve to the same existing original
callback on that build, before any emulator state restore. The ordinary
jump has now run on the exact new executable in Azahar. From an actual
ledge grab produced by normal controls, a same-executable replay used an
ordinary A press. Frame 28 was in the original jump child, frame 107 was
past its previous crash point, and frame 185 caught another original ledge
while descending. The emulator ended normally with the same inventory.
This verifies the exit crash fix, not a grounded landing past that second
ledge or the separate let-go input.

The final Geyser Rock Power Cell, original portal, and real Sandover
play still need verification on this executable. There is no claim of
handheld validation. This checkpoint contains only authored source and
test notes.
