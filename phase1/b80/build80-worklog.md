# Build 80 worklog: the live loop on the boot path

## Hardware verdict for Build 79 (Nathan's log, 2026-12-09)
- The game boots, links KERNEL, GAME and TITLE, and fully links VI1
  (43/43 data objects typed) and INT (7/7).
- gameBoot then stops after the DGO loads. Its verdict line says
  "play + display-loop linked; neither called".
- B79's play, dispatch and live loop sat in `properProof` (the PROPER menu
  entry), which the boot path never reaches. The witness shows
  `frames=0 draws=0` for the whole run, so the top screen stayed black.
  The second run in the log is the menu's Start Game, which runs the same
  gameBoot.

## Fix
- `gameStartAndShow()` runs at the end of gameBoot: `gk_threads_late`,
  display process, `(play #f #f)`, then the live loop.
- The GAME.CGO font load moved out of the loop start to frame 120
  (`liveLoadFont`). If it crashes on hardware, the text has already been on
  screen as a bar for two seconds and the log says where it stopped. The
  level arena is reset first, since GAME.CGO doesn't fit after VI1+INT.

## Verification before shipping
- **Device compile:** the devkitARM image (`devkitpro/devkitarm` via the
  mirror.gcr.io registry mirror; pkg.devkitpro.org and Docker Hub are
  blocked or rate-limited from the cloud) builds `spike2-b80.3dsx`
  (`make NO_SMDH=1`; the icon png isn't in the repo). This is a compile
  check only: the shipped CIA still comes from the pinned toolchain.
- **Boot-path gate** (`-DGATE_BOOTPATH`): hostgate goes straight from
  top-level to play, as the device boot does, skipping the PROPER checks.
  Output: `phase1/b80/qemu-hostgate-b80-bootpath.out`.
  - `PLAY returned 0x0`, 60 dispatch frames
  - the game's text at (32,24)-(169,33)
  - `lit-in-text-box=672`
  - `GS79 summary ... PASS`
  - The evidence_missing count there is the skipped PROPER lines.
- **Full gate:** ALL-PASS (`phase1/b80/qemu-hostgate-b80.out`).
- Lesson: a stale `gkslice.s` (copied before the corpus gained
  `gk-b79-font-setup`) crashed top-level on a null function. Always
  regenerate the slice with hostgate.sh before any device build.

## Next
Title screen and menu: ARM build of the title level's code, plus TITLE.DGO
art and text.
