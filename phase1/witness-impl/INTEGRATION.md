# Jak — Witness adoption: INTEGRATION (landing procedure)

**Status of this package.** The client is implemented and
host-verified (see the implementation-status section appended
to `phase1/witness-adoption-design.md`). It is staged here —
`phase1/witness-impl/` — and NOT yet landed in the returned
tree: the returned tree (`returned/`, the local clone of
`proper-handover`) failed an execution-risk check on arrival,
so nothing in it has been run, built, or edited by this lane.
Every site below was grounded by plain-text reading of the B68
tree (`returned/phase1/spike2-b68/`). Landing takes Nate's
explicit go-ahead for work inside that tree; the steps are
mechanical once given.

**Which build it rides.** The adoption build per design §8:
the first Ghost Jak build after the colour build — a new tree
`phase1/spike2-b69` copied from `spike2-b68` (house rule: never
edit a shipped tree), BUILD_NUM bumped in the three places
`docs/LOCAL-SETUP.md` §4 names. One variable: that build
changes nothing but the witness.

## 1. Phase 0 record (§11 item 1)

- **RSF `soc:U`: VERIFIED** by reading the returned tree's
  `spike2-b68/jak-178.rsf` — ServiceAccessControl carries
  `- soc:U` (line 244 of the file as read).
- **178 MB mode:** the RSF is the frozen `jak-178.rsf`; the
  runtime pin is visible in `main.c`'s HEAPGRANT header line
  (heap/linear split pinned to B36's). The exheader
  parse-back itself is part of the adoption build's own gate
  (the tree ships `cia_parseback.py`); it cannot be re-run
  from this lane without building in the tree.
- Tag/clock/core readings (§2.2–2.4) are implemented as
  designed: tag from `BUILD_NUM` via `JakWitnessInit(BUILD_NUM)`,
  `svcGetSystemTick()` clock, throwaway-create core probe.

## 2. Land the module (§11 item 2)

Copy `witness_jak.h` + `witness_jak.c` from this folder into
`spike2-b69/source/`. No Makefile edit: the Makefile builds
`source/` by wildcard. No other build-file change. Gates
`JAK_WITNESS` / `JAK_WITNESS_NET` default ON.

## 3. Call sites (§11 items 3–6) — anchors as read in B68

`source/main.c` (add `#include "witness_jak.h"` with the other
includes):

1. **K1 (BOOT):** `JakWitnessStamp(JAK_WP_BOOT);` as the first
   witness call in `main()`, beside `osSetSpeedupEnable(true)`.
2. **Init:** `JakWitnessInit(BUILD_NUM);` immediately after the
   harness log header block (the `logFile = fopen(
   "sdmc:/jak3ds/jakp0-s2-log.txt", "w")` block and its header
   lines) — the file channel exists there, and `gk_init` is
   still far away inside `gameBoot()`.
3. **Shutdown:** `JakWitnessShutdown();` at the head of the
   teardown block (the "teardown tail" comment), before both
   `EXIT clean` writes, so `W31END` precedes them in time.
4. **CGO brackets** in `gameBoot()`, around the three walks:
   `JakWitnessLoadBegin(JAK_LOAD_KERNEL_CGO);` +
   `JakWitnessLoadStage(JAK_LOAD_KERNEL_CGO, "walk");` before
   `bootWalkCgo(kern_path, "KERNEL", 8)`, `JakWitnessLoadEnd(
   JAK_LOAD_KERNEL_CGO);` after it; the same pattern with
   `JAK_LOAD_GAME_CGO` around `bootWalkCgo(game_path, …)` and
   `JAK_LOAD_TITLE_DGO` around `bootWalkCgo(title_path, …)`.
5. **K6 verdicts:** one `JakWitnessBootVerdict(...)` beside
   each `logLine("BOOT verdict=…")` in `gameBoot()`:
   NEED-ISO-EXTRACT → `JAK_VERDICT_NEED_ISO`; NO-EE →
   `JAK_VERDICT_NO_EE`; NEED-ARM-OBJECTS →
   `JAK_VERDICT_NEED_ARM_OBJECTS`; the final block maps
   DISPLAY-LOOP-LINKED → `JAK_VERDICT_DISPLAY_LINKED`,
   PLAY-LINKED → `JAK_VERDICT_PLAY_LINKED`, NEED-PLAY →
   `JAK_VERDICT_NEED_PLAY`.
6. **Loader stage helper (§5.2):** inside `loadProgress()`,
   after its `total == 0` early-out:
   `JakWitnessLoadProgress(stage, done, total);` — the one
   entry point every load stage already reports through.
7. **Frame population (§3.2)** in the flight/walk loop at the
   `C3D_FrameBegin(C3D_FRAME_SYNCDRAW)` / `sceneRender(draws,
   t)` / `C3D_FrameEnd(0)` sequence:
   before FrameBegin: `Stamp(FRAME_BEGIN)`, `Stamp(FENCE_IN)`;
   after FrameBegin: `Stamp(BEGINFRAME)`, `Stamp(FENCE_OUT)`;
   before `sceneRender`: `Stamp(RENDER_START)`,
   `Stamp(SUBMIT)`; after it: `Stamp(RENDER_END)`;
   before FrameEnd: `Stamp(SWAP_CALL)`; after it:
   `Stamp(ENDFRAME)`, `Stamp(SWAP_RET)`.
   (`uiPresent()`'s present is deliberately NOT stamped in v1:
   it is the boot/selector UI, not the game frame loop.)
8. **REWIND:** `JakWitnessStamp(JAK_WP_REWIND);` as the first
   statement of `cmdbufFrameDone()`.
9. **Harness level-load brackets:** `JakWitnessLoadBegin(
   JAK_LOAD_HARNESS)` / `LoadEnd(JAK_LOAD_HARNESS)` at the
   level loader's entry/exit (the load path `loadProgress`
   serves); stage lines already flow via item 6.

