# Build 69 worklog — DGO linker + Witness client (assembled Dec 7–8, 2026)

**Status: ASSEMBLED, HOSTGATE ALL-PASS — HELD FROM DELIVERY.**
The Azahar visual gate (Nate's Dec 7, 2026 rule, extended to Jak)
**FAILED**: the boot dies in Azahar before the DGO link attempt,
on a defect in the new Witness code itself (sampler-thread
`svcBreak`, root-caused below). The CIA exists but is **not
released**: no test card has been issued and Nate should not
install this build. The fix is small and named; it belongs to a
B70 cycle because it changes a host-proven module.

## What B69 carries

Tree `phase1/spike2-b69`, copied from the shipped B68 tree
(B68 untouched — `git status` on spike2-b68 is clean after the
baseline gate regenerated its files byte-identically).
BUILD_NUM 69 in all three places (main.c, Makefile
APP_DESCRIPTION, build-cia.sh); CIA version **63.6.0** per the
tree's scheme (major caps at 63; 69 → 63.(69−63).0).

1. **DGO linker** (`source/gklite_dgo.{c,h}`), landed per
   `phase1/dgo-linker/integration-b69.md`: `gk_dgo_register()`
   after the `format` registration in `gk_init()`; the gameBoot
   receipt block after the *entity-debug-inspect* BOOTARM block —
   arena init, `gk_dgo_load_c("TITLE.DGO", OUTPUT_LOAD |
   OUTPUT_LOAD_TRUE)`, the `BOOT dgo TITLE rc=…` line, and the
   verdict extension: on `rc==0 && linked==13 && partial==0` the
   verdict line becomes `BOOT verdict=DGO-LINKED (TITLE.DGO
   loaded+linked; play + display-loop linked; neither called)`,
   else the stock verdict line plus `BOOT dgo-verdict=FAIL`.
2. **Witness client** (`source/witness_jak.{c,h}`), landed per
   `phase1/witness-impl/INTEGRATION.md`: all twelve call sites
   (K1 boot stamp, init after the log header, shutdown at
   teardown head, K2 GK-init / K3 statics stamps in gklite.c,
   CGO brackets on the three boot walks, K6 boot-verdict stamps,
   load-progress hook, harness load brackets, frame-population
   stamps, upload stamp in texcache.c).

Judgment call, flagged: the frozen witness verdict enum has no
DGO-LINKED id, so the new verdict line stamps
`JAK_VERDICT_DISPLAY_LINKED` — the line's own text asserts the
same linked-not-called facts. Neither integration doc specified
this case.

Build plumbing deviation, documented: `scripts/hostgate.sh`'s
compile line was extended to link `gklite_dgo.c` and a gates-off
(`-DJAK_WITNESS=0`) `witness_jak.o`, because gklite.c now
references both modules. The steps are conditional on the files
existing, so pre-B69 trees gate with their original link line
(the B68 baseline below used exactly that path). The qemu gate
certifies the kernel slice's shape; the witness file channel
stands certified by the lane's own §9 host gate — the gate's
`gensrc/hostgate.c` never runs gameBoot, so no DGO lines can
appear in a gate log.

## Toolchain (the long way round)

Grok's frozen toolchain never arrived (no Drive upload as of
assembly). It was rebuilt locally to the tree's own recipes
(`~/jak-toolchain/`): libctru 0347d0d + citro3d 9f21cf7 at the
pinned commits, makerom, qemu-arm-static 7.2.22, and goalc
built from the pinned upstream commit
`acf0c39262c03b9df5f4e2b7ff377c593cd2ae88` + the tree's ARMv6
patch (21 files, no rejects). The Dec 5 goalc in
`tools/opengoal/` was tried first and acquitted itself of
usefulness: it aborts on `g_file_path_info.initialized` for any
real corpus in its own home tree. Environment notes: this VM
re-provisions roughly hourly, wiping apt packages and /tmp;
the audio -dev headers (pulse/sndio/jack) and nasm now live in
a persistent sysroot at `~/jak-toolchain/sysroot`, extracted
from the Ubuntu noble .debs.

**Fidelity proof:** with the rebuilt goalc, the B68 baseline
hostgate regenerated `spike2-b68/source/gkmanifest.h`
**byte-identical** to the committed B68 manifest, and the full
B68 gate ran **ALL-PASS** (fails=0, evidence_missing=0,
name_mismatch=0). A local B68 device build parse-back showed
title `0004000004A4D000`, version **63.5.0** — B68's exact
identity (SHA1 differs from Grok's, as LOCAL-SETUP §5 says
rebuilds do; sizes/symbols are the invariant).

## Gates

- **B69 qemu hostgate: ALL-PASS** (fails=0, fail_lines=0,
  evidence_missing=0, name_mismatch=0; A8 PASS; name-check
  3461 lines, 0 mismatches).
- **B69 device build:** `JakP0-Build69.cia`, 1,541,056 B,
  parse-back title `0004000004A4D000`, version **63.6.0**,
  SHA1 `d29a84d7c94d7fb41a9949c1f21187a67f4e6d53`
  (copy at `builds/JakP0-Build69.cia` — HELD, see below).
