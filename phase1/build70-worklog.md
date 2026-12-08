# Build 70 worklog — Witness sampler-thread fix (Dec 8, 2026)

**Status: BOTH GATES PASS — DELIVERED.**
B70 is B69 with exactly one variable changed: the Witness
sampler thread is created with libctru `threadCreate` instead
of raw `svcCreateThread`. The Azahar gate that killed B69 now
runs the full boot ladder, the DGO link attempt is reached and
completes with the host-proven counts, and the test card is
issued. CIA: `builds/JakP0-Build70.cia`, 1,541,056 B,
SHA1 `aec6802bbb40af48532b75913c785dfa1795a276`, parse-back
title `0004000004A4D000`, version **63.7.0**.

## Conclusions spent

- **B69 worklog root cause (convicted):** the sampler was
  created by raw `svcCreateThread` (witness_jak.c) and its
  first acts are `snprintf` + `fopen`; a raw thread has no
  per-thread reent structure, so the first reent-needing libc
  call hits `svcBreak` via `__syscall_getreent` (addr2line,
  PC 0x00395D44). B69's Azahar gate died seconds into boot,
  before the DGO link attempt; hardware would die identically.
- **B69 worklog fix option (a), taken verbatim:** create the
  sampler with libctru `threadCreate` on the probed core;
  keep the raw probe for core selection only.
- **Pinned libctru source check:** `threadCreate` does
  `_REENT_INIT_PTR(&t->reent)` and its entry trampoline calls
  `initThreadVars(t)` (ctru-src thread.c) — the reent/TLS the
  sampler needs is installed by construction.
- **Design §9 gate limits, still honoured:** a green gate
  certifies the file channel and the code's shape — never
  stream-on, the core grant, discovery adoption, timing, or
  residency. Those remain the hardware card's readings (§10).
- **Knowledge-spend / one-variable rule:** everything else
  from B69 carries unchanged — DGO linker, all twelve Witness
  call sites, the verdict-enum judgment call (DGO-LINKED
  stamps `JAK_VERDICT_DISPLAY_LINKED`).

## The change

Tree `phase1/spike2-b70`, copied from `spike2-b69` (B69
untouched). BUILD_NUM 70 in all three places (main.c,
Makefile APP_DESCRIPTION, build-cia.sh); CIA version 63.7.0
per the tree's scheme.

In `source/witness_jak.c` (+ the identical module copy in
`phase1/witness-impl/`, kept in sync):

- `JakWitnessInit`: after the unchanged raw probe
  (2 → 1 → 0, refusal Results still recorded for the header),
  the sampler is created by
  `threadCreate(jakw_sampler, NULL, 256 * 1024, prio, core, false)`
  on the first probed-granted core; a NULL return falls
  through to the next core. The manual `memalign` stack and
  its free-on-failure path are gone (threadCreate owns the
  stack).
- `JakWitnessShutdown`: `threadJoin` (same 2 s bound) +
  `threadFree`; the `jakw_stack` bookkeeping is deleted.
- Header comments in both files amended: the probe stays raw
  because its Results are the product; the B69 conviction and
  the B70 amendment are recorded where design 4's "threadCreate
  is not used" sentence stood, so the docs no longer contradict
  the code.
- The module host gate's stub (`witness-impl/hosttest/`)
  gained the libctru thread API (pthread-backed
  threadCreate/threadJoin/threadFree + `<stdbool.h>`), so the
  §9 host gate exercises the new creation path.

## Audit — raw-thread / libc contact

**Jak client (rest of the module):** the sampler creation was
the sole contact. Remaining raw creates run exit-only thread
functions: the witness's own probe (`jakw_probe_fn` →
`svcExitThread`) and main.c's affinity probe
(`affinityProbeThreadFn` → `svcExitThread`). All stamps are
plain volatile stores + `svcGetSystemTick` (an SVC stub, no
reent) and are called from main/GK contexts; Init/Shutdown
run on the main thread. main.c's worker threads (log writer,
win loader) already used `threadCreate`. Nothing else in the
module creates a thread.

**Cross-port (recorded, not fixed — neither is exposed):**
- **Sam:** the reference client
  (`the-witness/client/gfx_ctr_witness_block.inc.cpp:408`)
  creates its sampler with `threadCreate` (256 KiB, probed
  core) and shuts down via `threadJoin`/`threadFree`. Never
  exposed to this class — consistent with its sampler
  streaming on hardware since B34/B35.
- **JK:** `jk_witness.cpp` (phase2/m4/platform3ds) creates
  its sampler with `threadCreate` (line 1085, 256 KiB, probed
  core); its raw `svcCreateThread` use is only the throwaway
  core probe whose function makes one volatile store. Never
  exposed — consistent with M5B13's on-hardware streaming.
- Jak was the only client that diverged (design 4's raw-create
  sampler), and B69's gate is where the divergence was caught.

## Gates

