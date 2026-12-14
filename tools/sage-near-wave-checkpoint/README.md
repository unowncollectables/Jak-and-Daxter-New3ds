# Original Sentinel Beach near-wave mesh preflight

The existing sea stage is a masked 96 m grid, flat at water level.
Original `ocean-get-height` samples a periodic 32x32 field of heights
on a 3 m lattice from the map's corner. The source bounds and grid are
derived from the private existing sea asset. The preflight subdivides
three occupied ocean cells under the later authored water camera, keeping
the unoccupied fourth cell, colors, topology of far sea, and all
non-water draw data. The 3,201 new vertices have shared positions on
mutual edges. A smooth bounded transition to flat far preview vertices is
a port adaptation; it does not implement original near/far shading,
whitecaps, reflections, collision or swimming.

`bake_near_wave_stage.py CLIFF_STAGE ORIGINAL_WAVES PRIVATE_OUTPUT --tick 0
--private-bindings PRIVATE_J3WB` writes an optional private sidecar with
J3WB v1, first vertex/count, little-endian u16 sample IDs, 4-byte padding
and f32 edge weights. It is not accepted by a shipping loader yet.
Verified phase-0 static private stage SHA-256:
`82dc5781bc9a0c42e318b48fb34e153290dcd804e270898504f7a28009d09bc5`.

Run `python3 test_near_wave_stage.py` with GCC and NumPy. It checks all
2,048 interpolation phases and uint32 rollover against the reference,
exact sea-mask and seams, untouched outside vertices, bounds and corrupt
inputs. The standalone C kernel also cross-compiled for ARM11 (380 bytes)
and ran under Unicorn with exact float words at 13 phases. For ARM:
compile with arm-none-eabi-gcc `-march=armv6k -mfpu=vfp -mfloat-abi=hard
-Os -ffp-contract=off -ffreestanding`; link with `-Ttext=0x100000 -e
coast_update_height`, objcopy the .text section, and run
`test_wave_update_arm.py` on it.

Native Azahar ran the static phase-0 stage from the earned save, through
all 13 cutscene chunks, and back into normal movement with the existing
cliffs and Field Journal intact. It is a geometry-only test, not
a result for animated water. The kernel is not linked into the port;
wire it into a verified buffer at a GPU-safe point and flush the changed
linear range before drawing. Do not mutate an in-flight PICA vertex
buffer. Choose a verified frame timer and ensure the stage/sidecar pairs
match. Real ocean materials and actual hardware remain unverified.
