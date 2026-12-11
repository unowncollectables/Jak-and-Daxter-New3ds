# JAK AND DAXTER — Build 49 test

**Same menu as Build 45. Walk colours should not go rainbow.**

Install `JakP0-Build49.cia` with FBI (version 49.0.0). SD unchanged.

Build 45's menu is back. The colour break was that menu flushing and
swapping only the bottom screen, which left the top screen's textures
one buffer out of step. This build paints both bottom buffers and
swaps them back into place, and does not flush.

## Run
1. Launch. Bottom menu should look like 45.
2. Pick **Sandover Village Walk**.
3. Check terrain / hut colour against the 45 rainbow.
4. Send `sdmc:/jak3ds/jakp0-s2-log.txt`.
