# First Orb retained by the native save system

On the cumulative v167 Azahar build, ordinary controls collected the exact
first Geyser Rock Orb. The original menu wrote Slot 2 with generation 1.
A new emulator process loaded a byte-identical copy of the freshly
written bank through the original Load Game menu. Lifetime, spendable,
and Geyser-specific counts were all 1; original entity AID17601 did not
respawn. The test read the save, and did not modify the original bank.

The marked ledge footing was also verified in normal gameplay. The wood
crate AID17623 really drew and could be approached; three ordinary punch
attempts from that approach did not establish a break. This is not crate
completion or a device run. New Game still suspends after the opening with
Geyser Rock rendered, and additional read-only guard observations are in
progress. The corrected cold reload test and optional crate tester are QA,
not changes to production game state. No disc files, saves, retail data,
or test binaries are included.
