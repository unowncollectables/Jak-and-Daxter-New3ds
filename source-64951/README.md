# Jak New 3DS source baseline: 64951

This is the code-only source of the **64951** hardware-tested preview, based on the
exact 64945 inputs plus the three patches from PR #13, in order:

1. Geyser Rock terrain endpoint trim
2. Field Journal bottom-only framebuffer flush
3. Claude's Training terrain mipmaps (`JAK_TERRAIN_MIPS=1`)

Opaque-alpha and the Astra experiments are not included. This is not a release
or a standalone installer.

## Build the verified profile

Use devkitARM with the matching libctru and citro3d toolchain. Supply your matching
owner-local `source/gkslice.s` and `source/private-coast-authored.inc` from the
64945 build tree. The script verifies their hashes against the same manifest as
the tracked inputs. A PS2 ISO alone does not supply those generated files.

From this directory, run `sh build.sh`. It links `jak-64951.elf` with the exact
64951 build flags. The owner-local CIA builder is a separate step. Matching
library SHA-256 values from the tested build:

- libctru.a: `5e72cd24512b57908545e928cf0a1c1affbb8535f97773d7007be8f10f0e02bc`
- libcitro3d.a: `3f34eff859c1f1e60ebe597b6df9cf5e5e74563d9e64ca01a7b3292fde63016a`

## Hardware and visual checks

The New 3DS run loaded all 22 mip chains (310,272 extra bytes) and the Field
Journal advanced from 4 to 7 Orbs. In 480 moving frames of heavy Geyser Rock
gameplay, 64951 averaged **11.51 FPS** (86.89 ms/frame), compared with **5.13 FPS**
(194.95 ms/frame) in a separate 720-frame 64945 run with similar terrain counts.
The exposed graphics queue wait fell from 167.71 ms to 59.79 ms per frame.
These are comparable gameplay samples, not camera-locked or a full-game claim.

The previously delivered CIA was checked in Azahar at Geyser Rock (turns, terrain
edges, and a native Orb pickup). Its SHA-1 is
`0c08e6c55b25a58e75fc977b7f6db25645ca6a6e`. No CIA, game data, saves or raw
hardware logs are included in this source snapshot.

