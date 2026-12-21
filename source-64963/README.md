# Jak New 3DS: exact 64963 tester source

This source checkpoint matches the previously delivered private 64963 test ZIP.
It contains the cumulative historical recovery, including the original pond and
swim transitions, C-stick support, ledge and lift repairs, Beach interactions,
all eight Power Cell celebrations, and older scheduler, bounds, pond refresh and
Sandover loading fixes. Compile and package integrity checks passed. Gameplay
was not run for this package.

Known source regression: in Training, the dedicated held-Cell model reserves
an additional slot before the floating tutorial speaker. Both old guide slot
checks assume the older layout, so they can reject that speaker. The
[64964 source checkpoint](../source-64964/README.md) corrects those guards.

Build with the matching four private inputs from release-identifiers.json
and the pinned devkitARM/libctru/citro3d setup: `sh build.sh -j4`. The 145-input
manifest checks exact source bytes. Owner-local game assets, files for the SD
card, installer, saves and private logs are not in Git.
