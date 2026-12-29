# PC run of the whole-game branch (Natespc, Azahar only)

**Run 8: what is in it.** Run 7 (`0e4682f`) is finished. Pieces merged on `claude/jak-whole-game-renderer` since then, each on
top of the last:

| Merged in | From | What it changes | What to look for |
|---|---|---|---|
| `c402305` | levels `267e8fb` | with `JAK_BG3_BOTH`, Geyser Rock gives back its 3.4 MB of VRAM when it unloads; level changes wait for the GPU to finish | the Geyser Rock, Sandover, Beach and back check under "After run 7" below |
| `8257cde`, `ba2ef5b` | level code `5a7528c` | log lines only | in Z1: `SOURCE level actor settled` (with any `ART NOT FOUND`), `SOURCE level actor gone after 90 frames`, `MERC model ...` (with any `NOTHING DRAWN`), `MERC model ... is in no loaded level file`; see `LEVEL-CODE-RUN.md` |
| `e52379c` | levels `0ea02a5` (`59e7fe7` to `54d25f1`) | BG3 **version 10** (level files in pieces of about 512 KB, triangle strips, shared tables once), more textures to VRAM once there is room, menu text and HUD in place and kept, the sky no longer taken for an off-screen picture, letterbox to the screen's edges, `make-bg3.sh` builds with SDL set to console-only | see "Levels, opening and title in run 8" below |
| `6494c72` | levels `ef1bc51`, on top of `c2dc3a0` | the plants (texture coordinates 4096 times too large: **the level files must be made with this version of `tools/bg3`**), level water, dirt and soft ground edges drawn, texture-only (decal) colours, the sky's helpers found | see "Levels, opening and title in run 8" below |
| `f4d0069` | music and pickups `2d896fd` | `JAK_SFX` (needs `JAK_MUSIC`): the game's own sound effects and spoken hints in place of the simplified player; `JAK_WIDE_ARGS`: the engine code from `gkslice-wide.s`, in which 40 functions keep who a process belongs to (eco vents, periscopes, poles, cutscene copies, platforms, shots) and read an object's settings right. Both off | see "Sound, pickups and wide arguments in run 8" below |
| `273128c` | level code `72dd0fb` | the levels' own draw lists run (on with `JAK_MERC`): villagers, enemies, platforms, the title's logo and the opening's people can ask to be drawn; `JAK_SHARED_STACKS` (no `STACK-OOM`) and `JAK_LANES` (22 repaired engine functions), both off; a script for the scene files | "Since run 7" in `LEVEL-CODE-RUN.md` |
| `34c8cdf` | level code `8df3c87` | `make-level-code.sh` writes `LEVELS.GKM` (without the repair) and `LEVELS-WIDE.GKM` (with it); a build with `JAK_WIDE_ARGS=1` reads only `LEVELS-WIDE.GKM`, any other only `LEVELS.GKM`, and the wrong kind or run 7's older file gives `LEVELCODE REFUSED` and nothing of it runs | the same section |
| `d39e4ff` | speed `a76763c` (`203ff3b` to `87025c1`) | the crash of R and Y with `JAK_OCEAN_MIPS`; the sea texture's alpha and half pixel; `JAK_BG3_FAST` (nothing wholly outside the view sent) and `JAK_FAST_C3D` (cheaper draws), both off; cheaper mid and near ocean programs; `WORLDPERF` lines | see "Speed in run 8" below |

| `ec66968` | music and pickups `22c548f` | the option menu: the language picked there for text and cutscene voices, saves with the console's date and time, and every menu page on the bottom screen in every level (all on in every build); `JAK_PS2_MENU` (off): the menu drawn by the PS2 game's own handlers, with `Aspect ratio` and `Center screen` that work | `MENU` lines; see `PICKUPS-MUSIC-RUN.md` |

## Run 18: READY

