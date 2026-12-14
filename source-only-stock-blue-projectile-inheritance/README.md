# Original Blue Eco particles during the Training iris

The exact normal-route Azahar test reached the stock closed iris, spent its
earned Blue Eco at the original trigger, and observed the original open
animation begin. It then stopped before full opening. This was not
the old uninitialized door: the iris process was live and ran its own
opening state, with animation key 2 already visible to the observer.

The guest trace points from enter-state to the Blue projectile's
`projectile-dissipate` state at offset 0x3e014. Generated top-level order
copied the not-yet-linked parent before installing the two original blue
state code callbacks. The inherited enter callback was a generated
ARM instruction word, not a callable GOAL function. The authored
`projectile-blue` impact and dissipate overrides specify only code.

Run `repair-authored-blue-projectile-inheritance.py EXACT_RUNTIME_C NEW_C`
after admitting the original Training iris and before building the same
candidate. It verifies the input revision and reinstates the inherited
callbacks after the parent is linked, preserving the exact child
code and validating both states before writing either. The original
spark actor, animation, trigger, collision and lifetime are not disabled
or changed. No save manipulation or warp is involved in this fix.

The host fixture checks callback preservation, successful late
inheritance, original parent integrity, idempotence, and rejection
before partial writes. ARM compilation alone is not a pass through the
door. Verify a cold boot and normal replay through the entire door with
Blue Eco before counting the door as passed or handing the build out.
