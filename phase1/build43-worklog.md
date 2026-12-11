# Build 43 worklog — the B42 A/B patch-bug fix + the TEXUP witness

Dec 6, 2026. Tree `phase1/spike2-b43` (copy of spike2-b42). AI-assisted.

## 1. The A/B bug

B42's `probeLoad` split put `probe_count = 0` at the top of
`probeLoadOne`, so the second bundle (the RGBA8 twins) restarted the
index and overwrote the ETC1 panels' slots. The hardware log shows the
signature plainly (`bundle … 0 panels`, `armed count=16`, 192 rgba8 FB
lines and zero etc1).

Fix: the reset moved to `probeLoad` (once, before both calls) and the
record loop bounds against `PROBE_MAX_TEX`. The per-bundle log prints
the bundle's own record count. Verified in the B43 hardware log: both
bundles report 16, `armed count=32`, and the FB block now reads the
ETC1 set (etc1=48 lines) as well as the twins.

## 2. The TEXUP sampler-state witness (found in the B43 log)

Same lineage loss as the flushes: B34's `param=`/`maxlvl=` fields on
the TEXUP census were dropped by the same PROPER merges (0 in b43
before this item; present in b34/b36). Restored on both census paths —
the inline loader line and the texcache callback (whose signature
gained `tex_param`/`tex_max_level`, filled from the live texture
object after the upload). This matters for the colour lane: with the
ETC1 set now measured, the next question is what sampler state the
ETC1 installs carry, and that is exactly what the witness records.

## 3. Ship

Version 43.0.0, parse-back verified (TID 0004000004A4D000). Gate
ALL-PASS on the final tree. SD unchanged from B42
(`probe-rgba8.j3dt` already on the card). Card:
`builds/TEST-CARD-BUILD43.md`. The shipped CIA is the rebuild carrying
both items (SHA1 c1d9f6a0…).

## 4. B43 hardware verdict (Dec 6, 2026)

Run 1 (SHA1 5ac46195, the A/B fix only) verified the index fix but
produced no `param=`/`maxlvl=` witness; the read is filed in
`hardware-verdict-build5.md`. A second run on this build carries the
witness.

## 5. Second run + the layout bugs it exposed (Build 43b, same stamp)

The second hardware log (SHA1 14D58866, the TEXUP-witness build; PROPER
ALL-PASS, EXIT clean) repeated the split exactly (ETC1 clear% 52.5 at
1x vs twins 8.8; both arms identical). Two probe LAYOUT bugs of mine
came out of the numbers:

1. **Grid A was 8 rows x 32 px = 256 px on a 240 px screen** — the
   bottom rows (checker, barsalpha, and every twin) ran off the
   display, so the twin evidence came from rows that were partly
   absent and the last panels read clear by construction.
2. **Grid C was drawn at x = 216 + (i%4)*16**, i.e. unconditionally
   four columns wide, while its VBO only holds 16 quads — the draw
   offsets never lined up with the grid it claims to show.

Rebuilt layout (both in the VBO builder and the sampler table):
- Grid A: 32x16 cells at (72,8), 2 px x-gap, all 8 rows inside 152 px.
- Grids B and C: two stacked 4x4 blocks each — ETC1 set left, the
  RGBA8 twins right — so both sets are visible at every scale and the
  sampler has a real two-block origin rule.
- Cell sample points stay the five-point pattern on grid A; the tiny
  B/C cells use their centre.

Also confirmed in this run: the TEXUP witness still did not print
(`param=` 0 of 1,641 lines) because the run's CIA predates item 2
(5ac46195 / the first rebuild), and the second rebuild (c1d9f6a0)
carries it. The layout-fixed ship is the THIRD rebuild of the stamp
(SHA1 390ec4fd…); the gate is ALL-PASS on it.

Ship status of this stamp, in order: 5ac46195 (A/B index fix only),
c1d9f6a0 (+ TEXUP witness), **390ec4fd (final: + layout rebuild)**.
