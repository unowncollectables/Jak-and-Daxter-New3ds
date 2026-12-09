# JAK AND DAXTER — Build 76 test

**The game's own `(play)` is called after boot.**

Install `JakP0-Build76.cia` with FBI (version 63.13.0). The SD card is
unchanged.

## Building the CIA (on the PC, WSL)
The compiler patch changed, so goalc has to be rebuilt first:
1. `scripts/build-goalc.sh` rebuilds goalc with the new
   `tools/opengoal/armv6-goalc-target.patch`.
2. `TREE_NAME=spike2-b76 scripts/hostgate.sh` regenerates the slice.
   It must end with `PLAY returned 0x0 verdict=PASS` and
   `verdict=ALL-PASS`.
3. `TREE_NAME=spike2-b76 scripts/build.sh` builds the CIA.

## Run
1. Install 76 and launch it (it auto-boots).
2. Line 1 should read `JakP0-Build 76`.
3. In the log, look for these lines:
   - `GK init ... size=58720256`. The EE block is now 56 MiB. If the
     log instead says `could not allocate the 56 MiB EE block`, that is
     the result to report.
   - the usual `PROPER summary ... verdict=ALL-PASS`
   - `PLAY call (play #f #f)`, then the play banner, then
     `PLAY returned 0x0`
4. Send `sdmc:/jak3ds/jakp0-s2-log.txt` and the witness log.

The screen will not show the game yet. This build is about the boot
path reaching the game's entry point and coming back.
