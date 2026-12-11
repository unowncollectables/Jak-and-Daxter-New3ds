# JAK AND DAXTER — Build 81 test

**Build 80 started the game, then crashed loading its first texture page.
Build 81 fixes that crash.**

Install `JakP0-Build81.cia` with FBI (version 63.18.0).

## What crashed in 80
The game checks each texture page's file type by name before loading it.
To do that it looks up a symbol's name at a fixed distance from the symbol.
Our port had nothing at that spot, so the game read junk as a text pointer
and crashed (the crash dump points at `name=` called from the texture-page
loader, on `tpage-463` in ART.CGO). Build 81 keeps every symbol's name
where the game looks for it.

## Tested before you run it
- qemu gate `ALL-PASS`, including new `B81` checks that run the game's
  own `name=`, `file-info-correct-version?` and the full texture-page
  `relocate` (on an empty page built in the gate, no disc data).
- Boot-order gate (`-DGATE_BOOTPATH`): play, 60 frames, the text line, no fails.
- Device build compiles with devkitARM.

## SD card
Same as Build 80: `sdmc:/jak3ds/` with your ART.CGO, GAME.CGO and the rest.

## Building the CIA (on the PC, WSL)
1. `TREE_NAME=spike2-b81 scripts/hostgate.sh` must end with
   `B81 summary symstr=1 verdict=PASS` and `verdict=ALL-PASS`.
2. `TREE_NAME=spike2-b81 scripts/build.sh` builds the CIA.

## What to look at
1. Launch it. Wait for the bottom screen to say **LIVE**.
2. Look at the **top screen** for the yellow line **3DS PORT - BUILD 79**
   (in letters, or as a solid bar).
3. If it crashes instead, send the log and the crash dump like last time.
   It will be a new spot further along than 80.
