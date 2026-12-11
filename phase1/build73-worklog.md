# JAK AND DAXTER — Build 73 worklog (Ghost, Dec 8, 2026)

**Build 73 (tree spike2-b73, CIA 63.10.0, title 0004000004A4D000).**
The bridge pointer fix + un-deny admission retest, per Build 72's held
register. House rules followed: shipped B72 tree untouched, evidence in
the workspace (`phase1/b73-ladder/`), no pushes, no merges.

## Conclusions spent (knowledge-spend rule)

- **The B72 conviction (gdb-proven):** `bridge_new`/`bridge_new_method`
  stamped the type at obj+0 and returned obj, but the compiler's
  basic-pointer convention is base+4 with the tag at ptr−4. Virtual
  dispatch on a freshly bridge-allocated basic read the heap header's
  second word as the type (0 → call to EE base). This is what killed
  every un-deny retest since B67. Fix direction named by B72: bridges
  allocate size+4, stamp the tag at base, return base+4.
- **Field offsets are allocation-relative; type sizes include the tag**
  (proven arithmetically against the texture-pool manifest size, 688 B,
  and the generated field accesses). Every other consumer in the
  corpus is pointer-relative, so a uniform +4 shift is self-consistent.
- **Statics headroom:** B72 image 604,796 B of GK_STATIC_REGION
  606,208 (1,412 B spare) — the region had to grow before admission.
- **B71 bisect discipline** for the admission retest: one define at a
  time, boot retest each, then all together; a faulting define is
  convicted individually, not as a set.
