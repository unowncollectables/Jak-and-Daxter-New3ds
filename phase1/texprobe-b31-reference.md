# TEXPROBE-B31 -- host reference (Build 31)

Generated on the host from the B31 probe bundle
`probe.j3dt` (md5 `d52e2f3ccb44c3a6c8ac60dc0d4a4bb6`,
33,496 B -- the file in `builds/sdcard-b31/jak3ds/`,
byte-identical to a fresh `texprobe_gen_b31` run: the
generator is deterministic).

**What changed vs B30's probe, and why:** B30's panels were
single-level (`mip_levels=1`). B31's discriminator is the
mip chain itself, and a single-level panel has no chain to
clamp -- the probe's dual-arm presentation would have been a
no-op. The B31 generator (`phase1/textures/
texprobe_gen_b31.cpp`; the B30 generator is untouched and
its bundle md5 stands as the B30 record) emits the SAME 16
panels with a 3-level chain (64x32 -> 32x16 -> 16x8,
box-downsampled source per level, each level encoded by the
same codec). Level 0's encoding is unchanged -- the B31
reference sheet is byte-identical to B30's (md5
`b550c162ce217cd95a26ae87d3a0289f`). B30's
`texprobe-selflog-reference.md` expect column does NOT
apply to this bundle (the payloads grew); read B31
SELFLOG lines against the table below.

## How to read a B31 hardware log against this file