`source/texcache.c`:
10. **UPLOAD:** `JakWitnessStamp(JAK_WP_UPLOAD);` at the head
    of `texcache_install()` — the one choke point every
    texture install passes through. Add the include.

`source/gklite.c` (add `#include "witness_jak.h"`):
11. **K2 (GK_INIT):** immediately after the
    `gk_logf("GK init ee=… syms=%d funcs=%d types=%d statics=%lu
    fixups=%d", …)` call in `gk_init()`:
    `JakWitnessGKInit(<syms>, <funcs>, <types>, statics_bytes,
    <fixups>);` with the same values the log line prints.
12. **K3 (STATICS_VERDICT):** in `statics_build()`: on the
    `GK BAD statics image` path, after its `gk_logf`:
    `JakWitnessStaticsVerdict(0, 0);` — on the success path,
    after `statics_bytes = n;`:
    `JakWitnessStaticsVerdict(1, n);`.

Nothing else in engine or kernel code changes. Stamps are
unconditional calls; the gates live inside the module.

## 4. Gate (§11 item 7) — for the adoption build, in-tree

Blocked from this lane (needs the tree); the build's own list:

- qemu hostgate ALL-PASS with gates ON, shape preserved
  (23 W64 + A8), per `scripts/hostgate.sh`.
- File channel certified from the gate run's witness file:
  W31HEAD (probed core = the emulator's grant, named as such),
  K1–K6 in order, CGO bracket pairs closed, heartbeat
  discriminating FLOW/LOAD/STILL through the boot, W31END on
  gate exit.
- Gates-off build (`-DJAK_WITNESS=0`) links and boots with
  empty entry points.
- House rules: `nm -S` drift check vs B68, CIA parse-back
  (version + title ID `0004000004A4D000`), `clean-guard.sh`
  before any commit. Nate approves merges; nothing here
  pushes.

Gate limits (§9) go on the build doc verbatim: a green gate
certifies the file channel and the code's shape — never
stream-on, the core grant, discovery adoption, timing, or
memory residency.

## 5. Card (§11 item 8)

The adoption build ships with a test card whose acceptance is
design §10's reading list verbatim, the Witness app asked for
before launch, and the Ghost Packet + the SD witness file
(`sdmc:/jak3ds/jak-69-witness.log`) as the return.
