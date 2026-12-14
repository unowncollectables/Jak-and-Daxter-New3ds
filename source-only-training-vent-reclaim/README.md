# Training vent: isolated full charge and deactivated-slot follow-up

From the real cold save, a separate warp-assisted diagnostic put
Jak on the approach to the vent with zero Blue Eco. Normal movement
then touched the original live vent and filled the native timer.
This is useful isolation, not a pass for the training path, door, or
portal. The earlier harness incorrectly required the configured full
duration to equal cumulative timeout; the verified amount is the
remaining time. The independent verifier checks that relationship.

A later sample showed another stale form: the slot had the vent's
type but both entity and process state were inactive. The follow-up
patch recognizes those two sentinels together and uses the original
entity-link position for its approach guard. It still uses the normal
scheduler and never starts a pickup or changes the charge directly.
Apply this patch after the prior vent ownership patch.

The host assertions and ARM build pass. A separate unwarped run is
required to verify the follow-up candidate. No software is installed,
and this checkpoint contains no media, saved state, or retail data.
