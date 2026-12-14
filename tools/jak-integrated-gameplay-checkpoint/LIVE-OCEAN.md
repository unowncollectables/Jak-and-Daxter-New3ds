# Original wave geometry in the combined live Beach build

The coastal gameplay bank can use the original 64 height keys over the
three occupied coastal cells from the original water mask. Existing ocean
floor, far sea, original sky art and terrain stay byte-identical at the
indexed-vertex/material level. The exact detached immutable index archive
is read by the existing loader and omitted from the draw list; changing
phase changes only the CPU draw range. It does not modify GPU buffers,
original collision, native saves or the cutscene water path.

For the current port, the original integral clock remains fixed even while
Jak moves. The higher-level actual display-clock field advances and is used
to sample the original keys. Its timing and absolute phase are a port-side
choice, not a claim that a PS2 session will be phase-aligned.

## Reproduce privately

1. Bake `live_ocean_archive.py LIVE_STATIC_PACK ORIGINAL_HEIGHT_TABLE OUT`.
   The exact original live geometry pack is private and has SHA-256
   `287e16994897c8d84d488844af742bcf046d339db9ca2790a3e3f90e22ff2563`.
2. Build `patch_live_ocean.py ALIGNED_BUILD_CXI OUT` with devkitARM.
   The tested advancing-clock executable is
   `aebd56886e1a47cf55b4d1554db5d849f4df33c4c372d96ffd46e160772ed78f`.
   The native test never pairs the archived pack with an unpatched
   executable, because the extra archive record is not a real draw.
3. Stage the pack only as the private live Beach asset. Apply the existing
   native camera readback diff and `native-ocean-readback.diff` to copies
   of the native frontend. Use `beach_cold_live_ocean.py` and the previous
   verified stock-continue copy. Keep run files private.
4. Run `check_live_ocean.py ACTIVE_RUN FIXED_CLOCK_RUN PACK`. The negative
   exact executable used the original stalled field instead of the observed
   actual-frame-counter. The two exact runs prove native advancing draw
   keys on ordinary controls, plus an unchanged route in the freeze control.

Still not matched to PS2: original daylight response, envmap/foam/ripples,
transparent shallows, swimming wake, seaward haze, and handheld performance.
The PS2 reference shows broad moving turquoise bands and transparent
nearshore water with white circular swim wakes; changing the mesh alone
is not equivalent to restoring those visual effects. Ordinary Sandover
crossing and full route progression still open.
