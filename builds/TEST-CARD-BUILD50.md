# JAK AND DAXTER — Build 50 test

**Build 45's menu again (no flash). Then look at Walk colours.**

Install `JakP0-Build50.cia` with FBI (version 50.0.0). SD unchanged.

The loading flash was Build 49 swapping the bottom screen twice on
every progress tick. This build presents the menu the way 45 did:
paint once, show it, leave it. After the level is loaded it re-flushes
every texture so that menu flush does not leave Walk sampling a stale cache.

## Run
1. Launch. Menu should look like 45 and stay still while loading.
2. Pick **Sandover Village Walk**.
3. Check terrain colour against the 45 rainbow.
4. Send `sdmc:/jak3ds/jakp0-s2-log.txt`.
