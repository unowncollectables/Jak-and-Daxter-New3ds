# JAK AND DAXTER — Build 51 test

**Same menu as 45. Walk colours should match 44.**

Install `JakP0-Build51.cia` with FBI (version 51.0.0). SD unchanged.

Build 50 kept the 45 menu and still rainbowed Walk. The menu was
swapping the bottom screen on its own while textures loaded. This
build draws that menu inside the 3D frame, with the world, so the
texture path is the Build 44 path again. The loading text should
stay still (no Build 49 flash).

## Run
1. Launch. Menu should look like 45 and stay still while loading.
2. Pick **Sandover Village Walk**.
3. Check terrain colour against Build 44.
4. Send `sdmc:/jak3ds/jakp0-s2-log.txt`.
