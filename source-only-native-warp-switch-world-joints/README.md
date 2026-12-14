# Restore original Geyser Rock exit-switch contact

Apply the included patch once to the prior cumulative source. The Python entry
point is an equivalent alternative for a copied source directory. It fails if
the expected preceding source has diverged.

The original collider reports a 36-triangle mesh attached to joint 4. The prior
build registered the actor and its normal contact handler but never published
the joint matrix: homogeneous w was zero, so valid player contact never reached
the stock handler. The patch admits the original switch actor to the existing
typed animation-to-world matrix publisher without changing the collider,
contact tests, mission requirements, or level routing.

Azahar check on cumulative build
`9f0a182742743790f6cb871adba3c81112c2997b08670afbe419446811ad6c97`:
cold title and normal Load Game with a copied save holding the four earned
Power Cells and seven earned Scout Flies. With ordinary Circle Pad input, the
stock plate switched from up to down and created its own warp actor. Its same
mesh now reports w=1 and a finite center; no injected touch or warp was used.
This proves the switch and child spawn, not any unreported travel or hardware
behavior.

Previous cumulative build
`ee4cf44edc8fac80c48d0db63b8f3227282608c7279658dc7cc11699fa485c2f`:
cold normal Load Game, original Blue Eco pickup AID 17618, visible draining HUD,
and original pickup audio. Continued the same played emulator state via
ordinary inputs through genuine fatal contact, the original death sequence,
checkpoint respawn, and regained movement. Copied save banks were unchanged.
These are Azahar results, not physical New 3DS results.
