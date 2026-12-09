# JAK AND DAXTER — Build 77 test

**The game's own processes now run frame after frame.**

Install `JakP0-Build77.cia` with FBI (version 63.14.0). The SD card is
unchanged.

## Building the CIA (on the PC, WSL)
The compiler patch changed again, so goalc has to be rebuilt first:
1. `scripts/build-goalc.sh` rebuilds goalc with the new
   `tools/opengoal/armv6-goalc-target.patch`.
2. `TREE_NAME=spike2-b77 scripts/hostgate.sh` regenerates the corpus and
   slice from the ladder record. It must end with
   `DISPATCH summary frames=60 idle=0 verdict=PASS` and
   `verdict=ALL-PASS`. If it shows an assembler `Error`, stop: the gate
   would be running an old ELF.
3. `TREE_NAME=spike2-b77 scripts/build.sh` builds the CIA.

## Run
1. Install 77 and launch it (it auto-boots).
2. Line 1 should read `JakP0-Build 77`.
3. In the log, look for these lines, in this order:
   - `GK init ... size=67108864`. The EE block is now 64 MiB. If the log
     says it could not allocate the block, that is the result to report.
   - `PROPER summary ... verdict=ALL-PASS`
   - `DISPLAY spawn proc=... verdict=PASS`
   - the play banner, then `PLAY returned 0x0`
   - `DISPATCH frame=0 ...` through `DISPATCH frame=59 ...`
   - `DISPATCH summary frames=60 idle=0 verdict=PASS`
4. Send `sdmc:/jak3ds/jakp0-s2-log.txt` and the witness log.

The screen will not show the game yet. This build proves that the game's
own code (the display loop, camera and time of day) runs on the 3DS CPU
every frame. If it crashes, the last `DISPATCH frame=` line in the log
shows the frame it died in.
