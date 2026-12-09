# Build 72 worklog — CL1+CL2 folded in, the 44 survivors closed (0 live gaps), the method-slot mechanism convicted, INT.DGO links

Tree: `phase1/spike2-b72` (copied from spike2-b71; BUILD_NUM 72 in
build-cia.sh, Makefile, source/main.c). CIA: `JakP0-Build72.cia`,
1,867,712 B, SHA1 `f3158eb90ffc6281a81bbd49e95c217a36c952de`,
parse-back title `0004000004A4D000`, version **63.9.0** ✓.
Shipped binary = the stretch-probe build (additive logging after
the verdicts; the pre-probe build, SHA1 `81300443…`, passed the
same Azahar gate first and is superseded — the B71 pattern).
**Both gates PASS.** Nate's hardware run is the verdict.

## Conclusions spent

- **CL1 report** (phase1/compiler-lane-cl1-report.md): all 39 IR
  roots closed, record 5,857 forms / 44 live gaps; the live tree is
  `~/jak-toolchain/jak-project` (the workspace copy is a STALE
  snapshot — never built from); the progress-draw/progress-pc
  supersede pair nets 5,855 forms / 46 gap entries exactly as the
  report frames it (record surgery #1, below).
- **B71 worklog**: the cpad template (a missing global = a define
  that exists in the decomp sources but never entered the corpus);
  the addendum pattern (record-chained, one-by-one admission — a
  blanket defer pass is how boot-crash defines sneak in); the
  method-slot crash signature from the un-deny retest
  (`blx` to EE+0 through a zero slot, from a load-time constructor).
- **Azahar gate doctrine** + **gate priority** (Jak first) +
  **evidence under the workspace tree, never /tmp** (the /tmp wipe
  bit this session — two gdb logs were lost; everything decisive
  was re-captured into the workspace).
- **The Witness design**: unchanged this build; the B72 Azahar run
  shows JAK/72 packets with the new GK numbers,
  verdict=DISPLAY-LOOP-LINKED, statics_ok=1, discrx=0 in Azahar
  (its soc layer refuses the stream — hardware is the reading).

## The ladder run — 44 survivors → 0 live gaps

Base: CL1 record (5,857 forms / 44 live gaps) + surgery #1
(progress-draw's draw-progress + draw-notice-screen → superseded;
progress-pc's copies are the load-time winners per game.gd order)
= **5,855 forms / 46 gap entries**, the CL1 report's framing.

- **Step A** (addendum-b72.gc, 15 forms): 15/15 admitted.
- **Step B** (retry the 19 gap objects): 40 of 44 closed →
  5,895 forms / 6 gap entries. Error-writeback exposed the next
  blockers by name (speedruns → *hub2-cell-list*, sky-tng →
  set-sky-vf23-value, process-drawable → draw-bone-lines,
  progress-pc → *button-bind-names*).
- **Step C** (addendum-b72b.gc, 5 forms): 3 of 4 closed →
  5,898 / 3. **Step D** (addendum-b72c.gc, 1 form): do-joint-math!
  landed. **Final: 5,899 forms / 2 gap entries, both superseded.**
- **Surgery #2**: progress-pc's draw-options (landed step B)
  duplicated progress-draw's already-landed draw-options — the
  ladder's cross-replay supersede blind spot again; the older copy
  → superseded. **Shipped record: 5,898 forms / 1,705 defuns /
  3 gap entries (all superseded) / 0 live gaps**
  (`gklite/ladder-b72-stop326.json`).

### The four root causes (all convicted, none guessed)

1. **Missing globals (31 forms)** — every define exists verbatim
   in the decomp sources but never entered any corpus, by four
   mechanisms: (a) 'static/'debug defines dying silently in the
   ladder's DEFER pass; (b) heads outside DEF_HEADS classified
   'exec' and skipped silently (define-perm, def-progress-carousell,
   def-language-remap-info, def-mips2c, top-level kheap-alloc);
   (c) corpus-b59 SKIP comments; (d) defines nested in
   `(#when PC_PORT ...)` blocks the ladder's expand() doesn't
   unwrap. Fixed with the addendum pattern, the cpad template.
2. **NullType `get_size_in_memory` ×5 — a compiler bug, not a
   corpus problem.** All 5 forms contain one quoted `'none`; the
   slice driver's type-table builder calls `get_size_in_memory()`
   on the NullType for the symbol `none` and throws. **CL2 fix**:
   one guard in `goalc/armv6_slice_main.cpp` (skip NullType
   entries), labelled "Compiler lane CL2". Trust: probe compiles;
   CL1-vs-CL2 byte-identical `.s` AND `.h` on both plain corpora.
   CL1 binary kept at `armv6-bin/goalc-armv6-slice-cl1`.
3. **game-option type drift ×4 — a stale type seed.** The slice
   front-end seeds from the PS2-era all-types.gc (40-byte
   game-option); the PC fork's progress-h.gc shape is 84 bytes.
   Fix = a seed overlay (`tools/rung3/all-types-b72.gc`, only the
   game-option entry replaced) + wrapper `tools/rung3/goalc-b72.sh`
   (`--all-types` flag), threaded through the ladder and
   hostgate.sh. The default seed is untouched, so B68–B71 corpora
   still reproduce byte-exact with the frozen/CL1 binaries.
4. **The method-slot family** — see the conviction below.

**Ladder tooling patch (B72)**: `LADDER_ADDENDUM_APPEND=1` in
game_ladder.py — replaying a record that already carries an
addendum previously made LADDER_ADDENDUM a silent no-op (it cost
one wasted driver run before it was caught); now new forms append
and only they go through the live pass.

## Housekeeping from CL1 — done

- **Patch regenerated**: `tools/opengoal/armv6-goalc-target.patch`
  now describes the LIVE tree (21 files: the CL1 IR changes, the
  CL2 guard, and B65-era compiler work the stale snapshot predated;
  178,741 B vs the old 171,450 B). Upstream pin re-verified
  (open-goal/jak-project `acf0c392…`); round-trip proven: the new
  patch applies to upstream@pin and reproduces all 21 live files
  byte-for-byte.
- **Supersede pair resolved** as surgeries #1/#2 above.

## The method-slot mechanism — CONVICTED (the 5 stay denied; the fix is B73's headline)

The un-deny retest was re-run in this build as an experiment
record (shipped record + the 5 DEFER_DENY defines admitted last,
the most favourable ordering; scratch tree spike2-b72x, deleted
after; evidence `phase1/b72-ladder/undeny/`). It segfaults in the
qemu gate exactly as B71's retest did. This time the crash was
run to ground:

- **gdb**: PC = `0x48a000` = the EE base itself; caller =
  `gkfn_(method new texture-pool)` from `gkfn_top_level`.
- **Disassembly** of `(method new texture-pool)`: it allocates
  via type `object`'s slot 0 (bridge_new_method ✓), then performs
  the `initialize!` dispatch: `ldr r3, [obj, #-4]` (the object's
  type tag), `ldr r3, [type, #52]` = method slot 9, `blx` — with
  the slot read as 0, the call lands at EE+0.
- **The slot was NOT unfilled.** A gdb log of all 1,578
  `bridge_method_set` calls shows texture-pool's slot 9 WAS
  registered (`type=0xdcf90 id=9`, a sane function value), and
  the addendum ordering put every registration before the define.
- **The type read itself is wrong.** `bridge_new` /
  `bridge_new_method` stamp the type word at `obj+0` and return
  `obj` — but the compiler's basic-pointer convention (the real
  GOAL convention) is **base+4, type tag at ptr−4**. The dispatch
  therefore reads the word at `obj−4` — which in gk-lite's heap
  is the allocation block header's second word, not the type.
  For texture-pool that word is 0 → "type" = EE+0 → slot read in
  the zero page → call to EE+0. The B67/B71 symptom ("dispatch
  through an unfilled slot") was this, read one level too shallow.
- **Why nothing else ever hit it**: texture-pool's custom `new`
  is the first code path in the corpus that performs a *virtual
  dispatch on a freshly bridge-allocated basic object*. Field
  reads/writes through the same pointer are uniformly shifted
  and self-consistent, which is why e.g. the cpad list works.
- **Fix (B73, NOT in B72 — one variable per build, and this one
  moves every basic pointer in the kernel)**: the two bridges
  allocate `size + 4`, stamp the type at the base, return
  `base + 4`; audit the other basic-returning paths; then re-run
  the un-deny admission as a boot retest. The 5 globals stay
  DEFER_DENY in B72's shipped record.
- **Secondary wart (same family, observed)**: the registration
  for `(method do-joint-math! process-drawable)` (id 17) is
  dropped by bridge validation — BADTYPE, its generated
  registration passes a statics offset (`0x390b0`) as the type
  instead of the runtime type object. The method compiled and
  "landed" in B72 but is not actually registered; a future call
  would meet the same zero slot. Named for B73 alongside the fix.

## The hostgate hang — an environment conviction (not a corpus defect)

The B72 qemu gate initially "hung": zero output, guest burning
CPU, never finishing — while B71's shipped gate ELF passed in
~2 s. Bisecting it (breakpoint gates, exec traces, CPU sampling)
eventually produced the control that convicts it: **the B71 tree
rebuilt with the current devkitARM gcc 16.1.0 hangs identically;
the B71 ELF built with Ubuntu's gcc-arm-none-eabi 13.2.1 passes
in ~2 s.** The gate harness's compiler had silently changed when
/usr/bin/arm-none-eabi-gcc vanished in a reprovision and
hostgate.sh was pointed at devkitARM. `scripts/hostgate.sh` now
pins the gate compiler (labelled Build 72): /usr/bin
gcc-arm-none-eabi 13.2.1 when present, devkitARM only as
fallback. With it, the B72 gate runs clean (below). The corpus
was never the problem — worth remembering: the same trap would
have eaten any build gated that week.

## Gates

**qemu hostgate: ALL-PASS** (`builds/b72-azahar-gate/
qemu-hostgate.out`): replay reproduced **5,898 forms**;
`PROPER summary fails=0 fail_lines=0 evidence_missing=0
name_mismatch=0 verdict=ALL-PASS`; name-check 3,461 lines,
0 mismatches. GK init: **syms=4824 funcs=4398 types=524
statics=604796 fixups=12589**.

**Drift (B71 → B72, device ELFs)**: manifest tables grew
(gk_fixups/gk_func_names/gk_sym_names/gk_type_*) and kernel
functions recompiled against the new manifest constants
(gk_init −16 B, gk_census −4 B, the known get_arg pairing
artifact). **No library drift.** Evidence:
`phase1/b72-ladder/drift-b72.txt`.

**Azahar visual gate: PASS** on the shipped binary (evidence
`builds/b72-azahar-gate/evidence-20261208-164230`; the clean
pre-probe build passed identically first,
`evidence-20261208-163737`):

- GK init line equals the new record to the digit.
- TIT verdict exact: `objs=15 linked=13 partial=0 code=2
  fixups=7100 sym=110 typ=1094 miss=0`; `BOOT verdict=DGO-LINKED`.
- VI1 verdict exact: `objs=55 linked=43 partial=0 code=12
  fixups=35929 sym=2500 typ=19994 miss=0`. (VI1 intern_sym reads
  105 vs B71's 107 — the enlarged corpus already knows two of
  the symbols VI1 used to intern fresh; the link counts all
  match.)
- Frames inspected: bottom-screen selector up and legible
  (JAK AND DAXTER / **B72** tag / START GAME highlighted /
  TITLE chip / KEYS pill), no exception dialog.
- **Null-parent count: 8 — unchanged** (B68/B70/B71: 8).
  Reported honestly, with a correction to B71's framing: the
  count did not move even though the defstate gaps are now
  ALL closed — the wart's parents are not missing defstates
  from the record. The suspect pool is now: states whose
  parents live outside the ladder's game.gd walk, or parents
  that are #f at that point in the real game too.

**Stretch — LANDED.** After VI1 links, the probe links a
second level DGO into the same arena: **INT.DGO (the intro
level)** — `objs=8 linked=7 partial=0 code=1 fixups=4205
sym=52 typ=2083 miss=0`, arena cursor 0x18f92e0 → 0x1a89b80,
title + two levels co-resident. Where it stops: linking is
all it does — no level code is called or displayed yet; the
road's next step is calling play.

## Watch item — statics headroom

B72 statics = 604,796 B of the 606,208 B GK_STATIC_REGION:
**1,412 B of headroom left.** The next build that grows the
statics image must raise GK_STATIC_REGION (gklite.h) in the
same step, or statics_build will refuse the image.

## HELD register

- **The 5 DEFER_DENY globals** — mechanism convicted above;
  admission waits on the B73 kernel basic-pointer fix + boot
  retest. In the shipped record they remain dormant addendum
  entries 1–5.
- **do-joint-math! registration wart** (BADTYPE, statics-ref
  type arg) — B73, same lane as the pointer fix.
- **Statics region** — 1,412 B headroom (above).
- **JK ETC1 cross-port note** (from the M5B17 lane, filed
  `phase1/b72-ladder/held-register-note-jk-etc1.md`): JK's
  codec was convicted on three PACK-PIXIDX facets (little-endian
  u64 colour blocks; selector index ((1−p1)<<1)|(p1^p2);
  180°-rotated selector scan). Jak's `fr3_to_tex.cpp` is
  UNCHECKED against them — outside B72's scope (no texture
  conversion touched); the check is owed by the next Jak build
  that touches texture conversion or colour correctness.
- **CIA version scheme**: builds 64–126 ride 63.(n−63).0;
  a new scheme must be picked before Build 127.
- **Witness discovery** still never fired (discrx=0 in Azahar;
  the unicast/hotspot tests remain Nate's two-minute calls
  during a hardware run).

## Provenance

- Ladder: `phase1/b72-ladder/` (driver-b72.sh, step records
  rec-b72-a/b/c/d.json, ladder-b72-final.json, addendum run
  logs, CL2 trust evidence in cl2-trust/, patch-regen evidence
  in patchregen/, the gate-hang investigation logs, undeny/
  experiment evidence, drift + nm tables, build logs).
- Azahar: `builds/b72-azahar-gate/` (run-gate.sh, both
  evidence dirs, qemu-hostgate.out + run log).
- Tree + ladder changes are uncommitted on the jak-proper-work
  working tree (branch b69-gap-retry lineage) for Nate's call.
  No pushes, no merges.
