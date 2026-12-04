# JakP0 Build 16 — test card

**What this is:** two things you asked for, in two runs.

**Run 1 — Sandover with corrected geometry.** The shipped Sandover
bundle had a silent data bug: one giant structure draw (79,672 tris
of the village's instanced rock/platform geometry) overflowed its
16-bit indices, so **25,862 of its triangles — a third of that draw —
were rendering scrambled** (wrong verts, plausible-looking mush).
The re-issued bundle is census-proven to contain exactly the
intended triangles, nothing else changed. Same cast, same flight as
Build 14 — geometry is the only difference.

**Run 2 — Rock Village, populated.** Build 15's empty village was
the "not everything was there" build. Now its people are in: the
sage and Keira and the flutflut bird at the blue hut, a second Keira
down at the levitator, the warrior and the gambler mid-village, the
geologist out west, the oracle statue, and the sharkey offshore —
9 characters at their real spots playing their real idle clips. The
geometry is the re-issued bundle here too (three of its chunks had
the same overflow: the two big structure draws and the whole
elevated foliage/canopy layer).

## Install (~2 min)

1. Unzip `jakp0-build16-sdcard.zip` to the SD card root (carries
   `3ds/JakP0-Build16.3dsx` and the `jakp0/` data folder).
2. Launch **JakP0-Build16** — this is RUN 1 (Sandover). It auto-runs
   90 s and exits, or press START to end early.
3. Copy `sdmc:/jakp0-s2-log.txt` off the card (or rename it on the
   card to `jakp0-s2-log-v1.txt`) — run 2 overwrites it.
4. In `jakp0/`, rename `config-village2.txt` to `config.txt`
   (replacing run 1's config), relaunch **JakP0-Build16** — RUN 2
   (Rock Village). Same 90 s auto-run.
5. Send back both logs.

## Run 1 — what you should see (Sandover)

The Build 14 village flight, same cast in the same places — but the
structure geometry should read **coherent** where it used to mush:
look across the **beach/shore side**, the **east side** of the
village, and the **elevated ground and cliffs** (that's where the
corrupt draw lives — it's one instanced family spread over the whole
village, not one building). 

Eyes asks:
- Beach / east side / cliffs: clean structure geometry now, or still
  scrambled-looking patches anywhere? If scrambled, where?
- Everything else should be Build 14 as you know it — flag anything
  that looks *worse*.

## Run 2 — what you should see (Rock Village)

A slow 75 s wide orbit of the whole village — with people in it
this time. Compare against your Build 15 verdict ("colours starting
to be right but not everything was there"):

Eyes asks:
- **Completeness:** does the village feel populated now? You should
  catch figures at the blue hut (north end), mid-village, and out
  west as the orbit passes. Anyone floating, buried, upside-down, or
  giant? (The blue-hut sage is the trap to watch — at the wrong
  treatment he'd be 1.5× too tall, ~4.5 m.)
- **Colours:** vs the Build 15 baseline — more of it right? And
  where does it still look wrong (which building / surface / area)?
  "Not everything was there" is the thing we're chasing down, so
  naming the remaining gaps is the most useful verdict you can give.
- **Foliage:** the canopy layer overhead was one of the corrupt
  chunks — smooth/feathery leaf edges (correct) or blocky 4×4
  speckle (the eternal alpha question)?
- The sharkey out in the water pops a little every ~2 seconds —
  that's its real clip not looping cleanly (in the data, not a port
  bug). The oracle statue doesn't move at all — its only "clip" is
  a single frozen frame; there is nothing to play.

## Log verdict lines (Ghost checks these)

Run 1: banner `JakP0-Build 16`; `chunks=17` (was 16) with
`tris=508695`; 13 merc lines; FINAL total vs Build 14's 53.61 ms.
Run 2: banner `JakP0-Build 16`; `chunks=18` (was 17) with
`tris=590437`; `FINAL texcache ... loads` ≈737, purges 0;
**9 merc lines** (sage-bluehut, assistant-village2 ×2,
flutflut-bluehut, warrior, gambler, geologist, oracle, sharkey)
with per-character skin/anim costs.
