# Level code

The PS2 game loads each level's own code with the level: every object in a
DGO file that came from a source file is code (`windmill-one`, `lurkerworm`,
the villagers), placed on the level heap, linked by name and run once. The
port's slice (`gkslice.s`) holds only the engine; its loader skipped every
level code object, and only 33 of the 482 types the level files define had a
row in the port's type table. Everything else could not be born.

`make-level-code.sh` compiles all 183 level source files from the pinned
OpenGOAL checkout into a file for the SD card, `LEVELS.GKM`, one record per
source file, with the same compiler the slice comes from. With
`JAK_LEVEL_CODE` the port loads a record where the DGO names its object
(`../../source-64966/source/gk-level-code.c`).

| File | What it is |
| --- | --- |
| `goalc-level.patch` | on top of `../opengoal/armv6-goalc-target.patch`: a mode that leaves symbol offsets and static addresses to the loader, and the static pair fix of `../../checkpoints/native-static-pair-compiler` |
| `armv6_level_main.cpp` | the driver, `goalc-armv6-level`: the engine as context, then each level file as its own object |
| `level_objects.py` | the level files in DGO order |
| `test/check.sh` | boots the engine under qemu, links every level's files from `LEVELS.GKM` as a level load does, twice more over a dirtied heap, and gives birth to each actor type through the game's `birth!` |
| `pack.py` | reads the assembled objects and writes `LEVELS.GKM`; the format is in its header |

It makes the file twice: `LEVELS-WIDE.GKM` has the repair of `../wide-args`, for
builds with `JAK_WIDE_ARGS`. The file's header says which kind it is. Engine
code of one kind with level code of the other would lose a process's number or
an object's setting in half of the calls, so the port refuses it by name.

Only these scripts are in the repository. `LEVELS.GKM` is the game's code and
stays on the owner's machine and SD card, like `gkslice.s`.

Sizes (Dec 23): 4.4 MB for all 183 objects, 5.0 MB on the SD card. A level
takes 7 KB (Dark Cave) to 572 KB (Lost Precursor City) of its own level heap, in the
room its PS2 code would have had, which the port left empty.

Checked Dec 24 with `test/check.sh` and the rebuilt Build 84 engine code, once
for each kind (`WIDE=0`, `WIDE=1`): all 21 level lists link, run and link again;
482 of 482 types whole; each of the 245 actor types with an initializer of its
own is born or gets as far as asking for its art, which the disc has. A level
function that is handed a process (`handle->process-safe`) finds it with the
repair and not without. A file of the other kind is refused and nothing of it
runs. Run 7 loaded the first kind in the emulator with no failure; see
`../../checkpoints/claude-whole-game/LEVEL-CODE-RUN.md`.
