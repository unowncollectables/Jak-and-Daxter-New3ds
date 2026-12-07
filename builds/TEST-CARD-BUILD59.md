# JAK AND DAXTER — Build 59 test

**DMA / level-h / loader-h ARM objects toward play.**

Install `JakP0-Build59.cia` with FBI (version 59.0.0). SD data unchanged.

Build 58 proved early GAME math/geometry/timer. This build adds dma,
pad, display-h, file-io, loader-h, level-h, math-camera, connect,
settings-h, main-h, game-info-h (632 funcs total).

## Run
1. Install 59. Launch (auto-boots).
2. Line 1: `JakP0-Build 59 (GAME dma/level-h toward play…`.
3. Log: `BOOTARM have dma-sync-fast` / `dma-initialize` /
   `dma-buffer-length`; still miss `play`; `NEED-PLAY`.
4. Send `sdmc:/jak3ds/jakp0-s2-log.txt`.
