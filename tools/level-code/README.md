# Level code

The PS2 game loads each level's own code with the level: every object in a
DGO file that came from a source file is code (`windmill-one`, `lurkerworm`,
the villagers), placed on the level heap, linked by name and run once. The
port's slice (`gkslice.s`) holds only the engine; its loader skipped every
level code object, and only 33 of the 482 types the level files define had a
row in the port's type table. Everything else could not be born.

`make-level-code.sh` compiles all 183 level source files from the pinned
OpenGOAL checkout into one file for the SD card, `LEVELS.GKM`, one record per
source file, with the same compiler the slice comes from. With
`JAK_LEVEL_CODE` the port loads a record where the DGO names its object
(`../../source-64966/source/gk-level-code.c`).

| File | What it is |
| --- | --- |
| `goalc-level.patch` | on top of `../opengoal/armv6-goalc-target.patch`: a mode that leaves symbol offsets and static addresses to the loader, and the static pair fix of `../../checkpoints/native-static-pair-compiler` |
| `armv6_level_main.cpp` | the driver, `goalc-armv6-level`: the engine as context, then each level file as its own object |
| `level_objects.py` | the level files in DGO order |
| `pack.py` | reads the assembled objects and writes `LEVELS.GKM`; the format is in its header |

Only these scripts are in the repository. `LEVELS.GKM` is the game's code and
stays on the owner's machine and SD card, like `gkslice.s`.

Sizes (Dec 23): 4.4 MB for all 183 objects, 5.0 MB on the SD card. A level
takes 5 KB (Dark Cave) to 572 KB (Sunken City) of its own level heap, in the
room its PS2 code would have had, which the port left empty.
