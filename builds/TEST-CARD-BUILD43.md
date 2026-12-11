# JAK AND DAXTER — Build 43 test

**One install, one menu pick, one photo + one log.**

Install `JakP0-Build43.cia` with FBI (version 43.0.0, replaces 42).
The SD file `jak3ds/probe-rgba8.j3dt` is already on your card — nothing
else to copy.

## Run
1. Launch **JakP0**.
2. Pick **PROPER-3: colour lane fix (both sets)**.
3. Pick **Sandover Village — WALK** (the overlay only shows there).
4. The grid appears for ~10 s. Top block = 1:1 panels: rows of ETC1
   and ETC1A4 on the left half, their RGBA8 copies on the right half
   of the same rows. Bottom-left and bottom-right blocks repeat the
   pair at half and quarter size.
5. **Photo the top screen** while it's up.
6. Send the log (`sdmc:/jak3ds/jakp0-s2-log.txt`).

## What the photo settles
Left half wrong + right half right → the 3DS's ETC1 decoding is the
bug. Everything wrong → the TEV combine. Everything right → the
sampler is clean and the fault is in world geometry.

Also glance at terrain/shrub colour vs Build 41.
