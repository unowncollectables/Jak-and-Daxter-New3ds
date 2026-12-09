# JAK AND DAXTER — Build 78 test

**Your own disc files now link in the PS2 layout the game reads.**

Install `JakP0-Build78.cia` with FBI (version 63.15.0).

## SD card
Same folder as before: `sdmc:/jak3ds/`. The build reads your own files
from there, by these names:
- `TITLE.DGO`
- `VI1.DGO` (village1)
- `INT.DGO` (the intro level)

If they are already there from the earlier builds, nothing changes.

## Building the CIA (on the PC, WSL)
The compiler patch changed (it now builds objects in the PS2 layout), so
goalc has to be rebuilt first:
1. `scripts/build-goalc.sh` rebuilds goalc with the new
   `tools/opengoal/armv6-goalc-target.patch`.
2. `TREE_NAME=spike2-b78 scripts/hostgate.sh` must end with
   `B78 summary dgo-layout=1 verdict=PASS`,
   `DISPATCH summary frames=60 idle=0 verdict=PASS` and
   `verdict=ALL-PASS`. If it shows an assembler `Error`, stop: the gate
   would be running an old ELF.
3. `TREE_NAME=spike2-b78 scripts/build.sh` builds the CIA.

## Run
1. Install 78 and launch it (it auto-boots).
2. Line 1 should read `JakP0-Build 78`.
3. In the log, look for:
   - `PROPER summary ... verdict=ALL-PASS`
   - `DGOOBJ VI1 ... top=<type> ... verdict=LINKED` for each data object.
     `top=` names the type of the object, read from your file.
   - `BOOT dgo VI1 layout=GOAL rc=0 objs=... typed=... linked=...`
     `typed` should equal `linked`.
   - the same `BOOT dgo INT ...` line
   - `DISPATCH summary frames=60 idle=0 verdict=PASS`
4. Send `sdmc:/jak3ds/jakp0-s2-log.txt` and the witness log.

The screen still won't show the level: that needs the renderer. What this
build proves is that the data in your village1 file now sits where the
game's own compiled code expects it. The `V3-CODE` objects in the file are
PS2 MIPS code and stay unexecuted; the ARM build of those comes later.
