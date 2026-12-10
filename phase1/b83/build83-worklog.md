# Build 83 worklog — stack allocations and the font records

## B82 hardware result
- No crash. play loaded ART.CGO, font setup ran, live loop ran 107,027 frames
  (about 30 minutes of the log). The screen showed the yellow bar, then went grey.
- Log: from frame ~5,000 every `GK new-method` says `OOM`, and the GS frame
  changes (draws 1 -> 9): the game was out of memory and its own error path
  drew instead.
- Cause: each frame the game does `(new 'stack 'font-context ...)`,
  `(new 'stack 'sphere)`, `(new 'stack 'view-frustum)` (x2) and
  `(new 'stack 'discord-info)`. goalc compiles that to a call of the type's
  `new` method with the ADDRESS of a stack variable as the allocation (not a
  heap symbol). The kernel's alloc_from_heap treats any non-symbol as a stack
  address (zero it, return it). gk-lite's `new_object_sized` ignored the
  allocation argument and took ~600 B from the 40 MiB global heap per frame,
  never freed, until it hit the level arena at 0x2d00000.
- Second finding: `GS texture-relocate ... known=0` for all four font textures
  (text stayed a solid bar). `gs_note_texture` cut the record list at the slot
  of a re-noted (dest,psm); the level's pages share VRAM blocks, so later page
  uploads dropped the font page's records.

## Fixes
1. `gklite.c` `new_object_sized(type, req, allocation)`: a non-symbol allocation
   (>= 0xC000) is a frame address: host pointer = EE base + allocation (32-bit
   wrap; the host stack is outside the EE block and only 8-byte aligned), zero
   `size` bytes, basics get the tag at +0 and return +4, structures return the
   address. All the new bridges pass the allocation through.
2. `gs_ps2.c` `gs_note_texture`: replace the same-(dest,psm) record in place.
   The relocate bridge now also logs the first PSMT4/8 records if a font
   texture is ever unknown.

## Gate
- `tools/rung3/b83-stack-tests.gc`: 200 iterations of (new 'stack 'sphere) and
  (new 'stack 'font-context ...) (the game's own forms): values read back, the
  global heap must not grow, 400 allocations served from the frame.
- Steady-state check on the 60 dispatcher frames: global heap bytes in use at
  frame 5 == frame 59 (B82: +440 B/frame, the log's leak).
- Font records: a font-page record noted between two page uploads that share a
  block must survive (old code: known=0, as on the 3DS).
- Full gate ALL-PASS (`qemu-hostgate-b83.out`); boot-order gate fails=0
  (`qemu-hostgate-b83-bootpath.out`); devkitARM build compiles.
