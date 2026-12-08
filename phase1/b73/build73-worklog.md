# Build 73 worklog — the boot-path fixes (cloud session, Dec 8 2026)

Tree: `phase1/spike2-b73` (copied from `spike2-b71`, the newest tree on
GitHub; B72's tree and its 0-gap record live only in Ghost's local shop).
Compiler: `tools/opengoal/armv6-goalc-target.patch` regenerated
(round-trip applies to upstream@pin and reproduces the live tree's files
byte-for-byte).

**Gate status: qemu hostgate ALL-PASS** with all five DEFER_DENY globals
admitted (`phase1/b73/qemu-hostgate-b73.out`). This build has not been
through the Azahar gate, a device build, or hardware: the cloud box
can't reach the devkitPro package server.

## Baseline

The B71 tree, gated here with gcc-arm-none-eabi 13.2.1 and qemu-arm 7.2.15
(built from source, since deb.debian.org is blocked), reproduces ALL-PASS
with 5,814 forms and `syms=4722 funcs=4289 types=518 statics=585008
fixups=12193` (`phase1/b73/qemu-hostgate-b71-baseline-cloud.out`).
`scripts/hostgate.sh` now links `gklite_dgo.c` and `witness_jak.c` with
`JAK_WITNESS=0`, which B69+ trees need for the gate to link.

## The un-deny retest: four mechanisms, each convicted with gdb

The five DEFER_DENY globals were admitted at the end of the record:
`*texture-pool*`, both sparticle systems, `*matrix-engine*` and
`*backup-load-state*`. Each crash below was run down in gdb under qemu
before it was fixed.

1. **Method dispatch read the type word at -4 (compiler).** The ARMv6
   target sets `g_basic_offset_override = 0`: gk-lite addresses basics
   by header, with the type at +0 and fields at their deftype offsets.
   `compile_get_method_of_object` still hardcoded `-4`, so a virtual
   call on a basic read the heap block header as its type.
   **This corrects B72's conviction.** The bridges were right. The
   compiler's dispatch was the inconsistent part, not the allocator.
   A kernel-side "base+4" fix (tried first) broke field access, and the
   gate caught it: PROPER new and catch-form both FAILED.
   *Fix:* the dispatch load uses `-override` (0 here, -4 elsewhere).
2. **texture-pool's initialize! writes 136 B past the object (a game
   bug).** It clears `ids[0..159]`, but `ids` holds 126 entries. On the
   PS2 bump kheap that zeroes heap that isn't allocated yet. Under
   gk-lite's free-list heap it destroyed the next block's in-band header,
   and the next `'global` allocation ran out of memory.
   *Fix:* the global heap is a bump allocator, as the PS2 kheap is. GOAL
   never frees `'global` objects, and both users (`bridge_new_method`
   and `kmalloc4`) zero what they hand out.
3. **Every process allocation was built on top of the symbol table
   (compiler + kernel).** gkernel's `(defmethod new process ...)` tests
   `(eq? (-> allocation type) symbol)`. With header addressing, a
   symbol's +0 word is its value, so `'global`'s value was read as its
   type. That took the "allocation is an address" branch, and the
   process was placed at `'global + 4`, overwriting neighbouring cells
   (`array`'s value became a heap pointer). **This happened in every
   build that ran `*pc-dead-pool*`**, B71 included. It just wasn't
   visible until a later form used `array`.
   *Fix:* gk-lite stamps every symbol slot's second word (+4) with the
   `symbol` type, and goalc reads `(-> sym type)` there.
4. **Type objects didn't match GOAL's `type` layout (compiler +
   kernel).** Compiled GOAL reads `(-> t parent)` at +8 and `size` at +12,
   but the kernel kept parent at +4 and size at +8. `type-type?` walked
   "parents" that were sizes, into EE+0. The manifest's parent table was
   also broken: object, number, integer and handle were roots, and
   basic's parent was `type`.
   *Fix:* `gk_type_obj` is now `{tag, symbol, parent, size u16, psize,
   heap-base, allocated-length, methods@+20}`, with a `_Static_assert`
   on the offsets. goalc's `get_offset_of_method` is 20+4·id under the
   override, and every manifest row's parent is re-derived from the type
   system once all rows exist. `object` is its own parent.

## Layout changes in the same step (both mandatory)

- **Statics raised:** 0xC000..0xB0000 (656 KiB, +64 KiB). Types moved to
  0xB0000..0x100000 (616 slots of 532 B; 525 used).
- **Catch-frame stacks moved out of the global heap.** They were at
  0x600000, inside the 8 MiB global heap (0x500000..0xD00000). They're
  now at 0x480000, and static asserts guard both edges.

## Ladder

The gap retry was re-run with the fixed compiler, plus an 8-define
addendum (`gklite/addendum-b73.gc`: `*display-bones*`,
`*transform-regs*`, `*fallback-text*`, `*hub1-cell-list*`,
`*music-flava-name-list*`, `*pc-cpp-temp-string*`, `*atx*`,
`*debug-temp-string*`). It went from 87 gaps to 22 gaps and 5,879 forms.
That's 20 live gaps plus the 2 progress-draw/progress-pc supersede
entries, where progress-pc wins as the later file in load order.

New record: `gklite/ladder-b73-stop326.json`. GK init: `syms=4783
funcs=4370 types=525 statics=592472 fixups=12464`. top-level runs to
completion.

`do-joint-math!` is still a gap. Its remaining blocker is
`draw-bone-lines`, a debug-file function, so its BADTYPE wart can't
show here. Ghost's B72 record (0 gaps) was not available to check it
against.

## Still open

- The null-parent wart is still at **8**. It's the upstream guard in
  `inherit-state` (a defstate on a child before its parent). Nothing
  here moves it.
- `*gtype-basic-offset*` is the constant 4 in gkernel-h. With header
  addressing, the process heap arithmetic in gkernel is 4 bytes off.
  It's harmless today, but it's named here for the process-spawn rung.
- The DGO linker links real (MIPS-era) level objects, whose basics use
  the +4 convention. When level code is first *called*, that boundary
  needs a decision.
- No Azahar gate and no CIA from this session. Next steps are on Nate's
  machine: `scripts\build.ps1` (TREE `spike2-b73`, version 63.10.0),
  then the Azahar gate and the parse-back.
