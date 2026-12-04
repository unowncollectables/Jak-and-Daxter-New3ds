# JakP0 Build 17 — test card

**What this is:** your two complaints, fixed.

1. **No more config swapping.** The build scans the card for level
   bundles and shows a **level selector** at boot. Pick a level, fly
   it, press START (or let the 90 s bench end) and you're **back at
   the selector** — visit every level in one launch, touch no files.
2. **A loading bar.** Every load now shows a real progress bar on
   the **top screen** (with the stage and counts — Geometry /
   Textures / Characters — on the bottom screen). The bar is filled
   by work actually done: chunks read, textures installed,
   characters loaded. Nothing is faked or animated.

**Bonus in the same package:** Lavatube and the Citadel are on the
card and in the selector — first flights for both. Their camera
orbits are first approximations computed from the bundles' own
geometry bounds, so framing may be off-centre; that's expected and
your verdict tunes it. Neither has a cast yet (the selector says so).

## Install (~2 min)

1. Unzip `jakp0-build17-sdcard.zip` to the SD card root (carries
   `3ds/JakP0-Build17.3dsx` and the `jakp0/` data folder — all four
   levels included, ~165 MB unpacked).
2. Launch **JakP0-Build17**. That's the whole setup. There is ONE
   config.txt and you never touch it.

## The test (~4-5 min, one launch)

1. **Selector:** you should see a list on the bottom screen —
   Sandover Village, Rock Village, Lavatube, The Citadel, and the
   synthetic fallback — with a pulsing bar panel on the top screen
   (no black screens anywhere). D-Pad moves, A loads, START exits.
2. **Load Sandover (A).** Watch the top screen during the load:
   the bar should advance in stages (Geometry chunks, then
   Textures, then Characters), bottom screen showing the counts.
   Fly the village as usual (it's the Build 14/16 flight, re-issued
   geometry, 13 characters). START to end the flight → **selector
   again**.
3. **Load Rock Village (A).** Same bar (Textures is the long stage
   here — 737 textures through the streaming cache). The populated
   village from Build 16. START → selector.
4. **Optional:** give Lavatube and/or the Citadel a spin — first
   flights, static scenes, no characters. START → selector, then
   START once more to exit.
5. Send back the ONE log: `sdmc:/jakp0-s2-log.txt` (both village
   flights are in the same file now).

## Eyes asks

- **The bar:** did it show on every load and visibly advance with
  the stages? Any point where a screen sat black or frozen-looking?
- **The selector:** obvious how to use? Did returning to it after a
  flight work?
- **Villages:** same as Builds 14/16 (Sandover coherent after the
  re-issue; Rock Village populated — anyone floating/buried/giant,
  colours still wrong anywhere in particular, foliage smooth or
  blocky — the eternal question rides along).
- **Lavatube / Citadel:** recognisable as themselves? Is the camera
  orbit framing the level or staring at a wall/void (which way is
  it off — too far, too close, wrong centre)?

## Log verdict lines (Ghost checks these)

- Banner `JakP0-Build 17`; `selector levels found=4`.
- One `SELECT level=...` line per visit; `LOADPROGRESS` lines for
  Geometry / Textures / Characters each reaching their total
  (e.g. Textures 737/737 for Rock Village, Characters 13/13 and
  9/9 for the two casts).
- Per flight: the usual config line (village1 chunks=17 /
  tris=508695; village2 chunks=18 / tris=590437; lavatube
  chunks=34 / tris=1087696; citadel chunks=17 / tris=666996),
  merc lines (13 / 9 / none / none), FINAL frame totals, and the
  texcache FINAL line on the streaming levels.
