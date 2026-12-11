# Scene E facial-animation preflight

This checkpoint validates the original authored mouth/face shape weights and
the exact projection onto the current private Scene E character meshes.
**These shapes are not yet hooked into the New 3DS render loop.** The current
native eye patch is independent, so it should be kept when integrating this.

Inputs: the exact private SAISE stream and linked sector annotations, the
owner's original extracted LOD0 models, and matching exact private native
mesh and D2 calibration fixtures. D2 is used only to establish the native
vertex projection and verify precision, not as the source of any Scene E
expression. Current calibration reconstructs all 157,437 reference positions
within 0.000001 m. No outside actor, interpolated frame or synthetic expression
is substituted. Normal morph deltas are not exported in this first preflight.

Run `bake_face_geometry.py SCENE_E ANNOTATIONS MODEL_FIXTURE_DIR GLB_LEVELS OUT`.
All data stays private. The sparse J3FM format is little-endian:
six 32-bit header fields (J3FM, 1, mesh vertex count, artist frame count,
target count, sparse vertex count), then packed unsigned per-frame weights
(zero = 64), padded to 4 bytes. Each sparse vertex is uint16 index, uint16 delta
count, 3 float32 base coordinates; each delta is uint32 target, 3 float32
coordinates. Apply each delta with scale (weight − 64) / 128. Reject invalid
length, out-of-range or repeated indices, non-finite deltas and bad
counts before using the asset in guest memory. Apply only to the matching
Scene E actor before its normal skinning pass.

The compact privately generated totals are 431 Jak, 317 Samos and 270 Daxter
vertices; the three files together are about 204 KB. The intended integration
keeps the untouched original body/eye clocks and writes a base plus its
shape deltas, never adding deltas to a previously modified frame. Reverify the
portal, original voice, Beach and postscene controls in Azahar. This is not
evidence of working lip sync or physical New 3DS behavior yet.
