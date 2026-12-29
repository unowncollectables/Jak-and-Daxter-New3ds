# Test card: 64966 FULL, for the New 3DS

The whole-game build with every proven switch on (run 14's FULL). It is the first 64966 build to go on hardware;
everything below "What to look at" is what the emulator showed, not the console.

## What goes on the SD card
- `jak3ds\` from `E:\jak-64966-run9\card\jak3ds` (1,418 files, about 1.62 GB, the same set runs 9 to 14 used), copied to the
  SD card's root so that the files sit in `sdmc:/jak3ds/` and the level files in `sdmc:/jak3ds/bg3/`. It holds the disc's own
  files, `LEVELS-WIDE.GKM` and the level files made for this build. Other `jak3ds` folders from older builds don't match it.
- From run 17 on, one file of that set changes: copy `LEVELS-WIDE.GKM` from the run's `for-3ds` folder over
  `sdmc:/jak3ds/LEVELS-WIDE.GKM`. A card already set up from run 9's folder needs only that file. An older one gives
  `LEVELCODE REFUSED` in the log.
- The CIA from the run's `for-3ds` folder with its SHA-1 file beside it (about 3.3 MB).

## Install and start
1. Check the CIA's SHA-1 against the `.sha1` file.
2. Install it with FBI. It has the same title ID as earlier builds (0004000004A4D000), so it replaces them.
3. Start Jak and Daxter from the home menu.

## What to look at
- The title screen, then New Game: the opening plays and reaches Geyser Rock. That is the crash runs 9 to 13 fixed.
- Sandover, the Beach and Jungle: villagers and enemies drawn, the sky, music.
- How smooth it feels against 64951 (Geyser Rock ran at about 11.5 fps on it).

## Known faults (found in the emulator, not yet fixed)
- Fixed in run 17: the Jungle snake, the river, the moving platforms' collision and the stretched cutscene faces.
- Run 17 found, at Geyser Rock: after the first Power Cell's save notice the game can stay paused, and Jak sometimes
  lies on his side. Being worked on; run 18 has a fix only if its report says so.
- In the opening, Sandover and Misty wait at the cut.
- The title is missing its logo and Jak and Daxter.

## What to send back
- `sdmc:/jak3ds/jakp0-s2-log.txt` from the SD card, after it crashes or after you quit.
- In it, the line `LEVELCODE loaded code runs` must say `executable=yes`. If it says anything else, or
  `LEVELCODE REFUSED`, the levels' own code cannot run on this console and villagers and enemies won't appear.
- Any crash screen: a photo of it.
- The frame rate: from run 18 on, the log has a `FRAMESPLIT <level>` line every 120 frames (about every 10 seconds),
  with the frame rate and where each frame's time goes (the game's own code, the drawing, the wait for the graphics
  chip). Nothing to do but play: the log is the first timing of the full build on the console, and it decides what
  to speed up next.
- From run 18 on the game keeps the real time, as on the PS2: at a low frame rate Jak and everything else move at
  their proper speed in steps, where before the whole game slowed down. Below about 15 frames a second it still
  slows a little (the game's own limit). If Jak falls through the ground, misses jumps or a scene comes apart, say
  where: that points to this change.
- One test to try, from run 18 on: hold a finger on the bottom screen's top-left corner for about a second during
  play. That turns on an early start for the graphics chip (the log says `GPUOPT early start ON`), and the same again
  turns it off. Play a minute each way in the same place. If anything flickers, tears, shows wrong colours or freezes
  while it is on, turn it off and say so: it then stays off. The log's `FRAMESPLIT` lines say `early=on` or
  `early=off`, so the two minutes can be compared.
