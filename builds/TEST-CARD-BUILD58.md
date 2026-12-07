# JAK AND DAXTER — Build 58 test

**Method table grown; early GAME ARM objects linked.**

Install `JakP0-Build58.cia` with FBI (version 58.0.0). SD GAME/KERNEL/TITLE
unchanged.

Build 57 proved KERNEL ARM objects (`identity(42)`, kernel-dispatcher).
This build fixes `method-set BADID` (table 16→32) and adds early
GAME.CGO sources (geometry, transform, euler, timer, …) toward `play`.

## Run
1. Install 58. Launch (auto-boots).
2. Line 1: `JakP0-Build 58 (GAME play ARM…`.
3. Log: no `method-set BADID`; `BOOTARM have timer-count` /
   `transform-matrix-calc!` / `vector-flatten!`; still `NEED-PLAY`
   (no `play` yet).
4. Send `sdmc:/jak3ds/jakp0-s2-log.txt`.
