# Restore the original Jak 1 ledge-grab leaves

A read-only Azahar observation of the combined live Training game
found all four original edges/tris/split/list method slots pointing to
the unimplemented fallback. Ordinary first and second jumps did run;
the stock collision search was entered but produced no candidates.
This applies the missing process to the original GOAL collision data,
not a stage-specific step, teleport, or jump-height workaround.

The checked-in C leaves keep the original reach box, PAT filters,
oriented triangle and edge selection, ordered hold candidates and
split retries. The runtime bridge fills only missing method slots and
calls the existing original hand-placement and collision tests. It
does not replace the player's controller or state. The reference is
the pinned OpenGOAL Jak 1 collide_edge_grab MIPS2C implementation.

Run the host geometry test with a C11 compiler:
  cc -std=c11 -Wall -Wextra -Werror -ffp-contract=off gk-native-edge-work.c test-native-edge-work.c -lm -o /tmp/test-jak-edge
  /tmp/test-jak-edge

Apply the source with `apply-original-native-edge-work.py /path/to/new/source`
to a disposable copy of the verified combined runtime. Relink with
the current project's devkitARM settings. The host fixture and ARM
relink pass; normal ledge-grab and the earned Sandover return still
need emulator verification. No New 3DS hardware test or installer
is implied. This checkpoint contains source only with no game data.
