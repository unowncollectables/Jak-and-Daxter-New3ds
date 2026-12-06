# AGENTS.md — Jak and Daxter New 3DS port

## Rules (non-negotiable)
- **BYO-ISO.** Never commit or ship disc data or anything derived
  from it (ISO, CGO/DGO, extracted levels/art, `.bin/.j3d*` files,
  decompiler output). Run `scripts/clean-guard.sh` before every
  commit.
- **Numbered builds.** One variable per build. Copy the last shipped
  tree to a new `phase1/spike2-bNN`; never edit a shipped tree. Bump
  BUILD_NUM in all three places (see `docs/LOCAL-SETUP.md` §4). The
  title ID `0004000004A4D000` and `jak-178.rsf` are frozen.
- **Delivery.** Ship only the CIA (`builds/JakP0-BuildNN.cia` + SHA1)
  plus a plain-English test card (`builds/TEST-CARD-BUILDNN.md`:
  install with FBI, menu pick, send log). Ship an SD zip only if an SD
  file changed, and then only the changed files.
- **The hardware log is the verdict.** Azahar/qemu are not verdicts.
  Nate only installs, picks a menu entry and sends the log. **No
  retests**: start the follow-ups yourself.
- **Nate approves merges.** Work on branches and open PRs; never merge
  or push to `main` yourself.
- Before shipping, the host gate must be ALL-PASS (missing evidence
  counts as a fail), the `nm -S` drift check vs the previous build
  must show no library drift, and the CIA parse-back must show the
  right version and title ID.

## Where things live
- Windows source at `E:\cursor things\Jak-and-Daxter-New3ds`. Builds
  run in WSL through `scripts\*.ps1`, which call `scripts/*.sh`. The
  toolchain and outputs are in WSL `~/jak-toolchain`.
- `phase1/spike2-b40/` is the current tree (Build 40, PROPER-3).
  `phase1/spike2-b37/` is Build 39 (PROPER-2).
- `tools/opengoal/` holds the ARMv6 goalc patch + the pinned upstream
  commit. `tools/rung3/` holds the engine/math inventory and
  corpus-generation scripts. `tools/ctru/COMMITS.txt` pins
  libctru/citro3d.
- `phase1/phase1-status.md` is the state at a glance.
  `phase1/hardware-verdict-build5.md` holds all hardware verdicts.
  `phase1/buildNN-worklog.md` are the worklogs (the latest is
  `build40-worklog.md`, with the rung-3 gap inventory = next work).
- `programme-support/` holds the bug-class registry and UI spec.
