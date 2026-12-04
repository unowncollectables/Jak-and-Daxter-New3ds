# Test Card — JakP0 Build 10: Same Samos, Faster Skin (the A/B build)

**Your turn to test** (whenever suits — no rush, it keeps).
Time needed: ~2 minutes. One folder copy, one launch, watch.

## What this is

**Build 9 with one organ transplanted: the skinning implementation.**
Same flight, same full Sandover scene, same Samos standing in the
same spot doing the same breathing idle, same log format. Build 9
measured his animation at **2.237 ms of CPU per frame** — five times
the design budget, and too expensive to ever populate the village.
Build 10 rebuilds that one pass (data layout converted at load,
matrices precomposed, the hot loops in hand-written VFP assembly)
and this run is the A/B verdict: the log's `skin_total_avg` line is
directly comparable to Build 9's 2.237.

Nothing about what you should *see* changes: he should look and
move exactly as in Build 9. If he looks different in any way —
distorted, wrong colours, wrong textures — that's a bug in the new
path and the log plus your description will localise it.

| | Build 9 | Build 10 |
|---|---|---|
| Scene | 264 draws / 508,695 tris | identical |
| Samos | 32 draws / 5,163 tris | identical |
| Skinning (device) | 2.237 ms/frame | **this run measures it** |
| Frame average | 38.51 ms (~26 fps) | expect ~36–37 ms if the model holds |

## Install (2 minutes)

**One zip** — `jakp0-build10-sdcard.zip` — unzip it onto the root
of your 3DS SD card (complete package; the data files are the same
ones Build 9 used, only the `.3dsx` is new):

```
sdmc:/3ds/JakP0-Build10.3dsx              <- the build (Homebrew Launcher)
sdmc:/jakp0/config.txt                     <- settings (same as Build 9)
sdmc:/jakp0/village1-full-shrub-geo0.bin   <- the full static scene (23.9 MB)
sdmc:/jakp0/village1.j3dt                  <- the real textures (2.6 MB)
sdmc:/jakp0/village1-merc.j3dm             <- the character layer (2.9 MB, unchanged)
```

Then: Homebrew Launcher → **JakP0-Build10** → run it. It auto-exits
after 90 seconds and writes its log; START exits early, log either
way.

## What I need back

The log: **`sdmc:/jakp0-s2-log.txt`** — drop it in chat, no caption
needed. Line 1 is the build number; the FINAL lines carry
`skin_total_avg=` — that's the A/B number against Build 9's 2.237 ms.

Plus your eyes, one line each if you can:
- **Does Samos look like Samos — same as Build 9?** (Right shape,
  right colours/textures, staff and bird in place — vs distorted or
  wrongly coloured, which would mean the new skinning path has a
  bug the bench missed.)
- **Does he still move?** (Breathing/sway as before — "alive" vs
  "statue".)
- The **alpha question** from Builds 5/8/9 is still open if the
  foliage gives you a verdict: clean cutout edges = right;
  scrambled blocky transparency = byte-swapped.

## If it misbehaves

- Log has a **`merc FALLBACK`** line (or no Samos on screen) →
  `village1-merc.j3dm` wasn't found; check it's inside the `jakp0`
  folder at the SD root. Setup issue, not a renderer failure.
- Log says **`bundle_textures=0`** / bottom screen says CHECKER →
  `village1.j3dt` missing from `jakp0` (same as before).
- Samos present but **distorted or wrongly coloured** → don't bin
  the run: the log still prices everything, and the description
  plus the log is a complete bug report (the fallback is the
  bench-verified C path, a one-line switch).
- Black screen / crash → tell me roughly when (Phase A or the
  close-up?), and a photo of the bottom screen if you can.
