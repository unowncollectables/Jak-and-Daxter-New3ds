# JAK AND DAXTER — Build 80 test

**The 3DS top screen now shows what the game itself draws.**

Build 79 drew nothing because its drawing code sat on a menu entry the
boot never reaches. Build 80 runs it right after the boot.

Install `JakP0-Build80.cia` with FBI (version 63.17.0).

## SD card
Same folder as before, `sdmc:/jak3ds/`. This build also reads your
`GAME.CGO` from there (for the game's font). If it isn't there yet, copy
it from the `CGO` folder of your disc files.

## Building the CIA (on the PC, WSL)
1. `scripts/build-goalc.sh` (only needed if B78's goalc isn't built yet).
2. `TREE_NAME=spike2-b80 scripts/hostgate.sh` must end with
   `GS79 summary ... verdict=PASS` and `verdict=ALL-PASS`.
3. `TREE_NAME=spike2-b80 scripts/build.sh` builds the CIA.

## What to look at
1. Install 79 and launch it. Wait for the bottom screen to say **LIVE**.
2. Look at the **top screen**. There should be one line of yellow text near
   the top left: **3DS PORT - BUILD 79**.
   - The game's own font code draws that line, and its own display loop
     sends it to the screen, every frame.
   - About two seconds in, it loads the font from your GAME.CGO.
   - **In letters** means your GAME.CGO font loaded.
   - **As a solid yellow bar** means everything worked except the font.
   - **A black top screen** means the drawing didn't come through.
3. Press START to leave.

Just tell me which of those three you saw (a photo is great). The log at
`sdmc:/jak3ds/jakp0-s2-log.txt` helps if it's not the first one.

The next build puts the title screen and its menu on screen.
