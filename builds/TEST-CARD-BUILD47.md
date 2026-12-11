# JAK AND DAXTER — Build 47 test

**One install. You should see the bottom menu again.**

Install `JakP0-Build47.cia` with FBI (version 47.0.0, replaces 46).
SD unchanged.

## What broke in 46
Bottom UI painted once, then every C3D frame swapped to the *other*
bottom buffer (never painted) → black screens / “nothing.”

## What 47 does
Repaints the bottom back-buffer every frame, still without a private
`gfxSwap` (C3D presents both). Keeps the B46 colour fix.

## Run
1. Launch — bottom menu should be visible again.
2. Pick **Sandover Village Walk**.
3. Check colours (not rainbow) and that the load bar shows.
4. Send `sdmc:/jak3ds/jakp0-s2-log.txt`.
