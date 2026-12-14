# Restore authored normals on sphere/triangle sweep contacts

The original moving-sphere/triangle routine reports the polygon's winding
normal even for edge and vertex contacts. The stock solid-collision caller
uses it to reject backwards approaches. The target separately computes its
radial contact normal from the intersection point. Returning a flipped or
radial normal in place of the authored one changes both decisions.

Apply this source patch on top of the integrated M4 candidate. The focused
asset-free C tests cover front-face, back-face, edge, vertex and miss cases.
They reject the previous implementation and pass with this change. The
New 3DS executable compiles. This source checkpoint is a candidate, not a
claim that the ridge, vent, door, return or hardware has passed.

No PS2 assets, save states, test binaries, or installers are included.
