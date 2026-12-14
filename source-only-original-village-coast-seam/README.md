# Sandover coastal scenery and normal Sentinel Beach handoff

## Verified gameplay baseline

Following the original Geyser Rock warp, the same cumulative Azahar
executable moved through Sandover, across both original rope bridges on
foot, and into Sentinel Beach without another warp. At the actual native
VIS crossing, the active nickname changed from Village to Beach, the
stock continue and target ownership became Beach, and the native
renderer submitted the Beach scene. Both original hero eye controllers
remained valid. Circle Pad input then moved Jak another 1.16 m.
No stage writes, save injection, or debug actors were used. Proof was
from one continuous played history with same-executable QA snapshots.
Physical New 3DS and the disputed rock contact are not verified here.

## Original art recovery

The prior stage pack contains the base TFrag floor but omits most of
the original TIE LOD0 scenery between the final Sandover coast bend and
the connector. The optical gap and collision floor are different issues.
This additive tooling extracts only missing original, masked, base-LOD
triangles within that patch of the approach. It preserves every existing
texture and scene chunk byte-for-byte, reuses the original stage textures,
and retains authored positions, UVs, colors, sampler modes and cutouts.
It does not change collision, level ownership, water, or saves.

Run on local authorized extracts only. Expose the project's existing
village-sector/pack_village_sector.py on PYTHONPATH, then run the
restore script with the qualified stage J3DL, original Village background
GLB, and a new private output J3DL. Install that generated file in a
disposable test input folder only. Never commit the generated J3DL or
the original art.

Offline exact inputs added 3,614 nondegenerate authored triangles
(3,716 vertices, 20 draws, no new textures). The packaging test reopened
the result and checked every preexisting texture and chunk was
unchanged. The independent geometry audit confirmed 1,380 of 1,390
unique original near-bend TIE triangles present and 2,303 of 2,307
connector-window TIE triangles present. This is an offline asset
verification, not yet an emulator screenshot of the candidate.
Transparent TFrag dirt and full distant scenery are not included.
