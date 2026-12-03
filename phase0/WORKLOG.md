# Jak 1 → New 3DS — Phase 0 worklog

Project root for Phase 0 groundwork (Dec 3, 2026). Nate's ISO:
`~/workspace/user-data/jak/jak1.iso` (USA Rev 1, 1,460,305,920 B,
byte-verified against his Drive copy).

## Status

- [x] ISO file tree staged into the OpenGOAL clone's `iso_data/jak1/`
      (338 files, 1,458,851,106 B unpacked; `SCUS_971.24` + `SYSTEM.CNF`
      present — the reference NTSC-U black-label pressing, SCUS-97124).
- [x] Decompiler/extractor binaries built from the Round 2 FastBuild
      tree — DONE (walls: cubeb sndio/pulse cached checks cleared
      after the VM replacement ate the dev headers; CMake repointed
      at round2 tools ninja/nasm; binaries must sit under a path
      containing "jak-project").
- [x] Extractor run (task7 §3 checklist) → `extractor-run.md`
      C-1 PASS (serial SCUS-97124). All 25 FR3s + census in
      `extracted/`. "unknown" kB = uncategorized textures (verified
      against exact counts). Frame load measured by simulation
      (`tools/fr3_framesim.cpp`): Sandover = 95 mean / 242 worst
      coalesced draw calls at geo0.
- [x] Gate re-grade → `extractor-run.md` §re-grade:
      60 Sandover ~45% → ~60%; 60 whole-game ~20% → ~15%
      (lavatube is 2.4× village1); locked 30 ~85% → ~90%.
- [x] Spike 2 skeleton fed real data → `spike2/` — JakP0-Build 2:
      converter (`tools/fr3_to_j3d.cpp`) carries village1 tfrag
      geo0+geo2 through chunked (16-bit index) J3DL bundles; the
      skeleton loads them and flies the 75 s route; `repeat=`
      submission probe. WALL: tie/shrub/merc and real textures not
      converted yet (tfrag only) — see extractor-run.md.
- [x] Test card draft for Nate → `TEST-CARD.md` (+ ready-to-copy
      `sdcard/` package: .3dsx + jakp0/ data folder).

## Tools (kept in `tools/`)

- `fr3_inspect.cpp` — exact FR3 census (draws/visgroups/runs/tris/
  verts/textures), parses with upstream's own tfrag3 code.
- `fr3_framesim.cpp` — frustum frame-load simulation over real
  geometry (per-visgroup spheres from their own vertices).
- `fr3_to_j3d.cpp` — the Build 2 converter (tfrag → J3DL v2).

## Delivery format (Nate, Dec 3, 2026)

For this project Ghost supplies finished installable builds directly
(.cia preferred; .3dsx acceptable at skeleton stage with the reason
noted) plus a plain-language SD data-folder layout and two-minute
install steps. Nate never builds anything himself for this project.

## Layout

- `extracted/` — data products derived from Nate's own disc (FR3 files,
  census tables). Workspace only; never committed to any public repo.
- `extractor-run.md` — the C-1…C-9 checklist results.
- `spike2/` — Spike 2 skeleton work against real data.
- `TEST-CARD.md` — the hardware test card draft for Nate.
