# Original first Power Cell: state inheritance and continuation

This patch follows the first Geyser Rock reward joint fix. The ARM slice creates the fuel-cell states before the parent's pickup handlers have been linked. Without replaying the original inheritance, leaving the pickup can call a word from a default method as if it were a cleanup function.

Apply `gklite-original-fuel-cell-inheritance.patch` to the matching cumulative source checkout. The patch replays the original wait and pickup inheritance after top-level linking, keeps the authored overrides, and changes both states only after verifying their type, name, and callbacks. It does not skip an exit handler, force collection, or touch game data.

Run the asset-free host fixture with:

    python3 test-original-fuel-state-link.py path/to/source/gklite.c

The fixture checks the exact inheritance masks, repeated application, and rejection of invalid callbacks or mismatched states without partial changes.

The preceding exact Azahar test earned the Cell with normal controls and autosaved. A separate cold restart verified one Cell, five Orbs, and no respawn. The port is not cleared for physical hardware or a full-area release.

In the follow-up replay with this patch, the same normal-input route earned the Cell again. The original stream started and stopped, the game autosaved, and the emulator remained live for 1,079 more frames after the pickup receipt. Jak was back in the normal grounded gameplay state. The prior post-celebration crash did not reproduce. The strict audio probe did not see a completion marker before the stock stream stop; the exact audio tail and a movement input after the celebration remain separate checks.
