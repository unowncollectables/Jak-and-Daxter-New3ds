# Original Training sky follows the native camera

The emulator proof replaces finite Geyser Rock placement by translating
the original roof and both animated cloud meshes by the live, stock
camera eye relative to a qualified reference eye. This prevents camera
translation from introducing artificial sky parallax. The old verified
time-of-day texture and both original cloud scroll vectors are retained.

A VBO update uses an immutable table of 84 XYZ positions, never the
previously translated result. Scope is the exact 12-vertex roof then
two 36-vertex cloud bands. The 2,688-byte native flush covers only those
records. Existing UV animation, color, GPU blend/depth, cliffs, terrain
and game object positions are unchanged. The VFP loop rejects non-finite
or implausible camera coordinates. Seven exact ARM frames cover the
reference, positive and negative translations, reset/no drift, and
invalid states; no unrelated data is changed.

This is a proof inside the exact emulator-only cloud candidate, not
normal handheld linkage and not a distributable build. It does not
claim full celestial coverage or effects outside Geyser Rock. The
authored code, fixture, and capture audit are in this checkpoint; the
authorized game inputs, generated position table, binaries, saves and
emulator captures are not. The stage packer imports the decoder in
tools/village-sector-checkpoint.

Run the camera fixture with Unicorn using the ARM linked binary,
translate_sky_vertices symbol address, and privately generated table.
For the visual audit, supply a completed compatible native lane with
the published QA CAMERA telemetry and untouched PPM frames. For an Orb
run, supply the earlier qualified post-Orb capture via --orb-journal.

Both exact native Azahar routes closed 0/0. The short route moved the
real camera 4.351 m. The ordinary first-Orb route moved it 51.243 m,
with less than 0.0004 m relative drift in the sampled roof and cloud
vertices. The three matched captures did not reveal the old clear-color
gap. The original pickup cue played once and the final Journal matched
the earlier native reference byte for byte. No disposable save changed.