- **Module host gate (§9 host form): ALL-PASS.** Normal run:
  header `core=2`, KERNEL.CGO bracket + progress lines,
  `live=` FLOW/MOVE/STILL discrimination, ring dump, GK
  payload read back exact (4570/3999/509/563004/11496,
  DISPLAY-LOOP-LINKED), W31END. Refusal run (stub refuses
  core 2): header `core=1` with the refusal Result recorded
  verbatim — the probe fallback works through the new path.
  Discovery census via recvfrom interposition: 6 beacons,
  first-beacon + adopt + 10 s-revert lines. Gates-off build
  links, runs, creates no file. Evidence:
  `phase1/witness-impl/hosttest/evidence-20261208-b70/`.
  (This sandbox forbids UDP sends, EPERM even on loopback;
  the witness names it in its own W31NETERR line, as designed.
  Host port 39731 was held by another lane's Azahar, so the
  host runs used the module's own witness.cfg port override —
  the census path is port-independent under interposition.)
- **Qemu hostgate: ALL-PASS** — `fails=0 fail_lines=0
  evidence_missing=0 name_mismatch=0`; name-check 3,461
  lines, 0 mismatches; A8 PASS. Identical headline numbers
  to B69's gate. Full output:
  `builds/b70-azahar-gate/qemu-hostgate.out`.
  Environment note, for the next runner: this gate's script
  hardcodes `/usr/bin/arm-none-eabi-gcc`, which is Ubuntu's
  **gcc-arm-none-eabi 13.2.1** (setup-toolchain.sh's apt
  set). The VM's hourly reprovision had wiped it; an elf
  linked with devkitARM 16.1.0's rdimon/newlib instead runs
  pathologically slowly under this qemu (tens of CPU-minutes,
  no verdict), while the 13.2.1-linked elf completes in
  ~16 s. The apt pair was reinstalled to restore the gate;
  if the gate ever "hangs" again, check the gcc provenance
  first. Supporting identity proofs: B70's regenerated
  `gkmanifest.h` and `gkslice.s` are byte-identical to
  B69's, and the gates-off witness object is
  instruction-identical to B69's — the gate's inputs did not
  move.
- **Drift vs B69 (nm -S): limited to the sampler change.**
  `JakWitnessInit` 0x1c4 → 0x194, `JakWitnessShutdown`
  0x64 → 0x4c, `jakw_stack` removed; CSWTCH renumbering
  noise; `get_arg` lines are duplicate-symbol join ordering
  (identical size multiset both sides). No library symbol
  changed size: **no library drift.** (libctru's thread
  symbols were already linked via main.c's own threadCreate
  users; the CIA is byte-size identical to B69's.)
  Record: `builds/b70-azahar-gate/drift-b69-to-b70.txt`.
- **Device build:** `scripts/build.sh` clean; heap-pin wrap
  present; parse-back title `0004000004A4D000`, version
  **63.7.0** (B69's CIA in the same run read back 63.6.0,
  the control).
- **Azahar visual gate: PASS.** Plain Azahar 2127.0.1, the
  ship .3dsx, SD staged from the same data as Nate's card
  (KERNEL.CGO / GAME.CGO / TITLE.DGO). Evidence:
  `builds/b70-azahar-gate/evidence-20261208-021526/`.
  - Frames inspected: t=45 s — bottom UI `BOOT / KERNEL
    ONLINE / GK INIT`, load bar 60%, B70 tag; t=135 s —
    selector back up (`START GAME` highlighted, status
    TITLE, guest at 17 FPS) after the completed boot run.
    **No exception dialog in any frame** — the B69 failure
    shape is absent.
  - The DGO link attempt was **reached and completed**:
    `DGO verdict TIT.DGO objs=15 linked=13 partial=0
    code=2 … fixups=7100 sym=110 typ=1094 miss=0` — every
    counter equal to the host-proven census and to the
    card's pre-written good lines — then
    `BOOT verdict=DGO-LINKED`. Zero FAIL/PARTIAL lines in
    the guest log.
  - Witness §10 readings available in the emulator, from the
    file channel: header `JAK/70 … core=2 res2=00000000
    res1=00000000` (Azahar's grant, named as such); all
    three CGO/DGO bracket pairs closed (KERNEL 43 ms,
    GAME 301 ms, TITLE.DGO 55 ms guest time), `live=LOAD`
    through them; a later heartbeat reads the K2/K3/K6
    payload back exact (`syms=4570 funcs=3999 types=509
    statics=563004 fixups=11496 verdict=DISPLAY-LOOP-LINKED
    statics_ok=1`).
  - Named emulator limits (not defects): Azahar's soc layer
    refuses the witness bind (errno 112, then 22 on ladder
    retries) and its sends read EPERM — the ladder names
    every failure and the file channel continues, per
    design; stream-on, adoption and the END line remain
    hardware readings on the card. W31END does not appear
    (the emulator was killed at the selector; shutdown is a
    voluntary-exit path).

## Delivery state

- CIA: `builds/JakP0-Build70.cia` + `.sha1` — **DELIVERED**
  (both gates pass).
- Test card: `builds/TEST-CARD-BUILD70.md` — issued (the
  B69 withheld card, updated to Build 70 / 63.7.0).
- No SD zip: no SD file changed.
- No pushes, no merges. The spike2-b70 tree sits uncommitted
  in the returned clone for Nate's call, as B69's did.
