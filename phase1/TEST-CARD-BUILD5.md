# Test Card — JakP0 Build 5: Sandover Village, Now With Real Textures

**Your turn to test** (whenever suits — no rush, it keeps).
Time needed: ~2 minutes. One folder copy, one launch, watch it fly.

## What this is

Same flight as Build 4 — the full Sandover static scene (terrain +
buildings, 243 draw calls, same ~75-second circular route, same
90-second auto-exit) — but the checkerboard is **gone**. Build 5 loads
the real texture bundle: **667 village textures** (about 2.6 MB,
converted from the game's own texture pages into the 3DS's native
formats), and every draw now wears its real texture for the first time.

This is the first build where Sandover should actually *look like
Sandover* — sand, grass, wood, stone, roofs — instead of shapes in a
checker pattern.

## Install (2 minutes)

Copy the contents of the `sdcard-b5/` folder to the root of your 3DS
SD card. You end up with:

```
sdmc:/3ds/JakP0-Build5.3dsx            <- the build (Homebrew Launcher)
sdmc:/jakp0/config.txt                  <- settings (same as Build 4)
sdmc:/jakp0/village1-full-geo0.bin      <- Sandover tfrag+tie geometry (18 MB, same as Build 4)
sdmc:/jakp0/village1.j3dt               <- NEW: the real textures (2.6 MB)
```

(The `jakp0` folder is the same one Build 4 used — copying over it is
fine, it just adds the one new file.)

Then: Homebrew Launcher → **JakP0-Build5** → run it.

## What you'll see

- Top screen: the Sandover flight, textured. Buildings with their real
  surfaces, terrain with its real sand/grass/rock, colours as baked.
- Bottom screen: live FPS / average ms / worst ms — and a new line,
  `textures : 667 (real, village1.j3dt)`. If that line says **CHECKER
  fallback**, the texture file didn't load (see below).
- It **auto-exits after 90 seconds** and writes its log. Or press
  START any time — the log is written either way.
- One honest note: frame rate may dip a little vs Build 4 — real
  textures cost more than one tiny checker did. The log tells us how
  much; that's part of what this build measures.

## The one thing your eyes can settle: the see-through textures

About a third of the textures carry transparency (leaves, grass
tufts, soft-edged detail sheets lying over the terrain). Those use a
format (ETC1A4) whose transparency half has **one byte-order detail
that converter docs describe but nobody has confirmed on real 3DS
hardware yet**. Colour is stored separately and is right either way —
only the transparency pattern is in question. Your eyes settle it in
one flight. Here's exactly what to look at:

**The big soft-detail sheets over the terrain** (the largest
transparency texture in the scene — texture #4 in the bundle,
256×128, graded/soft alpha, used by 12 draws covering ~52,000
triangles of the terrain layer — the grass/foliage-style detail that
sits on top of the ground):

- **CORRECT:** the detail fades in and out smoothly — soft, feathery
  edges; you can see the ground through the thin parts and the detail
  is solid where it should be solid. It looks like texture, not like
  a pattern.
- **BYTE-SWAPPED:** the colours still look right, but the
  see-through pattern is scrambled — blocky 4×4-ish squares of solid
  and see-through in the wrong places, speckled holes where the
  surface should be solid, solid chunks floating where it should fade
  out. It looks *glitchy in a tiled, blocky way*, not just soft.

**The long thin cutout strip** (texture #38, 128×16, hard on/off
transparency — the crispest test of the lot, ~600 triangles):

- **CORRECT:** a clean cutout — solid where it's solid, fully
  see-through where it's clear, sharp edges.
- **BYTE-SWAPPED:** the cutout pattern is shuffled — see-through
  notches in the middle of solid parts, solid squares hanging in the
  clear parts. Unmissable once you know to look.

**The building/prop texture** (texture #293, "environment-generic",
64×64, hard on/off transparency, on the buildings layer, ~4,400
triangles): same test on the tie layer — clean cutout edges =
correct; blocky scrambled solid/see-through patches = swapped.

**One more soft one** (texture #13, 128×128, graded alpha, ~1,100
terrain triangles): soft fade = correct; blocky speckle in the fade =
swapped.

**What to tell me:** just one line — "alpha looks right" or "alpha
looks scrambled/blocky". Either answer is a win: right means the
format is confirmed on hardware; scrambled means the texture lane
flips one byte order in the converter and every transparency texture
is fixed at once. Colour textures (the majority) are unaffected
either way.

## What I need back

Just the log file: **`sdmc:/jakp0-s2-log.txt`** — drop it in chat, no
caption needed. Line 1 is the build number. Line 2 should say
**`bundle_textures=667`** — that's how we know from the log alone that
the real textures were live for the whole run.

## If it misbehaves

- Log says **`bundle_textures=0`** (or the bottom screen says CHECKER
  fallback) → the texture file wasn't found; check `village1.j3dt`
  is inside the `jakp0` folder at the SD root. That's a setup issue,
  **not** the alpha question — the flight still runs, just in
  checkerboard like Build 4.
- Bottom screen says `synthetic` → the geometry file wasn't found;
  check the whole `jakp0` folder is at the SD root (not nested).
- Black screen / crash → tell me roughly when, and send a photo of
  the bottom screen if you can (as with Build 4, a hard crash can
  leave the SD log empty — the bottom screen is the backup evidence).
