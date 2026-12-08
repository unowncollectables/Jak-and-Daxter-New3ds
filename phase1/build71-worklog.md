# Build 71 worklog — the retried ladder lands, the cpad fix, the un-deny boot retest, and a level link

Dec 8, 2026. Tree: `jak-proper-work/phase1/spike2-b71` (copied from
the returned clone's shipped B70 tree, build artifacts stripped).
BUILD_NUM 71 in all three places; CIA version **63.8.0** by the
tree's formula. Title `0004000004A4D000` (frozen). Shipped CIA:
`builds/JakP0-Build71.cia`, 1,761,728 B,
SHA1 `5da80a04afafd22cd743b28b7472d75b9bd6fad4`, parse-back
verified (title + version read back from the TMD). No SD zip:
no SD file changed (VI1.DGO reached Nate's card in the Dec 7
package). No pushes, no merges; the tree and the ladder changes
stay uncommitted on branch `b69-gap-retry` for Nate's call.

## Conclusions spent (knowledge-spend rule)

- **Gap-retry outcome** (`phase1/gap-retry-outcome-b69.md`): the
  trust check passed byte-for-byte with Grok's real frozen
  compiler; the sweep closed 204 of 311 gaps — new record
  5,794 forms / 1,653 defuns / 107 gaps; GK init
  4704/4218/517/580384. B71 builds the GAME image from that
  record, per the outcome doc's own "what B71 is".
- **The cpad shape is proven, not guessed**: the missing global
  is `(define *cpad-history-list* (new 'global
  'cpad-history-list))` — pad.gc line 260, form 29 of the file.
  pad itself sits in `done_rel` ("already in corpus-b59"), so
  the ladder skips the file wholesale; the b59 corpus carries
  34 of pad.gc's 44 forms including the `cpad-history` and
  `cpad-history-list` deftypes and the list's `new` method —
  everything except the define itself. Sibling form 28
  (`*cpad-list*`) is likewise absent but blocks nothing in the
  current record; observed and deliberately left out of scope.
- **The un-deny five compile** against the final corpus
  (individually retested by the retry lane) — admission is a
  boot question, decided by this build's gates (below).
- **DGO linker** (`phase1/dgo-linker-report.md`): host-proven on
  all 37 SD files; VI1 is its worst measured file (35,929
  fixups / 2,500 sym / 19,994 type links against a standalone
  census) — the stretch target.
- **B70's receipts are the regression bar**: TIT.DGO verdict
  line exact, `BOOT verdict=DGO-LINKED`, GK numbers matching
  the record the build was made from, null-parent count vs 8.
- **Azahar gate doctrine**: no build is talked about as working
  until the visual gate passes on the real user path with
  frames inspected; the gate may never claim network delivery
  (Azahar's soc layer refuses the Witness — stream/adoption
  stay hardware readings, named on the card).
- **B69's lesson**: a hostgate ALL-PASS is necessary, not
  sufficient — the Azahar gate caught the raw-thread sampler
  defect the qemu gate could not see. Both gates ran here.
- **Record-chained batch pattern** for long ladder work
  (restart-safe), and all evidence under the workspace tree.

## The ladder run (B71 record)

Mechanism (Ghost tooling, labelled in source): a
`LADDER_ADDENDUM` pass added to `tools/rung3/game_ladder.py`
on the `b69-gap-retry` branch, alongside the B69 error-
writeback patch. A live run compiles the addendum file's
forms individually against the corpus-so-far after the DEFER
pass and before the RETRY pass, and records them in the
record's `retried_idx` as `('ADDENDUM', k)` with the form
texts under an `'addendum'` key, so a pure replay re-emits
them at the identical position and byte-exact replay is
preserved. Chosen over editing `DEFER_DENY` or un-skipping
pad: both of those change more than the one variable.

Driver: `phase1/b71-ladder/driver-b71.sh` (record-chained,
restart-safe; a service restart killed its first launch
mid-step-A and it redid the step cleanly). Toolchain:
`~/workspace/jak-toolchain` (the frozen compiler; the
`goalc-armv6-slice` name there is a symlink to
`goalc-frozen-b68`).

- Step A (defer + addendum): `defer: 0/10` (the ten old
  deferred defines still do not land — unchanged from the
  sweep), **`addendum: 6/6`** — all six defines compiled and
  landed, *cpad-history-list* included.
- Step B (retry target,target2): **target 11/11, target2
  9/10** — every *cpad-history-list* closure landed; the one
  survivor is target2's `target-periscope`, a 64-bit-shift IR
  gap (compiler lane, below).
- Final record: **5,814 forms / 1,654 defuns / 87 gaps**
  (5,794 + 20 cpad closures; 107 − 20 = 87 exactly — nothing
  else moved). Installed in the tree as
  `gklite/ladder-b71-stop326.json`.

## The un-deny boot retest — the gates judged: DENIAL STANDS

All six addendum defines went into the first gate corpus.
The qemu hostgate then **segfaulted during statics build**,
and gdb (devkitARM `arm-none-eabi-gdb` against qemu's stub)
traced the fault: a call from inside `gkfn (method new
texture-pool)` dispatched through a slot holding the EE base
address (0x441000) as its target — execution jumped into the
EE block and died. Bisecting by removing one define at a
time from the record and re-running the full gate:

- **Run 3 (all 6 defines): crash** — caller
  `(method new texture-pool)`, after the texture-pool
  object's own 688 B allocation printed. *texture-pool*
  convicted.
- **Run 4 (no *texture-pool*): crash** — a 442,368 B kmalloc
  (the sparticle block allocation) completed, then a
  top-level method dispatch to the same EE-base target.
  The sparticle pair convicted as a family (the crash sits
  at the first or second of the two defines; they were
  removed together).
- **Run 5 (no texpool, no sparticle): crash** — cpad's
  allocations (the four 124 B cpad-history objects) printed,
  then the next define's top-level dispatch hit the same
  target. *matrix-engine* / *backup-load-state* convicted
  as a pair; individually untested.
- **Run 6 (cpad only): ALL-PASS.** *cpad-history-list*
  executes clean at boot — as it did inside runs 3–5, where
  its allocations always printed before the crash moved to
  the next define.

So the retest's verdict is per-global and evidence-backed:
**0 of the 5 DEFER_DENY globals are admitted.** B67's denial
was right, and for the reason it gave: these load-time
constructors do real work at statics time — they dispatch
methods/calls through slots this corpus has not filled
(texture-pool's `new` is a one-liner calling `initialize!`;
the sparticle `new` allocates its block arrays then the
define's dispatch dies; the pair in run 5 dies at the first
of its two defines). The shared signature across all three
crashes: `blx` to EE+0 through a zero function slot, from a
load-time constructor. Naming the exact unfilled slot per
constructor is the open mechanism — a future lane, and a
suspect for the gk-lite backend's method-slot registration
rather than five independent game bugs. The full six-define
record is preserved at
`phase1/b71-ladder/rec-b71-full6.json`; the shipped record
carries the cpad define only. **If a later compiler/backend
lane fills those slots, the five defines re-enter through
the same addendum mechanism and the same boot test.**

GK init, shipped corpus (qemu hostgate, run 6):
**syms=4722 funcs=4289 types=518 statics=585008
fixups=12193** — statics fit the 606,208 B region with
21,200 B to spare. (B70: 4570/3999/509/563004/11496.)

Gate plumbing note: runs 1–2 failed on environment, not
code — the VM reprovision had wiped `/usr/bin/arm-none-eabi-gcc`
again (reinstalled: gcc-arm-none-eabi 13.2.1, the B70
provenance), and jak-proper-work's `scripts/hostgate.sh`
lacked the B69 conditional module-link block (the DGO bridge
+ gates-off Witness objects) that the returned clone's script
carries; the block was ported verbatim, so B71's gate links
the same modules B70's did.

## Gates

**Qemu hostgate (run 6, cpad-only addendum): ALL-PASS** —
`PROPER summary fails=0 … verdict=ALL-PASS`, name-check
3,461 lines / 0 mismatches, W64 bit-exact, A8 pass, statics
fixup census PASS. Evidence:
`builds/b71-azahar-gate/qemu-hostgate.out` (+ run log).

**Drift (B70 → B71)**: only the manifest-generated tables
grew (`gk_fixups`, `gk_func_names`, `gk_sym_names`,
`gk_type_names/parents/sizes`), `gk_init` +8 B of
manifest-count-coupled code, and the known `get_arg`
pairing artifact that B69→B70 also shows. No library drift.
Evidence: `builds/b71-azahar-gate/drift-b70-to-b71.txt`.

**Azahar visual gate: PASS** on the ship binary (the
probe build below; the clean build passed identically
first, evidence `evidence-20261208-071138`). Receipts,
guest log of the probe run
(`evidence-20261208-072519`):

- GK init line **equals the new record to the digit**
  (4722/4289/518/585008/12193).
- TIT.DGO verdict **reproduces B70 exactly**:
  `objs=15 linked=13 partial=0 code=2 bytes=1312624
  fixups=7100 sym=110 typ=1094 miss=0`, then
  `BOOT verdict=DGO-LINKED`.
- Frames inspected: bottom screen mid-run and at t+90 s —
  the B71 selector up, legible (JAK AND DAXTER / B71 tag /
  START GAME highlighted / TITLE chip / KEYS pill), no
  exception dialog — the B69 failure shape absent.
- **Null-parent count: 8 — the same as B68/B70.** Named
  plainly: the cpad fix landed the 20 defstates it blocked
  and the error count did not move. The wart's parents are
  therefore NOT the cpad family; the suspect pool narrows
  to the defstates still gapped (26 remain across the 87)
  or parents outside the GAME image. The card tells Nate
  to expect the same 8.

## Stretch — VI1.DGO: LANDED

The boot gate was clean and quick (verdicts at poll 1), so
the stretch ran. A scoped probe block in `main.c` (after
the TIT verdict block's `logFlush()`, before the selector
headline — the BOOT verdict is already flushed, so the
probe can only add log lines) calls
`gk_dgo_load_c("VI1.DGO", OUTPUT_LOAD|OUTPUT_LOAD_TRUE)`
and logs the result. The probe build was re-gated in
Azahar with VI1.DGO staged on the gate SD from the Dec 7
package zip. Result, from the guest log:

```
DGO verdict VI1.DGO objs=55 linked=43 partial=0 code=12
  bytes=11241184 fixups=35929 sym=2500 typ=19994 miss=0
  intern_sym=107 intern_typ=27 heap_cur=0x18f92e0
BOOT dgo VI1 rc=0 linked=43 partial=0 code=12
```

Every link count matches the host census **exactly**
(35,929 fixups / 2,500 sym / 19,994 type / 0 misses);
43 objects fully linked, 12 MIPS-code objects placed not
executed, zero partials. Placed bytes read 11,241,184 vs
the census's 11,242,080 — an 896 B accounting difference
in the census's placement total, noted for the record;
the link itself is complete. TIT + VI1 sit together in
the 19 MiB arena with room to spare (heap cursor
0x18f92e0 of the arena top 0x2000000). The selector came
up after the link (frame inspected). **The probe build is
the shipped build** — the probe is additive logging after
the verdict, and this exact binary passed the visual
gate. (The pre-probe clean build, SHA1 `890cb04c…`, passed
the same gate in `evidence-20261208-071138` and is
superseded.)

## What remains of the 87

- **The IR family — the next compiler lane (not attempted
  here, per the brief):** 39 root forms by the retry
  census — 27 `Int128Math3Asm` + 12 shift-by-≥32 — whose
  error texts dominate the survivors (42 of the 87 gap
  error texts mention the IR limits). This is goalc
  backend work: 128-bit math lowering and wide shifts on
  ARMv6.
- ***atx* family** (7 gaps carrying the error directly,
  ~11 by dependency), ***transform-regs*** (6),
  **NullType `get_size_in_memory`** (5),
  **progress-pc** deeper blockers (4 of its 8; the other
  progress-draw pair stays superseded by design — re-landing
  would duplicate progress-pc's asm labels),
  **set-sky-vf27** (3), and ~17 singletons (collide-cache
  is the largest single object with 11, mostly IR-family).
- **26 defstate gaps remain** — now the null-parent wart's
  prime suspect pool (see the gate section).
- **The 5 un-deny globals** stay denied on this build's
  boot evidence; their re-admission test is written above.
- `*cpad-list*` (pad.gc form 28) remains undefined and
  blocks nothing in the current record — one line in a
  future addendum if anything ever references it.

## Provenance

- Ladder driver + logs: `phase1/b71-ladder/` (driver-b71.sh,
  driver.log, step records, all six hostgate run logs).
- The addendum mechanism + error-writeback patch live in
  jak-proper-work's working tree on `b69-gap-retry`,
  labelled Ghost work; nothing committed, nothing pushed.
- Azahar: plain 2127.0.1 via the programme harness;
  evidence under `builds/b71-azahar-gate/`.
