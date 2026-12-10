# JAK AND DAXTER — Build 83 test

**Build 82 ran, but went grey after a few minutes. Build 83 fixes why.
It also fixes the text staying a bar.**

Install `JakP0-Build83.cia` with FBI (version 63.20.0).

## What went wrong in 82
- **Grey screen:** the game makes a few small temporary objects every frame.
  Our port gave them permanent memory instead of the frame's own scratch space,
  so it ran out after about 80 seconds (about 5,000 frames) and the game stopped.
- **Bar instead of letters:** the font texture was loaded, but the port forgot
  where it was when later textures loaded.

## Tested before you run it
- A new check runs the game's own temporary-object code 200 times. Memory must not grow.
- Another check runs 60 frames and compares memory use. Build 82 grew 440 bytes
  a frame, and Build 83 grows none.
- A check on the font bookkeeping that reproduces Build 82's failure, then passes.
- Boot-order run: no fails. The device build compiles.

## Building the CIA (on the PC, WSL)
1. `TREE_NAME=spike2-b83 scripts/hostgate.sh` must end with `verdict=ALL-PASS` and show
   three `B83 ... verdict=PASS` lines.
2. `TREE_NAME=spike2-b83 scripts/build.sh` builds the CIA.

## What to look at
1. Launch it and wait for **LIVE**.
2. Top screen: the text should show as **letters**, not a bar. That is
   "3DS PORT - BUILD 79" (the text still says 79).
3. **Let it run for 5 minutes.** It should not go grey.
4. Press START to leave. Send the log either way.
