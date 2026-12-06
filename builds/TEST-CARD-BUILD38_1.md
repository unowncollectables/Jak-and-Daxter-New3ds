# JAK AND DAXTER — Build 38.1 test (the colour discriminator; launch-crash fix)

**Replaces Build 38.0 — don't use `jakp0-build38-sdcard.zip`.**
38.0 crashed on launch (before the game even started) on the
toolchain's heap setup. 38.1 is the same build with that fixed:
same title, version **38.1.0**, so it installs over 38.0 or 36.
**Nothing else is different, so the legs below are unchanged and
this still counts as your first run of the B38 card.** If it
launches, the log's **second line** reads
`HEAPGRANT remaining=... heap=100663296 linear=...`
(heap = 96 MiB, linear about 84 million). If it ever crashes
at launch again, send the Luma crash dump and tell me.

**Your turn.** One install, one launch, ~2 minutes of
legs plus a ~15 s hands-off probe at the start of
each level. Stamped **38.1.0** (37 is PROPER-2, the
kernel line, still unshipped — the stamps never
collide in FBI). Base tree: Build 36 (the colour
line). One thing changed: the instrument.

**What's new.** Three builds tried to read what's on
your top screen with the CPU and all three failed.
Build 38 makes the GPU copy the finished, on-screen
frame into memory the CPU can read, and it checks
itself first: each probe visit flashes a known
pattern and the copy has to reproduce it exactly
before any number counts. Building it turned up why
the old calibrations never worked: **the old pattern
was never actually drawn.** It was culled and
clipped by the GPU, and the overlays were drawn
rotated, so they landed away from where they were
read. Both are fixed for the instrument's own
overlays. On the emulator the copy now reproduces
the pattern exactly (6/6 colours, 60/60 grid).

Then, with your view held still, it runs the world
colour A/B **by itself**: shipped mip chain vs.
forced level 0 (the full-res texture), twice each,
plus one frame without shrubs and one without the
characters so it knows what each sampled pixel is
(ground, shrub, character, sky). The log prints a
one-line verdict.

## The package

Extract `jakp0-build38_1-sdcard.zip` to the SD root.
Install `JakP0-Build38_1.cia` with FBI: same title
(0x4A4D0 / CTR-P-JAK1), version **38.1.0**, it
overwrites. Launch **JakP0**. No config edits.

What changed on the card vs B36: only the CIA, the
.3dsx and `config.txt` (and 38.1 vs 38.0: the CIA,
.3dsx, config note). Every data bundle is
byte-identical to B36's.

## The run (one launch)

At the start of every level the probe runs on its
own. **Keep your hands off for ~15 s** (don't press
A or B, they dismiss it). What you'll see:
1. A quick full-screen colour pattern (ramp + four
   squares). That's the self-test.
2. The texture panels over the scene for ~4 s, in
   two arms. **These are now drawn upright at their
   real size. If you can, take a photo.**
3. The screen goes still for ~2 s (shrubs or
   characters may blink out for a frame).
4. **The eyes leg, ~6-10 s:** the world flips between
   the two arms 4 times. **Orange square top-left =
   shipped mip chain, cyan square = forced level 0.**
   Watch the ground and the shrubs: **does the icy
   blue or the dark shards change between orange
   and cyan?** A short video here is gold.

Then play as normal:

1. **Sandover Village — WALK** (~1 min after the
   probe). Walk around and through some tree-detail
   country.
2. **Lavatube — FLY.** A full flight, START at the
   end so the log closes cleanly.
3. **Citadel — FLY.** The entry, a stretch of flight,
   START.

**In passing, only if you notice:**
- **The loading bar** on the top screen: a normal
  horizontal bar in the middle, or a sideways/
  stretched strip? (That says whether the old
  overlay-rotation bug also hits the loading UI.
  It's not fixed in this build, just checking.)
- Foliage edges: fade or hard cutout (the old open
  question).
- The B36 terrain fix: still no holes while trees
  swap detail?

## Send back

The log: **`sdmc:/jak3ds/jakp0-s2-log.txt`**.

Optional, if it's easy: the `gxcap-*.bmp` files in
`sdmc:/jak3ds/`. They're the exact frames the
instrument captured, about 288 KB each, 3 per level.
They stay on your card. Never upload them anywhere
public, since they're frames of the game.

What the log decides on its own: `GXCAL ... PASS/FAIL`
(was the copy proven), `GXCAL liveness` (it follows
the screen), then `GXAB verdict world ...`: **MIP-CHAIN
CONVICTED / ACQUITTED / DETAIL-NOT-CAST**, with
per-class lines for ground, shrubs and characters.
