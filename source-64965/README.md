# Jak New 3DS: 64965 development baseline

64964 plus two fixes and three opt-in speed changes. Each change is its own
commit and each speed change has its own Makefile switch. `build.sh` turns
all three on, so one CIA carries everything; any one can be turned off by
passing `NAME=0` to `build.sh`.

## Fixes

1. **Every Training actor gets a character slot.** Geyser Rock now loads
   20 actors, but `MAX_CHARS` was still 16. The Scout Fly loop stops at
   the limit, so Scout Flies 5, 6 and 7 had no slot and were never drawn,
   and the tutorial speaker's fixed slot check (15, or 16 with the held-Cell
   slot) could never pass. `MAX_CHARS` is now 24 (+257 KB of program
   memory), and the speaker takes the next free slot and must stay the
   last one.
2. **`build.sh` checks all four owner-local inputs**, including the iris and
   pond GOAL appendix files added in 64959.

## Speed changes

| Switch | What it does | Extra memory | Expected effect |
| --- | --- | --- | --- |
| `JAK_TERRAIN_MIPS_RGBA8` | Mip chains for the 35 see-through Training terrain textures | 539,904 bytes (in VRAM once Astra's move runs) | Largest of the three on Geyser Rock |
| `JAK_VILLAGE_MIPS` | Mip chains for the Sandover gameplay terrain atlas | about a third of that atlas | Sandover only |
| `JAK_TERRAIN_PACKED_VERTS` | 20-byte Training terrain vertices instead of 32-byte | 20 bytes per packed vertex, only with 16 MiB to spare | Helps only if vertex fetch limits the frame |

### `JAK_TERRAIN_MIPS_RGBA8`

64951's mipmaps cover only the 22 opaque RGB8 terrain textures, and that
alone took Geyser Rock from 5.13 to 11.51 FPS on hardware. The 35 atlas
textures that keep alpha (cutouts and blends, about 207 of 512 terrain draws
at the pinned frame 120) still sample full size at any distance. This adds
their mip chains. Alpha is the plain 2x2 mean; colour is weighted by alpha
so transparent texels can't tint cutout edges. Slot 34 keeps Astra's
verified one-level cutout mip. Any allocation failure keeps the
single-level texture. The VRAM copy in `astra64953.inc` checks the exact
atlas size, so its bank-A size follows the flag (2,213,120 bytes; colour
buffer plus atlas still fits the 3 MiB bank).

### `JAK_VILLAGE_MIPS` (needs the switch above)

The native Sandover atlas had no mipmaps at all. Build 42's hardware A/B on
Sandover measured 34.16 ms per frame with mips against 47.96 ms without, at
the same view. The mips apply only to the gameplay atlas load; the title and
opening scenes that read the same `village1-opening.j3dl` keep their exact
textures.

### `JAK_TERRAIN_PACKED_VERTS`

New shader `terrain_sparse_packed.v.pica` reads texcoords as 16-bit
integers and colours as bytes and scales them back, so a Training terrain
vertex is 20 bytes instead of 32 (37.5% less vertex data per frame). A chunk
is packed only if every texcoord is an exact multiple of a power of two that
fits 16 bits and every colour is an exact byte value, so the decoded values
are bit-identical to the float ones. Chunk 0 (scrolling clouds) and the last
chunk (pond ripples) keep float buffers because the CPU rewrites them each
frame. The float buffers stay for collision. Packing is skipped when it
would leave less than 16 MiB of linear heap, so a tight heap (Azahar's
smaller grant) draws exactly as 64964 does.

### How the expected gain was estimated

64951's hardware log: 86.89 ms per frame on Geyser Rock, of which the CPU
waited 59.79 ms on the graphics chip (CPU work about 19 ms). The 64951 mips
removed about 108 ms per frame from 64945 by fixing a third of the terrain
textures, which says full-size texture reads were the main cost. The
see-through textures cover the next largest share of terrain draws, so they
should remove a further real slice of the wait; my estimate is 10 to 25 ms.
Phase 0's hardware test put geometry at about 0.11 µs per triangle, roughly
34 ms for Geyser Rock's ~300k terrain triangles, which is a floor that mips
cannot lower. Packed vertices lower that floor only if fetching vertex data
is what limits it; if triangle setup limits it, they change nothing.
Overall estimate for Geyser Rock: about 13 to 17 FPS, up from 11.51. These
are estimates; only the hardware log can confirm them.

## Checked in the cloud

- All 37 C files compile for ARM11 with the 64965 flags and all `.s` files
  assemble (stock `arm-none-eabi-gcc` 13.2.1, `-std=gnu2x`, libctru
  `0347d0d` and citro3d `9f21cf7` headers, picasso built from source, empty
  stand-ins for the owner-local files). No new warnings against 64964.
- With each speed switch off, `main.c` disassembles identically to the tree
  before that switch was added.
- `checkpoints/claude-64965/run-rgba8-mip-test.sh` runs the exact mip
  generator against an independent reference (8 atlas sizes, random,
  cutout and fully clear alpha): all levels match.
- `checkpoints/claude-64965/run-packed-vertex-test.sh` runs the exact
  packing code: packed positions, texcoords and colours decode to the float
  values exactly; chunks that can't be packed exactly, the cloud and pond
  chunks, and a tight heap all stay on float buffers.
- The packed vertex attribute order follows the same loader and buffer
  layout rules as the existing hero GPU path.
- The bank-A size matches the 64945 atlas census (`EX_A` for 64964's
  RGBA8 set reproduces its 1,673,216 bytes the same way).

## Not checked

Linking, the CIA, the qemu gate, Azahar and hardware. These need the four
owner-local inputs listed in [release-identifiers.json](release-identifiers.json)
and the SD set from 64963 (no SD assets changed). In Azahar, compare the
Geyser Rock ground with `JAK_TERRAIN_PACKED_VERTS=0` and `=1` (only on a
heap large enough that the packed log line shows chunks packed); if any
texture is shifted or tinted, ship with that switch off.

Use the repository's pinned toolchain, supply the four inputs, and run
`sh build.sh -j4`. Do not upload owner-local assets, generated game code,
installers or saves.

## Test card

1. Install the CIA with FBI and start a New Game or load a save before the
   Scout Flies are collected.
2. At Geyser Rock, look for the floating tutorial speaker near the start.
   It should appear and talk at its usual triggers.
3. Find all seven Scout Fly crates. Each fly should show when its crate opens.
4. Walk and turn around for about two minutes. Distant grass, fences and
   other see-through edges should shimmer less than before, with no dark
   fringes or holes up close. Ground textures should sit exactly where they
   did on 64964, with no stretching, sliding or colour change.
5. Take the warp to Sandover and walk around the village. Distant ground
   should shimmer less, with no holes or blur up close.
6. Send the log. Look for `SOURCE Training RGBA8 terrain mips textures=35`,
   `SOURCE Training packed terrain chunks=`, `ASTRAEXP 64959 VRAM active`,
   `SOURCE Sandover terrain mips textures=`, and the `TRAINPERF` /
   `TRAINQUEUE` lines (64951 averaged 86.89 ms per frame moving on Geyser
   Rock).
