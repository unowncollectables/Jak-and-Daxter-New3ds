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
   Add `JAK_SHARED_STACKS=1` and `JAK_LANES=1` ("Since run 7" below).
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

## Since run 7: why nobody was drawn, and what run 8 must show

**Cause.** An actor with a place in a level goes on that level's draw list, not
on the common one. The PS2 game runs a level's lists while it draws the level's
ground (`(method draw bsp-header)`, called through `*background-draw-engine*`).
The port draws the ground itself and never ran that engine, so villagers,
enemies, platforms, the title's logo and the people of the opening were alive
and never asked to be drawn. `gk-level-foreground.c` runs that engine now with
the game's own code. The earlier note that the source showed no fault on the
way from an actor to the renderer was wrong. No switch: it is on with
`JAK_MERC`.

**Compiler faults.** 22 engine functions that compare four numbers at once gave
wrong answers or returned to a wrong address (`tools/opengoal/repair_lanes.py`).
Level actors use them to find ground, touch each other and stay in view. Some
were patched by hand in the owner's `gkslice.s`; how many is not known here.

**Memory.** `GK thread STACK-OOM` was one 64 KiB stack for each process out of
the app heap. `JAK_SHARED_STACKS=1` shares a few.

Before the builds, once, in the tree's folder (the owner's file is only read,
and neither may be committed; bring back the whole list it prints):

    python3 ../tools/opengoal/repair_lanes.py source/gkslice.s source/gkslice-lanes.s

A line `STACK ...` or `TEST NOT FOUND ...` names a function it could not vouch
for; go on, and report it. Voices: the run's SD folder lacked nine scene files,

    python3 tools/sd-files/str_files.py <iso_data/jak1 of the extractor> <the SD card's jak3ds folder>

copies every one that is missing.

Z1 is then W + `JAK_LEVEL_CODE=1 JAK_SHARED_STACKS=1`, Z1L is Z1 + `JAK_LANES=1`, and Z2 is Z1L +
`JAK_WIDE_ARGS=1` (PC-RUN.md, "Run 8 builds"). If Z1 crashes, build it again without `JAK_SHARED_STACKS` to say which.

| Stand | Must be seen |
| --- | --- |
| Sandover: beside the farmer, the explorer, the mayor, the sculptor, the yakows, the oracle; then talk to the mayor and the sculptor | each of them, in play and in the talk scene, with a voice |
| the Beach: beside the bird lady, the pelican, a crab, a puppy, a babak, the gulls, the cannon | each of them, moving |
| the Jungle: beside the fisherman, a hopper, a snake, the fish | each of them |
| the title, and the opening from New Game (W) | the logo; the people, the Lurkers and the boat in the opening's shots |
| Geyser Rock: crates, Orbs, Scout Flies | each once, not twice in one place |

| In the log | Must say |
| --- | --- |
| `FOREGROUND pass=... levels=... lists level0=a+b+c level1=a+b+c default=...` (every 300 passes) | `level0` or `level1` above 0 with actors near. `FOREGROUND cannot run` names a missing piece |
| `MERC` requests | above 240 for 120 frames beside any of them |
| `MERC model <name>` | one line for each of the models above, `on_screen` above 0 |
| `GK thread largest saved stack ... bytes, ... for all, live=...` | a few KB each, well under 1 MB for all |
| `GK thread STACK-OOM`, `STACKS-FULL`, `SAVE-OOM`, `RESUME-BLOCKED`, `STACK-OVERRUN` | none |
| `STRRPC ... ERROR` | only `SAISB.STR`, once in the opening: the original game asks for that file too, and no disc has it |
| the heap lines at the Beach | several MB free where run 7's Z1 had 88,648 bytes |

If `FOREGROUND` counts are above 0 and `MERC` requests stay at 240, the actors
are on the lists but hidden or out of view: bring back `SOURCE level actor
settled` for the actor stood beside (its `status`, `lod` and place). If the
counts are 0, none got on the list. If requests rise and nothing shows, the
`MERC model` line names the step that loses it.

