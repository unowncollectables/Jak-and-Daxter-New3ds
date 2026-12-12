# Original Geyser Rock pickup, opening handoff, and effects data

Source-only integration checkpoint, stacked on the original actor-state repair.
A private Azahar test is not physical New 3DS qualification.

- The scheduler repair let the original first Orb (AID 17601) live in its
  original wait state and let Jak walk/jump normally again. The normal
  controller route entered the original hud-collecting code on that Orb,
  where the ARM compiler collapsed the original complete handle into one
  word (bitwise OR of a process pointer slot and its PID). The process
  read was unaligned and the callback failed before incrementing the count.
- The two ARM patches preserve the pointer slot and full PID as separate
  ARM32 argument words. Both original lookups validate the same unmodified
  native HUD process; the original animation, increment event, and
  deactivation remain responsible for their own timing. The host test
  exercises the actual helper without a disc and rejects stale or bad PIDs.
  `python3 test-arm-hud-handle.py /path/to/patched/source/gklite.c`
- First-opening regression: the restored allocator could reuse C's old
  released pool slot for native Daxter before B's exit. AID 22138 still
  referenced it. The guarded C-only repair discards that stale edge when
  it is conclusively a different waiting detached actor; it does not
  deactivate Daxter, spawn a replacement or change the authored timing.
  Fresh title/New Game with the exact v159 candidate verified the native
  C birth request then advanced into the original C animation stream.
- The MERC base-material candidate loads the exact private Orb mesh and
  pose, validating the three authored joints and four-entry palette.
  Its world geometry is submitted only for a live native money actor
  with reciprocal original links and its native state/visibility flags.
  Root spin, position and scale come from that actor. Original reflection
  and HUD rendering of the animated 3D icon still need separate verification.
- PS2 effect audit `python3 audit-geyser-retail-v3-relocations.py /path/to/TRA.DGO`
  reads (does not run) the original training-part relocation tables. It
  validates 9 typed groups, 45 authored launchers, 302 group items and 731
  field specifications; indices match the corresponding original GOAL
  definitions. It rejects a truncated DGO and an aliased launcher table.
  Nine textures occur on the normal group/next-launcher graph. The exact
  PS2 rain callback also calls launcher 763 with lakedrop, making ten
  textures needed for full coverage. The v2 pack verifies all ten against
  exact original RGBA hashes. It rejects a changed lakedrop texel,
  truncation and trailing bytes. No claim that the FX are live yet.

References: [original HUD state](https://github.com/open-goal/jak-project/blob/acf0c39262c03b9df5f4e2b7ff377c593cd2ae88/goal_src/jak1/engine/ui/hud.gc#L305-L341),
[original rain callback and effect definitions](https://github.com/open-goal/jak-project/blob/acf0c39262c03b9df5f4e2b7ff377c593cd2ae88/goal_src/jak1/levels/training/training-part.gc#L231-L276).
Keep the user's disc, extracted art, playback files, emulator logs and
executable test builds out of Git and this source backup.
