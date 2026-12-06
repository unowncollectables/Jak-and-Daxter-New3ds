# Build 41 worklog — rung 3 gaps G1–G5 closed

Dec 6, 2026 (America/Toronto). Tree `phase1/spike2-b41` (a copy of
`spike2-b40`; the shipped B40 tree is untouched). AI-assisted.

## 1. G1 — Int128 ARMv6 lowering

`IR_Int128Math2Asm` / `IR_Int128Math3Asm` got real `do_codegen_armv6`
bodies in `goalc/compiler/IR_armv6.cpp` (scalarised 32-bit lanes, the
VF pattern):

- Math2 `PW_SLL` / `PW_SRA` / `PW_SRL`: per-lane vmov → lsl/asr/lsr
  (SSE PSLLD/PSRAD semantics: imm ≥ 32 → 0 / sign-fill), r0 saved
  around the loop.
- Math3 `PSUBW`: per-lane 32-bit sub (x86 lowers it to vpsubd).
- Math3 `PEXTLW` / `PEXTUW` / `PCPYLD` / `PCPYUD`: both sources
  spilled to a 32-byte stack temp (dst may alias), then reloaded in
  the x86-swap order IR.cpp documents (`pext*_swapped(dst, src2,
  src1)`, `pcpyld_swapped(dst, src2, src1)`, `pcpyud(dst, src1,
  src2)`).
- Math2 `VPSHUFLW` / `VPSHUFHW` (0x88) / `VPSRLDQ` / `VPSLLDQ` (the
  `.ppach` build sequence): 16-byte stack-temp scalarisation over
  8 halfwords / byte-shift with zero fill.

Unblocked: vector-degi, vector-degf, vector-degmod, vector-deg-diff,
matrix-transpose!, vector-rad<-vector-deg!, vector-rad<-vector-deg/2!.

One emitted-asm bug found and fixed on the way: `vldmia sp, {..}!`
(the `!` must sit on the register list in GNU syntax) — three gate
crashes traced to it before the syntax fix.

## 2. G2 — the four 64-bit integer cases

Build 40's high-word rule (a 64-bit value with zero low word held as
its high word) extended honestly:

- `or dst, hi, lo` (vector=, matrix-axis-sin-cos!): folding the
  0xffff<<48 mask with the packed compare mask keeps a zero low word
  — the result stays a high-word value (analysis keeps the domain).
