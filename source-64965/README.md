# Jak New 3DS: 64965 development baseline

64964 plus two fixes and one opt-in speed change. Each is its own commit.

## Fixes

1. **Every Training actor gets a character slot.** Geyser Rock now loads
   20 actors, but `MAX_CHARS` was still 16. The Scout Fly loop stops at
   the limit, so Scout Flies 5, 6 and 7 had no slot and were never drawn,
   and the tutorial speaker's fixed slot check (15, or 16 with the held-Cell
   slot) could never pass. `MAX_CHARS` is now 24 (+257 KB of program memory,
   taken from the linear heap split), and the speaker takes the next free
   slot and must stay the last one.
2. **`build.sh` checks all four owner-local inputs**, including the iris and
   pond GOAL appendix files added in 64959.

## Speed change (`JAK_TERRAIN_MIPS_RGBA8=1`, on in `build.sh`)

64951's mipmaps cover only the 22 opaque RGB8 terrain textures. This adds
mip chains for the 35 Training atlas textures that keep alpha (cutouts and
blends; about 207 of 512 terrain draws at the pinned frame 120). Alpha is
the plain 2x2 mean; colour is weighted by alpha so transparent texels can't
tint cutout edges. Slot 34 keeps Astra's verified one-level cutout mip.
Extra linear heap: 539,904 bytes. Any failure keeps the single-level
texture. The VRAM copy in `astra64953.inc` checks the exact atlas size, so
its bank-A size follows the flag (2,213,120 bytes) and the atlas still moves
to VRAM. With the flag off, the compiled code matches the two fixes alone.

## Checked in the cloud

- All 37 C files compile for ARM11 with the 64965 flags and all 11 `.s`
  files assemble (stock `arm-none-eabi-gcc` 13.2.1, `-std=gnu2x`, libctru
  `0347d0d` and citro3d `9f21cf7` headers, empty stand-ins for the
  owner-local files). No new warnings against 64964.
- With `JAK_TERRAIN_MIPS_RGBA8` off, `main.c` disassembles identically to
  the fixes-only tree.
- `checkpoints/claude-64965/run-rgba8-mip-test.sh` runs the exact mip
  generator against an independent reference (8 atlas sizes, random,
  cutout and fully clear alpha): all levels match.
- The bank-A size matches the 64945 atlas census (`EX_A` for 64964's
  RGBA8 set reproduces its 1,673,216 bytes the same way).

## Not checked

Linking, the CIA, the qemu gate, Azahar and hardware. These need the four
owner-local inputs listed in [release-identifiers.json](release-identifiers.json)
and the SD set from 64963 (no SD assets changed).

Use the repository's pinned toolchain, supply the four inputs, and run
`sh build.sh -j4`. Do not upload owner-local assets, generated game code,
installers or saves.

## Test card (draft)

1. Install the CIA with FBI and start a New Game or load a save before the
   Scout Flies are collected.
2. At Geyser Rock, look for the floating tutorial speaker near the start.
   It should appear and talk at its usual triggers.
3. Find all seven Scout Fly crates. Each fly should show when its crate opens.
4. Walk and turn around for about two minutes. Distant grass, fences and other
   see-through ground edges should shimmer less than on 64964, with no dark
   fringes or holes up close.
5. Send the log. Look for `SOURCE Training RGBA8 terrain mips textures=35`,
   `ASTRAEXP 64959 VRAM active`, and the `TRAINPERF` / `TRAINQUEUE` lines
   (64951 averaged 86.89 ms per frame moving on Geyser Rock).
