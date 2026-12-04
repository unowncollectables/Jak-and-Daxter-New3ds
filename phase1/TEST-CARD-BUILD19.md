# JakP0 Build 19 — test card

**What this is:** the night-shift harvest build. Everything the
night produced, in one launch:

- **The Citadel gets its cast** (from Build 18 — if you already ran
  18, section A is a re-check, skip it).
- **Lavatube gets its cast AND its frame-cost road:** Keira at the
  tube entrance, the energy-hub set-piece, and spatial-cell
  culling that should draw only ~54% of the tube's triangles.
- **Skinning round 2 in Sandover:** background characters now
  update at half rate (heroes stay full rate), unchanged poses are
  skipped bit-exactly, and there's a faster bucket-1 path.
- **The ETC1A4 texture fix:** the corrected texture bundles ship in
  this package — foliage fades/cutouts should finally be smooth.

## Install (~2 min)

1. Unzip `jakp0-build19-sdcard.zip` to the SD card root (carries
   `3ds/JakP0-Build19.3dsx` and the `jakp0/` data folder — all
   four levels plus the Citadel and Lavatube cast files,
   ~174 MB unpacked).
2. Launch **JakP0-Build19**. Same deal as always: ONE config.txt,
   never touched — except section B, which asks for ONE edit,
   spelled out there.

## The test (~6-8 min, one launch, sections skippable)

### A. The Citadel (~2 min — skippable if Build 18 already ran)

1. Selector → **The Citadel**.
2. Load bar should run a **Characters** stage: **14/14**
   (5 Babaks, Keira, 4 cages, 4 sages).
3. Fly it. Eyes: Babaks standing ON the ground; each sage **inside**
   his hanging cage at the right size — **stare at the green sage**
   (he carries the 1.5× Samos trap; if the fix missed he's half
   again too big for his cage); Keira upright at the exit by the
   warpgate. Anyone missing, doubled, or stiff in bind pose — name
   who.

### B. Lavatube + the culling A/B (~3 min)

1. START → selector → **Lavatube**. Load bar: **Characters 5/5**.
2. Fly it. Eyes: **Keira at the start** — upright, normal size,
   standing on the ground at the tube entrance (not flipped, not
   buried). Then the **energy-hub set-piece** further in: the hub
   and its base in place as one structure, two doors in their
   frames. The doors stand still in bind pose ON PURPOSE (their
   animation is a one-shot open/close the game triggers, not a
   loop) — still is correct for them.
3. **The A/B:** exit the build. Edit `jakp0/config.txt`: add the
   line `cull=0`. Relaunch, fly Lavatube again (~40 s is plenty).
   Then delete the line (or set `cull=1`) so the card is back to
   shipped defaults.
   - Flight 1 (no edit, shipped default) = culling ON.
   - Flight 2 (`cull=0`) = culling OFF.
   - Ghost compares the two FINAL lines: `total_AVG` (frame cost)
     and `drawn_tris_avg`. Host bench predicts culling draws
     **54.1%** of the tris. Your eyes: does the cull=0 flight feel
     heavier? Does anything visibly pop or vanish at the edges in
     the cull=1 flight?

### C. Sandover — skinning + the texture fix (~2 min)

1. START → selector → **Sandover Village**.
2. **Skinning:** watch the BACKGROUND villagers (not Jak/Daxter/
   Samos). Their idle motion now updates at half rate — does it
   read as ~10-13 Hz stepping on the far characters, or is it
   unnoticeable in practice? Heroes should stay smooth.
3. **ETC1A4 — the seven-times-asked question:** foliage fades and
   cutout edges (leaves, shrubbery, grass fringes). With the
   corrected bundles they should now be **smooth and clean**, not
   blocky/permuted. This is the proven host-side fix; your eyes
   are the hardware confirmation that closes it.

## Log back

Send the ONE log: `sdmc:/jakp0-s2-log.txt` — all flights from the
launch(es) land in that one file (the A/B's second launch appends
its own banner; Ghost separates the flights by banner).

## Log verdict lines (Ghost checks these)

- Banner `JakP0-Build 19`; `selector levels found=4`.
- Citadel: Characters **14/14**; lavatube: Characters **5/5**.
- Lavatube FINALs: flight 1 `cull=on` with `drawn_tris_avg` /
  `drawn_draws_avg`; flight 2 `cull=off` — plus both `total_AVG`s
  for the A/B.
- Per-character FINAL lines with `sub_tq/sub_walk/sub_fold/
  sub_bucket/sub_flush`, `skip_pose`, `skip_rate`, `rate_div`,
  `b1_unit` (the skinning decomposition — first hardware pricing).
- Texcache FINAL line per level.
