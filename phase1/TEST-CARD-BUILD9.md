# Test Card — JakP0 Build 9: Samos Stands Up (first character, first animation)

**Your turn to test** (whenever suits — no rush, it keeps).
Time needed: ~2 minutes. One folder copy, one launch, watch.

## What this is

Build 8's full Sandover flight (everything static: terrain, buildings,
vegetation, 667 real textures) **plus the first character the port has
ever drawn: Samos the Sage**, standing in the village, **animated** —
breathing, swaying gently, his free arm moving, head turning a little,
and the bird on his head riding along. Keira, the farmer, the yakow
and the rest of the cast are converted too (the whole merc layer is in
the new bundle), but Samos is the one on stage this build.

How it works, honestly labelled: his mesh, skinning weights and bone
assignments are 100% the real extracted data, converted from your own
ISO. The *motion* is procedural — a hand-built idle composed from bone
matrices each frame (his joints and pivots identified from the game's
own data) — because the game's real animation clips live in a data
path the extractor doesn't capture yet. Extracting those is a named
follow-on; the skinning pipeline this build proves is the same one
they'll feed. The log also times the skinning pass itself, so this
run prices character animation for the whole project.

| | draws | triangles |
|---|---|---|
| Build 8 scene | 264 | 508,695 |
| **Samos (new)** | **32** | **5,163** |
| **Build 9 total/frame** | **296** | **513,858** |

**What to expect:** Phase A (first ~45 s) is the exact Build 8 flight
— same route, same scene, so the frame numbers compare directly
(Samos adds a little CPU work per frame; the log's `skin_total_avg`
line says exactly how much). At ~45 s the camera blends down to
ground level and spends the rest of the run in a **close-up orbit on
Samos** — that's when to watch him: chest rising, slight sway, right
arm swinging gently, head and bird moving. He's ~3 m tall; in the
close-up he should fill a good part of the frame.

## Install (2 minutes)

**One zip this time** — `jakp0-build9-sdcard.zip` — unzip it onto the
root of your 3DS SD card (it's the complete package; nothing else to
hunt for). You end up with:

```
sdmc:/3ds/JakP0-Build9.3dsx               <- the build (Homebrew Launcher)
sdmc:/jakp0/config.txt                     <- settings (same as Build 8)
sdmc:/jakp0/village1-full-shrub-geo0.bin   <- the full static scene (23.9 MB)
sdmc:/jakp0/village1.j3dt                  <- the real textures (2.6 MB)
sdmc:/jakp0/village1-merc.j3dm             <- NEW: the character layer (2.9 MB)
```

Then: Homebrew Launcher → **JakP0-Build9** → run it. It auto-exits
after 90 seconds and writes its log; START exits early, log either way.

## What I need back

The log: **`sdmc:/jakp0-s2-log.txt`** — drop it in chat, no caption
needed. Line 1 is the build number; there should be a line starting
`merc model=sage-lod0 verts=4156 tris=5163` and FINAL lines carrying
`skin_total_avg=` (the measured cost of animating him, in ms).

Plus your eyes, one line each if you can:
- **Does Samos look like Samos?** (Right shape, right textures, staff
  in his left hand, bird on his head — vs a stretched/exploded mess,
  which would mean a skinning bug and the log + your description will
  localize it.)
- **Does he move?** (Subtle is correct — breathing and sway, not
  waving. "Alive" vs "statue" is the verdict that matters.)
- The **alpha question** from Builds 5/8 is still open if the foliage
  gives you a verdict: clean cutout edges = right; scrambled blocky
  transparency = byte-swapped.

## If it misbehaves

- Log has a **`merc FALLBACK`** line (or no Samos on screen) →
  `village1-merc.j3dm` wasn't found; check it's inside the `jakp0`
  folder at the SD root. Setup issue, not a renderer failure.
- Log says **`bundle_textures=0`** / bottom screen says CHECKER →
  `village1.j3dt` missing from `jakp0` (same as before).
- Bottom screen says `synthetic` → the geometry bundle wasn't found.
- Samos present but **distorted** → don't bin the run: the log still
  prices everything, and "distorted" plus the log is a complete bug
  report.
- Black screen / crash → tell me roughly when (Phase A or the
  close-up?), and a photo of the bottom screen if you can.