Frame time will rise with every actor drawn; Z1's numbers beside W's say how
much.

## After run 8's crash at the first moving water

Make again, in this order: `tools/level-code/make-level-code.sh` (copy the new
`LEVELS-WIDE.GKM` to the card), then `tools/wide-args/make-slice.sh` (it should
say 231 functions, and name any it left). Build with `JAK_WIDE_ARGS=1`; then
`JAK_MIPS2C_RIPPLE=1` may stay on, and the Makefile now refuses it without. `JAK_LANES` is
not needed beside it. No level (`.bg3`) or mips2c file changes.

Open, not looked into: the Jungle snake's stretched bone and the river that
isn't drawn. Also open: `collide-mesh`'s own methods (11, 12, 14, 15) and the
three that let Jak touch a moving mesh (`collide-shape-prim-mesh` 12 to 14) are
not in the port (`GK UNSET-METHOD`, `Illegal collide-shape-prim type`); only
some objects have replacements, so Jak may fall through other moving platforms.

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

## Run 17: the Jungle's snake, moving platforms, the Jungle's river

**Make these three again first**, in this order (the first makes the WORK
folder the second needs, also where the disk clean-up took it away):
1. `tools/level-code/make-level-code.sh`: `LEVELS-WIDE.GKM` onto the card.
2. `tools/wide-args/make-slice.sh`: `gkslice-wide.s` (it should say 252 functions differ; 253 since run 18's fix for Jak on his side).
3. `tools/mips2c-gk/check.sh` with devkitARM's `ARM_CXX` and `ARM_AR`: `libmips2c_gk.a`.

No new switch, no `.bg3` change. None of this has run in the emulator or on a console.

**The snake.** Four vector functions the port's first builds had rewritten gave
other results than the game's (`tools/wide-args/game_math.py` names them): a
cross product put a number into w, normalizing scaled w, adding summed it, and
a cross product over one of its own arguments was wrong. Bones, cameras and
look-at code that build axes this way got a fourth number, which adds the
bone's place in the world to its size. `make-slice.sh` now puts the game's
results in.

- `GAMEMATH vector functions: the game's results (... ok ...)` once, before the
  first level's code. `OLD REWRITES` means a `gkslice-wide.s` from before.
- `MERC model junglesnake-lod0 ... largest axis`: near 1. Run 8 had 1203553.62.

**Moving platforms.** Six of the game's collision methods were empty slots:
standing on a moving mesh, being pushed by one, a sphere against one, and
whether there is room above Jak to stand up. An empty slot answered 0, read as
"touching", so Jak counted as riding whatever mesh was near. OpenGOAL's own
translations of them are now bound with `JAK_MIPS2C`. Behind that, the compiler
moved one number of four where the game tests the sign of another one, so
"which point of this triangle is nearest" was wrong in one case of five, and
21 engine functions with it (what Jak stands on, ledges he can grab, camera
walls, enemies' ground). Repaired in `goalc-wide-args.patch`; that is why the
level code must be made again too.

- `MIPS2C methods bound=6 of 6`. `MIPS2C (method ...) MISSING` means an old library.
- No `GK UNSET-METHOD` line while Jak stands on a platform.
- `FG mesh joint not posed yet`: a few when a level starts are right; it takes the
  place of run 14's 1,090 `Illegal collide-shape-prim type` lines. The same actor
  counting on and on is not: name it.

**The river.** The only log line of it here is run 8's, and its cause was the fault that stopped
run 8 at the first moving water: loading a see-through model lost half of its pointers,
among them the list of its matrices. Repaired on Dec 24 (in every run from 9 on);
`level_draw_test.c` now runs the river's own code: with run 8's `gkslice-wide.s` it
asks for no matrix, now for the right one. What was never looked at since is the picture.

- `MERC model water-anim-jungle-river-lod0` (or `-lod1` from afar): `bad_bones=0`, `tris` above 0, no `NOTHING DRAWN`.
  One picture of the river in the Jungle.