- mixed ADD (`hi + lo`, vector='s "+1 overflow"): the 32-bit sum of
  the held high word and the low operand equals the 64-bit
  truncation, and the zero? verdict agrees in overflow and
  non-overflow cases. Result leaves the domain. Mixed SUB still
  poisons (borrow needs the low word).
- all-hi ADD/SUB now INSERT the dest (B40 only kept the sources):
  (a<<32) ± (b<<32) = ((a±b)<<32) — the dest really is high-word.
- 64-bit compare vs a known-zero register (`deg-seek`'s `< abs-diff
  0`): a 32-bit signed compare of the two registers is exact — the
  sign of (v<<32) equals the sign of the held high word. Known-zero
  registers tracked through `mov-ic 0`.
- `abs(diff)` (deg-seek): a one-arg call whose arg is the hi register
  and whose return register differs — abs of a high-word value has a
  zero low word, so the return register stays high-word.
- `imul64` high word (rand-uint31-gen): at the IMUL_64 whose product
  has exactly one ≥ 32-bit shift consumer, emit `umull` into
  {dst, r1} and park the high word on the stack; the consuming
  shr/sar pops it into its dest (the true high word, NOT a
  high-word value). The analysis tracks the chain through moves and
  only allows one consumer. mul64 sets are now cleared per function
  (B40's per-function hiword clear missed them — the first regen
  put rand-uint31-gen's pop into sin's sar).
- RegSet moves now propagate `hi` onto every write (colouring can
  split a value across its 128-bit twin id), and the `ppach` IR ops
  (PCEQW added, VPSHUF*, VPS*DQ) cover vector= and matrix-axis-
  sin-cos!.

Unblocked: rand-uint31-gen, vector=, matrix-axis-sin-cos!, deg-seek.

## 3. G3 — pp (quaternion-validate)

`with-pp` (kernel/gkernel-h.gc) added to the rung-3 prelude
(perform.py game_prelude, 4 → 5 forms). On the ARMv6 target the rlet
lands pp in the process register (r9 in this port, where gk-lite
already plants the process pointer) — no kernel change needed.

## 4. G4 — method tables

- `gk_type_obj` gained the GOAL method table: method id i at
  16 + 4*i (get_offset_of_method's layout — the object carries no
  name; the manifest's gk_type_names is the name source). 16 slots,
  GK_TYPE_OBJSZ 80.
- gk-lite binds `method-set!` (bridge_method_set: bounds-checked
  write of the method into the type object).
- mkcorpus.py no longer skips defmethods — all 14 engine/math
  defmethods link and register through the kernel primitive.

## 5. G5 — type objects + global heap

- mkcorpus.py's TOPLEVEL_SKIP emptied: *random-generator* (seed
  0x666edd1e), *identity-matrix* + matrix-identity!, the vector-array
  / box8s-array heap-base set!s all link.
- The slice driver's type table now includes every type the corpus's
  statics fixups reference AND every manifest symbol that names a
  type the compiler knows (all-types.gc already defines the engine
  types, so the old new-types-only walk found nothing). The parent
  walk is bounded (16 hops) — the type system's parent chain cycles
  through unregistered names ('structure'), which hung the first
  attempt.
- `new 'global X` dispatches through X's type object 'new' method
  (method id 0): types_build binds every type's method 0 to
  bridge_new_method, which allocates from a NEW dedicated GOAL global
  heap (GK_GLOBAL_OFF, 8 MiB in the EE block) — the common kmalloc
  heap stays pristine for the rung-1 alloc checks (the first gate run
  failed 4 alloc checks because the G5 top-level consumed 0x10008
  before them).
- New PROPER5 evidence lines (device + gate, wired into the
  expected-evidence table): `PROPER5 g5 seed=` and `PROPER5 g5
  identity=` — verified PASS under qemu (seed 0x666edd1e read back
  from the global-heap object; identity matrix diagonal 1/0 through
  (new 'global 'matrix) + matrix-identity!).

## 6. Gate + ship

- Inventory: 238/238 engine/math forms compile (was 226 + 12 gaps).
  Slice: 257 functions, 305 symbols, 2448 statics bytes, 37 fixups,
  20 type rows.
- Host gate (qemu-arm 7.2): ALL-PASS, 67 PASS lines — 28/28 rung 3
  (25 regression + matrix-transpose!, vector-deg-diff,
  vector-rad<-vector-deg!, all bit-exact vs the x86 reference, whose
  gmath_ref.c grew the three G1 references with the exact GOAL
  bodies: ftoi/pslw/psubw/psra/itof lanes and ROT_TO_RAD 0x38c90fda)
  + 2 PROPER5 lines.
- `tools/opengoal/armv6-goalc-target.patch` regenerated from the
  patched tree (139,850 bytes) and verified to apply clean to the
  pinned upstream commit.
- `nm -S` drift vs B40: the only non-harness size diffs are
  bridge_catch_alloc / bridge_catch_arm_pre / bridge_new (kernel
  pieces the G4/G5 work touched); the +66 new symbols are the
  newly-linked engine functions/types and renumbered CSWTCH tables.
  No library drift.
- CIA parse-back: title 0004000004A4D000, version 41.0.0. CIA-only
  delivery (SD files unchanged from B39/B40). Identity: BUILD_NUM 41
  in main.c/Makefile/build-cia.sh; selector entry
  "PROPER-3: GOAL kernel + gaps G1-G5 (rung 3)".

## 7. Hardware verdict (Dec 6, 2026)

ALL-PASS on device — full section in
`hardware-verdict-build5.md` (Build 41). Highlights: the three new
gmath checks bit-exact on hardware (`matrix-transpose!`,
`vector-deg-diff`, `vector-rad<-vector-deg!`; rung3 `checks=28
fails=0`), the G2 high-word paths exercised with zero divergence,
quaternion-validate linked via with-pp, kernel method-set! completed
every defmethod registration (zero BADTYPE/BADID), and G5's
`(new 'global X)` through the type-object `new` method out of the
global heap worked on device — `PROPER5 g5 seed=0x666edd1e PASS`,
`PROPER5 g5 identity PASS`. Common heap stayed pristine (the global
heap took the G5 allocations). LOADTIME village1 16.24/16.22 s,
CAST 13/13, `log_dropped=0 sync_timeouts=0`, EXIT clean. Log:
`hw-logs/build41-log.txt` (SHA1 14DC4B04…).
