# Level code: what the first run needs

`JAK_LEVEL_CODE` puts the levels' own code in: villagers, enemies, moving
scenery and water volumes of every level (`tools/level-code/README.md`). It
has passed its test under qemu and has never run in the emulator or on a
console.

1. Once, on the owner's machine (the result is the game's code and is never
   committed):

       OUT=<the SD card's jak3ds folder> ARM_AS=$DEVKITARM/bin/arm-none-eabi-as \
         sh tools/level-code/make-level-code.sh

   It needs no disc image. It writes `LEVELS.GKM` (5.0 MB).
2. Build with everything on, adding `JAK_LEVEL_CODE=1`. It needs
   `JAK_ONE_SYMBOL=1` and `JAK_LEVEL_ACTORS=1`; its actors are seen only with
   `JAK_MERC=1 JAK_JOINT_MATH=1` and the `JAK_MIPS2C` set.
3. Compare with the same build without it, in this order: Geyser Rock,
   Sandover, Sentinel Beach, Forbidden Jungle.

| Look for | In the log | On screen |
| --- | --- | --- |
| the file | `LEVELCODE LEVELS.GKM objects=183` | |
| each level's pieces | `LEVELCODE <name> place=... ran`, no `FAILED` | |
| the pages may run | no `LEVELCODE memory permission` | no crash at the first level load |
| births | `SOURCE level actor born: <level> ... <type>`; `SOURCE actor type not in this build` should name no type of the level | Sandover: the farmer, the explorer, the yakows, the windmill. Beach: the mayor, the sculptor, the bird lady, the pelican, seagulls, crab, worm and puppy lurkers. Jungle: the fisherman, lurkers, elevators, mirrors |
| room on the level heap | no `FAILED at level heap` | |
| cost | the frame times beside the build without it | |

Not known until then: how much time the added actors take each frame, whether
each actor behaves once it has its art, and the first four rows on a console.
Known to be left out on purpose: nine files the engine code already holds
whole (`lc_in_slice` in `gk-level-code.c`).
