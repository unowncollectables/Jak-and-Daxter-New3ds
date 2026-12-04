# Test Card — JakP0 Build 11: Samos Plays a REAL Animation (first real clip)

**Your turn to test** (whenever suits — no rush, it keeps).
Time needed: ~2 minutes. One folder copy, one launch, watch Phase B.

## What this is

**Build 10 with the stand-in choreography replaced by the real thing.**
The procedural breathing idle is gone. Samos now plays
**`sage-idle-ecorocks-breathe`** — an actual animation clip extracted
from your Jak 1 disc's art groups (the DGO data the FR3 extractor
never captured; new extractor + format written for this). It's his
default village idle from the game itself: the one the sage actor
plays standing at the eco rocks.

Same flight, same full Sandover scene, same spot, same facing, same
skinning path as Builds 9/10 — the only change is where his bone
matrices come from: a real clip, evaluated per frame on the 3DS
(skeleton walk + frame blending), timed separately in the log as
`anim_total_avg` (design price ~0.15 ms; the skinning A/B number
`skin_total_avg` stays comparable to Build 10's 0.927 ms).

**Set expectations honestly: a real idle is SUBTLE.** The procedural
one exaggerated everything so the pipeline was visible. The real
clip is a 1.87-second breathing loop — chest and head rising a
couple of centimetres, arms settled, the bird on his staff stirring
its wings. Watch for *gentle, alive* motion, not big movement.

## What to watch (Phase B, 45–90 s close-up)

1. **He holds a planted staff.** In the real pose his staff stands
   on the ground beside him and his left hand rests on it. (The
   procedural idle never did this — if the staff is planted and his
   hand is on it, the real clip is driving him.)
2. **Breathing**: slow rise/fall of the chest and head, ~2 s cycle,
   looping seamlessly. The staff sways very slightly with him.
3. **The bird** on the staff moves its wings a little.
4. **Fail states** (tell me + keep the log): he's giant or tiny,
   exploded/twisted, sunk into the ground, the staff floating or
   detached from his hand, or he's frozen stock-still for the whole
   close-up (frozen = the clip isn't advancing).

Phase A (0–45 s) is the usual village route — scene fps should read
like Build 10 (~26–28 fps); the anim cost is inside that number and
also broken out in the log.

## Install (2 minutes)

**One zip** — `jakp0-build11-sdcard.zip` — unzip it onto the root
of your 3DS SD card (complete package; everything Build 10 used,
plus one new small file):

```
sdmc:/3ds/JakP0-Build11.3dsx              <- the build (Homebrew Launcher)
sdmc:/jakp0/config.txt                     <- settings (same as Build 10)
sdmc:/jakp0/village1-full-shrub-geo0.bin   <- the full static scene (23.9 MB)
sdmc:/jakp0/village1.j3dt                  <- the real textures (2.6 MB)
sdmc:/jakp0/village1-merc.j3dm             <- the character layer (2.9 MB, unchanged)
sdmc:/jakp0/sage-lod0.j3da                 <- NEW: skeleton + real clips (200 KB)
```

Then: Homebrew Launcher → **JakP0-Build11** → run it. It auto-exits
after 90 seconds and writes its log; START exits early, log either
way.

## What I need back

The log: **`sdmc:/jakp0-s2-log.txt`** — drop it in chat, no caption
needed. The lines I'm reading:

- `anim=sage-idle-ecorocks-breathe (REAL clip, sage-lod0.j3da)` in
  the boot section — proves the clip loaded (if it says `anim=NONE`,
  the .j3da didn't land on the card; he renders in bind pose).
- `anim_total_avg` — the real playback price on hardware.
- `skin_total_avg` — should sit at Build 10's ~0.93 ms.

And your eyes on Phase B: breathing? staff planted, hand on it?
That's the verdict this build exists for — the first real Jak 1
animation ever played by the port.
