# Build 78 worklog: PS2 object layout, so disc DGO data links

Nathan's ask: "i just wanna load my files". The loader (gklite_dgo.c,
Build 69) already placed and linked V4 data objects from the user's own
DGOs, but everything gk-lite and the ARM compiler built used header
addressing (object pointer = type word). The disc data uses GOAL's
standard layout (object pointer = type word + 4), so the game's code
could not read it. Build 37's worklog flagged this ("Rung 3 must
revisit"). B78 switches the whole ARM side to the PS2 layout.

## Compiler (tools/opengoal/armv6-goalc-target.patch)
- `g_basic_offset_override` defaults to -1 (GOAL standard). Set
  `GOALC_ARMV6_HEADER_ADDR=1` to get the B37-B77 header mode back.
  Every B77 header-mode hack is guarded on `== 0`, so none are active.
- Static basics: no extra tag word, plain 16-byte alignment; the type
  record sits on the type word. Strings get their type fixup on their
  first word.
- `IR_StaticVarAddr` / static loads add the static's `addr_offset`. Pairs
  (offset 2) were read 2 bytes off before, which is what made B77's quoted
  lists (load-boundary, debug menus) read as garbage.

## gk-lite
- `GKF(o)` (gklite.h) turns a type-relative field offset into a
  pointer-relative one; thread/process/stack-frame offsets use it.
- No more +0 type writes on new objects.
- Strings: length at +0, chars at +4 (`GK_STR_LEN`, `GK_STR_CHARS`).
- Catch frames: `(new 'stack 'catch-frame)` returns alloc + 4; GOAL-armed
  frames map to the C struct at frame - 4.
- New: basic's `copy` (method 6). It was unset in B77 too, so
  `(copy *walk-mods* 'global)` got #f and the following field stores hit
  the symbol table; under header addressing that was harmless, in the
  PS2 layout it zeroed gk-catch-begin.
- DGO login: a data object's symbol now holds placed + 4 (the PS2
  kernel's link entry). Each object logs the type linked into its first
  word (`top=`), and the verdict counts `typed`.

## Gate (qemu, phase1/b78/qemu-hostgate-b78.out)
- New B78 section: tools/rung3/mk_synth_dgo.py writes a tiny synthetic V4
  DGO (no disc data: one proper-pair basic with a type link, a pointer
  fixup and a symbol link). gk-lite links it, then compiled GOAL
  (tools/rung3/b78-dgo-tests.gc) reads its type and fields:
  `B78 summary dgo-layout=1 verdict=PASS`.
- `DISPATCH summary frames=60 idle=0 verdict=PASS` (the B77 game frames
  still run in the new layout).
- `PROPER summary fails=0 ... verdict=ALL-PASS`.

## Device
main.c still loads TITLE.DGO, VI1.DGO and INT.DGO from sdmc:/jak3ds/;
the VI1/INT lines now carry `layout=GOAL objs typed linked`. The device
build and the hardware log are the verdict (devkitPro is not reachable
from the cloud session).

## Next
- V3 objects are MIPS code: level code has to come from ARM-compiled
  goal_src/levels.
- Wire the game's own level load (`*load-dgo-rpc*` / dgo-load path) so
  play loads village1 itself.
- Renderer (DMA -> citro3d) to show it.
