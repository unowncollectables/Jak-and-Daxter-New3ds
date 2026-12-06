# Build 39 (PROPER-2) worklog — rung 2 of the proper programme

**Renamed: developed as Build 37, shipped as Build 39** (Dec 5, 2026):
Nate already has 38.1 installed, so this build is stamped **39.0.0**,
package `builds/jakp0-build39-sdcard.zip`, card
`builds/TEST-CARD-BUILD39-PROPER2.md`, push list
`repo-push/jak-build39.paths`. The tree keeps its name `spike2-b37`
(`BUILD_NUM 39`, CIA `JakP0-Build39.cia`).

**Status: SHIPPED Dec 5, 2026, awaiting hardware.** (Earlier status: IN PROGRESS.) Tree: phase1/spike2-b37 (copied from
spike2-b35, the PROPER-1 tree). Version 37.0.0 (36 is the
harness colour/stale-LOD build). One selector entry,
PROPER-2, runs the whole ladder: PROPER-0/1 regression +
rung-2 checks + the level-resident census reprint.

## The three items

1. **Retire the regeneration debt.** PROPER-0's goalc
   ARMv6 target lived in a /tmp clone that was cleaned;
   rung 1's slice was hand-emitted in its style. The
   target is rebuilt in the durable clone at
   tools/opengoal/jak-project and the full corpus
   regenerated from gklite/corpus.gc. The proof section's
   values are the regression test.
   *(gate evidence: PENDING — see below)*
2. **Process-mix soak.** Kernel change first: gk_spawn
   now recycles DEAD slots (RETURNED/EXITED/THREW) when
   no EMPTY slot remains; live slots are never recycled
   (a spawn with all 8 live still fails — receipt
   printed). A switches counter prices scheduler
   activations. The soak: 3 waves × 8 workers × 24
   rounds of pool churn (rotating free order), common-heap
   churn, catch/throw cycles, suspends. Predictions
   stated in the proof code before the run: per wave
   suspends +192, activations +200, throws +24, hits
   +24, recycles +7/+8/+8, every pool back to used=0
   with one 262136-byte free block, common heap ending
   exactly as it began.
   **Kernel-side pre-verification (host, old slices):**
   a throwaway C test against the PROPER-1 slices proves
   the recycling discipline + switch counter on their
   own: 9th spawn while live = NULL; 8 suspend-tests =
   16 activations; wave 2 = 8 recycles, all RETURNED 222.
   ALL-PASS.
