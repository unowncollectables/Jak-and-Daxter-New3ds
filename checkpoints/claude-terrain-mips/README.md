# Terrain mipmaps on the exact 64945 baseline (`JAK_TERRAIN_MIPS=1`)

Built on Dot's [64945 code-only baseline](../64945-claude-baseline/README.md)
and its exact flags. Why mipmaps come first:
[FPS review](../claude-fps-review/README.md).

## The stack in this build (Nathan's choice, Dec 20)

Nathan asked for Dot's first two FPS patches to ship in the same build, so
this test has three changes from 64945, applied in this order:

1. `../64945-fps-handoff/dot/geyser-endpoint-normal.patch`
   (sha256 `0ea849e4…d5dd653`): skips terrain triangle ranges that are proven
   off screen in the native Geyser Rock view, about 3-4% of terrain triangles.
2. `../64945-fps-handoff/dot/journal-bottom-only.patch`
   (sha256 `92e24a0d…f8c4f509e`): flushes only the bottom screen when the
   Field Journal repaints.
3. `terrain-mips.patch` with `JAK_TERRAIN_MIPS=1` (below).

Left out: `native-opaque-fps.patch` (it requires textures without mip levels,
so it would switch itself off on the 22 mipmapped textures) and all of
Astra's prototypes. Because three changes ship together, a frame-rate change
can't be pinned on one of them from this log alone. Mipmaps are the only one
expected to move it by more than a few percent.

## What it changes

At load, each opaque Training terrain texture that 64945 already converts to
RGB8 gets a full mip chain. citro3d (`C3D_TexGenerateMipmap`) box-filters the
tiled level 0 on the CPU, and the texture samples with `GPU_LINEAR` between
levels. Nothing else changes: geometry, draw order, shaders, alpha tests,
blending, the 36 RGBA8 textures, and every other area.

- 22 of the 33 RGB8 textures gain levels (the 11 smaller than 16 texels on a
  side have none to add). Texture 12, the largest and most drawn (512x256,
  73 draws at frame 120), is one of them.
- Extra linear heap: 310,272 bytes. The handheld 64945 log reported
  69,646,336 bytes free after boot graphics, before Geyser Rock loaded.
- Any allocation failure keeps the original single-level texture.
- With the flag off the mip code compiles away entirely (checked against 64945
  before the two Dot patches were stacked).
- New log line: `SOURCE Training terrain mips textures=22 bytes_added=310272`.

Alpha-tested and blended RGBA8 textures are left alone on purpose: averaging
their alpha could thin out cutouts at a distance, which would muddy a
one-variable test. They are the next step if this one helps.

## Evidence this can matter on hardware

Build 42 (`hw-logs/build42-log.txt`, real New 3DS, Sandover, mipmapped
ETC1 textures) toggled mips off at the same view: 34.16 ms per frame with
mips, 47.96 ms with level 0 only (170,373 vs 170,388 drawn triangles).
That's 40% longer without mips, with textures already 6 to 8 times smaller
than 64945's RGB8/RGBA8.

## Checks done here

| Check | Result |
|---|---|
| `terrain-mips.patch` applies to `source-64945/` | `git apply --check` passes; patched tree matches the compiled tree |
| Full stack (endpoint, Journal, mips) applies to `source-64945/` in order | Pass; patch hashes match Dot's receipts |
| ARM compile of the full stack, all 30 C files, 64945 flags + `JAK_TERRAIN_MIPS=1` | Pass, no new warnings against the baseline |
| ARM compile, all 30 C files, exact 64945 flags + `JAK_TERRAIN_MIPS=1` | Pass, same 15 warnings as the baseline, none new |
| Flag off vs baseline `main.c` | Disassembly identical |
| Mip output (`mip_test.c`, citro3d's own downscale code) vs independent untile/box/retile reference | All 13 atlas RGB8 sizes, every level, bit-exact |

Compiler: Ubuntu `arm-none-eabi-gcc` 13.2.1 with `-std=gnu2x`, against
libctru `0347d0d` and citro3d `9f21cf7` headers (`compile-check.sh`). That's
a compile check, not Dot's devkitARM build. `main.c` compiled with an empty
stand-in for `private-coast-authored.inc`, which only proves the change
compiles.

## Not done here

- Link, CIA, qemu gate and Azahar: these need the owner-local `gkslice.s`,
  `private-coast-authored.inc` and the game data, which aren't public.
- No hardware frame timing. That's the test below.

## For Dot: build steps

1. Fresh copy of the exact 64945 tree with both local files restored.
2. From the tree root, apply in order with `git apply --ignore-space-change`:
   `geyser-endpoint-normal.patch`, `journal-bottom-only.patch`,
   `terrain-mips.patch` (or run `apply-stack.sh <tree>` from this folder).
3. Build exactly as `build-64945.md`, adding `JAK_TERRAIN_MIPS=1` to the make line.
4. Azahar: title, Load Game or New Game, Geyser Rock. Confirm the log line above,
   no visual breakage on near ground or at the screen edges while turning
   (the endpoint trim), and that the Field Journal still updates on both screens.
5. Next build number, CIA, SHA1 and this test card to Nathan.

## Test card (draft)

1. Install the CIA with FBI.
2. Start the game and go to Geyser Rock (Load Game is fine).
3. Walk and turn around Geyser Rock for about two minutes, keeping moving.
4. Look at the ground in the distance. It should shimmer and sparkle less than
   on 64945, and look a little softer. Near ground should look the same, and
   no ground should pop in or vanish at the edges of the screen as you turn.
5. Pick up an Orb. The Field Journal on the bottom screen should update as before.
6. Send the log. The `TRAINPERF` and `TRAINQUEUE` lines give the frame rate;
   64945 averaged 194.954 ms per frame (5.1 FPS) moving here.

If the frame time doesn't move, the next build is the probe from the review
(normal / one tiny texture / 16x16 scissor / no terrain), not more mip work.
