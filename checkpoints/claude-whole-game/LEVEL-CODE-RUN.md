# Level code: what the first run needs

`JAK_LEVEL_CODE` puts the levels' own code in: villagers, enemies, moving
scenery and water volumes of every level (`tools/level-code/README.md`). It
passes its test under qemu and loaded without a failure in run 7's emulator
build; it has never run on a console.

1. Once, on the owner's machine (the result is the game's code and is never
   committed):

       OUT=<the SD card's jak3ds folder> ARM_AS=$DEVKITARM/bin/arm-none-eabi-as \
         sh tools/level-code/make-level-code.sh

   It needs no disc image. It writes `LEVELS.GKM` and
   `LEVELS-WIDE.GKM` (5.0 MB each); put both on the card. A build with
   `JAK_WIDE_ARGS=1` takes the second, any other the first. Files made before
   Dec 24 (run 7's) are refused: make them again.
2. Build with everything on, adding `JAK_LEVEL_CODE=1`. It needs
   `JAK_ONE_SYMBOL=1` and `JAK_LEVEL_ACTORS=1`; its actors are seen only with
   `JAK_MERC=1 JAK_JOINT_MATH=1` and the `JAK_MIPS2C` set.
3. Compare with the same build without it, in this order: Geyser Rock,
   Sandover, Sentinel Beach, Forbidden Jungle.

| Look for | In the log | On screen |
| --- | --- | --- |
| the file | `LEVELCODE LEVELS.GKM objects=183 wide=0`, or `LEVELS-WIDE.GKM ... wide=1`; no `LEVELCODE REFUSED` | |
| each level's pieces | `LEVELCODE <name> place=... ran`, no `FAILED` | |
| the pages may run | `LEVELCODE loaded code runs: ... executable=emulator` (Azahar) or `executable=yes` (console), no `LEVELCODE REFUSED` | no crash at the first level load |
| births | `SOURCE level actor born: <level> ... <type>`; `SOURCE actor type not in this build` should name no type of the level | Sandover: the farmer, the explorer, the yakows, the windmill. Beach: the mayor, the sculptor, the bird lady, the pelican, seagulls, crab, worm and puppy lurkers. Jungle: the fisherman, lurkers, elevators, mirrors |
| each actor's art and state | `SOURCE level actor settled: <level> AID=... <type> state=... art=... at x y z particles=<group>`, 90 frames after its birth, four of a type at most. `ART NOT FOUND` means it can draw nothing | |
| each model's draw | `MERC model <name> ... tris=... on_screen=...`, once a model. `is in no loaded level file`, `NOTHING DRAWN`, or `bad`, `zero`, `no_texture`, `no_eye` or `bad_bones` above 0 names the step that loses it | |
| room on the level heap | no `FAILED at level heap` | |
| cost | the frame times beside the build without it | |

Not known until then: how much time the added actors take each frame, whether
each actor behaves once it has its art, and the first four rows on a console.
Known to be left out on purpose: nine files the engine code already holds
whole (`lc_in_slice` in `gk-level-code.c`).

## Running loaded code on a New 3DS

New for this port: until now all game code was linked into the application
(`gkslice.s`), and the level files gave only data. What the source shows:

- **Permission.** The EE block is on the app heap, which the system maps
  read-write and never executable. `gk-level-code.c` opens it once, before the
  first level's code, with `svcControlProcessMemory` (0x70, operation 6), the
  one call that can. `jak-178.rsf` already grants it (`SystemCallAccess` 112,
  with 39, 84, 2 and 42, which it also uses), and Luma3DS's handler runs any
  call in its table without looking at that list. ScummVM's 3DS plugins are
  opened by the same call on the same kind of memory.
- **Caches.** After each file is placed and relocated its bytes are written
  back (`svcFlushProcessDataCache`), then the whole instruction cache is
  dropped (0x94, Luma3DS's own call), and only then does its code run. The
  loading and the running are both on the main thread.
- **Proof at run time.** Before the first file the port asks the kernel whether
  every page may run, then runs a two-word function there and rewrites it eight
  times. A refused permission, a page that may not run or a stale answer gives
  `LEVELCODE REFUSED`, no level code runs, and each file left out is named.

Azahar does not have call 0x70 and runs code from any page, so a run there
proves neither the permission nor the caches. Only a console can show
`executable=yes`.

## Run 7 (build Z1, Dec 23)

All 183 files loaded, none failed or refused, and no actor type was missing at
Geyser Rock, Sandover, the Beach or the Jungle.

The small dark green shape in Sandover's sky is most likely one of the
village's own butterflies (`group-village1-butterflies`, `village1-part.gc`),
which `villagea-part`, a level type, now starts. Its colour in the pictures
has almost no red and about half as much blue as green, which is how those
butterflies are tinted (red 0, green random, blue 128 at least); they drop in
from 14 to 17 m up; it moved between the two pictures; and it is about a
metre across at the distance that suggests. It is not `evilplant`, whose place
(`EVIL_POS` in main.c) is behind that camera, nor the 24 m `sagesail` beside
it. The next run settles it: `SOURCE level actor settled` names the group and
place of the first four spawners.
