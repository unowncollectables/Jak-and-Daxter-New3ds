# JakP0 Build 20 — test card

**What this is:** the Rock Village cast fix, and nothing else new.
Build 19's data was always complete — the village2 cast loaded only
5 of 9 on hardware because `loadMercFor()` ran out of **linear
memory** mid-cast (village2 residency ≈31.8 MB against the 32 MiB
linear heap; warrior was the first character that didn't fit, and a
leak in the old failure branches then shrank the pool further for
everyone after him). Full investigation:
`phase1/village2/fallback-investigation.md`.

Build 20 changes, harness binary only (data side byte-identical to
Build 19, ETC1A4-corrected bundles included):

- **Linear heap 32 → 48 MiB** (post-build header patch, verified in
  the shipped .3dsx: `__linear_heap_size = 50,331,648`).
- **`merc LOADFAIL` stage logging** — any future drop names its
  exact failure branch in the log.
- **Leak plugs** in `loadMercFor()`'s failure branches.

## ⚠️ The boot check comes first

The 48 MiB heap is the one flagged risk: total heap commitment is
now 72 MiB (inside the New 3DS's 256 MB, but if your loader setup
refuses the larger linear heap, **Build 20 fails visibly at boot** —
black screen / immediate exit before the selector). That outcome is
**data, not disaster**: report it as-is ("didn't boot") and Ghost
falls back to the unpatched binary. If the selector appears, the
heap was granted and the rest of the card applies.

## Install (~2 min)

1. Unzip `jakp0-build20-sdcard.zip` to the SD card root (carries
   `3ds/JakP0-Build20.3dsx` and the `jakp0/` data folder — same
   layout as Build 19, ~174 MB unpacked).
2. Launch **JakP0-Build20**. ONE config.txt, never touched — except
   the Lavatube A/B in section C, which asks for ONE edit, spelled
   out there (carried over from the Build 19 card, still untested).

## The test (~6-8 min, one launch, sections skippable)

### A. Rock Village — the fix's verdict (~2 min, DO THIS FIRST)

1. Selector → **Rock Village**.
2. Load bar **Characters** stage: watch the count. The log is the
   real verdict (below), but the stage should run the full cast.
3. Fly it. Eyes: the four who were missing should now be standing
   in the village — **warrior, gambler, geologist**, and
   **sharkey** out at his sea-surface spot — alongside sage-bluehut,
   both Keiras, flutflut and the oracle from Build 19. Anyone still
   missing, doubled, or stiff in bind pose — name who.
4. **Exit the level cleanly** (START back to the selector): the
   flight should close with its FINAL line and texcache counters —
   Build 19's village2 flight never got a clean recorded exit, so
   this closes that gap too.

### B. The Citadel (~2 min — still untested from Build 19)

1. Selector → **The Citadel**.
2. Load bar **Characters** stage: **14/14** (5 Babaks, Keira,
   4 cages, 4 sages).
3. Fly it. Eyes: Babaks standing ON the ground; each sage **inside**
   his hanging cage at the right size — **stare at the green sage**
   (he carries the 1.5× Samos trap; if the treatment missed he's
   half again too big for his cage); Keira upright at the exit by
   the warpgate.

### C. Lavatube + the culling A/B (~3 min — still untested)

1. START → selector → **Lavatube**. Load bar: **Characters 5/5**.
2. Fly it. Eyes: **Keira at the start** — upright, normal size, on
   the ground at the tube entrance. Then the **energy-hub
   set-piece** further in: hub and base as one structure, two doors
   in their frames. The doors stand still in bind pose ON PURPOSE
   (their animation is a one-shot the game triggers, not a loop).
3. **The A/B:** exit the build. Edit `jakp0/config.txt`: add the
   line `cull=0`. Relaunch, fly Lavatube again (~40 s is plenty).
   Then delete the line (or set `cull=1`) to restore defaults.
   - Flight 1 (no edit, shipped default) = culling ON.
   - Flight 2 (`cull=0`) = culling OFF.
   - Ghost compares the two FINAL lines: `total_AVG` and
     `drawn_tris_avg`. Host bench predicts culling draws **54.1%**
     of the tris. Your eyes: does the cull=0 flight feel heavier?
     Anything pop or vanish at the edges in the cull=1 flight?

### D. Sandover — foliage alpha + skinning eyes (~1 min)

1. START → selector → **Sandover Village**.
2. **ETC1A4 — the seven-times-asked question:** foliage fades and
   cutout edges (leaves, shrubbery, grass fringes). With the
   corrected bundles (in this package since Build 19, still not
   eyes-confirmed) they should be **smooth and clean**, not blocky
   or permuted. Your eyes close this one.
3. **Skinning:** watch the BACKGROUND villagers. Their idle motion
   updates at half rate — does it read as stepping on the far
   characters, or is it unnoticeable? Heroes (Jak/Daxter/Samos)
   should stay smooth.

## Log back

Send the ONE log: `sdmc:/jakp0-s2-log.txt` — all flights from the
launch(es) land in that one file (the A/B's second launch appends
its own banner; Ghost separates flights by banner).

## Log verdict lines (Ghost checks these)

- Banner `JakP0-Build 20`; `selector levels found=4`.
- **Village2 cast: 9/9 `merc model=` lines, ZERO `merc FALLBACK`,
  ZERO `merc LOADFAIL`** — the fix's verdict. (If a LOADFAIL does
  appear, it names the stage — send the log, the branch is
  convicted without another investigation round.)
- Village2 flight closes with FINAL + texcache lines (clean exit).
- Citadel: Characters **14/14**; lavatube: Characters **5/5**.
- Lavatube FINALs: flight 1 `cull=on`, flight 2 `cull=off`, both
  `total_AVG`s and `drawn_tris_avg`s for the A/B.
- Per-character FINAL lines with the skinning sub-timers
  (`sub_tq/sub_walk/sub_fold/sub_bucket/sub_flush`, `skip_pose`,
  `skip_rate`, `rate_div`, `b1_unit`).
- Texcache FINAL line per level.
