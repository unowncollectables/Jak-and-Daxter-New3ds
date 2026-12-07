# JAK AND DAXTER — Build 54 test

**This tries to start the real game. Not Walk Sandover.**

Install `JakP0-Build54.cia` with FBI (version 54.0.0). Skip 51–53.

Build 45's bottom menu is back and left alone. On launch the app
goes straight into the real boot path (OpenGOAL DiskBoot): look for
`KERNEL.CGO` and `GAME.CGO` on the SD, bring the GOAL kernel up, then
stop where the missing linker is. That is the ladder to the title
screen (`play` → `title-start`).

There is no GAME.CGO on the card yet. Extract your Jak 1 ISO with
OpenGOAL and copy `KERNEL.CGO` + `GAME.CGO` to `sdmc:/jak3ds/`
(BYO-ISO — do not put them in the repo). After boot stops, the Build
45 menu is still there if you need it; Walk is marked debug only.

## Run
1. Install and launch. Do not pick Walk.
2. Watch the bottom screen say it is starting the game.
3. Send `sdmc:/jak3ds/jakp0-s2-log.txt`.
