# JAK AND DAXTER — Build 42 test

**One install, one SD file, one menu pick, one photo + one log.**

## Install
1. Install `JakP0-Build42.cia` with FBI (same title, version 42.0.0,
   replaces 41).
2. Copy **`probe-rgba8.j3dt`** from the zip onto the SD card's
   `jak3ds/` folder (next to `probe.j3dt`). This one new file is the
   whole SD change.

## Run
1. Launch **JakP0**.
2. At the selector, pick **PROPER-3: colour lane (flush + ETC1 A/B)**.
3. Pick any level. The **TEXPROBE overlay** appears over the scene
   for ~10 seconds: grid A (top, 8 rows) shows the known-answer
   panels — rows 0-1 are ETC1, rows 2-3 ETC1A4, rows 4-5 are the same
   ETC1 panels decoded on the PC and uploaded as plain RGBA8, rows 6-7
   the same for ETC1A4.
4. **Take one photo of the top screen** while the overlay is up.
5. Let it run; when it returns to the selector, send the log
   (`sdmc:/jak3ds/jakp0-s2-log.txt`).

## What the photo decides (the whole point)
- Rows 0-3 garbled but rows 4-7 clean → the 3DS's ETC1 decode is the
  fault.
- Everything garbled → the TEV combine stage.
- Everything clean → the sampler is fine and the bug lives in the
  world geometry path only.
