# JAK AND DAXTER — Build 46 test

**One install, one Walk pick, eyes on colour, one log.**

Install `JakP0-Build46.cia` with FBI (version 46.0.0, replaces 45).
SD unchanged. Bottom menu stays.

## What this fixes
Build 45's bottom UI called `gfxScreenSwapBuffers(BOTTOM)` on its
own. That desynced GSP from C3D's dual swap and brought **rainbow
textures** back. Build 46 still draws the bottom UI, but only writes
the back buffer — C3D presents both screens together. Also re-flushes
every resident texture once after load.

## Run
1. Launch **JakP0** — bottom menu should still look good.
2. Pick **Sandover Village Walk**.
3. **Look at terrain / hut / trees colour** vs the B45 rainbow.
4. Send `sdmc:/jak3ds/jakp0-s2-log.txt`.

If colour is back to B44-ish and the menu still works, we're good to
push world coverage next (the 16/17 chunk / more terrain work).
