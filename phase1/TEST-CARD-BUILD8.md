# Test Card — JakP0 Build 8: The Full-Vegetation Flight

**Your turn to test** (whenever suits — no rush, it keeps).
Time needed: ~2 minutes. One folder copy, one launch, watch it fly.

## What this is

Build 5's flight — the full Sandover static scene with all 667 real
textures — plus the one layer it was missing: **shrub**. The bushes,
grass tufts, rice plants, cattails and palm tops are converted and in
the scene for the first time.

The scene is now **everything static Sandover has except the
characters**:

| | draws | triangles |
|---|---|---|
| Build 5 (terrain + buildings) | 243 | 407,276 |
| **shrub (new)** | **21** | **101,419** |
| **Build 8 total** | **264** | **508,695** |

The shrub geometry rides in a new bundle file; its first 13 chunks are
byte-identical to Build 5's proven bundle, with the vegetation
appended — the ground and buildings you already flew cannot have
changed. The loader didn't change at all; only the config points at
the new file.

**What this build measures:** the vegetation is *alpha-tested cutout*
foliage (every shrub draw: blending on, alpha test on) and the flight
draws **everything, unculled — the worst case**. Honest expectation:
a real dip from Build 5's ~35 fps, plausibly into the high-20s. The
log gives the exact price of the greenery; that number is the point
of the build.

## Install (2 minutes)

Copy the contents of the `sdcard-b8/` folder to the root of your 3DS
SD card. You end up with:

```
sdmc:/3ds/JakP0-Build8.3dsx              <- the build (Homebrew Launcher)
sdmc:/jakp0/config.txt                    <- settings (points at the new bundle)
sdmc:/jakp0/village1-full-shrub-geo0.bin  <- NEW: terrain+buildings+shrub (23.9 MB)
sdmc:/jakp0/village1.j3dt                 <- the real textures (2.6 MB, same as Build 5)
```

(The `jakp0` folder is the same one Builds 4/5 used — copying over it
is fine. The old `village1-full-geo0.bin` can stay on the card; Build
8's config doesn't reference it.)

Then: Homebrew Launcher → **JakP0-Build8** → run it.

## What you'll see

- Top screen: the Sandover flight, textured, **with vegetation** —
  bushes, grass and plants standing in the scene where they belong.
- Bottom screen: live FPS / average ms / worst ms, and the
  `textures : 667 (real, village1.j3dt)` line, same as Build 5.
- It **auto-exits after 90 seconds** and writes its log. Or press
  START any time — the log is written either way.

## While you're flying: the transparency question rides again

It's still open from Build 5, and this build is full of new witnesses:
**all of the shrub is see-through-edged foliage.** Same one-line
verdict settles it:

- **CORRECT:** leaves and grass blades have clean, crisp cutout
  edges — solid leaf, clear air, nothing in between looking wrong.
  The soft detail sheets over the terrain fade feathery.
- **BYTE-SWAPPED:** the cutout patterns look *scrambled* — blocky
  4×4-ish squares of solid and see-through in the wrong places,
  speckled holes in leaves, solid chunks floating in clear air.

Just tell me **"alpha looks right"** or **"alpha looks
scrambled/blocky"** — either answer wins: right confirms the format
on hardware; scrambled means one byte-order flip in the converter
fixes every transparency texture in the game at once.

## What I need back

Just the log file: **`sdmc:/jakp0-s2-log.txt`** — drop it in chat, no
caption needed. Line 1 is the build number. Line 2 should say
**`data=village1-full-shrub-geo0.bin ... draws=264 tris=508695
bundle_textures=667`** — that's how we know from the log alone that
the full scene with vegetation was live for the whole run.

## If it misbehaves

- Log says **`bundle_textures=0`** (or the bottom screen says CHECKER
  fallback) → `village1.j3dt` wasn't found; check it's inside the
  `jakp0` folder at the SD root. Setup issue, not a renderer failure.
- Bottom screen says `synthetic` → the geometry bundle wasn't found;
  check `village1-full-shrub-geo0.bin` is in `jakp0` at the SD root
  (and that `config.txt` came with it — it's what names the file).
- Black screen / crash → tell me roughly when, and send a photo of
  the bottom screen if you can (a hard crash can leave the SD log
  empty — the bottom screen is the backup evidence).
