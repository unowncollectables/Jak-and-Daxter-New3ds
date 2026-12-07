# Build 54 worklog — real game boot, B45 menus frozen

Dec 6, 2026. Tree `phase1/spike2-b54` (copy of `spike2-b45`).
Builds 51–53 (GPU bottom target / far plane / console strip) are
abandoned. Nate's steer: leave the Build 45 menus alone; stop the
Walk Sandover test-menu chase; get the normal game's title and boot.

## What changed
- Bottom UI is bit-identical to Build 45 (CPU paint + one bottom
  swap). No `bottomUiGpu*`, no dual-swap, no console rewrite.
- New `gameBoot()`: OpenGOAL DiskBoot ladder on device.
  Probe `sdmc:/jak3ds/KERNEL.CGO`, `GAME.CGO`, `TITLE.DGO`; read
  DGO headers; `gk_init` + top-level; log the stop reason.
- Launch runs `gameBoot` first. Selector still exists after that;
  first item is "Start game"; Walk/flights/PROPER are marked debug.
- Far plane is Build 45's (900 m). No sky stretch from 52.

## Why this is not the title screen yet
Retail boot is: InitMachine → link KERNEL → link GAME.CGO → call
GOAL `play` → `display-loop` → `title-start`. gk-lite can host the
EE block and the compiled math slice. It does not yet have
`load_and_link_dgo_from_c`. The SD card today has converted harness
bundles only; `iso_data/jak1` in the toolchain is empty. Title art
lives past the linker + `play`.

## Next
1. Nate extracts the ISO with OpenGOAL (BYO) so GAME.CGO / KERNEL.CGO
   exist on the SD.
2. Port the OpenGOAL DGO linker into gk-lite / the harness.
3. Call `play` and bring up `title-start`.

## Ship
- Gate: ALL-PASS
- CIA: `builds/JakP0-Build54.cia`
- SHA1: `f544f4677abc9b7682f4c8ff2b686662e9d47986`
- tmd 54.0.0, TID `0004000004A4D000`
