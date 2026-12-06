# Build 35 (PROPER-1) — worklog

Rung 1 of the proper programme (phase1/proper-programme-
scope.md's ladder), on the PROPER-0 tree: the tree is
phase1/spike2-b35, copied from spike2-b33. Frozen identity
unchanged (UniqueId 0x4A4D0 / CTR-P-JAK1 / title
0x0004000004A4D000); version **35.0.0** (34 is the colour
lane's, still unrun). One selector entry — "PROPER-1:
GOAL kernel proof (rung 1)" — runs the full ladder.

## 1. The census gap: convicted, and it was never the kernel

PROPER-0's open item: after the kernel proof ran, village1
failed to load deterministically, no reason logged, so the
level-resident census never happened. The suspect by
construction was the resident 32 MiB EE block.

**Conviction: the proof section bypassed `applyLevel()`.**
`properProof()` (B33 main.c) called
`loadLevelData(&LEVELS[0])` directly. `applyLevel()` is the
only place that points the `cfg_*` globals at the selected
level — including `cfg_data = lv->geo` =
"village1-full-shrub-geo0.bin". The selector's level path
calls it before every load; the proof never did. So
`cfg_data` still held its compile-time default,
"village1-full-geo0.bin" (main.c), and `vsLoadScan()`'s
first act — `fopen("sdmc:/jak3ds/village1-full-geo0.bin")`
— returned NULL and the function returned false, silently.

Evidence chain:
- Source: `applyLevel` (main.c) is the sole writer of
  `cfg_data` from a LevelDef; `loadLevelData` never sets
  it; the proof called the latter only.
- Package: the shipped B33 zip contains
  village1-full-shrub-geo0.bin and NOT
  village1-full-geo0.bin (zip listing). The shipped
  config.txt carries no `data=` key (defaults only; its
  own header says the selector overrides those keys).
- The hardware log's shape: `SELECT level=village1
  geo=village1-full-shrub-geo0.bin` (the SELECT line reads
  `lv->geo` directly — the right name), then `LOADARM`,
  then `HEAP ... lfree=45031168`, then `LOAD FAILED` with
  zero lines between HEAP and LOAD FAILED — exactly the
  vsLoadScan fopen path, which logs nothing before its
  first return. Split-brain confirmed: availability and
  the SELECT line use `lv->geo`; the actual open used the
  stale global.
- The kernel is acquitted on mechanism: the EE block is a
  BSS array (`gk_ee_base` in gklite.c), resident from boot
  whether or not `gk_init` has run; gk-lite never touches
  the libc or linear heaps; the log's lfree=45,031,168 is
  the normal B32-era entry reading for this build family.

Fix: the proof now runs the cheap split anyway (it is the
honest instrument, and it makes the census structural
rather than incidental): village1 loads through the
selector's own path (`applyLevel` + `loadLevelData`)
**before** `gk_init` (`PROPER load-split pre-kernel
village1=OK|FAILED`), unloads, and loads again after the
checks for the census. Either arm failing prints its
LOADFAIL stage.

**Loader instrumentation.** Every geometry-load failure
return in all three arms now goes through
`loadFail(stage, detail)`, which logs
`LOADFAIL stage=<arm>-<phase> detail=<path> lfree=<n>`
and stores the reason for `loadLevelData`'s LOAD FAILED
line (`reason=` suffix). 18 sites: window-open/header/
texrec/nch/alloc/arena/scan, vs-open/header/texrec/nch/
alloc/scan, legacy-open/header/texrec/nch/chunk (the
legacy chunk path keeps its GEOFAIL line; the LOADFAIL
points at it). Texture/cast failures still do not fail a
load and are untouched.

## 2. The goalc clone is gone; the rung-1 slice is hand-emitted

Re-cloning was the plan's first step; it failed on facts:
`/tmp/opengoal` no longer exists (the clone lived in /tmp;
no backup under ~/workspace/backups, no goalc binary
anywhere checked). What survives from Build 33: the
generated artefacts (gensrc/slice.s, gensrc/offsets.s,
gensrc/hostgate.c), the shipped slice (source/gkslice.s,
byte-identical in this build), and gklite/corpus.gc.

Consequence, stated plainly: rung 1's new GOAL functions
(source/gkslice1.s, 7 functions) are **hand-emitted in the
generator's exact output style** — same register
conventions (scalar args/results as bit patterns in GPRs;
r9/r10/r11 environment), same symbol-cell addressing
(`[r10, r12]` EE-indexed loads), same prologue shapes —
and corpus.gc now carries the full rung-1 GOAL source
(deftypes, the record-carrying static, all new functions)
as the regeneration source of truth. The manifest
(source/gkmanifest.h) was hand-extended in the
generator's format: Build 33's 16 symbols and 13 functions
are byte-identical and unmoved (the shipped manifest's
first-use order is the corpus's, with vector-dot heading
the function table); rung 1 appends symbols 16–36 and a
second function table (gk_func_table1) so gkslice.s stays
untouched. **Regeneration debt:** when goalc is next
available (re-clone + re-apply the ARMv6 target per
build33-worklog), regenerating from corpus.gc must
reproduce gkslice1.s and the extended manifest; until
then the hand-emitted slice is the shipped artefact and
the host gate below is its proof.

## 3. Rung-1 kernel work (source/gklite.c)

**(c) Free-list kmalloc — first, because everything else
allocates.** One allocator core (gk_heap) over EE
regions: 8-byte block headers (payload size | used bit,
next-free link), payloads rounded to 8, address-ordered
coalescing free list, first-fit, split at ≥16 B
remainder. Instances: the common heap (1 MiB) and one
pool per process (256 KiB), replacing both PROPER-0 bump
allocators. GOAL-visible: gk-kmalloc / gk-kfree /
gk-pool-free join gk-pool-alloc. **Accounting change,
priced openly:** every allocation now costs its 8-byte
header, so PROPER-0's pool check reads differently —
the pool test's 64-byte block sits at **pool_base + 8**
(not pool_base) and pool_used is span accounting
(64 + 8 = **72**, not 64). The check's own formulation
(cell in-pool, used ≥ 64) still passes; the rung-1
checks state the exact new numbers in advance (below).

**(a) Catch frames as GOAL objects.** A dedicated EE
region (GK_CATCH_OFF 0x600000, 4 KiB/process) holds a
per-process stack of catch-frame objects (144 B: type
header, tag, code, prev link, and the captured gk_ctx).
`gk-catch-begin(tag)` links a frame and captures the
continuation; `gk-throw2(tag, code)` walks the current
process' frames and, on a tag match, unwinds
**in-process** — the scheduler never sees the throw.
No match keeps PROPER-0 semantics exactly (process dies
THREW, code recorded). `gk-catch-end` / `gk-catch-depth`
complete the surface.

*Design correction, convicted at the host gate:* the
first implementation captured the continuation inside
the C bridge (setjmp-style). It segfaulted, and the
mechanism matters: the bridge's frame is dead the
moment it returns — the thrower's own call chain reuses
that stack — and the bridge's callee-saved registers are
the bridge's, not the GOAL function's. The capture now
happens in an asm wrapper at the call boundary
(`gk_catch_begin_wrap`, gk_asm.s): the C half
(`bridge_catch_alloc`) only registers the frame; the
wrapper stores the **caller's** r4–r11, sp-at-call, and
return address into the frame's ctx. That is the
setjmp-safety shape: the resumed frame (the GOAL
function) is still live at throw time, and its saved
slots sit above the captured sp, where deeper calls
never write. `gk_catch_capture` was removed.

**(b) Format.** `gk-format(fmt, a0, a1, a2)` is the
GOAL-visible service: fmt is the EE offset of a
NUL-terminated string; %d/%x consume int args, %s
consumes an EE string offset (bounds-checked), %%
escapes; output goes through the kernel log sink;
returns the rendered length. gk_logf remains the
kernel's C-side sink only.

**(d) Types, `new`, statics.** Type objects (32 B:
type_of, parent, size, name_cell, inline name) are
built at init into a dedicated region from the
manifest's type table — type, basic, proper-pair
(12 B), proper-rec (20 B), catch-frame (144 B). A
type's name symbol holds the type object in its value
cell, as in GOAL. `gk-new(type_cell, heap_sel)`
validates the cell holds a type object, allocates the
type's size (common heap or the caller's pool), zeroes
it, writes the type header. Statics: the statics image
(gkslice1.s .data — the *proper-rec* object with its
record words zeroed, plus the two string statics) is
copied into the EE statics region at init and the
manifest's fixup table resolves its records: word 0 →
the proper-rec type object, word 1 → the vector-dot
symbol's value-cell offset, word 2 → the vector-dot
function value, word 3 → the proper-pair type object;
word 4 is the immediate 1234. This is the runtime half
of the record-fixing pass; the compiler half is the
regeneration debt above.

## 4. The checks, with expectations stated in advance

All of these ran at the host gate (qemu-arm, the real
ARM code) before the device build: **ALL-PASS**.

- alloc first-fit: A/B/C = alloc(256) ×3 on the pristine
  common heap → 0x10008 / 0x10110 / 0x10218.
- alloc coalesce: free(A), free(B) → one 520 B free
  payload; alloc(512) → 0x10008, whole block, no split.
- alloc restore: free all → alloc(512) → 0x10008 again;
  post-checks census shows the heap back to one free
  block (largest_free = size − 8 when untouched).
- alloc churn+oom: 200 × {alloc(96), alloc(48), free,
  free} stable; alloc(2 MiB) → 0, heap unchanged.
- statics fixup: *proper-rec* at 0xC000, words =
  (0x8060, 0x1038 [the vector-dot value cell], the
  vector-dot function value, 0x8040, 1234);
  gk-rec-num returns 1234 through the kernel call path.
- format: gk-fmt-test renders exactly
  "PROPER-FMT val=4242 hex=abc str=jak-one end" and
  returns 43.
- new: gk-make-pair(40,2) → 0x10008 (header 0x8040,
  fields 40/2); second pair → 0x10020; free the first,
  make-pair(7,7) → reuses 0x10008.
- math regression: PROPER-0's ten checks, unchanged
  vectors and bit-exact expectations — 10/10.
- proc regression: suspend/resume (RETURNED 222, cell
  222, 1 suspend), throw (THREW 77, cell 333),
  pool+exit (EXITED, cell = pool_base + 8, used = 72).
- catch-frame: throw2(55, 777) inside a tag-55 frame →
  RETURNED, retval 777, cell 777, catch hits +1.
- catch-nested: frames 11/22; throw2(22, 555) caught
  inner, throw2(11, 666) caught outer → RETURNED 999,
  cells (555, 666), hits +2.
- catch-miss: frame 33, throw2(44, 888) → THREW 888,
  cell 0, hits +0.
- pool-freelist: x = alloc(64) = pool+8, y = alloc(32)
  = pool+80, free(x), z = alloc(48) = pool+8 (split
  reuse); catch depth 1 after begin, 0 after end;
  RETURNED 4242.
- catch accounting over the proc section: throws 5,
  hits 3, exits 1.

Census (host gate): pre-level — EE 33,554,432 B;
symtab 39 slots / 312 B; types 5 objects / 160 B;
statics 104 B, 4 fixups; common heap used 0, one free
block of 1,048,568; stacks region 524,288 B; EE
headroom 28,835,840 B (identical to PROPER-0's — the
new regions live in the EE block's free span).
Post-checks: common used 856 (the math scratch and
result cells, still live by design); pool-test pool
used 72; pool-fl pool used 96 (y 40 + z 56 spans; x
freed and coalesced). The level-resident census is the
hardware run's to print: kernel census + the harness's
`PROPER census level-resident heap lfree=... chunks=...`
line, in one run — kernel heaps, renderer residency,
and the linear heap measured together.

## 5. Device build + package

Device build clean (make, devkitARM). CIA built by
build-cia.sh; **TMD parse-back verified** with the
parser calibrated on Build 33's CIA in the same run:
ticket TID == TMD TID == 0x0004000004A4D000, version
35840 = **35.0.0**. Package:
builds/jakp0-build35-sdcard.zip (52 files; every data
bundle byte-identical to Build 33's zip — CRC-compared;
only the CIA, the .3dsx, and config.txt differ). Card:
builds/TEST-CARD-PROPER1.md.

Azahar smoke: attempted once (azahar-run/azahar-b35.sh,
240 s wall, autofirst=1 + autoproper=1) — **no result:
the harness never wrote a log** (evidence-walk-
20261205-184820 holds only the emulator's stdout; the
qt-config.ini seed was also absent in this
environment). The known VM starve pattern from the
B31/B32/B33 smokes; stated plainly, not retried. The
qemu-arm host gate above is the pre-hardware
evidence; the hardware run is the verdict.

## 6. What rung 2 needs

- The process-mix soak (the scope's named preliminary):
  many synthetic processes with interleaved suspend /
  catch / pool churn, pricing frame-time composition
  risk before game code depends on the model.
- Catch frames created by GOAL code itself (the `catch`
  special form) rather than kernel primitives — gated
  on goalc's return (the regeneration debt).
- `format` with GOAL's real ~-escape syntax and output
  destinations (files, strings); PROPER-1's is a
  %-subset behind one primitive, log-bound.
- kmalloc's remaining discipline: level heaps and the
  two-slot level lifecycle, when game code arrives
  (rung 3 pricing, not rung 2's).
- Statics emitted by the compiler's own record pass —
  the regeneration debt again; the runtime half here
  is ready to consume them.
- The full slot-recycling receipt for process pools
  under GK_MAX_PROCS pressure (spawn currently prefers
  EMPTY slots; dead-pool recycling at respawn is the
  stated discipline but the synthetic set — 7 spawns
  in 8 slots — never forces it).
