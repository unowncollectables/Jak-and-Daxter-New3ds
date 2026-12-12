# Normal route from Samos's hut to the lower workshop

Native Azahar took the original Training portal, finished all 13 opening
Sage chunks and the original audio, then walked from the hut around the
lower slope and into the authored workshop with ordinary controls.
This did not use a teleport or alter an original save. The wrapped run
closed 0/0. Ten checkpoints agree with the original collision floor;
the largest difference was 0.033 m. The disposable slot files were
unchanged. The final native player focus was about 2.076 m from the
authored Assistant actor location. Two ordinary Talk probes did not
produce a verified interaction; this does not claim Keira works.

The render-only lower corridor uses the same scoped camera concept as the
west balcony while guarding a separate lower band. It holds the original
view direction and does not change the gameplay camera, collision, or input.
The test route samples the live player focus (stock root plus the observed
1.25 m guide offset), avoiding stale rate-limited textual target logs.
Nine exact ARM camera tests passed. All user-visible captures were produced
by the real native guest render; no edited visuals are used for proof.

The exact trial corridor.cxi was
1b8adbf834496f9dc99de0bdf4ec3b3020b47353a29594c1772867f57f9d2eca.
The connector stage e9418b450e06e9e5aa900acb5e92b51ceb3c1b14bb7705ca3e7e388a03a1479a
adds 2,534 original northern terrain triangles with no new textures.
The previous vertices, draw groups, materials, water, and roof are
preserved byte-for-byte. Native resident counts were 57,968 vertices,
145,551 indices, 112 draws and 60 textures. The connector is resident;
individual paths through its far end and bridges are not yet verified.

Compile ARMv6K C and the render-only adapter using the supplied linker
section layout to reproduce the exact private emulator prototype. Use the
previous extractor and converter scripts on the authorized data locally.
The test geometry, binaries, logs, screenshots, and save banks are not
included. This is not a handheld-ready build; no real 3DS was tested.