- `TEXPROBE-SELF i=.. expect=` must equal the expect column
  (FNV-1a 32 over the record's FULL payload, all 3 levels).
  `readback=` is the same checksum over the uploaded
  texture's own memory, folded over the extents the upload
  actually copied (citro3d's maxLevel for 64x32 is 2, so all
  three levels copy). expect == readback keeps the upload
  exonerated, now for the whole chain.
- `TEXPROBE-FB arm=ship|lvl0 scale=1|0.5|0.25 i=..` --
  the presented framebuffer at each grid's five points.
  - scale=1 (grid A, 1:1): both arms sample level 0; read
    against the level-0 table (identical to B30's).
  - scale=0.5 (grid B): arm=ship should read the LEVEL-1
    table; arm=lvl0 the B(lvl0) average table.
  - scale=0.25 (grid C): arm=ship should read the LEVEL-2
    table; arm=lvl0 the C(lvl0) average table.
  - The lvl0 averages are box averages of the level-0
    decode over the minification footprint (2x2 / 4x4
    texels) -- approximate by a texel or two of alignment;
    the solids are exact under every model.
  - The discriminating reads: if arm=ship's minified values
    match the level tables but the WORLD still garbles at
    texmip=ship and cleans at texmip=lvl0, the mip chain
    (generation/addressing/selection) is convicted for the
    world path. If the probe's own arm=ship minified values
    garble while its level tables are clean, the fault is
    in the sampler's mip path generally. If BOTH arms
    garble identically everywhere including scale=1, the
    layer is base-level ETC1 interpretation / TEV, and the
    per-format split (ETC1 vs ETC1A4 panels) directs it.
    The greyramp panels are the "dark" symptom's witness:
    their values must stay on the grey diagonal at every
    scale and arm.

## SELF expect (FNV-1a over the full 3-level payload)

| i | panel | bytes | expect |
|---|-------|-------|--------|
| 0 | probe:red:etc1 | 1344 | cb174e45 |
| 1 | probe:red:etc1a4 | 2688 | 43a72ec5 |
| 2 | probe:green:etc1 | 1344 | a29d5945 |
| 3 | probe:green:etc1a4 | 2688 | 8fa99ac5 |
| 4 | probe:blue:etc1 | 1344 | 5ee24245 |
| 5 | probe:blue:etc1a4 | 2688 | e9332ec5 |
| 6 | probe:magenta:etc1 | 1344 | 524a4bf5 |
| 7 | probe:magenta:etc1a4 | 2688 | 38166ab5 |
| 8 | probe:hueramp:etc1 | 1344 | b8e1cce5 |
| 9 | probe:hueramp:etc1a4 | 2688 | 80d69425 |
| 10 | probe:greyramp:etc1 | 1344 | 2a251005 |
| 11 | probe:greyramp:etc1a4 | 2688 | 76584245 |
| 12 | probe:checker:etc1 | 1344 | 4d1cc945 |
| 13 | probe:checker:etc1a4 | 2688 | 632e6b85 |
| 14 | probe:barsalpha:etc1 | 1344 | 9cf1b6e5 |
| 15 | probe:barsalpha:etc1a4 | 2688 | 1dc0c925 |

## Level tables (software decode over magenta, five points c,p1,p2,p3,p4)

Level 0 = grid A (both arms). Level 1 = grid B at
arm=ship. Level 2 = grid C at arm=ship.

| i | panel | level | c | p1 | p2 | p3 | p4 |
|---|-------|-------|---|----|----|----|----|
| 0 | red:etc1 | 0/1/2 | FD0000 | FD0000 | FD0000 | FD0000 | FD0000 |
| 1 | red:etc1a4 | 0/1/2 | FD0000 | FD0000 | FD0000 | FD0000 | FD0000 |
| 2 | green:etc1 | 0/1/2 | 00FD00 | 00FD00 | 00FD00 | 00FD00 | 00FD00 |
| 3 | green:etc1a4 | 0/1/2 | 00FD00 | 00FD00 | 00FD00 | 00FD00 | 00FD00 |
| 4 | blue:etc1 | 0/1/2 | 0000FD | 0000FD | 0000FD | 0000FD | 0000FD |
| 5 | blue:etc1a4 | 0/1/2 | 0000FD | 0000FD | 0000FD | 0000FD | 0000FD |
| 6 | magenta:etc1 | 0/1/2 | FF02FF | FF02FF | FF02FF | FF02FF | FF02FF |
| 7 | magenta:etc1a4 | 0/1/2 | FF02FF | FF02FF | FF02FF | FF02FF | FF02FF |
| 8 | hueramp:etc1 | 0 | 02F0FF | 6EFF08 | 9700FD | 6EFF08 | 9700FD |
| 8 | hueramp:etc1 | 1 | 0DD9FF | 62FF0D | AE00F2 | 62FF0D | AE00F2 |
| 8 | hueramp:etc1 | 2 | 18B1FF | 38FF16 | D500E6 | 38FF16 | D500E6 |
| 9 | hueramp:etc1a4 | 0 | 02F0FF | 6EFF08 | 9700FD | 6EFF08 | 9700FD |
| 9 | hueramp:etc1a4 | 1 | 0DD9FF | 62FF0D | AE00F2 | 62FF0D | AE00F2 |
| 9 | hueramp:etc1a4 | 2 | 18B1FF | 38FF16 | D500E6 | 38FF16 | D500E6 |
| 10 | greyramp:etc1 | 0 | 808080 | 404040 | C4C4C4 | 404040 | C4C4C4 |
| 10 | greyramp:etc1 | 1 | 828282 | 424242 | C4C4C4 | 424242 | C4C4C4 |
| 10 | greyramp:etc1 | 2 | 838383 | 444444 | CACACA | 444444 | CACACA |
| 11 | greyramp:etc1a4 | 0 | 808080 | 404040 | C4C4C4 | 404040 | C4C4C4 |
| 11 | greyramp:etc1a4 | 1 | 828282 | 424242 | C4C4C4 | 424242 | C4C4C4 |
| 11 | greyramp:etc1a4 | 2 | 838383 | 444444 | CACACA | 444444 | CACACA |
| 12 | checker:etc1 | 0/1/2 | 000000 | FFFFFF | FFFFFF | FFFFFF | FFFFFF |
| 13 | checker:etc1a4 | 0/1/2 | 000000 | FFFFFF | FFFFFF | FFFFFF | FFFFFF |
| 14 | barsalpha:etc1 | 0/1/2 | FF02FF | 0000FD | FFFFFF | 0000FD | FFFFFF |
| 15 | barsalpha:etc1a4 | 0/1/2 | FF00FF | 4400FD | FF33FF | 4400FD | FF33FF |

## arm=lvl0 minified expectations (level-0 decode box averages)

Grid B points average the 2x2 texel footprint; grid C the
4x4. Solids and the bars/checker centres are exact; ramp
values are approximate (alignment ±1 texel).

| i | panel | grid | c | p1 | p2 | p3 | p4 |
|---|-------|------|---|----|----|----|----|
| 0-7 | solids (red/green/blue/magenta, both formats) | B/C | the solid colour at every point (FD0000 / 00FD00 / 0000FD / FF02FF) |
| 8 | hueramp:etc1 | B | 02F7F7 | 82FE04 | 8204FE | 82FE04 | 8204FE |
| 8 | hueramp:etc1 | C | 01F3F3 | 82FE04 | 8204FE | 82FE04 | 8204FE |
| 9 | hueramp:etc1a4 | B | 02F7F7 | 82FE04 | 8204FE | 82FE04 | 8204FE |
| 9 | hueramp:etc1a4 | C | 01F3F3 | 82FE04 | 8204FE | 82FE04 | 8204FE |
| 10 | greyramp:etc1 | B | 7E7E7E | 3D3D3D | C0C0C0 | 3D3D3D | C0C0C0 |
| 10 | greyramp:etc1 | C | 7F7F7F | 3D3D3D | BFBFBF | 3D3D3D | BFBFBF |
| 11 | greyramp:etc1a4 | B | 7E7E7E | 3D3D3D | C0C0C0 | 3D3D3D | C0C0C0 |
| 11 | greyramp:etc1a4 | C | 7F7F7F | 3D3D3D | BFBFBF | 3D3D3D | BFBFBF |
| 12 | checker:etc1 | B/C | 7F7F7F | 7F7F7F | 7F7F7F | 7F7F7F | 7F7F7F |
| 13 | checker:etc1a4 | B/C | 7F7F7F | 7F7F7F | 7F7F7F | 7F7F7F | 7F7F7F |
| 14 | barsalpha:etc1 | B/C | 8080FF | 007E7E | FFFF80 | 007E7E | FFFF80 |
| 15 | barsalpha:etc1a4 | B/C | BB44FF | 3B6598 | FF3BDD | 3B6598 | FF3BDD |

Note the checker split: at arm=ship the minified grids
read the mip levels' own checker (black centre, white
insets -- the levels preserve the pattern); at arm=lvl0
they must read flat mid-grey 7F7F7F (the footprint average
of the 8px checker). Few reads separate the arms as
cleanly.
