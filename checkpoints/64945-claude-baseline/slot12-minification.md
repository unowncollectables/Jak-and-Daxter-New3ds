# Slot 12: frozen-view minification check

An independent analytic model of the pinned build 64945 Geyser frame-120
camera and exact ordered ranges predicts substantial minification for slot
12. The asset is the 512×256 opaque RGB8 terrain texture: 73 submissions,
167,407 triangle records. It is a narrow first mip candidate without
touching cutouts, pond, sky, other textures, or actors.

The model clips at the authored near/far planes and differentiates
perspective-correct interpolation of U/W, V/W and 1/W. At each covered
pixel center it takes the larger of the two screen-axis texture-space
gradient lengths, then buckets floor(log2(rho)) clamped to the 0–5 mip
range (minimum level dimensions 16×8). Analytic derivatives passed an
independent central-finite-difference fixture. Fixed-view coverage matches
the prior 318,785 center-attempt count. All four authored wrap modes were
included; a proxy that zeros derivatives on saturated clamp axes gave the
same bucket counts.

| Model LOD band | Center attempts before depth/occlusion |
| --- | ---: |
| 0–1 | 0 |
| 2 | 6,628 |
| 3 | 26,896 |
| 4 | 105,277 |
| 5 or larger | 179,984 |

This model is **not** the PICA hardware LOD rule, measured sample count,
texture bandwidth, visual fidelity, or FPS. The final band contains clipped
values; do not interpret it as all accesses actually selecting level 5.
Use the same view and one texture first. The resident slot-12 mip allocation
would be 524,160 bytes instead of 393,216, an extra 130,944 bytes. The
replacement must fit contiguously alongside the old base until it is ready.
The exact 64945 loader leaves tex_has_mips false for its atlas: if a
base/full-range comparator is used, make it specific to Training slot 12 and
ensure it controls the copied clamp sampler as well as the repeat path.
An identical-allocation base/full/base comparison with unchanged draw/transfer
work and independently checked pixels is more informative than comparing
moving windows or changing every texture at once. No renderer or package
was changed for this check.
