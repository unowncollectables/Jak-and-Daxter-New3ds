# Geyser Rock opaque draw culling

The existing whole-chunk cull stays in place. This additional side-plane check
rejects only entire indexed draws from the exact static Geyser Rock packet.
Water, blending, alpha test, protected blockers, non-spatial geometry,
physics and actor updates are not changed. Only the temporary bounds query
clears the spatial marker shared with the Sandover title horizon; the
published render flags remain untouched.

Four fixed camera comparisons in Azahar were pixel-identical across
all 400×240 top-screen pixels. The additional check skipped respectively
118, 72, 51, and 7 draws (14,606, 7,991, 4,266, and 250 triangles).
A separate 17,000-frame ordinary replay with culling on preserved the
animated strike volume and skipped about 41 more draws per rendered frame
on average. It did not improve the median frame interval in that regression
replay. This is not a physical New 3DS FPS claim or an updated installer.

Use `python install-geyser-opaque-culling.py /path/to/runtime/source --check`
on the compatible private recovery source, then repeat without `--check`
to apply. The fixture uses the compatible renderer's
`conservative-static-frustum.h` and `native-sandover-draw-cull.inc`.
No retail game data, binaries, saves or captures are included.
