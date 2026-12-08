# Build 75 — boot-path fixes on top of Build 74, in B74's own convention

**Base:** Ghost's Build 74 (`b69-gap-retry` @ 7b0a1f6). Its kernel, its
compiler patch, and its convention are all kept: bridges return base+4,
the tag sits at ptr-4, and methods sit at 16+4·id. Nothing from my
divergent "B73" tree is used here. Every change below is made inside
B74's convention.

**Gate:** qemu hostgate **ALL-PASS** with all five DEFER_DENY globals
admitted (`phase1/b75/qemu-hostgate-b75.out`). top-level runs to the
end.

The ladder record is `gklite/ladder-b75-stop326.json`: **5,879 forms,
GK `syms=4783 funcs=4370 types=525 statics=592472 fixups=12464`**. Ghost's
0-gap record was never pushed and can't be recovered, so this one was
rebuilt here with the B75 compiler. That covers the B71 record, the gap
retry, a 14-form addendum (the 6 original addendum forms plus
`gklite/addendum-b75.gc`) and the five DEFER_DENY globals. It leaves 22
gaps: 20 live, plus the 2 progress-draw/progress-pc supersede entries.
The branch needs nothing from anyone's PC.

## What B74 still had: each item reproduced on B74's own code first

Method: B74's kernel (`spike2-b74/source/gklite.[ch]`) and B74's goalc
patch, built here. The five globals were admitted at the end of the
record, as in the B73 U1–U5 retests. Each crash was run down in gdb.

1. **texture-pool overrun → OOM (B73 U2/U3 "exhaustion").** The log
   shows `GK new-method size=688` immediately followed by
   `GK new-method OOM size=52`. The heap top was ~0x68a000 in an 8 MiB
   heap that ends at 0xD00000, so about 6.5 MB was free. This is not
   exhaustion. texture-pool's `initialize!` clears `ids[0..159]` of a
   126-entry array, overwriting the next free block's in-band header.
   **Fix (object-level, the remedy the B74 reconciliation named):**
   `bridge_new_method` pads texture-pool's allocation by 144 B, so the
   overrun lands inside its own block.
2. **`*pc-dead-pool*` builds processes on top of the symbol table
   (B73 U4).** gdb with breakpoints either side of the
   `(new 'global 'dead-pool ...)` call reads `array`'s cell as
   `0xb9060` (its type object) before the call and `0x67dfd0` (a heap
   pointer) after it. The *matrix-engine* crash that follows is a call
   through that clobbered cell. The cause is gkernel's process `new`,
   which tests `(eq? (-> allocation type) symbol)`. Under header
   addressing that reads the symbol's value. This is independent of the
   bridge convention: it's about symbols, which no bridge allocates.
   **Fix:** goalc reads `(-> sym type)` at slot+4, and gk_init stamps
   every symbol slot's +4 with the `symbol` type. With this, `array`
   survives top-level.
3. **Type objects read 4 bytes late.** The next crash after fix 2 was
   `type-type?` (from array's `new`) loading `[t, #8]` as the parent.
   B74's kernel keeps the parent at +4 and the size at +8. goalc reads
   `type` fields header-relative (override 0), but gk-lite builds type
   objects pointer-relative, as the GOAL kernel does.
   **Fix:** goalc reads fields of `type` pointer-relative (offset -4).
   `gk_type_obj` becomes GOAL's pointer-relative layout: symbol +0,
   parent +4, size/psize +8, heap-base/allocated-length +12, methods
   +16. The method table offset is unchanged, so **dispatch and the
   16+4·id convention are untouched**. A type's own tag moves to ptr-4,
   like every other basic. It lives in the previous slot's last method
   word, so method id 127 is now refused. `bridge_new`'s type check, the
   free-side tag check, and DGO intern follow the move.
4. **`(-> x type)` read 0 on every bridge-allocated basic.** With
   bridges returning base+4, the object's own `type` field (ptr+0) was
   left zeroed. Dispatch reads ptr-4 and was fine, but `rtype-of` and
   `type?` read ptr+0. The hostgate pair test shows it: the fields are
   at p+4 and p+8, and p+0 is empty.
   **Fix:** both bridges also stamp the tag at ptr+0. The test
   (`gensrc/hostgate.c` PROPER new pair) now checks the B73+ shape:
   p = base+12, tag at p-4 and at p.

## Unchanged
- 8 null-parent errors: the upstream `inherit-state` guard.
- `do-joint-math!`: it's a gap in the B71 record, so it doesn't show
  here. On Ghost's 0-gap record it's the BADTYPE at `0x390b0`, the
  next item to look at.
- Static basics: the compiler emits them header-addressed (tag at +0),
  so a virtual call on a *static* basic still reads ptr-4. Noted for
  when that path is exercised.

## To build (Ghost / Nate's machine)
Build tree `spike2-b75`, CIA **63.12.0**. Rebuild goalc from the
regenerated `tools/opengoal/armv6-goalc-target.patch`. Its round-trip
was checked here: it applies to upstream@pin and reproduces the live
tree. The ladder record is in the tree, so `scripts\\hostgate.ps1` replays it
as-is. After that come the CIA build, the Azahar gate, and hardware.
