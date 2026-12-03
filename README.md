# Jak and Daxter for New 3DS

A native New Nintendo 3DS port of **Jak and Daxter: The Precursor Legacy**
(PS2), built on the OpenGOAL decompilation. This is the heroic one of the
three ports: a from-scratch ARM11 backend for the GOAL compiler and a
from-scratch citro3d renderer, against a hard bar — the PS2 original runs
at 60 fps, and this port counts as "as good as the original" only if it
gets there too.

## BYO data — no game data in this repo, ever

This repository contains **code and documents only**. No game data is
committed, shipped, or distributed here — no disc images, and nothing
extracted from one: no geometry, textures, audio, or text from the game.

To play, you supply an image of **your own legally obtained PS2 disc**
(the NTSC-U release, SCUS-97124, is the reference pressing). Extraction
happens at build/install time from your image, on your side — the same
bring-your-own-data pattern as the OpenGOAL project itself.

## Status: Phase 0 (Dec 3, 2026)

Phase 0 asks two questions cheaply: can GOAL code become fast ARM11 code,
and can Sandover Village render at 60 fps at 400×240 on a real New 3DS?

- **Extractor run complete.** The OpenGOAL toolchain ran against the
  reference disc image and produced the full level census. Sandover
  (village1) in numbers: 667 textures (~11 MB), terrain layer 64,404 tris
  at full detail, and — the discovery that moved the odds — visible
  geometry coalesces into far fewer draw calls than the raw counts
  suggest (~95 in a typical view, 242 worst). Record:
  `phase0/extractor-run.md`.
- **Spike 2 (renderer) measured on hardware (Dec 3, 2026).** Build 2 flies
  a ~75-second route over the real Sandover terrain (terrain layer only,
  checker stand-in texture — the buildings/bushes/character layers are not
  converted yet) and logs frame rates. Nate's hardware verdicts:
  - repeat=1 (terrain as-is): **~59 fps average** (16.91 ms; worst frame
    33.46 ms — one periodic dropped frame is the entire gap to locked 60)
  - repeat=3 (full-scene submission stand-in): **~44 fps average**
  - repeat=6 (deliberate overload): ~22.5 fps, degrades without collapsing

  Full record: `phase0/hardware-verdict-build2.md`. Test card:
  `phase0/TEST-CARD.md`.
- **Gate re-grade on real data:** Sandover-class scenes at locked 60 now
  rated ~60% (up from ~45%); whole-game 60 ~15% (the tail is heavier than
  Sandover — the lava tube carries 2.4× its geometry, the citadel 35 MB of
  textures, so texture streaming is a Phase 1 design item); locked 30 ~90%.
  Per Nate's gate, a solid-30 outcome is a stop-and-decide point, not a
  pass — 60 remains the bar.

## What's here

- `docs/phase0-scope.md` — the Phase 0 spike scope (compiler spike +
  Sandover renderer spike).
- `research/` — two rounds of deep-research dossiers (compiler routes,
  vector-math benchmarks, renderer data, 60 fps analysis, citro3d notes,
  and the gap hunt).
- `phase0/` — the work log, the extractor run record, the FR3 inspection /
  frame-simulation / conversion tools (`phase0/tools/`, source only), the
  Spike 2 skeleton source (`phase0/spike2/`), the test card, and the
  hardware verdicts.

## Upstream

The decompilation is not vendored in this repo:

- [open-goal/jak-project](https://github.com/open-goal/jak-project) — the
  OpenGOAL decompilation and toolchain this port's compiler work builds on.

## Licence

This repo's own port code, tools, and documents are Nate's project work.
The upstream OpenGOAL project (jak-project) is MIT-licensed; code derived
from it carries that licence's terms, and this repo will carry the
corresponding licence text alongside any such code when it lands. No
licence here grants any rights to Jak and Daxter game data, which remains
Sony/Naughty Dog's and is never distributed here.
