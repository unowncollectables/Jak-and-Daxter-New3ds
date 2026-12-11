# JAK AND DAXTER — Build 48 test

**One install. Bottom screen should show the level list again. It should not crash.**

Install `JakP0-Build48.cia` with FBI (version 48.0.0, replaces 47).
SD unchanged.

## What happened
Build 47 painted the bottom framebuffer from the CPU every frame.
That data-aborted (Luma dump) and the console died. Build 48 puts
the same menu back on the libctru console (the path that used to
show) and does not touch the framebuffer.

## Run
1. Launch. Bottom screen: level list, Sandover Walk first.
2. Pick Walk. Check that colours are not the B45 rainbow.
3. Send `sdmc:/jak3ds/jakp0-s2-log.txt`.
