# Combine the qualified lighthouse cliffs and original near-ocean mesh

The late Beach cutaway uses an 81-draw table. The original water grid
now fits in that same stage, through stable identical-vertex packing:
every preceding indexed vertex resolves to the identical byte payload,
not an approximate merge. Preserve the exact draw order, texture bytes,
coarse sea outside the three selected cells, and collector visibility.
Final counts: 56,051 vertices / 152,940 indices. Combine with
`combine_wave_and_shore.py OUTER_STAGE ORIGINAL_WAVES OUTPUT SIDECAR --tick 0`.

The joined frozen stage ran through the original scene, returned to
normal gameplay, and retained the Field Journal and START behavior in
Azahar. Use the same private qualified outer-cliff CXI.
- Frozen joined stage SHA-256:
  `d84161e825cab26da42351067a05f62a7a9c6c880a5684892cd0dd6e6cf2c24b`.
- Authored J3WB runtime binding SHA-256:
  `f407c474ab3a7d87660380152f1b0667020f3be7e828eef1a5283fb20937b9a4`.

The viewport screenshot and install build are not part of this source
checkpoint. Joining a frozen phase does not implement moving water,
water optics, underwater effects or swimming.

## Source-side runtime preflight, not yet linked

`runtime_wave_hook.c` requires a caller-confirmed graphics queue fence,
verified shape and art window, original authored wave inputs, scene
serial and explicit GPU cache-flush callback. It updates/flushes only
the contiguous wave vertex range and returns failure on invalid state.
Its host test covers queue guard, range, phase cache, invalidation,
boundaries and flush fallback. Cross-compiles for ARM11. Caller must
use a separately safe static fallback on flush failure. Do not ignore
return values and do not update a buffer earlier referenced by the GPU.

The exact CPU fence diagnosis uses local Citro3D's
`.text.C3D_FrameBegin` from `renderqueue.o`. On the recorded exact CXI,
`audit_native_frame_fence.py CXI SDK_FRAME_BEGIN_SECTION` verifies the
relocation-normalized function, the genuine SYNCDRAW render branch and
its failure check, known scene caller and existing loader flush. It
does not modify the title or prove timing on the physical console.
Before linking, prove that no same-frame draw already uses this
dedicated buffer. Integrate by verified build source or audited section
placement. No new binary hook or executable layout has been guessed.

Run `test_identical_pack.py` without assets. To build
`test_runtime_wave_hook.c`, link it with the prior checkpoint's
`ocean_height_update.c` using a C compiler and `-ffp-contract=off`.