3. **Compiler-emitted forms.**
   - Catch frames by GOAL's own construction: the corpus
     defines gk-catch-frame (140 B, kernel-identical
     layout), allocates it with gk-new from the process
     pool, and arms it via the new gk-catch-arm primitive
     (bridge_catch_arm_pre links; gk_catch_arm_wrap in
     gk_asm.s captures the continuation — same discipline
     as gk-catch-begin's wrap). Disarm is the normal path.
     The context capture stays a kernel primitive, as in
     the real kernel (whose catch-frame new is an
     asm-func); the frame object, its allocation, and its
     lifecycle are GOAL's.
   - Record statics, two routes now: *proper-rec* keeps
     its top-level set! construction — and the kernel
     RUNS the generated top-level function once
     (gk_run_top_level), which is how GOAL itself loads a
     file; the records land with the same values the
     PROPER-1 fixup table wrote. *proper-rec2* is built
     by static construction ((new 'static ...) with field
     initialisers) so the compiler's static builder emits
     the records for the fixup pass.
   - format with GOAL's real ~ syntax: bound to the
     all-types extern `format` ((function _varargs_
     object)); a new bridge consumes r0..r7 positionally
     (destination, format string object, args as the
     directives demand). ~D/~X/~S/~A/~C/~%/~~. Destinations:
     #t (log sink) and string objects (length word set to
     the count). The PROPER-1 %-style gk-format stays.
   - Strings are real objects now: regeneration turns
     *proper-fmt* / *proper-str* from PROPER-1's raw char
     arrays into StaticString objects (header, length,
     chars at +8). Both format bridges read either form
     (discriminator: the length word), so the PROPER-1
     format check's expectations are unchanged.

## Environment repairs (this session)

- qemu-arm was also a /tmp casualty: recovered as
  qemu-arm-static 7.2 into tools/qemu/ (durable). The
  B35 baseline gate reproduces ALL-PASS under it.
- arm-none-eabi-gcc + devkitPro are present; the b37
  device build compiles/links clean with the kernel and
  proof edits before the regenerated slices land.

## Gate evidence (Dec 5, 2026, Grok box)

### Environment
- goalc built from `tools/opengoal/jak-project` (target
  `goalc-armv6-slice` only; out-of-tree dir `tools/opengoal/goalc-build`).
  It used pip cmake and pip-ninja in `tools/opengoal/`, apt nasm, and
  `-DSDL_UNIX_CONSOLE_BUILD=ON`. Use `-j3` because `-j7` OOM-kills
  cc1plus. The binary must run from inside the jak-project tree
  (project-path lookup), so it is copied to
  `jak-project/armv6-bin/`.
- The patch backup `tools/opengoal/armv6-goalc-target.patch` was
  re-exported (`git diff HEAD`, 19 files) with this session's fixes.
- Host gate toolchain: Debian `arm-none-eabi-gcc` 14.2 + newlib
  rdimon, and qemu-arm-static **7.2** (from the bookworm .deb, kept at
  `tools/qemu/qemu-arm-static-7.2`). devkitARM's rdimon hangs under
  any qemu, and the system qemu 10 cannot map the low ELF.
- Scripts: `work-b37/regen.sh` (regenerate the slice),
  `work-b37/gate.sh` (regen + build + run the gate).

### The regeneration debt is retired, and it was bigger than "pending"
The corpus's rung-1/rung-2 half had **never been compiled**. PROPER-1's
slice for it was hand-emitted. Running it through goalc found these
defects, each fixed by its root cause:

Corpus (`gklite/corpus.gc`):
1. `gk-soak-step` was missing one `)`, so the reader failed.
2. `(pointer int)` cells: GOAL's `int` is 64-bit, so `(-> cell 1)` hit
   byte 8. The C side's cells are int32, so all 20 became
   `(pointer int32)`. The PROPER-0 tests only ever touched cell 0,
   which is why this never showed.
3. The `proper-rec` fields were typed uint32 but assigned
   symbol/function/type values. They are now `symbol`/`function`/`type`.
4. Typing: pool-fl test stores became `(the int …)`, and the
   self-recursive `gk-soak-step` gets a `define-extern` first (otherwise
   GOAL resolves the call as a method).
5. `*proper-rec*` was `(new 'global …)`, which calls the type's `new`
   method. gk-lite has no method tables, so it is now
   `(new 'static …)` + the top-level `set!` forms (still "set!
   construction run at top level").
6. `*proper-rec2*`'s `:fn vector-dot`: GOAL's static builder cannot
   take a named function's value (it is not a compile-time constant;
   real GOAL reaches functions through symbol records). rec2 now
   carries `:fn-sym`, `:ty (type-ref proper-pair)`, `:num 777`, and its
   fn word is 0. The check expectations (hostgate + main.c) moved to
   `fn=0`.

ARMv6 goalc target:
7. `deftype` emitted a runtime `type-new` with a 64-bit flags word
   (`LoadConstant64 0x90000000c`) plus an inspect method. On ARMv6 both
   are skipped: gk-lite builds types from the manifest table
   (`compilation/Type.cpp`, guarded on the instruction set).
8. Basic addressing: goalc derefs basics GOAL-style (pointer = header +
   4), but gk-lite, the PROPER-1 hand slice and every kernel check
   address them by header. The slice driver sets
   `g_basic_offset_override = 0` (`common/type_system/Type.cpp`,
   `StaticObject.cpp`), so field offsets match the kernel's layout.
   **Rung 3 must revisit this** (the real game is GOAL-style).
9. Symbol mangling kept `-`, which GAS rejects. `-` now becomes `_`
   (PROPER-0's style).
10. Manifest statics: the driver paired `define` names with image
    statics by order, which broke as soon as a function body carried
    its own string literal (duplicate, conflicting `GK_STATIC_*_OFF`).
    Now the generated top-level stores every define'd static's address
    into its symbol (GOAL's own load semantics). The manifest emits
    `GK_TOPLEVEL_SETS_STATICS`, and `gklite.c` skips its hand-set
    symbols under it.
11. The format prelude typed `gk-format`'s args `uint`. It is now
    `object` (strings are objects).

Kernel (`gklite.c` / `gk_asm.s`):
12. GOAL passes up to 8 args in r0..r7. AAPCS C reads only r0..r3, so
    `format`'s 5th/6th arguments (`~C`, `~S` in the 6-argument test)
    were lost. `gk_format_real_wrap` (gk_asm.s) spills r4..r7 as the
    C bridge's stack arguments.

Prediction correction (stated in advance, wrong arithmetic):
13. Soak recycles were predicted as wave 1 +7, then +8 +8. The ladder
    spawns **9** processes before the soak (the two catch-form tests
    were not counted), so one slot was already recycled and the soak
    meets 8 dead slots: **+8 every wave**. Behaviour by construction;
    the expectation was corrected in hostgate.c and main.c, and the
    original wording is kept beside it.

`source/gkslice1.s` (the hand-emitted rung-1 slice) **retires**: the
single regenerated `source/gkslice.s` (SHA1 4e62c0bf…, 28 functions,
51 symbols, 216 statics bytes, 9 fixups) and `source/gkmanifest.h`
replace both slices. The pre-regeneration copies are in
`work-b37/pre-regen/`.

### Host gate (qemu-arm 7.2): ALL-PASS, 36/36 checks
`gensrc/hostgate-proper2.out`:
- PROPER-1 regression on the regenerated slice: alloc 4/4, statics 2,
  format 1, new 2, math **10/10 bit-exact** (vector-dot bits
  0x42000000, normalize-zero +0), proc 8/8 (catch-nested (555,666),
  pool-freelist cells as B35).
- PROPER-2:
  - rec2 PASS (hdr=proper-rec, sym=vector-dot cell, fn=0,
    ty=proper-pair, num=777);
  - format-tilde #t "PROPER-FMT2 n=4242 hex=abc ch=A s=jak-two end"
    (45) PASS, string-dest "FMT2D v=777 s=jak-two" (21) PASS;
  - catch-form (2025, frame 0x3c0008 inside pool 0x3c0000) PASS,
    catch-form-disarm PASS;
  - soak waves 0/1/2 each: suspends 192, switches 200, throws 24,
    hits 24, recycles 8, cells_ok, pools_ok, ninth spawn NULL, all
    PASS;
  - common heap identical before/after (856 used, 1 block).
- Census: ee_headroom 28,835,840, the same as B35.
- The math functions' code differs in size from B35's slice (the target
  now emits them, not the old generator) and still passes bit-exact.

### Device build
- `make CTRULIB=/workspace/jak-3ds-port/tools/ctru-b36-prefix`, with
  `-Wl,--wrap=__system_allocateHeaps` + the 38.1 heap-pin block and
  HEAPGRANT log line ported verbatim. `initSystem` calls
  `__wrap___system_allocateHeaps` (disassembly-checked).
- **Drift check vs B35 (last hardware-proven ELF of this line,
  `spike2-b35-cia.elf`):** the embedded libctru/citro3d paths are
  `/home/hatch/.../src/libctru` vs `tools/ctru-src/libctru` (both
  source-built). `nm -S`: **no library symbol differs in size**. The
  only differences are gk-lite (`gk_init`, `gk_spawn`, `gk_run_all`,
  `bridge_format`, tables), the regenerated slice functions, `main`,
  and the static `get_arg` copies.
- CIA `JakP0-Build39.cia` (288,192 B, SHA1
  93abf6ec46f36d431eac899b459464d7347de5af). Parse-back from the
  shipped zip: ticket TID == TMD TID == 0x0004000004A4D000, version
  39936 = **39.0.0**, icon at 258816. The .3dsx is
  `3ds/JakP0-Build39.3dsx` (SHA1 feec462e8ae75729925544af5a42d1cd20acbcbf).
- `builds/jakp0-build39-sdcard.zip` (79,379,291 B, 52 entries, SHA1
  2eece4923bcfabf66f5f72afefaa6b58c13d5182): the 38.1 package's data
  byte-identical, with CIA/.3dsx/config note swapped.
- No emulator smoke: the PROPER entry has no auto-select hook, and the
  host gate runs the same kernel + slice. The device-only parts
  (village1 loads, census, soak timing) are the card's questions.

## Rung 3 — concrete plan (ordered; not started)

1. **Pick the slice:** the game's own math substrate from OpenGOAL's
   decompiled tree (`goal_src/jak1/engine/math/`: `vector-h`,
   `vector`, `matrix`, `quaternion`, `trigonometry`, `math`). These are
   OpenGOAL's source files, not ISO data, and they compile without
   any DGO. Feed them through `goalc-armv6-slice` with the real
   `kernel-defs`/`gcommon` prelude in place of the corpus' stand-ins.
2. **Price the target's gaps from that compile, before writing
   code:** count asm-functions (`rlet` / VU `.lvf`/`.vmul` blocks),
   128-bit `uint128` ops (2 Int128 IR ops are stubbed), method
   definitions (`defmethod` needs method tables), and
   `(new 'global …)`. Each count becomes a work item; the first
   compile's error list is the inventory.
3. **Kernel object layout to the game's:** switch gk-lite to GOAL
   basic addressing (header+4) and drop `g_basic_offset_override`.
   Give type objects real jak1 layout (symbol, parent, size, psize,
   heap-base, allocated-length, method table at the jak1 offset) and
   make `deftype` emit a 32-bit `type-new` again. Re-run the full
   PROPER-2 gate as the regression before any game code runs.
4. **Process layout:** replace the pool-base r9 stand-in with the
   game's `process`/`thread`/`cpu-thread` field layout (from
   all-types.gc), so `(-> self …)` in game code resolves to real
   fields. The soak becomes the regression.
5. **Lower vector math to VFPv2:** VU macro ops become VFP sequences,
   checked bit-exact on host against a PC OpenGOAL run of the same
   functions (the host gate grows a "game math" section). Then the
   device card.
6. **Needs Nate's ISO (Rev 1 USA, on his PC; never on the box or in
   the repo):** none for steps 1–5. From the first DGO-backed rung on
   (game objects, levels, the collide mesh), he runs OpenGOAL's
   extractor on his PC. Its database accepts **SCUS-97124 with two
   ELFs** (the black label `ntsc_v1`, and the later revision `ntsc_v2`,
   game name `jak1_us2`), identified by ELF hash. Rev 1 should be
   the `ntsc_v2` entry, and the extractor prints which it matched.
   The `ntsc_v2` decompiler config exists but merges PAL/JP casts,
   so it is a less-trodden path than v1. The collide-mesh extractor
   lane lands here, before physics or player control is judged.
