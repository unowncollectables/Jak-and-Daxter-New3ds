# Geyser Rock: original two-layer cloud proof

Private Azahar prototype only. Do not run the patched NCCH on a handheld
or ship the executable. No game input, derived art, executable, save, or log
is stored here. Builder packaging is not changed. The previous
verified live-color-only build remains the safe fallback.

The stage builder takes an exact qualified Training roof and the
owner-provided original 64x64 extracted cloud image. It preserves the
existing roof and every cliff record, adds the original two nine-quad
cloud bands with their own texture coordinates and tint, and audits the
native loader's legal material range. The prototype uses finite world
coordinates for the Geyser Rock route, not a camera-relative dome.

The draw adapter qualifies the exact Training cliff layer and restores
the game clock's original roof compositor. It reads both live scroll
pairs in GOAL's sky state, updates just the 72 cloud vertex UVs, then
flushes their 2,304-byte range with the actual GSP data-cache API.
The two validated cloud draws use additive RGB, color-only writes, and
normal depth comparison without changing whatever blend/depth state the
other draws require. An unavailable GOAL scroll state skips the two
cloud draws rather than drawing an opaque fallback.

Build the exact probe with the local ARMv6K devkitARM assembler, link with
`training_clouds.ld`, extract its code with objcopy, and get the draw
symbol address with nm. The stage packer imports the adjacent reference
geometry and `../village-sector-checkpoint/merge_village_daylight_roof.py`
(add its containing folder to PYTHONPATH). Neither the original extracted
PNG nor its staged J3DL is included. Use exact private source inputs, not
Internet downloads. The patcher rejects changes to the base, stage, UV
table, expected renderer call sites, and padding. Its emulator-only
mapping is a proof, not an acceptable integration to retain in a build.

Run `test_cloud_arm.py CODE DRAW_ADDRESS PRIVATE_UV_TABLE` with Unicorn.
The frozen control assembles with `--defsym FREEZE=1` and holds both original
offset pairs at the first live sample. It retains the real day clock, both
draw calls, blend, sky color, input, and assets. The native front end reads
the draw and UV counters without changing either variant's guest memory.
`compare_training_clouds.py LIVE_LANE FROZEN_LANE` compares only the later
settled camera samples; it must not compare startup or a moving character.

Native result: moving and frozen runs both exited 0/0 after normal cold
load and movement. The save bank remained byte-identical. The settled
matched sky region changed in 1,881 moving pixels compared with 1,270
under the still-changing day clock alone; high-frequency temporal detail
was 2.017 vs 0.568. The sampled cliffs and the full Journal were
pixel-identical. Nine ARM fixture cases passed.

Before packaging: re-link as ordinary game code rather than repurposing
the exact-image map; replace finite placement with camera-relative sky
placement; run representative routes with dawn/night, pause/resume,
water, and cold save/load; verify on a physical New 3DS.
