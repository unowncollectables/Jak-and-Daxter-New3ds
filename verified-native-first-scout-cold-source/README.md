# First original Scout Fly: save and clean reload
In the same cumulative Azahar build, the real iron crate was opened with
ordinary controller inputs and the real menu wrote a previously empty File 3.
A new emulator process loaded only that native bank through the title menu,
not a saved emulator state. The Journal and original ledger both retained
one Power Cell, thirteen Orbs, and one Scout Fly. The first Cell and Fly
crate retained their collected flags; normal movement returned. The loaded
copy did not change the save bytes.

The original Scout Fly count comes from the task reminder's per-Fly mask.
The first byte is the task stage (2, need-hint); the second byte is the mask
(0x01, one fly). Do not count the stage byte as a second Fly. This
read-only checker validates the mask, original Cell flags, Orb balances,
and normal cold-load evidence when supplied.

No game assets, save banks, test captures or binaries are included. This
was an Azahar check, not a physical New 3DS test or full first-area pass.
