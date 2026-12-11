# JAK AND DAXTER — Build 60 test

**Slice relink fix (B59 shipped a stale gklite.o).**

Install `JakP0-Build60.cia` with FBI (version 60.0.0). SD unchanged.

Build 59's banner was 59 but the EE only registered 510 funcs (B58
table) — dma symbols missed. This build force-rebuilds gklite against
the current gkmanifest after every slice regen.

## Run
1. Install 60. Launch (auto-boots).
2. Line 1: `JakP0-Build 60 (slice relink; GAME toward play…`.
3. Log: `GK init … funcs=632` (not 510); `BOOTARM have dma-sync-fast`
   / `dma-initialize` / `dma-buffer-length`; still `NEED-PLAY`.
4. Send `sdmc:/jak3ds/jakp0-s2-log.txt`.
