# Jak New 3DS: 64964 development baseline

This is 64963 plus a narrow fix for the floating Training tutorial speaker.
An extra character slot for the held Power Cell had made the older fixed-slot
checks reject the guide. The loader and update now agree on the supported
slot, including a reserved slot whose optional Cell model fails to load.
The existing original speaker assets, speech, triggers and rendering remain
unchanged. The held-Cell animation and C-stick/original cutscene camera are
not removed by this fix.

This source compiled and linked for ARM; the linked pond/static audit passed.
The tutorial camera was not gameplay-tested on this revision. This checkpoint
does not provide an installer or require new SD assets beyond 64963.

Use the repository's pinned toolchain and the four matching owner-local
inputs from [release-identifiers.json](release-identifiers.json).
Run `sh build.sh -j4` to verify the 145 exact inputs and link the ELF.
Do not upload owner-local assets, generated game code, installers or saves.
