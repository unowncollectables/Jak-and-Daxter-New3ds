# Build 79 worklog: the game's own draw commands on screen

Nathan wants to see the game, not logs. The game already ran 60 frames a
second on ARM (B77) and its display loop sent a finished DMA chain each
frame to `__send-gfx-dma-chain`, which was a stub. B79 interprets that
output.

## GS model (source/gs_ps2.c, texview_gs.h)
- DMA chain walk (refe/cnt/next/ref/refs/call/ret/end). The tag's upper
  64 bits and the data feed VIF1.
- VIF1: DIRECT/DIRECTHL carry GIF data. MPG/UNPACK/MSCAL (VU1 work, the
  3D renderers) are counted and skipped. They need their own ports.
- GIF PACKED/REGLIST/IMAGE against a GS register model. Triangles,
  strips, fans and sprites come out as screen-space vertices grouped by
  texture/blend state.
- The GS swizzle for PSMCT32/16 and PSMT8/4 was written from the GS
  manual's page/block/column layout. It was checked texel for texel
  against the reference addressing over 64-512 wide buffers, with 0
  mismatches. TEX0 decode includes the CLUT lookup.
- PC-port texture path:
  - `__pc-texture-upload-now` places a page in VRAM the way the PS2
    upload did (32-bit, 128 wide).
  - `__pc-texture-relocate` records the font move to PSMT4HL/HH. Decoding
    the relocated TEX0 resolves to the original texture.
- The PC-port game skips put-draw-env, so the default draw offset is the
  one set-draw-env builds: (1792, 1936) on a 512x224 field.

## gk-lite
- The global heap now gives 16-byte-aligned payloads. GOAL's kernel puts
  every basic's type word on 16, so a dma-buffer's data is
  quadword-aligned. B78's buffers were 8 off, which made the DMA tags
  read misaligned.
- The DGO loader runs relocate (method 7) for texture-page and
  texture-page-dir objects when loading with EXECUTE.

## Raster (source/gs_raster.c)
- A software raster to 400x240 with the PS2 picture in a 4:3 window.
- Gouraud colour, MODULATE/DECAL, (Cs-Cd)*As+Cd blending, painter's order.
- Fine for 2D. 3D goes to the GPU later.

## Device (main.c)
After the 60 dispatch frames, the live loop runs every frame:
- The game's font code adds a status line (`gk-b79-hud`,
  tools/rung3/b79-gs-tests.gc).
- The dispatcher runs the game's processes, and the frame is rasterized
  to the top screen.
- START exits.

Before the loop, GAME.CGO is loaded with EXECUTE (its tpages relocate),
then `setup-font-texture!` runs.

## Gate (phase1/b79/qemu-hostgate-b79.out)
- `GS79 frames=60 ... tris=76 ... bbox=(32,24)-(169,33)`: the game's own
  font code drew the line exactly where it was asked to.
- `GS79 raster ... lit-in-text-box=672 lit-lower-half=0`
- `GS79 font-reloc ... same=1 pattern=1`
- `PROPER summary ... verdict=ALL-PASS`, 60 dispatch frames.

The gate has no disc data, so its text draws untextured (a bar). On the
device, the font comes from the user's GAME.CGO.

## Next
- Title screen: build the title level's code for ARM and load TITLE.DGO's
  art and text, so the game's own menu draws.
- 3D renderers (tfrag/tie/merc) on the GPU.
