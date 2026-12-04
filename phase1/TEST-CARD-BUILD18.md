# JakP0 Build 18 — test card

**What this is:** the Citadel gets its cast. Build 17's first flight
of the Citadel was an empty shell; now the people are home:

- **5 Babaks** standing on the ground where the game puts them.
- **Keira** (the assistant) at the exit, by the warpgate.
- **The four sages in their cages** — blue, red, yellow, green —
  hanging where the game hangs them, swaying with their cages.

Everything else is Build 17 unchanged: the level selector, the
loading bar, all four levels, both villages exactly as they were.
**Lavatube still has no cast** — it's the only level left without
people; that's a named gap, not an oversight.

## Install (~2 min)

1. Unzip `jakp0-build18-sdcard.zip` to the SD card root (carries
   `3ds/JakP0-Build18.3dsx` and the `jakp0/` data folder — all four
   levels plus the new Citadel cast files, ~172 MB unpacked).
2. Launch **JakP0-Build18**. Same deal as 17: ONE config.txt, never
   touched.

## The test (~4-5 min, one launch)

1. **Selector:** pick **The Citadel** (A).
2. **Watch the load:** the bar should now run a **Characters** stage
   for the Citadel too — 14 characters loading (5 Babaks, Keira,
   4 cages, 4 sages). In Build 17 the Citadel had no Characters
   stage at all.
3. **Fly the Citadel** and look for the cast (eyes asks below).
   START → selector, then START once more to exit.
4. Send back the ONE log: `sdmc:/jakp0-s2-log.txt`.

## Eyes asks

- **Babaks:** five of them, down on the ground — standing on it, not
  floating above it or sunk into it? (They're the four-legged
  creatures; one of them may sit slightly off its ground — a prop
  under him isn't in our geometry yet — if so, which one / how far
  off?)
- **The sages in their cages:** each sage should be **inside** his
  hanging cage, at the right size. **The green sage is the one to
  stare at** — his animation carries the same 1.5× trap Samos had;
  if the fix missed, he'll look half again too big for his cage.
  The other three ride along as the control group.
- **Keira:** upright at the exit by the warpgate, normal size,
  facing the room — not flipped, not buried.
- **Anyone missing, doubled, or in bind pose** (T-pose / stiff)?
  A character whose clip failed to load renders stiff — name who.
- Rides along as always: foliage smooth or blocky — the ETC1A4
  alpha question is still open and your eyes are still the verdict.

## Log verdict lines (Ghost checks these)

- Banner `JakP0-Build 18`; `selector levels found=4`.
- `SELECT level=citadel` (or the citadel row's name as printed);
  `LOADPROGRESS` Characters reaching **14/14** for the Citadel.
- Citadel flight: config line (citadel chunks=17 / tris=666996),
  merc lines for the citadel cast (14 characters), FINAL frame
  totals, and the texcache FINAL line.