Commit: the head of `claude/jak-whole-game-renderer` that carries this heading (all code as of `03f0fc6`, the speed
thread's last piece merged; nothing after it but these notes). If your Power Cell freeze fix is ready, put it on top
first (step 2.3) and name the merged commit in the report. One full build and the short check; no
play-through. In `E:\jak-64966-run18`:
1. Start from run 16's `tools\run.py` as in run 17: it deletes the raw pictures and the game copies after the check.
2. **Make two files again**; run 17's `LEVELS-WIDE.GKM` stays, and the card is run 17's:
   1. `gkslice-wide.s` (the fix for Jak lying on his side), as run 17's step 3.2 with the same `WORK`:
      `SLICE=<folder with gkslice.s> WORK=<work> sh tools/wide-args/make-slice.sh`. It should say `253 functions
      differ: 253 replaced, 0 patched by hand and left` and `repair_lanes: 525 rounded numbers in 254 functions kept`
      (the cloud's copy says exactly that). The Makefile stops at an older one.
   2. `libmips2c_gk.a` (the speed pieces' own code for the particles and the far sea), as run 17's step 3.3:
      `tools/mips2c-gk/check.sh` with devkitARM's `ARM_CXX` and `ARM_AR`. With run 17's library the build does not
      link (`gk_m2c_fast` missing).
   3. If the Power Cell freeze fix (a sign extension in the engine code) is ready, put it into `gkslice-wide.s` now,
      after 2.1. Nothing else is made by hand: with `JAK_SHORT_CODE` the Makefile makes `gkslice-short.s` from that
      `gkslice-wide.s` at every build (python3, under a minute). Bring back its line, `4961 functions, N left as they
      were: ...`, and the `left (...)` line under it if there is one: a function with an instruction the tool does not
      know is left as it was, which is safe (checked in the cloud with a sign extension put into three functions).
3. In `source-64966`: `sh build.sh` with FULL's switches (below), package the CIA, write its SHA-1 beside it.
   - **`JAK_BG3_TRAINING` is on for the first time.** It was in run 17's list, but the Makefile had no line for it and
     ignored it, so run 17 still drew Geyser Rock the hand-built way. The Makefile now stops at any switch it doesn't read.
   - New: `JAK_FRAME_PACE` (on) and `JAK_GPU_EARLY` (built in, off until turned on in play, below), and the speed
     thread's seven (`SPEED-RUN18.md`): `JAK_BG3_LAMPS`, `JAK_VRAM_KEEP`, `JAK_REAL_CLOCK`, `JAK_MIPS2C_FAST`,
     `JAK_C3D_AGAIN`, `JAK_BONES_KEEP`, `JAK_SHORT_CODE`.
   - **`JAK_SHORT_CODE` touches all of the game's own code** (a quarter of its instructions taken out, every function
     tested the same in software, never run in the emulator). If the short check fails anywhere (a crash, a freeze,
     Jak or a scene behaving differently from run 17), first build once more with FULL less `JAK_SHORT_CODE=1` and
     nothing else changed, and run the same check: if that one passes, it is the build for his morning, and the
     report says so.
   - **`JAK_REAL_CLOCK` changes how the game keeps time:** the game now goes on by the real time a frame took, as on
     the PS2 (up to 4 screen refreshes a frame, the game's own limit). A scripted walk goes up to four times as far in
     the same number of frames, so walks counted in frames are shortened or counted in seconds.
4. The short check as in run 17 (title, New Game to Geyser Rock, Sandover, the Beach, Jungle, no crash; a cutscene
   face, the Jungle snake and river). New:
   - **Geyser Rock drawn the game's own way:** `BG3 training` lines with no `rejected`, and one picture with the iris
     door, Orbs and a crate in view. Missing or doubled actors are a fault. If Geyser Rock fails, one more build without
     `JAK_BG3_TRAINING` says whether that switch is the cause; that build is the one for his morning then.
   - **Jak on his side:** `GAMEMATH ... two turns ok`; from the save after the first Power Cell, hold L1 on a slope, let
     go and walk: he stands within a second.
   - **`JAK_FRAME_PACE`:** nothing tears or jumps in pictures of moving scenes.
   - **`JAK_GPU_EARLY`:** once at Sandover, hold a finger (the mouse) on the bottom screen's top-left corner for about a
     second: the log says `GPUOPT early start ON`. Walk 30 seconds, take a picture, then the same again to turn it off.
     With it on, nothing may flicker, tear or come out wrong; a fault means it stays off. The emulator can't show
     cache faults, so only the console can clear it.
   - **`JAK_REAL_CLOCK`:** `GAMECLOCK <place> frames= real_ms= game_ms=`: the two times close wherever it runs at 15 fps
     or more. If Jak falls through something, misses a jump he made before or a scene comes apart, one more build
     without this one switch says whether it is the cause; the other switches stay.
   - `FRAMESPLIT <level>` lines: bring back the last two of each place, with `early=on` and `early=off` at Sandover;
     and the `WORLDPERF`, `GAMECLOCK`, `MIPS2CPERF` and `MIPS2C ready ... fast=1` lines that `SPEED-RUN18.md` lists.
5. If it passes, put the CIA and `TEST-CARD-64966.md` in `E:\jak-64966-run18\for-3ds\` (the card is run 17's, so no new
   `LEVELS-WIDE.GKM`).

**Run 17: FULL with everything finished since run 16** (one build and the short check; no play-through). In
`E:\jak-64966-run17`. New in it: Geyser Rock drawn the game's own way (`JAK_BG3_TRAINING`), the rounding repair (the
cutscene faces, hair, beards and stretched jumps), and the level code's Jungle work (the snake, moving platforms, the
river). Steps and log lines for the Jungle work: `LEVEL-CODE-RUN.md`, "Run 17".
1. Start from run 16's `tools\run.py`, which deletes the raw pictures and the game copies after each check. Keep only
   the CIA, its SHA-1, the report, the logs and the pictures named below.
2. Build from `main`: `git fetch origin && git checkout main && git pull --ff-only`. Since Dec 28 `main` holds everything
   in the full build (the whole-game branch, every helper branch, PR 15's 64965 and the New Game fix), merged at `9a019d7`;
   use main's head named in the message that sends this.
3. **Make these three again, once, from that head and in this order** (in WSL as in run 9, with its `WORK` folder if it
   is still there; both branches changed the compiler side, so files made from either branch alone are wrong):
   1. `WIDE_ARGS=1 OUT=<card>/jak3ds WORK=<work> sh tools/level-code/make-level-code.sh`: `LEVELS-WIDE.GKM` (version 3).
   2. `SLICE=<folder with gkslice.s> WORK=<work> sh tools/wide-args/make-slice.sh`: `gkslice-wide.s`. It should say
      `253 functions differ: 253 replaced, 0 patched by hand and left` and `repair_lanes: 525 rounded numbers in 254
      functions kept` (the cloud copy of the Build 84 code says exactly that). Bring back those lines, the
      `display_frame_start`, `build_requests_bang` and `pc_merc_blend_shape` lines, and any `ROUNDING NOT KNOWN`: only
      his `gkslice.s` can say that his copy has the same fault.
   3. `tools/mips2c-gk/check.sh` with devkitARM's `ARM_CXX` and `ARM_AR`: `libmips2c_gk.a` (six collision methods new).
   The Makefile stops at an old `gkslice-wide.s`; an old `LEVELS-WIDE.GKM` gives `LEVELCODE REFUSED`.
   Also run `python3 tools/opengoal/repair_lanes.py --check` on `goalc_training_iris_appendix.s` and
   `goalc_training_pond_appendix.s` and bring back what it says (it changes nothing).
4. **Card:** run 9's card folder (`E:\jak-64966-run9\card\jak3ds`) with one file replaced: `LEVELS-WIDE.GKM` from step
   3.1. No `.bg3`, scene or sound file changes. `LEVELS.GKM` is not read by FULL and stays as it is.
5. In `source-64966`: `sh build.sh` with FULL's switches (below; new since run 16: `JAK_BG3_TRAINING`), package the
   CIA, and write its SHA-1 beside it.
6. The short check: the title, New Game to Geyser Rock, Sandover, the Beach and Jungle from the saves, no crash. Pictures:
   - **Cutscene faces:** four of the opening's scenes (Samos, Keira, Daxter): no stretched face, ear, hair or beard.
   - **Geyser Rock:** one with the iris door, Orbs and a crate in view. Missing or doubled actors there are a fault.
   - **Jungle:** one of the snake and one of the river.
   In every log:
   - `JOINTS calls=`: the last says `wrong=0` after `part of a picture`. `MERC faces so far`: the last says
     `STRETCHED=0`. No `JOINTS WRONG` or `MERC face STRETCHED` line (if there is one, copy the first eight).
     `MERC Jak stretched` lines: copy them with `animation joint ... scale`.
   - `GAMEMATH vector functions: the game's results (... ok ...)` once; `OLD REWRITES` means a stale `gkslice-wide.s`.
   - `MIPS2C methods bound=6 of 6`; no `MIPS2C (method ...) MISSING`; no `GK UNSET-METHOD` while Jak stands on a platform.
   - `BG3 training` lines with no `rejected`.
   - Jungle: `MERC model junglesnake-lod0 ... largest axis` near 1 (run 8: 1203553.62); `MERC model
     water-anim-jungle-river-lod0` (or `-lod1`) with `bad_bones=0`, `tris` above 0 and no `NOTHING DRAWN`.
   - `MERC no Jak`, `MERC frames without Jak so far` and `MERC Jak tilted` lines of the Beach and Jungle logs.
   - The last two `WORLDPERF` lines of each place.
   What to look at that may now move: the repair starts two of the game's frame counters that stood still, so the sea's
   waves at Sandover and the Beach, the pond ripples at Geyser Rock, moving textures (waterfalls, the Jungle river),
   blinking HUD parts (the Orb and Power Cell counters) and flickering lights may move where they did not. Say if one
   looks wrong in a picture.
7. If it passes, put the CIA, `LEVELS-WIDE.GKM` and `TEST-CARD-64966.md` in `E:\jak-64966-run17\for-3ds\`. If Geyser
   Rock fails, one more build without `JAK_BG3_TRAINING` says whether that switch is the cause.

**The rounding repair (in run 17).** The port's compiler ruined a number whenever the game rounded it down and went on using
it (`vcvt.s32.f32` in place, `IR_FloatToInt` in `armv6-goalc-target.patch`). The part of a picture an animation has gone
past became minus the picture's number, so each joint and face shape ran on along a straight line: hardly seen on slow
turns, wild on ears, lips, hair and beards. `tools/opengoal/repair_lanes.py` now keeps the number, in 254 engine functions of
the rebuilt Build 84 code and in the level code; `tools/opengoal/animation_test.sh` shows the fault and the repair with the
game's own animation code. Only his `gkslice.s` can say that his copy has the same fault: `make-slice.sh` prints it.

**Run 15: FULL with the levels' code back in their heaps** (one build and the short check; no play-through). In
`E:\jak-64966-run15`:
1. Check out the head named in the message that sent this. Only C files changed since run 14 (`d7def0c`): keep run 9's
   mips2c library, `LEVELS-WIDE.GKM`, `gkslice-wide.s` and card files as they are (`E:\jak-64966-run9\card\jak3ds`).
2. In `source-64966`: `sh build.sh` with FULL's switches (below; `JAK_QA_PICKUPS` is not among them), package the CIA,
   and write its SHA-1 beside it.
3. The same short check. New Game should now play Misty Island's scene past 50 s and reach Geyser Rock. In each log:
   - `LEVELCODE loaded code runs`: copy the line.
   - `LEVELCODE <name> place=` addresses lie inside the level heaps again (as in run 13), not from 0x3ca0000.
   - Every `DGOHEAP` line (new: a texture page or other loaded file that moved its level heap's end). Misty needs one that
     moves `mis.DGO`'s end back by more than 67,872 bytes, or its last object won't fit.
   - No `DOES NOT FIT` line and no `left the heap's end outside the heap` line.
   - Count `NOTICE: rogue` lines (the game's own unload finding a level's process still alive: expected, harmless).
4. If it passes, put the CIA and `TEST-CARD-64966.md` (this folder) in `E:\jak-64966-run15\for-3ds\` for the owner.
   If not, bring back the `DGOHEAP`, `DGORPC begin` and `DOES NOT FIT` lines, and for a crash the 40 log lines before it.

**Run 14: FULL with the New Game fix, a build for the New 3DS** (one build and the short check; no play-through). In
`E:\jak-64966-run14`:
1. Check out the head named in the message that sent this. Only C files changed since run 13 (`4c87fad`): keep run 9's
   mips2c library, `LEVELS-WIDE.GKM`, `gkslice-wide.s` and card files as they are (`E:\jak-64966-run9\card\jak3ds`).
2. In `source-64966`: `sh build.sh` with FULL's switches (below; `JAK_QA_PICKUPS` is not among them), package the CIA,
   and write its SHA-1 beside it.
3. The same short check. New Game should now reach Geyser Rock. In each log:
   - `LEVELCODE loaded code runs`: copy the line (the emulator may say `executable=emulator`; on the console it must say `yes`).
   - No `DOES NOT FIT` line (the new stop when a DGO object would pass its level heap) and no `does not fit its level's code room`.
   - `LEVELCODE <name> place=` addresses now lie from 0x3ca0000 to 0x3de0000, not in the level heaps.
4. If all five pass, put the CIA and `TEST-CARD-64966.md` (this folder) in `E:\jak-64966-run14\for-3ds\` for the owner.
   If New Game still crashes, set `JAK_LEVEL_CODE_WATCH=1` beside FULL's switches for one more build and bring back its
   `ENGINE SYMBOL` and `LEVELCODE` lines.

**Run 13: FULL again, to settle the New Game crash** (one build and the short check; no play-through). In `E:\jak-64966-run13`:
1. Check out the head named in the message that sent this. Only C files changed since run 12 (`edeff17`): keep run 9's
   mips2c library, `LEVELS-WIDE.GKM`, `gkslice-wide.s` and card files as they are.
2. In `source-64966`: `sh build.sh` with FULL's switches (below), and package the CIA as before, with its SHA-1.
3. The same short check. Bring back every line with `ENGINE SYMBOL`, every `LEVELCODE` line that has `code changed`,
   `lies under` or `village-obs words`, and for the crash the 40 log lines before it and the registers. Together they say which
   it is: the evil plant's two words linked wrong (`village-obs words`), changed later and by what (`code changed`, `lies under`),
   or the two symbols emptied while some process ran (`while process ... ran`).

**Run 12: FULL again, with the engine symbol watch repaired** (one build and the short check; no play-through). In `E:\jak-64966-run12`:
1. Check out the head named in the message that sent this. Only C files changed since run 11 (`6f40674`): keep run 9's
   mips2c library, `LEVELS-WIDE.GKM`, `gkslice-wide.s` and card files as they are.
2. In `source-64966`: `sh build.sh` with FULL's switches (below), and package the CIA as before, with its SHA-1.
3. The same short check as run 11. Run 11's watch spent its 12 lines on `*draw-hook*`, which changes every frame; it now logs
   only an engine function symbol that stops holding a function.
   - Bring back every `ENGINE SYMBOL` and `ENGINE SYMBOLS` line (one `ENGINE SYMBOLS after <name>.DGO` line per DGO).
   - For a crash: the 40 log lines before it and the registers.

**Run 11: FULL again, after run 10's two crashes** (one build and the short check; no play-through). In `E:\jak-64966-run11`:
1. Check out the head named in the message that sent this. Only C files changed since run 10 (`2ff377a`): keep run 9's
   mips2c library, `LEVELS-WIDE.GKM`, `gkslice-wide.s` and card files as they are.
2. In `source-64966`: `sh build.sh` with FULL's switches (below), and package the CIA as before, with its SHA-1.
3. The same short check: the title, New Game to Geyser Rock, Sandover, the Beach and Jungle from run 7's saves, no crash.
   - The `HEAPSPANS` line's second span should now start just above `0xc008000`, not at `0xc000000`: that is the main
     thread's stack left out (the Beach and Jungle crash).
   - Bring back every `ENGINE SYMBOL` line (the first is `ENGINE SYMBOLS watched from ...`), whether or not New Game crashes.
Bring back, for any crash: the 40 log lines before it, the registers, and the `LEVELCODE <name> place=` lines.

**Run 10: FULL again, after run 9's stack fault** (one build and the short check; no play-through). In `E:\jak-64966-run10`:
1. Check out the head named in the message that sent this. Only C files changed since run 9 (`7f04bb5`): keep run 9's
   mips2c library, `LEVELS-WIDE.GKM`, `gkslice-wide.s` and card files (`E:\jak-64966-run9\card\jak3ds`) as they are.
2. In `source-64966`: `sh build.sh` with FULL's switches (below), and package the CIA as in run 9, with its SHA-1.
3. The same short check as run 9: the title, New Game to Geyser Rock, Sandover, the Beach and Jungle from run 7's saves, no crash.
   `suspend called without enough stack` should no longer appear: count it.
4. Only if New Game, the Beach or Jungle still crash: one more build, FULL without `JAK_ARENA_HEAP` (with run 8's level files, made
   with `FREE_MB` unset), and the same check, to say whether that switch is behind the crashes.
Bring back, for each crash: the 40 log lines before it, the crash's registers, the `HEAPSPANS` line, every `LEVELCODE <name> place=`
line (run 9's New Game crash returned to code at 0x1F7398C in the game's block, which these lines can name), and what the build's
`.map` file has at the crash's PC and LR (run 9's Beach and Jungle: LR 0x005AF5C8, R3 0x0026338D).

**Run 9: the one full build, and a short check only** (Nathan, Dec 24: one build, and no play-through). In
`E:\jak-64966-run9`, reusing run 8's tools, harness and level files from `E:\jak-64966-run8`:
1. Check out the head of `claude/jak-whole-game-renderer` named in the message that sent this.
2. `tools/mips2c-gk/check.sh`: the mips2c library again (the sky changed it).
3. `tools/level-code/make-level-code.sh`, then copy `LEVELS-WIDE.GKM` (and `LEVELS.GKM`) to the card's `jak3ds` folder.
4. `SLICE=<source-64966/source> WORK=<the same WORK> sh tools/wide-args/make-slice.sh`: `gkslice-wide.s` again (after step 3,
   from the same WORK).
5. In `source-64966`: `sh build.sh` with FULL's switches (the list below). One build only.
6. Package it as a CIA the same way as the 64965 CIA (`E:\jak-64965-pr15-8edc88b-package`: same makerom step, rsf and title
   ID), and write the CIA's SHA-1 beside it.
7. Card files: run 8's `.bg3` set (made with `FREE_MB` unset; it loads with `JAK_ARENA_HEAP`, a few more textures compressed
   than need be), `LEVELS-WIDE.GKM`, and the scene files `str_files.py` copied, on top of the run 7 SD set.
8. One short Azahar check: it starts to the title; New Game reaches Geyser Rock; Sandover, the Beach and Jungle load (from run 7's
   saves for those places, not by playing there); nothing crashes. Bring back only: whether each of those happened, any crash with
   the last log lines before it, and every line with `REFUSED`, `rejected`, `STACK-OOM`, `FAILED` or `cannot run`. Nothing else is
   tested or measured.

**From run 8 on: one full build per run** (Nathan, Dec 24: "Yes, one full build"). Each run builds FULL first, with every
switch that a separate build below tests, and tests it everywhere the table's rows say. A separate build is made only when FULL
shows a fault, to find which switch causes it: FULL without that switch, then the row's own build.

FULL is `build.sh` (which already sets the ground, time of day and the 64965 switches) with these:

    JAK_MERC=1 JAK_LEVEL_ACTORS=1 JAK_TEX_UPLOAD=1 JAK_MIPS2C=1 JAK_MIPS2C_JOINT=1 JAK_MIPS2C_TEXTURE=1 JAK_SPRITE=1
    JAK_MIPS2C_SKY=1 JAK_SKY=1 JAK_MIPS2C_SHADOW=1 JAK_SHADOW=1 JAK_MIPS2C_OCEAN=1 JAK_OCEAN=1 JAK_MIPS2C_RIPPLE=1 JAK_FOG=1
    JAK_MIPS2C_GENERIC=1 JAK_GENERIC=1 JAK_SPRITE_MIPS=1 JAK_SPRITE_DISTORT=1 JAK_OCEAN_MIPS=1 JAK_BG3_LOWRES=1 JAK_BG3_ENVMAP=1
    JAK_MUSIC=1 JAK_NO_LOADING_BAR=1 JAK_BG3_HUB=1 JAK_ONE_SYMBOL=1 JAK_JOINT_MATH=1 JAK_BG3_BOTH=1 JAK_BG3_PREFETCH=1
    JAK_BG3_VIS=1 JAK_LINEAR_EXTRA_MB=10 JAK_GAME_CAMERA=1 JAK_OPENING_GAME=1 JAK_DIRECT=1 JAK_TITLE_GAME=1 JAK_LEVEL_CODE=1
    JAK_SHARED_STACKS=1 JAK_WIDE_ARGS=1 JAK_OCEAN_TEX_GPU=1 JAK_FAST_CHAIN=1 JAK_LAZY_UPLOAD=1 JAK_BG3_FAST=1 JAK_FAST_C3D=1
    JAK_SFX=1 JAK_PS2_MENU=1 JAK_ARENA_HEAP=1 JAK_BG3_TRAINING=1 JAK_FRAME_PACE=1 JAK_GPU_EARLY=1 JAK_BG3_LAMPS=1
    JAK_VRAM_KEEP=1 JAK_REAL_CLOCK=1 JAK_MIPS2C_FAST=1 JAK_C3D_AGAIN=1 JAK_BONES_KEEP=1 JAK_SHORT_CODE=1

- Not in FULL: `JAK_QA_PICKUPS` (a test switch; X's eco check needs it, so that one row stays a separate build), and
  `JAK_LANES` (`gkslice-wide.s` already has its repair, and with `JAK_WIDE_ARGS` the build ignores it).
- Files that must match FULL: `gkslice-wide.s` (from `make-slice.sh`), `LEVELS-WIDE.GKM` on the card (a build with
  `JAK_WIDE_ARGS` reads only that one), and the level files made with `FREE_MB=71` (`JAK_ARENA_HEAP` gives 13.4 MiB more to them;
  the `FREE_MB` unset set also loads, with more textures compressed than need be). Put that set in its own folder for the card.
- Memory with everything on: the two heap moves add up (10 MiB for `JAK_LINEAR_EXTRA_MB`, 13.4 MiB for `JAK_ARENA_HEAP`, which
  gives the C heap the same 13.4 MiB back inside the game's block). Run 7's Z1 had about 3.4 MB of the app heap to spare at the
  Beach; `JAK_SHARED_STACKS` frees most of the 64 KiB a process took there, and `JAK_SFX` adds its banks and a sound ring. Bring
  back `HEAPSPANS`, every `BG3 memory` line, and any line about memory refused. If FULL runs out, the first separate build is
  FULL without `JAK_ARENA_HEAP`.
- All eleven rows' switch sets and FULL compile in the cloud, and each one's objects leave no symbol of the port undefined;
  linking itself needs the owner's files.

**Run 8 builds** (the steps; and, for FULL's faults, the separate builds). Build the commit named in the message that sent this run (the head of `claude/jak-whole-game-renderer`),
tree `source-64966`, into `E:\jak-64966-run8`, with the same emulator and harness as run 7. One variable per build, against the
build named in its row. Run the builds in the order of the table, and write `REPORT.md` as each one ends: a usage limit can stop
the run partway, and the first builds hold what matters most. If time runs short, stop after any build with its report written.

First, once, in this order (bring back what each prints):
1. `tools/mips2c-gk/check.sh`: the mips2c library again (the speed pieces changed the ocean programs).
2. `tools/bg3/make-bg3.sh` with `FREE_MB` unset: every level file again. The loader refuses run 7's version 9 files (`BG3 <level>
   rejected: unsupported version`), and the plants need this converter. Keep the whole output and its last lines, one for each
   pair of levels.
3. `tools/level-code/make-level-code.sh`: copy both `LEVELS.GKM` and `LEVELS-WIDE.GKM` to the SD folder's `jak3ds` (run 7's
   `LEVELS.GKM` is refused).
4. `SLICE=<source-64966/source> WORK=<the same WORK> sh tools/wide-args/make-slice.sh`: writes `gkslice-wide.s` (with the lane
   repair below in it too).
5. In `source-64966`: `python3 ../tools/opengoal/repair_lanes.py source/gkslice.s source/gkslice-lanes.s`. A `STACK ...` or
   `TEST NOT FOUND ...` line names a function it could not vouch for: go on and report it. `gkslice.s` is only read; never commit
   `gkslice-wide.s`, `gkslice-lanes.s`, the level files or the level code files.
6. `python3 tools/sd-files/str_files.py <the extractor's iso_data/jak1> <the SD folder's jak3ds>`: copies every scene file the
   folder lacks (run 7 missed nine; `SAISB.STR` is on no disc, and the game asks for it once in the opening).
7. `tools/music/compare.sh` again: Lava Tube is now compared in the part that has its notes.

| # | Build | Switches | Places, in this order | What it must show |
|---|---|---|---|---|
| 1 | Z1 | W + `JAK_LEVEL_CODE=1 JAK_SHARED_STACKS=1`, with `LEVELS.GKM` | Geyser Rock (the low plants and the sky, close); Sandover (beside the farmer, explorer, mayor, sculptor, yakows, oracle; talk to the mayor and the sculptor); the Beach (bird lady, pelican, a crab, a puppy, a babak, gulls, the cannon); Jungle (the fisherman, a hopper, a snake, the fish) | villagers and enemies drawn, in play and in the talk scenes; the plants whole and green; the tables under "Since run 7" in `LEVEL-CODE-RUN.md` (`FOREGROUND` lists above 0, `MERC` requests above 240 per 120 frames, one `MERC model` line for each, no `STACK-OOM` or other `GK thread` fault, several MB of heap free at the Beach) |
| 2 | V | as in run 7 (`JAK_LINEAR_EXTRA_MB=10`) | a true New Game: Geyser Rock's four tasks (swim in its pond; after each Power Cell press OK on the save notice and wait 5 s), the warp to Sandover, the Beach, back to Sandover; save at Sandover; quit, load that save; Jungle (swim in its water) | the plants as in Z1; the sky with no `cannot run`; Jungle's ground drawn; the Beach's ground beside Sandover after Geyser Rock (`more textures to VRAM`, `ASTRAEXP ... given back`); Jak upright 5 s after each cell and swimming out of both waters (`MERC Jak tilted` / `upright again`); the warp (`PICKUPS-MUSIC-RUN.md` step 7); Sandover's music after the load (`MUSIC village1 started`, step M3); the pause menu's percentage, Yes/No and Orb pages (step P2b) |
| 3 | W | as in run 7 | the title (a minute or more), New Game (the whole opening) | the letterbox at the edges, menu text that stays, the sky; the title's logo, Jak and Daxter and the opening's people, now that the levels' draw lists run; Misty in the opening, or the `BG3` line that refused it |
| 4 | Z1L | Z1 + `JAK_LANES=1`, with `gkslice-lanes.s` | as Z1 | the same as Z1 or better: actors that find the ground, touch, stay in view; anything that differs from Z1, with pictures |
| 5 | Z2 | Z1L + `JAK_WIDE_ARGS=1`, with `LEVELS-WIDE.GKM` and `gkslice-wide.s` (which has the lane repair, so `JAK_LANES` adds nothing here) | as Z1, the eco vents (Geyser Rock's 17716, the Beach's five), then the title and the opening | `LEVELCODE LEVELS-WIDE.GKM objects=... wide=1`; sparks and eco from the vents; the title's logo, Jak and Daxter and the opening's copied movements, beside W's |
| 6 | Y | V + `JAK_OCEAN_TEX_GPU=1 JAK_FAST_CHAIN=1 JAK_LAZY_UPLOAD=1`, and `JAK_OCEAN_MIPS=1` if V lacks it | New Game to Geyser Rock, Sandover, the Beach, at V's spots | no crash at Geyser Rock or Sandover; Jak free at the Beach (no `TARGET in target-continue`); `OCEANGPU check` about 1 everywhere (each line whole); V's picture; frame time beside V's |
| 7 | Y2 | Y + `JAK_BG3_FAST=1 JAK_FAST_C3D=1` | the same spots as Y | the same picture as Y, with a lower frame time. Anything missing at the edge of the picture in Y2 and not in Y is a fault: bring both pictures |
| 8 | X | T + `JAK_DIRECT=1 JAK_QA_PICKUPS=1` (test switch, never in the final build) | as `PICKUPS-MUSIC-RUN.md` step 5b | yellow and red eco (`QASEEK yellow-eco`, `QASEEK red-eco`, `PICKUP eco now yellow` / `red`), or which levels have none |
| 9 | S | W + `JAK_SFX=1` | Geyser Rock, Sandover, the opening | the game's own sound effects (`SFX`) and spoken hints (`VOICE`); the music silent in the opening, as the game has it |
| 10 | M | W + `JAK_PS2_MENU=1` | the title's and the pause menu's pages | `MENU drawn by the PS2 game's own handlers`; `Aspect ratio` changes the picture, `Center screen` moves it, the language changes the text and the cutscene voices |
| 11 | A9 | W + `JAK_ARENA_HEAP=1`, with its own level files (`FREE_MB=71 OUT=<another folder> sh tools/bg3/make-bg3.sh`) | as W, and Jungle beside Sandover | only if time is left: see "Room for two large neighbouring levels" below |

Why Z1 has two switches: run 7's Z1 was 88,648 bytes from running out of the processes' stacks, so without `JAK_SHARED_STACKS` the
villagers' check could stop on `GK thread STACK-OOM`. The log keeps the two apart: the `GK thread` lines are the stacks', the
`LEVELCODE`, `FOREGROUND` and `MERC` lines the level code's. If Z1 crashes, build it again without `JAK_SHARED_STACKS` to say which.

Every build: no `BG3 ... rejected`; no `LEVELCODE REFUSED` where level code is on; close pictures of Jak's and Daxter's faces and
of Jak in a jump at Sandover and the Beach; the last two `WORLDPERF` lines of each place from Z1, V, W, Y and Y2 (with
`WORLDPERF <level> processes`); the `MERC no Jak` lines with their reasons and `MERC Jak stretched` beside the animation's own
scale; `SHADOW` lines. Bring back as well the lines that the sections below name.

**Sound, pickups and wide arguments in run 8.** None of this has run in the emulator yet.
- On the PC, before the builds, in this order: `tools/level-code/make-level-code.sh` again (it writes both `LEVELS.GKM` and
  `LEVELS-WIDE.GKM`; copy both to the card's `jak3ds` folder; run 7's `LEVELS.GKM` is refused), then
  `SLICE=<source-64966/source> WORK=<the same WORK> sh tools/wide-args/make-slice.sh`, which writes `gkslice-wide.s` beside the
  owner's `gkslice.s` (the game's code: never committed). A build with `JAK_WIDE_ARGS=1` stops without that file.
- `JAK_WIDE_ARGS` works with `JAK_LEVEL_CODE`: each build takes only the level code file of its own kind. Never copy one kind under
  the other's name. A build's log says which it took: `LEVELCODE LEVELS-WIDE.GKM objects=... wide=1` or `LEVELCODE LEVELS.GKM ... wide=0`.
- Lines to bring back: `SFX`, `VOICE`, `LEVELCODE` (any `REFUSED`), and those `PICKUPS-MUSIC-RUN.md` names.
- How to test the pickups (run 7's misses came from the test, not the game): the Scout Fly crate at Geyser Rock is iron and opens
  only to a dive, a jump and then punch from about 3 m beside it; the warp gate's button is refused until Geyser Rock's four
  tasks are done; the eco vent is named `eco` and `ecovent` in the level files (Geyser Rock's is 17716), and with `JAK_WIDE_ARGS`
  touching it should give sparks and eco; the game mutes its own music in the opening, so silence there is right.

**Room for two large neighbouring levels: `JAK_ARENA_HEAP=1` (off; build 11 of run 8, only if there is time).**
At start-up the port loaded and linked TITLE.DGO, VI1.DGO and INT.DGO as tests of its own and never used them again: 14.2 MB of the
game's 64 MiB block. The game loads those files itself, into its own level heaps. With the switch the tests are left out, the
port's `malloc` uses that memory first, and the linear heap, where the level files go, gets 14,024,704 bytes (13.4 MiB) more. No
address the game uses moves, so `gkslice.s`, `gkslice-wide.s` and the level code files stay as they are.
- Build A9: W + `JAK_ARENA_HEAP=1` (it needs nothing else). Level files for it: `FREE_MB=71 OUT=<another folder> sh tools/bg3/make-bg3.sh`
  with the same `WORK`; bring back the last lines, one for each pair of levels.
- First lines to look for: `HEAPSPANS game block=... malloc has ... asked N times` (N above 0; at 0 this toolchain's `malloc` does not
  go through `_sbrk_r` and the build is no use), `HEAPGRANT ... linear=` 14,024,704 above W's, `BOOT dgo link tests left out`,
  `DGO verdict ART.CGO` and `COMMON.CGO` with `miss=0` and their `heap_cur=` (must stay below 0x3080000).
- Then New Game (the opening with Misty and Sandover), Sandover and Jungle: no `is NOT drawn beside`; every `BG3 memory` line, whose
  `never_used` and `free_in_arena` say how much `malloc` has left (`span=1` once it is past the first piece).
- What fits by run 7's file sizes (version 9; version 10 is smaller by an amount only the PC's files show), in MiB:

| Pair | Too much before | With the switch, the game's own textures | With the smallest textures the converter allows |
|---|---|---|---|
| Sandover + Misty (opening) | 13.0 | fits, 0.3 to spare | fits |
| Jungle + Sandover | 10.3 | fits, 3.1 to spare | fits |
| Lava Tube + Volcanic Crater | 7.5 | fits, 5.9 to spare | fits |
| Boggy Swamp + Rock Village | 8.5 | fits, 4.9 to spare | fits |
| Lost Precursor City + Rock Village | 11.9 | fits, 1.5 to spare | fits |
| Mountain Pass + Volcanic Crater | 14.8 | 1.4 too much | fits |
| Precursor Basin + Rock Village | 16.6 | 3.2 too much | fits, 0.2 to spare |
| Mountain Pass + Rock Village | 21.8 | 8.4 too much | fits, 2.3 to spare |
| Citadel + final boss | 17.4 | 4.0 too much | 2.0 too much |
| Citadel + Lava Tube | 34.7 | 21.3 too much | 17.3 too much |

  The two Citadel pairs are drawn together in the game: at the Citadel's entrance (`citadel-entrance`, `lavatube-end`) and on the lift
  to the final boss. Whether version 10 closes the last 2.0 for the first of them is in the script's last lines.
- `tools/heap-spans/check.sh` runs newlib's own `malloc` over the two pieces under `qemu-arm`.

**Sky after run 8's first builds** (`drawn=0 bad_vertex=80 behind=324`): make the mips2c library again (`tools/mips2c-gk/check.sh`; it
changed), then build. Right is `SKY ... tris=` about 30 or more a dome frame, `drawn` equal to `tris`, `bad_vertex=0 behind=0`: a dome
with colour changes, two moving cloud layers, and dark blue below the horizon. Still about 5 tris a frame means the old library.

**Levels, opening and title in run 8.** None of this has run in the emulator yet.
- Remake every level file first (`tools/bg3/make-bg3.sh`, no change to the script by hand any more): the loader refuses version 9 files, with `BG3 <level> rejected: unsupported version`; that line means a level file was not remade.
  Bring back its whole output: file sizes beside run 7's, and the last lines, whether each pair of levels fits. The picture is meant
  to be the same as version 9's: the converter's own test compares every triangle.
- Plants (all builds, all levels): whole green plants and flowers in place of pale speckles. In the script's report
  every `kind=shrub` line has `st_shift` above 0 (run 7's Sandover had 0, the fault itself).
- New in the picture, and right: see-through water, dirt and soft edges on the ground (`kind=trans`, `dirt`, `water`), which were
  left out or cut hard before. Say if any of it looks wrong.
- Sky: `MIPS2C bound=` names helpers beside the symbol table, then `SKY render-sky-tng bytes=` and no `cannot run`. The sky dome and
  clouds have never been drawn before in any build, so bring close pictures at Geyser Rock, Sandover and the Beach.
- Jungle (V, W, Z0, Z1): its ground is drawn; no `BG3 jungle` line says it found no block of memory.
- New Game, Geyser Rock, Sandover, Beach (V and W): the Beach's ground shows, and `BG3 both` has no `is NOT drawn beside` for
  Beach and Sandover. Count of textures in VRAM at Sandover: 40 of 667 in run 7 after Geyser Rock, 413 before it; look for the
  line `more textures to VRAM`.
- Opening (W): the credits and coloured puffs over black at the start, the letterbox at the top and bottom edges and across the
  whole width, Sandover's sky, and Misty's shots. Sandover and Misty still don't fit together, so a wait remains at that cut;
  `were read ahead, the rest now` says how much of Misty was ready.
- Title (W, then Z2): menu text that stays for a minute or more, and the logo, Jak and Daxter. In run 7 they were missing because the
  game hides them: each copies its movement from the main logo through `clone-anim-once`, which takes a handle, and without
  `JAK_WIDE_ARGS` the handle loses its process and the copy is hidden. The title's camera and the opening's actors that copy
  a movement go the same way, so the title is checked in Z2, which has `JAK_WIDE_ARGS=1`, beside W and Z1, which don't. If the logo is still missing in Z2, bring back every `MERC request frame=` and `JOINTS movie` line from the title: they name each model asked for,
  the file that has it, and whether each was posed and drawn.
- `DIRECT` lines: `window=512x224` and `no_tex=0`.

**Speed in run 8.** None of this has run in the emulator yet. The mips2c library has to be made again (`tools/mips2c-gk/check.sh`).
- **Y is built on V now, not on L.** Run 7's R and Y were built on L, which has no `JAK_ONE_SYMBOL`: without it the Beach's level names
  don't match, its visibility strings are never read and the game holds Jak in `target-continue` with no sea (runs 3 and 4 found the same
  at the Beach, and `1514a40` fixed it). It has nothing to do with the sea's drawing. In Y: no `TARGET in target-continue` after the Beach
  has loaded, and `OCEANGPU batches` with `gpu` above 0 there.
- Y with `JAK_OCEAN_MIPS=1`: Geyser Rock and Sandover without the crash in `rasterizer_cache.h`.
- `OCEANGPU check` about 1, never above 2, at every place, New Game and saves. Run 7's 2.0 (New Game, dark) and 10 to 11.5 (in full light)
  were one fault: the port's picture was half a pixel off and its alpha half of what it should be, and the brighter the light the more
  it shows. The line now ends with each colour and the worst texel: bring back every one.
- Y2: Y + `JAK_BG3_FAST=1 JAK_FAST_C3D=1`, same places and the same spots as Y: the same picture. If something at the edge of the picture
  is missing in Y2 and not in Y, that is a fault: bring both pictures.
- `BG3 <level> frames=120 tris_per_frame=` in Y and Y2, and Y2's `outside the view: tris_per_frame=` and `cut into pieces=`.
- `WORLDPERF <level>` (three lines, every 120 frames, in every level, so also at Sandover and the Beach): the last few of each place,
  with `TAILPERF`. They cut the frame into its parts; `gpu_us` is the GPU's own time, which counts most on a console.
- New last `WORLDPERF <level> processes` line, in every build: the game's own time by the type of the process that ran, as
  `type=us a frame/runs a frame`, the most costly first (`process(display)` holds the reading of the draw lists). Run 7's Z1 took about
  100 ms a frame more than W at Sandover and the Beach with some 30 more actors; this says which of them. Bring back the last two of
  each place from **Z1 and W**, and from Y.
- If the emulator has an option that imitates the console's GPU speed, say whether it was on.

**Run 7: build the branch head (the merge of the levels, pickups and music, and speed branches, after run 6) on
`claude/jak-whole-game-renderer`, tree `source-64966`.** First remake every level file with the new converter
(`tools/bg3/make-bg3.sh`, which passes `--report`): BG3 version 9 keeps the game's own texels unless two
levels would not fit in memory together, and the loader refuses older `.bg3` files. Leave `FREE_MB`
unset: its default, 58, is in MiB and already comes from run 6's log (60,507,776 bytes free after GAME.bg3 is 57.7 MiB, plus the
2 MiB more that V and W move to linear memory, less what else loads). Keep the script's whole output in `logs/`: each changed texture with its format, size and
difference, and whether each pair of levels fits.

| Build | Switches | Places | What it should show |
|---|---|---|---|
| V | T + `JAK_BG3_BOTH=1 JAK_BG3_PREFETCH=1 JAK_BG3_VIS=1 JAK_LINEAR_EXTRA_MB=10` | Beach, Sandover, Jungle, New Game to Geyser Rock | both levels the game holds loaded and drawn (`BG3 both`), the Beach's ground under its sea (`BG3 ground under`), Jak free to move |
| W | V + `JAK_GAME_CAMERA=1 JAK_OPENING_GAME=1 JAK_DIRECT=1 JAK_TITLE_GAME=1` | the title (idle), New Game (the whole opening) | the title from the game's own levels, camera, actors and menu (`TITLE`); the opening with its actors, light and sea (`LEVELS`, no `SOURCE opening camera empty`) |
| X | T + `JAK_DIRECT=1 JAK_QA_PICKUPS=1` | as `PICKUPS-MUSIC-RUN.md` says | crates, Orbs, Scout Flies, eco and the HUD counts outside Geyser Rock, the warp at its own speed, music; `JAK_QA_PICKUPS` is a test switch and never goes in the final build |
| R | L + `JAK_OCEAN_TEX_GPU=1` (as before) | New Game to Geyser Rock, Sandover, Beach | the sea texture from the GPU no longer black: `OCEANGPU check` near 0 the right way up |
| Y | R + `JAK_FAST_CHAIN=1 JAK_LAZY_UPLOAD=1` | the same as R | the same pictures as R, with a lower frame time (`TAILPERF`, `GSPERF`) |

`JAK_LINEAR_EXTRA_MB` is 10 in V and W, not 12: in run 6's opening the app heap had 4.8 MB it never used, and 12 would have taken 4.2 of it.
If the last lines of `make-bg3.sh` say a pair does not fit, or is not held together, run anyway: that pair is drawn one level at a time (`BG3 both: ... is NOT drawn beside ...`).


Two more builds for the levels' own code (`JAK_LEVEL_CODE`, merged in `4f3d4b7`, see `LEVEL-CODE-RUN.md`). First, once,
on the PC: `OUT=<the SD card's jak3ds folder> ARM_AS=$DEVKITARM/bin/arm-none-eabi-as sh tools/level-code/make-level-code.sh`,
which writes `LEVELS.GKM` (about 5 MB; the game's code, never committed). It needs no disc image.

| Build | Switches | Places | What it should show |
|---|---|---|---|
| Z0 | W (run 7's fullest build) | Geyser Rock, Sandover, Beach, Jungle | the comparison for Z1 |
| Z1 | W + `JAK_LEVEL_CODE=1` (W already has `JAK_ONE_SYMBOL` and `JAK_LEVEL_ACTORS`) | the same, in that order | `LEVELCODE LEVELS.GKM objects=183`, each level's `LEVELCODE <name> place=... ran` with no `FAILED` and no `memory permission` line; `SOURCE level actor born` for each level's villagers, enemies and moving scenery; `SOURCE actor type not in this build` naming no type of the level; frame times beside Z0's |

For a console later: making the loaded code runnable uses `svcControlProcessMemory` (in the title's allowed calls) and svc 0x94, which is Luma3DS's (and Azahar's) own instruction-cache call, not the stock kernel's; check it on a console with Luma before the final build turns `JAK_LEVEL_CODE` on.

In the emulator the `LEVELCODE loaded code runs` line says `executable=emulator`; only a console says `executable=yes`, and the final build's console run has to show that before `JAK_LEVEL_CODE` stays on. `JAK_LINEAR_EXTRA_MB=10` fits Z1 too: the levels' code goes into the game's own memory, and while a level loads it takes one object's size of app heap at a time.

Video memory: with `JAK_BG3_BOTH` the loader keeps 1.25 MB of VRAM free for what is made later (the sea's GPU texture, at most 8 targets of 128 by 128 with their smaller levels, about 0.7 MB, and the heat haze's 0.5 MB copy of the picture). Geyser Rock's own textures (`ASTRAEXP`) take 3.4 MB of VRAM; in run 7 (`0e4682f`) they keep it after you leave, so by the New Game path little VRAM is left for the next levels: compare the `in VRAM` and `stay in linear memory` lines at Sandover and the Beach in V (by New Game) with W (by the title).

**After run 7:** with `JAK_BG3_BOTH` Geyser Rock gives that VRAM back when it unloads and takes it again when Jak returns. To check in
the next run: go from Geyser Rock to Sandover, the Beach and back. `ASTRAEXP 64959 VRAM given back at scene unload, vram_free=` shows about
3.4 MB more, the next level's `in VRAM` line has as much there as by the title, and `ASTRAEXP 64959 VRAM active` comes again at Geyser Rock.

Close pictures in every build that reaches them: the place beside Jak where the pale wedge was (Sandover and the Beach), Jak's and Daxter's faces, and Jak in the middle of a jump.

Lines to bring back as well as run 6's: `SOURCE camera level`, every `BG3 memory` line, `BG3 ... in VRAM, vram_free=`, `BG3 ... stay in linear memory`, `ASTRAEXP`, `BG3 both` (with any `is NOT drawn beside`), `BG3 ground under`, `TITLE`, `LEVELS`, `SOURCE opening camera empty`,
`LEVELCODE`, `SOURCE level actor born`, `SOURCE actor type not in this build`, `SKY render-sky-tng bytes=`, `JOINTS`, `MERC hero matrices`, `SHADOW frames`, and those `PICKUPS-MUSIC-RUN.md` names; for R and Y,
`GSPERF`, `TRAINPERF`, `TAILPERF`, `OCEANGPU check` (near 0) and `screen_dropped` (0).
Pictures: the Beach and Sandover in V, the title and the opening's shots in W; in R and Y side by side, the sea, the sky,
the HUD text and Jak's eyes.

**Run 6 (short): build the branch head (`129ffad` or later: `JAK_JOINT_MATH` merged in `7a97e93`, the shadow fix in `d081c23`, Daxter's bones and the shine pass in `129ffad`) on
`claude/jak-whole-game-renderer`, tree `source-64966`, with only the two builds below.** If the branch head has moved
past it, build this commit anyway unless this file says otherwise. Run 5 (`191a7dd`, `E:\jak-64966-run5`) found
Jak's 79 skinning matrices all zero and the opening's camera joint at 0,0,0: the game's `do-joint-math!` is not in the
compiled game code, so no animated actor's bones were ever worked out. `64d4160` (merged in `7a97e93`) adds it behind
`JAK_JOINT_MATH`; its host test matches OpenGOAL's joint.cpp exactly, and it has never run in the emulator.

| Build | Switches | Places | What it should show |
|---|---|---|---|
| T | S + `JAK_JOINT_MATH=1` (O + `JAK_ONE_SYMBOL=1 JAK_JOINT_MATH=1`) | New Game to Geyser Rock, Sandover, Beach, Jungle | Jak drawn by the game's own merc request on every frame (`MERC hero matrices` with zero=0 and bones on screen), shadows (`SHADOW frames` front and back above 0), and at the Beach and in Jungle Jak free to move with that level's ground |
| U | Q + `JAK_ONE_SYMBOL=1 JAK_JOINT_MATH=1` (O + `JAK_GAME_CAMERA=1 JAK_OPENING_GAME=1 JAK_ONE_SYMBOL=1 JAK_JOINT_MATH=1`) | New Game (the whole opening), Sandover | the opening drawn from the sequence's own camera joint, with no `SOURCE opening camera empty` lines; the game's camera at Sandover |

`JAK_OCEAN_TEX_GPU` stays off here: run 5 drew the sea black with it (being fixed separately). Lines to bring
back: `JOINTS` (calls, joints, skipped, no_fn, bad, zero_scale, us), `MERC hero matrices` (for eichar and sidekick), the whole `MERC` line, `SHADOW frames`,
`SOURCE opening camera empty`, `TARGET in target-continue`, `LEVELS`, `TAILPERF`, `GSPERF`, and the frame time.
Pictures: Jak at Geyser Rock and Sandover in T, the opening's shots in U.

**Changed after the fifth run: characters and shadows (branch
`claude/jak-wg-characters-cojv8w`).** Needs `JAK_JOINT_MATH=1` in every build with `JAK_MERC` (from the levels
branch): without bones there is nothing to draw or to cast a shadow. No new builds or switches.

- `MERC hero matrices`: `zero=0` (or only the first matrix or two), `on_screen` above 0 and a `largest axis` near 1.
- `MERC request ... bucket=`: Jak and Daxter in a pris bucket (49, 52 or 55), so they are drawn after the shadows.
- The pale wedge of runs 5 and 6: Daxter's shine was drawn with Jak's vertices. citro3d sends a vertex buffer to the GPU only after
  a fresh `C3D_GetBufInfo`, and the merc passes kept the old pointer, so every buffer change after the first draw was lost. The
  same fault gave blend-shape draws (faces, for instance in jumps) the wrong vertices, and sprites after heat haze, the smaller
  sea textures, and the ground's and shadow's state after their second passes. `tools/sprite/check.sh` now refuses it anywhere.
  Look for: no wedge with the shine on, Jak's face and body whole in jumps.
- `MERC hero matrices` is logged for `eichar` and `sidekick-lod0`; both must have `zero=0 bad=0` (`flat` counts bones scaled to nothing,
  which is allowed); `JOINTS ... zero_scale=` says how often that happens.
- **Jak on his side (run 7).** `*swim-surface*` was 0 in the port, so while the game took him for swimming every rate he has was 0:
  he could not swim off, turn or lean back upright (the Jungle walks stuck in the water, and Jak lying down after he was moved
  away from the pond). Fixed in `gk-native-ground-material.c`; the boot log must have both
  `SOURCE *standard-ground-surface* linked` and `SOURCE *swim-surface* linked`. Host test: `tools/opengoal/jak_upright_test.sh`.
  Test: swim across the Jungle's water and Geyser's pond with the pad alone, then walk out.
- `MERC Jak tilted:` (at most 32) and `MERC Jak upright again after N frames`: his own up, state, `mode`, tilt rate and speed
  rate. Right after a Power Cell he may lie tilted for a few slow frames, and stays so while the first autosave notice is up
  (the game is paused, `mode=progress`). Press OK, wait 5 seconds without touching the pad, take a picture: he must be standing.
  Still down with `mode=game` is a fault: send every line. `tilt-rate=0` on land is one too.
- **Jak on his side after a slope (run 17).** The port's own version of `quaternion*!` had four wrong signs, so once he leaned (he
  ducks on a slope) nothing could turn him back. `tools/wide-args/game_math.py` puts the game's result in. **Only
  `gkslice-wide.s` must be made again** (step 3.2 of run 17, with the same `WORK`; about a minute); it then says `253 functions
  differ: 253 replaced`, and the Makefile stops at an older one. `LEVELS-WIDE.GKM`, `libmips2c_gk.a` and the card stay as
  they are. The log: `GAMEMATH vector functions: the game's results (... two turns ok)`. Check: from the save after the first
  Power Cell hold L1 on a slope, let go and walk; he stands up within a second and no `MERC Jak tilted` line keeps counting
  with `mode=game`. Host test: `tools/level-code/test/math_test.c`.
- `MERC no Jak:` (at most 24, and 16 more marked `IN VIEW`): a frame where the game did not ask for Jak, with the reason.
  `hidden` and `outside the view` are the game's own; only `IN VIEW` is a fault. Send `MERC frames without Jak so far` (the last one)
  and every `IN VIEW` line, for the Beach most of all.
- `MERC Jak stretched:` (at most 16): his longest bone in a jump, beside the largest scale the animation itself gives a joint
  (`animation joint= scale`). Alike: the animators' squash and stretch. A matrix far beyond that scale is a fault in the joint step.
- `GK thread STACK-OOM n= live= peak=`: no memory for a process's stack, so that process stands still. Run 7 had it in 14 runs
  where Jak had been moved by the test, with him frozen. Send the first eight.
- `SHADOW screen`: where the shadow volumes are, against Jak's own `screen` range. Shadows of anyone but Jak and Daxter need
  characters in the level: run 6 had no request for any other character.
- Draws use their own depth test (GEQUAL), so the shine on Jak's and Daxter's metal parts and on shiny scenery can show at all.
- `SHADOW frames`: `front` and `back` both above 0, `dropped=0`, `bad_vertex=0`.
- Pictures: Jak standing still at Geyser Rock in B (Jak), F, G and L (Jak with a shadow on the ground under him, moving with
  him, and not darkened by it himself), and an enemy or villager with its shadow in O.

**Music, crates, Orbs, Scout Flies, eco, the HUD counts and the warp** have their own tests in
`PICKUPS-MUSIC-RUN.md`, with a build of their own (T + `JAK_DIRECT=1 JAK_QA_PICKUPS=1`).

**Changed after the fourth run (Dec 23, 17:06Z, `E:\jak-64966-run4\REPORT.md`).**
Run 4 built `8082c0b` (with the gs_submits rename in its copy). These commits act on what it found, so the next run builds
the branch head, with builds A to Q as below and two more:

| Commit | Fixes or adds |
|---|---|
| `08609df` | the `gs_submits` clash that stopped E to Q compiling (the merc counter is now `gs_chain_sends`) |
| `bf7ef66` | Jak's flicker: the draw tail reads the display's frame table 32 bytes apart (B onward); the sea now runs every frame |
| `1514a40` | `JAK_ONE_SYMBOL` (off): one name, one symbol; the Beach's and Jungle's VIS strings load, so Jak is not held there |
| `b2b5af4` | `JAK_OCEAN_TEX_GPU` (off): the ocean texture drawn by the GPU; `OCEANGPU check` compares it with the CPU model's |
| `c566911` | `JAK_OPENING_GAME`: the opening's shots from the camera combiner while math-camera is empty (build Q's black opening) |
| `5c3f20b` | takes `c566911`'s combiner shot out again (the intro's camera is the sequence's camera joint, not the combiner) and logs why math-camera is empty (`SOURCE opening camera empty`) |
| `3c078ed` | logs where Jak's skinning matrices put him on screen (`MERC hero matrices`) |

| Build | Switches added | What it should show |
|---|---|---|
| R | L + `JAK_OCEAN_TEX_GPU=1` | L's picture with the sea texture from the GPU; `OCEANGPU check` near 0 the right way up; frame time well under L's |
| S | O + `JAK_ONE_SYMBOL=1` | Jak leaves target-continue at the Beach and in Jungle (no `TARGET in target-continue` after the load), lit ground there |

From this run, builds G to Q draw the sea every frame (the flicker fix), so without R's switch they are expected to be
slower than in run 4. Lines to bring back as well: `OCEANGPU`, `SOURCE opening camera empty`, `MERC hero matrices`,
`TARGET in target-continue`, `MERC` (`hero_bits`).

**Changed after the third run (Dec 23, 15:44Z, `E:\jak-64966-run3\REPORT.md`).**
Run 3 built `707d10b`. These commits act on what it found, so the next run
builds the branch head, with builds A to O and P and Q below (no extra builds are needed:
run 3's F-camfix, F-align and O-real changes are now in the source):

| Commit | Fixes or adds |
|---|---|
| `f6b295e` | the shadow stop in F: the mips2c entry stub now aligns sp to 8 bytes before C++ runs; the draw tail's shadow check takes `*math-camera*` at 4 mod 16 (a basic); `real_mode` is set for a level drawn only from its level file (O's Sandover, every build's Jungle); `gk_logf` lines up to 511 characters, and a cut line still ends in a newline |
| `67f596f` | `GSPERF` after each `TAILPERF`: the chain walk (`send-gfx-dma-chain`, which runs the ocean's VU1 programs) and each ocean program, in us per frame |
| `9cfe2fb` | 1-quadword pc-port packets are no longer taken as merc requests (`pcport_other=`); the `MERC` line adds `submits`, `chain_hero`, `chain_nohero`, `nohero_same_chain` |
| `aa7b460` | the HUD build (M) skipped Geyser Rock's ground for 1.5 MB of linear memory: idle sprite textures are freed first (`BG3 <level> released N KiB of idle sprite textures`), and the HUD's vertex buffers are made only once it draws |
| `2568e15` | `BG3 light ...`: the game clock, erase colour, sky flag and mood weights, for the dark Jungle and Beach |
| `9089209` | `JAK_GAME_CAMERA` (off, stand-in 18): the game's own camera on every stage, none of the port's follow camera, look-at or wall pull-in |
| `f5f8e2f` | `JAK_OPENING_GAME` (off, stand-in 4): the opening from the game's camera, actors and level ground |
| `53322b2` | `TARGET in target-continue ...`: what holds Jak still after a load (the Beach); with `JAK_BG3_HUB` the Beach's births are the game's own |
| `5e67999` | `LEVELS ...` on each change of the game's levels, mode or Jak's level (title, opening, Beach) |

Two more builds after O, each on top of O (so the hub levels come from their files):

| Build | Switches added to O | What it should show |
|---|---|---|
| P | `JAK_GAME_CAMERA=1` | the game's own camera everywhere, including shots the port used to replace; no `SOURCE game camera refused` lines in play |
| Q | `JAK_GAME_CAMERA=1 JAK_OPENING_GAME=1` | the opening from the game's own camera, actors and level ground, in place of the track-file shots (New Game run; `SOURCE camera level` lines at the Misty shots). Expected still black while `SOURCE opening camera empty` appears: bring those lines back, they say why |

Lines to bring back as well as run 3's: `GSPERF`, the whole `MERC` line,
`SHADOW frames` (front and back counts), `BG3 light`, `BG3 ... released`, `TARGET in target-continue`,
`LEVELS`, `SOURCE camera level`, `SOURCE game camera refused`. Pictures to look at: F to O at
Geyser Rock for Jak's shadow; O at Sandover, Beach and Jungle for colour.

**Changed after the second run (Dec 23, 06:23Z, `RUN2\REPORT.md`).** Run 2
built `d81aef5`. These commits act on what it found, so the next run builds
`707d10b`:

| Commit | Fixes or adds |
|---|---|
| `05e43a3` | `build-inputs.sha256` matches the branch again (run 2 had to refresh 8 lines in its copy) |
| `514efbc` | the black ground in A to C: `build.sh` turns on the game's time of day with the ground (`JAK_BG3` now needs it), and moves 8 MB from the heap to linear memory (`JAK_LINEAR_EXTRA_MB=8`), as run 2's extra L build did |
| `39d93a9` | `JAK_BG3_VIS` (off): the ground culled with the level's own visibility data |
| `e9f2b5b`, `541b63b` | the shadow stop in F: `SHADOW inputs ...` and `MIPS2C stack low ...` lines |
| `4b887c9` | `TAILPERF` and `MIPS2CPERF` lines after each `TRAINPERF`: where G's ~148 ms of game code goes |
| `f534d62` | the `MERC` line splits `bad` into `bad_parse` and `bad_bones`, adds `hero_bits`; `MERC request ...` lines name each request of the first six frames |
| `19c69a0` | `JAK_BG3_HUB` (off): Sandover and the Beach from `village1.bg3` and `beach.bg3` with the game's own actors |
| `f672ee4` | `JAK_DIRECT` (off): the game's HUD text, menus and subtitles in the native picture |

Builds A to L stay as in section 5 (A now includes the two `build.sh`
changes). Then three more, each on top of L:

| Build | Switches added to L | What it should show |
|---|---|---|
| M | `JAK_DIRECT=1` | the HUD's numbers, pause menu text and subtitles over the picture |
| N | `JAK_BG3_VIS=1` | the same picture with fewer ground triangles (`BG3 ... tris_per_frame=`) |
| O | `JAK_BG3_HUB=1` | Sandover and the Beach from their level files, with the game's villagers and objects |

Lines to bring back as well as section 7's: `TAILPERF`, `MIPS2CPERF`,
`SHADOW inputs`, `MIPS2C stack low`, `MERC` (with `bad_parse`, `bad_bones`,
`hero_bits`), `MERC request`, `BG3 vis`, `DIRECT`.

**Changed after the first run (Dec 23, 03:00Z).** The first run built
`2d2a2bd`; its report is `RUN\REPORT.md`. These commits fix what stopped it,
so the next run builds `d81aef5`:

| Commit | Fixes |
|---|---|
| `cb16320` | the mips2c functions' stack started 8 bytes off a quadword (title-menu stop from build D on) |
| `d312917` | game structures from the kernel's heaps now start on a quadword with `JAK_MIPS2C` (the `sp-process-block-2d` stop); a quadword access still off one is logged as `MIPS2C quadword access off alignment` and no longer stops the game |
| `cb0f16d` | the level ground never drew: the game's `update-subdivide-settings!` is now run before the detail distances are read |
| `0af2c64` | the null read at `0xC` from build H on (fog bound NULL to texture unit 1) |
| `194c7b7` | the converter now makes `finalboss`, `sunken` and `firecanyon` too |
| `1534d18` | builds D to L link without `MIPS2C_LIB=` on the command line |
| `2c3a161` | Geyser Rock loads `training.bg3` before the 5 MB packed copy of the hand-built ground, so it fits from build B on; each BG3 load or skip logs the app heap beside linear memory (`BG3 memory ...`) |
| `70b076e` | the `MERC` line counts frames with no request, with Jak requested and with Jak drawn (the Sandover flicker) |
| `5b4a2c1` | texture pages are copied into the VRAM model a block at a time (build C's frame time) |
| (bridge) | each mips2c function's first call is logged with its arguments (`MIPS2C first call ...`), for the shadow fault |
| `9abe4ef` | `JAK_LINEAR_EXTRA_MB=N` (unset by default): if a run's `BG3 memory` lines show the heap with `never_used` of 16 MB or more while a level file is skipped, one more build of L with `JAK_LINEAR_EXTRA_MB=16` shows whether that room is enough |

Rebuild the mips2c library (section 2) and the converter (section 3) from
this commit, and remake all 25 level files.

Still open after these, so expected in the next run: the shadow fault from
build G on at Sandover and the flicker at Sandover from build B on. Bring
back the `MIPS2C first call`, `MIPS2C quadword access off alignment`,
`MERC`, `BG3 memory` and `BG3 inputs` lines with each run's log.

**Scope.** Nathan said yes on Dec 23 to a build of this branch on his PC and a
run in the Azahar emulator there, for our own checking. He is not being asked
to test anything. Nothing is installed on his 3DS, and no CIA is needed: Azahar
loads the `.3dsx` directly.

**Never:**
- write, move or delete anything in `E:\DotWork`, his own Azahar folders or
  Dot's (copy *from* them only);
- commit or upload game data, the four owner-local inputs, `.bg3`/`.fr3`
  files, the disc image, saves, CIAs or logs that quote game files.

Everything goes under one new folder, `E:\jak-64966-run\` (below: `RUN`).

| Folder | What goes there |
|---|---|
| `RUN\repo` | a fresh clone of the repository, at the commit above |
| `RUN\bg3-work` | OpenGOAL's extractor work tree for the level files (about 15 GB) |
| `RUN\bg3` | the `.bg3` level files it makes |
| `RUN\azahar` | a separate, portable copy of Azahar with its own `user` folder |
| `RUN\out\<build>` | each build's `.3dsx`, `.elf`, `.map` and build log |
| `RUN\logs\<build>` | what each run brings back |

## 1. Source and inputs

1. In WSL, clone (path must not contain spaces):
   `git clone https://github.com/unowncollectables/jak-and-daxter-new3ds.git /mnt/e/jak-64966-run/repo`,
   then `git -C /mnt/e/jak-64966-run/repo checkout 2d2a2bd9390984a87cdd2246b79a30dd98727fe4`.
   Check `git rev-parse HEAD` prints that hash.
2. Copy (do not move) the four owner-local inputs into
   `RUN\repo\source-64966\source\`: `gkslice.s`,
   `goalc_training_iris_appendix.s`, `goalc_training_pond_appendix.s`,
   `private-coast-authored.inc`. They are the same four the 64965 build used
   (Dot's package, `E:\DotWork\64965 local inputs`). Their SHA-256 must match
   `source-64966/build-inputs.sha256` (lines for those four names); stop if
   any differs.
3. Toolchain: the same WSL toolchain the 64965 build used (`~/jak-toolchain`:
   devkitARM in `/opt/devkitpro`, the libctru/citro3d prefix from
   `tools/ctru/COMMITS.txt`, see `docs/LOCAL-SETUP.md`). Nothing new to install.

## 2. The mips2c library (needed from build D on)

```
cd /mnt/e/jak-64966-run/repo
git -C ~/jak-toolchain/jak-project rev-parse HEAD   # must equal tools/opengoal/UPSTREAM_COMMIT
JAK_PROJECT=~/jak-toolchain/jak-project \
ARM_CXX=/opt/devkitpro/devkitARM/bin/arm-none-eabi-g++ \
ARM_AR=/opt/devkitpro/devkitARM/bin/arm-none-eabi-ar \
sh tools/mips2c-gk/check.sh
```

It must end with the bridge line naming `tools/mips2c-gk/build/libmips2c_gk.a`
and the link check passing. It compiles OpenGOAL's own files from that
checkout into the gitignored `build/` folder; nothing is copied into the repo.
If that checkout is not at the pinned commit, use a separate clone at the
pinned commit under `RUN\` instead of changing it.

## 3. Level files from his disc image

Use the disc image Nathan names (his own Jak and Daxter disc). In WSL:

```
ISO=/mnt/e/<path to his disc image> \
OUT=/mnt/e/jak-64966-run/bg3 \
WORK=/mnt/e/jak-64966-run/bg3-work \
sh /mnt/e/jak-64966-run/repo/tools/bg3/make-bg3.sh
```

It clones OpenGOAL at the pinned commit into `WORK`, runs OpenGOAL's own
extractor on the image, and converts each level to `OUT/<level>.bg3`. Keep its
output; the per-tree report goes in `RUN\logs\bg3.txt`. Needs git, cmake and a
C++20 compiler in WSL.

## 4. The emulator's own SD folder

1. Copy Azahar (the same version his other runs use) into `RUN\azahar\` and
   create an empty `RUN\azahar\user\` folder next to the program before its
   first start, so it runs portable and keeps its settings, saves and SD card
   there. After the first start, check that `RUN\azahar\user\sdmc` exists;
   if Azahar wrote to its usual `%APPDATA%` folder instead, stop and report.
2. Copy the 64965 SD set into `RUN\azahar\user\sdmc\jak3ds\` (copy from where
   the 64965 runs read it, never move). 64965 notes say 1,135 files.
   That set has only the first levels' disc files. Also copy every `*.DGO`,
   `*.CGO`, `*.VIS`, `*.MUS` and `SBK\*.SBK` from the extractor's copy of
   the disc (`RUN\bg3-work\jak-project\iso_data\jak1\`) that the set
   lacks, without overwriting any file the set has, so later levels load.
3. Copy `RUN\bg3\*.bg3` into `RUN\azahar\user\sdmc\jak3ds\bg3\`.
4. For build K (music): check that the disc's `*.MUS` files and
   `TWEAKVAL.MUS` are in `sdmc\jak3ds\` or `sdmc\jak3ds\MUS\`; if the SD set
   lacks them, copy them from the extractor's copy of the disc (search
   `RUN\bg3-work\jak-project\iso_data\` for `*.MUS`).

## 5. Builds, in order

Each build adds one group of switches to the one before. Between builds run
`make clean` in `source-64966`, because make does not see switch changes.
After each build copy `jak-64966.3dsx`, `jak-64966.elf`, the `.map` and the
full build output into `RUN\out\<letter>\`. Stop at the first build that fails
to compile, link or run, and report it with its log. All are run from
`/mnt/e/jak-64966-run/repo/source-64966` as `sh build.sh -j4 <switches>`.

| Build | Switches added (on top of the previous build) | What it should show |
|---|---|---|
| A | none (`build.sh` as is: BG3 ground for every level, the game's time of day, 8 MB moved from the heap to linear memory) | the game as 64965, with BG3 ground where `.bg3` files exist, lit by the game's time of day |
| B | `JAK_MERC=1 JAK_LEVEL_ACTORS=1` | characters and objects from the game's own models, in every level |
| C | `JAK_TEX_UPLOAD=1` | every character's own eyes |
| D | `JAK_MIPS2C=1 JAK_MIPS2C_JOINT=1 JAK_MIPS2C_TEXTURE=1 JAK_SPRITE=1 JAK_TIME_OF_DAY=1` | particles, HUD sprites, the game's time of day |
| E | `JAK_MIPS2C_SKY=1 JAK_SKY=1` | the game's own sky |
| F | `JAK_MIPS2C_SHADOW=1 JAK_SHADOW=1` | shadows |
| G | `JAK_MIPS2C_OCEAN=1 JAK_OCEAN=1 JAK_MIPS2C_RIPPLE=1` | the game's own sea at the Beach and Sandover |
| H | `JAK_FOG=1` | distance fog |
| I | `JAK_MIPS2C_GENERIC=1 JAK_GENERIC=1` | dissolving enemies, HUD 3D icons |
| J | `JAK_SPRITE_MIPS=1 JAK_SPRITE_DISTORT=1 JAK_OCEAN_MIPS=1 JAK_BG3_LOWRES=1 JAK_BG3_ENVMAP=1` | heat haze, smoother distant particles and sea, low-detail trees, shiny scenery |
| K | `JAK_MUSIC=1` | the game's music |
| L | `JAK_NO_LOADING_BAR=1` | no port LOADING bar on level loads |

So build L is `sh build.sh -j4` with every switch in the table.

## 6. Each run

1. In `RUN\azahar`, load `RUN\out\<letter>\jak-64966.3dsx` (File, Load File).
   Use the New 3DS model in Azahar's settings.
2. Start a New Game and let the opening play. At Geyser Rock walk around for
   two minutes, break a crate, collect orbs, open a Scout Fly crate, then take
   the warp to Sandover and walk to the Beach. Builds B onward: watch Jak,
   Daxter and the villagers. Build G onward: look at the sea. Build K: listen.
3. Take Azahar screenshots at: Geyser Rock start, a crate breaking, Sandover
   centre, the Beach shore, the HUD with orbs counted, and anything that looks
   wrong. Note the frame rate Azahar shows at each.
4. Close the game with START where it offers it, or close Azahar.

## 7. What to bring back for each build

Into `RUN\logs\<letter>\`, then report a summary:

- `user\sdmc\jak3ds\jakp0-s2-log.txt` (the port's log) and Azahar's own log
  (`user\log\`);
- the screenshots, named by place;
- the build command, compiler warning count, and `.elf` size
  (`arm-none-eabi-size`);
- whether it ran to the Beach, and where it stopped, froze or crashed if not.

In the port's log, the lines that matter for each piece: `BG3`, `MERC`,
`SPRITE`, `SKY`, `SHADOW`, `OCEAN`, `FOG`, `GENERIC`, `DISTORT`, `MUSIC`,
`LOADPROGRESS`, the `STAT`/`TRAINPERF` frame lines, and any line with
`skipped`, `rejected`, `missing`, `no_tex`, `bad` or `dropped` and a non-zero
count. Report the counts; do not paste game text or file contents.

## What only a run can confirm

- That every piece links (the cloud only compile-checks; the mips2c library
  was link-checked, the app has never been linked).
- Linear memory: the branch adds about 5.5 MB at full switches (ocean 1.8 MB,
  merc face shapes about 1 MB, generic 0.85, heat haze 0.72, shadows 0.6,
  sprites 0.4, sky 0.13) on top of 64965, plus each level's `.bg3` file with a
  12 MB reserve; the `BG3 ... linear_free=` lines show what is left.
- VRAM: heat haze takes 512 KB of VRAM for its copy of the picture; if VRAM is
  short it logs `no_tex` and draws nothing.
- The heat haze's reading of the copied picture: I chose its row direction
  from how the 3DS GPU lays out pictures and textures; only a screenshot shows
  whether the haze bends what is behind it or a mirrored image.
- Music needs the emulator's DSP (Azahar's HLE or LLE audio); without it the
  log says music is not played.
