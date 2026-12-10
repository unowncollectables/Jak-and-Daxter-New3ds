# JAK AND DAXTER — Build 82 test

**Build 81 put the game's first picture on the top screen, then crashed
about two seconds later. Build 82 fixes that crash.**

Install `JakP0-Build82.cia` with FBI (version 63.19.0).

## What crashed in 81
Two seconds in, the build re-read all of GAME.CGO to get the font. That did
two bad things:
- One of its pieces (`depth-cue`) replaced a function the game calls every frame.
- It loaded on top of the textures the game had just loaded.

Build 82:
- Stops pieces of the disc files from replacing the game's functions or types.
- Doesn't re-read GAME.CGO at all. The font is already in ART.CGO, which the
  game loads itself.

## Tested before you run it
- qemu gate `ALL-PASS`. A new B82 check loads a fake file with the same
  shape. With Build 81's code the gate crashes the same way your 3DS did.
  With Build 82 it passes, and the game's display loop keeps running.
- Boot-order gate: no fails. The device build compiles.

## Building the CIA (on the PC, WSL)
1. `TREE_NAME=spike2-b82 scripts/hostgate.sh` must end with `verdict=ALL-PASS`
   and show `B82 object login ... verdict=PASS`.
2. `TREE_NAME=spike2-b82 scripts/build.sh` builds the CIA.

## What to look at
1. Launch it and wait for **LIVE** on the bottom screen.
2. The top screen should show **3DS PORT - BUILD 79**, first as a yellow bar.
   About two seconds in it should turn into **letters** and keep running.
3. Press START to leave. Send the log either way. If it crashes, send the dump too.
