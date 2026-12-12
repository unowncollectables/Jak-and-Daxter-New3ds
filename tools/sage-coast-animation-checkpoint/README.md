# Immutable Sentinel Beach wave geometry during Scene E

This checkpoint follows the authored wave height track in the original
lighthouse cutaway, without modifying GPU buffers while drawing. It does
not add the original water shading/foam, a dynamic sky, swimming or a full
gameplay ocean. Relative time follows the verified 30 Hz camera track and
60 Hz wave clock; the absolute original session phase is unverified.

The normal J3DL loader validates all vertex and index bytes once. An archived
trailing draw is never submitted. The draw selector instead points the sole
near-water draw at one immutable 4-KiB-aligned slot. The far ocean, cliffs,
textures, preexisting stage draw payloads and 938–1161 collector window are
preserved. Thirty-nine samples cover authored frames 1160 through 1312 (one
each four authored frames), using every fourth point of the real 3 m height
lattice. Later slots clamp to the last sample. The outside edges taper back
to the unchanged coarse ocean. This is deliberately a visual preview, not a
physical timing or PS2-fidelity claim.

The optional private CXI patch replaces only the already-owned 92-byte cue
plus its two content digests. It requires the exact qualified cliff build
and paired stage. No header layout, executable segment, stock code, SDK call,
frame fence, or original files change. Never pair this CXI with a different
stage. The independently runnable ARM test covers 1,959 boundary, malformed
selector, original prop cue and argument-preservation cases. The native
route cold-loads game-earned Training, uses the switch and warp normally,
runs all 13 Scene E chunks, and verifies movement returns and holding START
does not quit in Azahar. The fixed sample control isolates actual water
motion from the moving camera.

Build the selector with `bash build_wave_selector.sh OUT`; run the fixture
on OUT/wave_selector.bin. The bake and patch scripts each require exact,
user-owned private input and explicit output paths. The independent sample
verifier and native shot comparator run from disposable outputs. No game
data, exact stage payload, executable, capture, or save is bundled here.
