# Original splash draw building blocks, not a release

- The original field interpreter has now resolved all live entry
  launchers 124–128 in the controlled native run. The verifier restores
  the temporary test RNG settings before returning from its sample. The
  native launcher is still stubbed in the production candidate.
- The original 3D plane and ST recipe uses cdata 12–15 and 8–11 from
  sprite-setup-frame-data. Reviewed and tested flat ring vs upright
  quarter-turn splash against the pinned OpenGOAL renderer transform.
- The packet builder accepts only the three observed original GS texture
  identifiers and preserves the original planar UV order. Conversion
  to PICA tiled ABGR is explicit and exhaustive-tested for 32/64 pixels.
  The actual derived art is private and not in this checkpoint.
- The tail-pass prototype receives authored packets and binds consecutive
  packets with the same texture without reordering alpha draws. It uses
  the existing camera matrices, preserves depth occlusion and never writes
  depth for particles. A separate shader forwards alpha without changing
  the live game's terrain/character/UI shader. Strict ARM compilation
  and pica assembly pass. No render fixture or live output has verified
  the tail pass yet. Do not add it to a packaged candidate until the
  lifecycle, 2D path, shader/texture cache, and exact emitter gate pass.
- Next: on the disposable replay the existing page-2 capture should fill
  an owner-local cache, then verify a single genuine packet draws and
  occludes correctly in the normal Training frame. Continue from the
  original entry checkpoint; don't replay the opening.