- **CL1/CL2 proof standard:** a kernel-wide change is proven by
  byte-identical behaviour on the existing corpus (hostgate ALL-PASS
  with the previous build's GK numbers), or every delta named.
- **Hostgate compiler trap (B72):** the gate ELF must be built with
  Ubuntu gcc-arm-none-eabi 13.2.1; `scripts/hostgate.sh` pins it.
- **Witness discovery has still never fired** on any port (held, below).

## What landed

1. **The bridge fix** (`source/gklite.c`): `bridge_new` and
   `bridge_new_method` allocate `t->size + 4`, stamp the type tag at
   the allocation base, and return base+4 — the compiler's convention.
   Raw-memory bridges (`gk-kmalloc`, `bridge_kmalloc4`, `gk-pool-alloc`)
   do not construct basics and are deliberately unchanged.
2. **The one C consumer of the old stamp position**, `bridge_catch_arm_pre`
   (GOAL-allocated catch frames), now validates the stamp at frame−4.
   Its other field reads were already pointer-relative and are
   unchanged. Gate evidence: catch-arm lines fire correctly on the new
   offsets (frames at …0c) in every B73 gate run.
3. **Free-side translation** (`gk_heap_free`): the first proof run
   failed exactly 2 checks — the PROPER pair test frees bridge objects
   through the heap free with the object pointer, which the old
   convention made identical to the payload. `gk_heap_free` now, only
   on its not-used failure path, recognises an object pointer (live
   type tag at ptr−4 + used block header at ptr−12) and translates it
   back to the payload. Raw frees of live blocks take the original
   path bit-exactly; a genuine double free still logs DOUBLE-FREE (its
   −4 word is a free-list link, and heap links never overlap the type
   region, so one can never pose as a tag). The pair checks in
   `gensrc/hostgate.c` and `source/main.c` were updated to the new
   contract (object = payload+4, tag read at ptr−4) with Build 73
   comments.
4. **Statics raise:** GK_STATIC_REGION 0x94000 → 0xA4000 (671,744 B;
   margin 66,948 B over the B72 image), GK_TYPE_OFF 0xA0000 → 0xB0000,
   GK_TYPE_REGION 0x60000 → 0x50000 (620 type slots; current 524 +
   DGO interns TIT 3 + VI1 27 + INT 3 = 557 ≤ 620). The B72 all-five
   experiment measured statics = 604,796 B with all five defines
   admitted, so the admission delta is 0 B; the raise is headroom,
   sized with the margin stated. All references go through the macros;
   the `_Static_assert`s hold at equality on both boundaries.

## Proof (brief item 1)

Baseline first: the B72 record on the pristine B72 kernel reproduced
ALL-PASS with the exact B72 numbers, validating the invocation. Then,
on the B73 kernel with the shipped B72 record: **hostgate ALL-PASS,
syms=4824 funcs=4398 types=524 statics=604796 fixups=12589 — every
number identical**, name-check 3461/0, STATE ERROR count 8 (the
null-parent wart, unchanged), zero DOUBLE-FREE lines. The fix changes
no observable behaviour on the existing corpus.
(`b73-ladder/fixproof2-hostgate.out`; the first proof attempt,
`fixproof-hostgate.out`, is the 2-fail run that convicted the free
path — kept as evidence.)

## Un-deny admission retest (brief item 3)

Cumulative steps, one define per step, full hostgate boot retest each
(`b73-ladder/hostgate-u1..u5.out`, `driver.log`):

- **U1 `*texture-pool*` — ADMITTED.** ALL-PASS; GK numbers identical
  to B72. The 688 B construction that segfaulted every retest since
  B67 (`GK new-method size=688 -> off=0x6d6884`) now runs through the
  whole top-level and every PROPER check. This is the shipped record:
  `ladder-b73-stop326.json` = B72 record + ADDENDUM 1. Ship-tree
  hostgate: **ALL-PASS**, same numbers (`ship-hostgate.out`).
- **U2 `*sp-particle-system-2d*` — CONVICTED (individually).**
  `GK new-method OOM size=52`, then `GK kmalloc4 OOM bytes=2896` and
  `bytes=3336192`, then SIGSEGV writing through the null object. The
  global heap is exhausted by end of top-level: texture-pool's 688 B
  was the last successful fit; the sparticle system's own 52 B object
  cannot allocate, and its 3,336,192 B particle-array ask has no home
  in any case.
- **U3 `*sp-particle-system-3d*` — CONVICTED (individually).** Same
  mechanism: `GK new-method OOM size=52`, `GK kmalloc4 OOM
  bytes=442368`, SIGSEGV.
- **U4 `*matrix-engine*` — CONVICTED (individually), different
  mechanism.** No OOM. gdb on the step's gate ELF: the define's
  boxed-array allocation loads the `array` symbol cell expecting
  array's type object; the cell holds a global-heap pointer
  (0x67dfd0) whose +16 word is the mood-context type offset
  (0xdbb30); the code calls through it and branches into the
  mood-context type object itself (host 0x565b30) → SIGSEGV.
  Conditional-breakpoint bisect proved the cell is corrupted inside
  `(method new mood-context)` — between its 32 B and 1940 B
  allocations (both called from a base-corpus top-level define at
  gkslice.s:1412112) — via a store through a computed address (no
  direct store through `__gk_symoff_array` exists anywhere in the
  slice). Array's real type object is intact in the same run
  (methods[0] = bridge_new_method). So the corruption pre-dates B73,
  is silent in the shipped corpus (nothing later reads the `array`
  cell expecting the type), and only becomes fatal when
  *matrix-engine*'s define allocates a boxed-array through it.
- **U5 `*backup-load-state*` — CONVICTED (individually).**
  `GK new-method OOM size=2092` → SIGSEGV. Same global-heap
  exhaustion wall as U2/U3.

**Net: 1 of 5 admitted.** The bridge fix did its job — the
constructions no longer die on the pointer convention. The remaining
four are walled by two named mechanisms (global-heap geometry at end
of top-level; the mood-context cell corruption), both of which are
next-rung work, not this rung's scope. Heap geometry note: the EE
layout is fixed-region (common 1 MiB, pools, stacks, global 8 MiB);
resizing means moving regions — a deliberate next-rung decision.

## The do-joint-math! BADTYPE (brief item 4) — CONVICTED, not fixed

It does not share the registration path; the registration is the
victim. Full mechanism, gdb + asm proven this session:

- The top-level chunk that initialises `*part-id-table*`'s group-id
  entries (gkslice.s ~1390243, labels .Lgk4397_18443–18461) stores six
  statics offsets at `[table + 8192 + {56,60,64,68,72,76}]`.
- `*part-id-table*`'s own define — the only store to its cell — is at
  gkslice.s line 1411533, roughly **212,000 asm lines later** in
  top-level order. At spray time the cell is still 0.
- With the base 0, the six stores land at EE 0x2038..0x204C — inside
  the symbol table. Three symbol **values** are sprayed:
  `sound-angle-convert` ← 0x38f30, **`process-drawable` ← 0x390b0**,
  `music-volume` ← 0x38d70 (the +60/+68 stores hit the slots' second
  words).
- The two function symbols are healed later when their defuns store
  real function values into their cells. process-drawable is a **type**
  — its cell's only writer is `types_build`, which ran before
  top-level — so the corruption persists to the end of top-level,
  where `(method-set! do-joint-math! …)` on process-drawable reads
  0x390b0 and `bridge_method_set` correctly rejects it: BADTYPE.
- A conditional-breakpoint bisect over the ship build confirmed the
  cell is correct at top-level entry (0xe0780) and first reads wrong
  immediately after this chunk.
- The fix belongs to ladder/top-level ordering (or a nil-table guard
  in the generated init) — compiler-lane work, named here for that
  lane. Evidence: `b73-ladder/gdb-pd.log`, `gdb-cells2.log`.

## The null-parent wart (brief item 5) — survives, suspect pool refreshed

8 STATE ERRORs, unchanged, multiset identical to B68–B72
('wait' ×1, 'notice-blue' ×1, 'pickup' ×3, name=#f ×3, decoded from
the name-field symbol offsets). B72 already corrected the theory —
the parents are NOT missing defstates (all closed). Fresh pool from
this session's evidence:

- **(A)** Virtual defstates whose parent type registers no same-named
  state before them in top-level execution order — the same
  order-of-initialisation disease as the part-id-table spray, which
  this session proved is a real failure class in the ladder's
  top-level order (two independent convictions). `inherit-state`
  itself tolerates a missing parent by design (Naughty Dog's own
  comment: "The child won't be usable like this, but it will prevent
  a crash") — part of the pool may be retail-faithful.
- **(B)** The three #f-named states: a statics-construction gap in one
  of the two state-hook paths — their name field was never baked.
- Candidates remain the defstates in collectables.gc (wait /
  notice-blue / pickup for eco-collectable, money, fuel-cell, buzzer)
  and crates.gc (wait / notice-blue for crate).

## Build + drift

- Device build via `scripts/build.sh` (TREE_NAME=spike2-b73):
  `JakP0-Build73.cia`, 1,867,712 B, SHA1
  `2676eaf120244565edfd7ed4dbb44b0f14f83716`. Parse-back:
  title 0004000004A4D000, version **63.10.0** ✓.
- nm drift vs B72 (`b73-ladder/drift-b72-b73.txt`): only the edited
  kernel functions moved (bridge_new +12, bridge_new_method +12,
  bridge_catch_arm_pre +4, gk_heap_free +128, properProof +16 for the
  updated check, gk_dgo_load_file −8 from the header constant change)
  plus compiler switch-table renumbering noise. **No library drift.**

## Azahar visual gate — PASS

Run after the JK M5B18 gate vacated the emulator (no contention;
gate script process-matching scoped to this build's ROM).
Evidence: `builds/b73-azahar-gate/evidence-20261208-174602/`
(`jakp0-s2-log.txt`, `jak-73-witness.log`, frames
`shot-01-t45s.png`, `shot-02-t90s.png`).

- GK init line reproduces the final record numbers
  (4824/4398/524/604796/12589); `GK new-method size=688 ->
  off=0x6d6884` present at log line 246, immediately before
  `GK top-level ran` — the admitted texture-pool construction,
  on the device build.
- Receipts reproduce B72 **exactly**: TIT (objs=15 linked=13
  partial=0 code=2 fixups=7100 sym=110 typ=1094 miss=0),
  VI1 (objs=55 linked=43 partial=0 code=12 fixups=35929
  sym=2500 typ=19994 miss=0, intern_sym=105), INT stretch
  (objs=8 linked=7 partial=0 code=1 fixups=4205 sym=52
  typ=2083 miss=0). BOOT verdict=DGO-LINKED.
- Null-parent count: **8**, reported honestly — unchanged,
  as expected (see the suspect pool above).
- Frames inspected: bottom-screen selector legible with the
  **B73** tag, START GAME highlighted, TITLE status, KEYS
  pill; stable across both frames; no exception dialog.
- Witness: header `JAK/73`, core=2, `stream=on socInit=ok`.
  Discovery: did not fire (the standing cross-port defect;
  not a gate criterion, held below).

**Both gates pass — Build 73 is delivered** (CIA + this
worklog + TEST-CARD-BUILD73.md). Hardware verdict is Nate's.

## Held register

- **U2/U3/U5 heap geometry:** global-heap exhaustion at end of
  top-level (52 B / 2,092 B object OOMs; particle-array asks of
  442,368 B and 3,336,192 B). Next rung: EE region geometry decision.
- **U4 mood-context cell corruption:** a store through a computed
  address inside `(method new mood-context)` overwrites the `array`
  symbol cell; exact instruction not isolated (gdb bounds it to
  between the method's 32 B and 1940 B allocations). Compiler-lane.
- **BADTYPE / part-id-table spray:** ladder top-level ordering;
  compiler-lane. Three symbol values sprayed per boot; two self-heal,
  process-drawable's persists (wart is one BADTYPE line per boot).
- **Free-path hazard (residual):** the `gk_heap_free` object-pointer
  translation only triggers on the not-used path with a live type tag
  at ptr−4; raw frees are bit-exact. No new DOUBLE-FREE/BAD lines vs
  the B72 baseline in any B73 gate run (count 0 in the ship run).
- **DGO data objects** carry real-convention baked pointers;
  reconciliation with the bridge convention is the "call play" rung's
  problem (named in the B72 analysis; untouched here).
- **Statics-resident basics** still dispatch via [ptr−4] into the
  preceding image word — compiler's domain, untouched.
- **Witness discovery** has still never fired on any port; the
  unicast-adoption fix remains the standing candidate (needs Nate's
  hands for the decisive test).
- **JK ETC1 cross-port note (from M5B17):** Jak's `fr3_to_tex.cpp`
  converter remains UNCHECKED for the three convicted ETC1 facets.
