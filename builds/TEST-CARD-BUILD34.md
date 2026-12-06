# JAK AND DAXTER — Build 34 test

**Your turn.** One install, one launch. (Numbering
note: 33 on this title is PROPER-0, the GOAL-kernel
proof — separate card, separate run. This is the
colour build, stamped **34.0.0** so the two never
collide in FBI.)

Build 34 is Build 32 whole — loads stay fixed
(village 16.2 s, lavatube 11.4 s) — with the colour
lane worked end to end. What the investigation
found, plainly:

- **The install paths were NOT leaving different
  sampler state.** A host state-dump ran every
  install path (preload / streamed / texcache /
  cast) over the real textures field by field:
  identical filters, wrap, and mip state everywhere,
  and the cast's textures get exactly the world's
  state. That suspect is acquitted — the state table
  is in the worklog.
- **What WAS missing, in every path: the flush.**
  The CPU copies texture bytes into memory and the
  GPU sampler reads them — and no installer ever
  flushed the data cache in between, while the same
  code flushes every geometry buffer it writes.
  SELF's 16/16 readback is CPU-side, so it could
  never see the gap. Every upload now completes
  with the flush. **This is the build's bet: watch
  the ground.**
- Two bookkeeping fixes ride along: the mipmap
  filter now keys on the chain that actually copied
  (one path keyed on the record's claim), and
  maxLevel can never advertise a level that wasn't
  uploaded. `TEXUP` lines now print the installed
  state (`param=`/`maxlvl=`) as the receipt.
- **The probe visit calibrates itself now.** B32's
  framebuffer samples never landed on the panels
  (every solid read the same value — the portrait
  mapping was never proven). Each visit now first
  draws a known full-screen pattern and scores 8
  candidate mappings against it (`FBMAP` lines);
  the panel samples that follow use the proven one.
  This run's FB read is the first trustworthy one —
  it settles mip-chain vs base-level for the probe.

## The package

Extract `jakp0-build34-sdcard.zip` to the SD root.
Install `JakP0-Build34.cia` with FBI — same title
(0x4A4D0 / CTR-P-JAK1), version **34.0.0**, it
overwrites. Launch **JakP0**. No config edits.

What changed on the card vs B32: only the CIA, the
.3dsx, and `config.txt`. Every data bundle is
byte-identical to B32's.

## The run

1. **Sandover Village — WALK** (the headline leg).
   Walk a few minutes: through the village, out
   toward the far side. **Eyes on the ground and
   the shrubs: warm sand and green, or still the
   bright icy blue? Dark shards still on the
   ground / in the tree crowns?** Jak himself was
   already palette-correct in B32 — it's the world
   we're asking about. The probe visit fires on its
   own early in the walk — let it finish (pattern
   flash first, then panels, two arms; it restores
   everything itself; B dismisses early). Coverage
   line should now read `chunks=16/17 void=1` —
   chunk 13 was never a hole (it's merged into a
   sibling at distance detail; the log's new
   `VSVOID` line names it).
2. **Lavatube — FLY** (still owed from B32's card:
   its log tail was lost). A complete flight this
   time — entry, a full run of the tube, and exit
   with START so the log closes with its FINAL and
   `LOGWRITER stop` lines (the direct sync_timeouts
   read is still owed; expect 0).
3. **Citadel — FLY** (also still owed). Entry
   against the ≤ 45 s budget, and the sliced LOD
   swaps in flight — brief holes in a swapped tree
   for a few frames instead of a freeze.

Eyes in passing, only if they cross you: foliage
alpha (an old open question), walk steering feel.

Send the log (`sdmc:/jak3ds/jakp0-s2-log.txt`) when
you're done, as usual.