- **Drift vs the local B68 build:** 137 diff lines, all
  accounted: the new modules' symbols (`gk_dgo_*`,
  `JakWitness*`, the soc:u socket family and libc helpers they
  pull), 19 changed-size functions — every one a documented
  call-site host (main, loadProgress, loadRealData,
  sceneRender, texcache_install, the win-loader pair,
  printStats) — plus CSWTCH renumbering noise. **No library
  symbol changed size: no library drift.**
- **Azahar visual gate: FAIL.** Plain Azahar 2127.0.1, the
  ship .3dsx, SD staged from the same zip on Nate's card
  (KERNEL.CGO / GAME.CGO / TITLE.DGO). The guest booted, the
  bottom UI came up (`STARTING...`), the SD log wrote its
  header, HEAPGRANT and INITSTEP lines — then Azahar raised a
  modal exception dialog: **Exception Type: Break, Thread ID 5,
  PC 0x00395D44**, and emulation halted. All 8 frames captured
  over 6 minutes are byte-identical (the dialog). The SD log
  stops after `FB bottom=` — **the DGO link attempt was never
  reached.** Evidence:
  `builds/b69-azahar-gate/evidence-20261208-013535/`.

## Root cause (convicted, not suspected)

addr2line on the ship ELF: PC 0x00395D44 = `svcBreak`
(libctru svc.s:402), LR inside `__syscall_getreent`
(libctru syscalls.c:25). The Witness sampler thread is created
by **raw `svcCreateThread`** (witness_jak.c:824/862 — the
design deliberately avoided libctru's `threadCreate`), and the
sampler's first acts are `snprintf` + `fopen` (jakw_sampler,
witness_jak.c:537+). A raw thread has no per-thread reent
structure; the first reent-needing libc call runs
`__syscall_getreent`, which svcBreaks. On hardware the same
break fires — this is not an emulator artifact; B69 would die
the same way on the console, seconds into boot. The lane's §9
host gate could not see it: on the host, pthreads carry full
TLS/reent. B68 never hit it because its only raw thread is a
tiny affinity probe that makes no libc calls.

Fix options for the B70 cycle (smallest first):
(a) create the sampler with libctru `threadCreate` on the
probed core (it installs the reent/TLS the sampler needs);
keep the raw probe for core selection only;
(b) make the sampler reent-free (hand-rolled formatter, raw
service calls) — larger change to a host-proven module;
(c) format on the main thread, sampler sends only — changes
the design's concurrency shape.
Any of them re-opens the module's host gate + this Azahar
gate before a B70 ships.

## Withheld test card (ready to issue with the fixed build)

> **JAK AND DAXTER — Build 69 test (DGO linker)**
> Install `JakP0-Build69.cia` (version 63.6.0) with FBI. SD
> data is already on your card — nothing to copy. Boot it and
> let it run through the boot ladder (or pick Start game), then
> send the log.
>
> **Good** (the first level-format load in the port's history):
> - `DGO open TIT.DGO objs=15`
> - 13 lines `DGOOBJ TIT.DGO … class=V4-DATA … verdict=LINKED`
> - 2 lines `… class=V3-CODE … verdict=CODE-MIPS-NOT-EXEC`
>   (title-obs + static-screen — expected: MIPS code, placed
>   not run)
> - `DGO verdict TIT.DGO objs=15 linked=13 partial=0 code=2 … fixups=7100 sym=110 typ=1094 miss=0`
> - `BOOT verdict=DGO-LINKED`, then the usual clean EXIT with
>   `dropped=0`.
>
> **Bad**: `DGO verdict TIT.DGO FAIL …`, any `verdict=PARTIAL`,
> `miss=` above 0, a freeze during the DGO step, or a crash —
> send the log (and the dump if Luma offers one) either way.

Witness first-run reading list (design §10), to read in order:
(1) header tag `JAK/69` + probed core (expect core 2, refusals
named); (2) stream-state `stream=on`, `socInit=ok`, any
`W31NETERR` naming step+errno; (3) discovery `discrx=`
counters + adoption line (a counted zero files as the
cross-port discovery defect, with Jak's evidence attached);
(4) net counters climbing, app showing `JAK/…` live, file and
stream cross-checked by sequence; (5) K2 GK stamp and
heartbeat counters agreeing with the log's GK init line; K3
splitting any statics failure; (6) KERNEL.CGO / GAME.CGO
bracket pairs closed, `live=LOAD` through them, no CRASHED on
a healthy boot; (7) K6 stamp and the `BOOT verdict=` line read
together; menu/walk flow `live=FLOW`, dwell ~0; (8) voluntary
exit producing the END line with final sequence + counters
(HOME-park branch named untested); (9) Nate's verdict tap in
the app.

## Delivery state

- CIA: `builds/JakP0-Build69.cia` — **HELD** (gate FAIL above).
- Test card: **withheld** (text above, ready to issue).
- No SD zip: no SD file changed.
- No pushes, no merges. The spike2-b69 tree and the
  hostgate.sh plumbing change sit uncommitted in the returned
  clone for Nate's call.
