# JAK AND DAXTER — Build 56 test

**CGO files are on the card. This build walks them.**

Install `JakP0-Build56.cia` with FBI (version 56.0.0). SD already has
GAME.CGO / KERNEL.CGO / TITLE.DGO — leave them.

Build 55 proved the files open. This build lists every object inside
KERNEL + GAME + TITLE on the device, then stops at NEED-ARM-OBJECTS
(retail CGO is PS2 MIPS; title needs ARMv6 goalc objects next).

## Run
1. Install 56. Launch (auto-boots).
2. Line 1 must say `JakP0-Build 56 (CGO walk…`.
3. Log should show `BOOTWALK` / `BOOTOBJ` lines, then `NEED-ARM-OBJECTS`.
4. Send `sdmc:/jak3ds/jakp0-s2-log.txt`.
