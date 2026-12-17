# Geyser pond entry, original particle path

The repaired stock Training water control makes the original entry splash request.
Exact scoped Azahar chain: the original pool returned part-tracker, PID 225;
selector 1 selected group 40; the native callback initialized control 0x1164234;
20 observed calls tagged to that control reached the original
`sp-launch-particles-var` symbol bound to a no-op/return stub. A diagnostic must
not read the projected splash origin as an EE arena pointer: the origin passed
by this call is on the live GOAL execution stack, outside the static EE arena.
Use an explicit bounded pointer handoff from the assembly call site or the
launch-control's copied center, not a permissive unchecked reinterpretation.

Group 40 (entry) and 41 (small) come from the original water script. Both use
texture IDs 0x20009 (lakedrop), 0x20010 (water-splash), 0x2001e (water-ring).
Those IDs were independently read from the matching OpenGOAL North American
page-2 texture index. The earlier nine-texture Geyser bundle contains the ring
only; it does not provide two missing art inputs.

Narrow integration order:

1. On the owner's E: staging profile extract only original page-2 images for
   those three IDs from the private asset source. Pin decoded RGBA identities;
   preserve GS texture alpha semantics, do not fake asset presence or publish
   the art. Reject a non-matching revision before packaging.
2. Restrict an ARM bridge to the actual Training water volume and native
   splash tracker captured when it receives the water control's request.
   Track process type, PID, the stock callback identity, group table identity,
   launch control, and original per-emitter launch-state membership. Neither
   an address nor a sprite ID alone is a sufficient identity. Keep unrelated
   launch calls at their existing behavior.
3. Use the existing linked original `sp-init-fields!` ABI for authored
   launcher fields, including RNG, copy semantics, alpha, next-launcher, and
   callbacks. Runtime addresses of the original fields must be read from
   native launch state. Stock source equivalents exist in the pinned
   Jak 1 sparticle MIPS2C code; the full entry point additionally handles
   reservation, native rotation transforms, palette/texture state, optional
   sound and lifecycle. Its later 2D/3D processing and particle ADGIF
   setup symbols are also gaps. Do not claim restoring emit alone makes
   stock artwork visible. Compare the emitted field layout and timed
   sprite output against the original stock behavior before checking hardware.
4. Isolated helper `pond-launch-accumulator.h` is only the reserve/debit
   arithmetic with the same rate operation order, single-precision arithmetic
   and truncation on valid nonnegative rates. Stock debit occurs only after
   successful emission. Strict host/UBSan fixture compared 524,288 steps
   and ARMv6 hard-float compiled. This is not integrated, a particle engine,
   a renderer, a fixed splash or a package.

## Scoped runtime proof on the next diagnostic

- The 28-byte declared group fields have a **32-byte inline-array stride**
  in original GOAL. The fixed guard accepts all 20 traced launches, covering
  the five live entry launcher IDs 124–128.
- The original effects tpage-2 was decoded immediately after its stock full
  upload in the disposable Azahar profile. All three original textures
  were captured with raw alpha. The water-ring's decoded bytes match the
  independently verified OpenGOAL extraction. No pixels are stored here.
- The linked original field initializer resolves all five authentic
  launchers on the native path. Texture field IDs 0x00200900, 0x00201000,
  0x00201e00 map to the three expected images. Initial alpha zero for IDs
  126/127 is correct; next-frame fading has to raise it before drawing.
  Do not force ring visibility or alter the HUD/water rendering.
- The shared motion helper passes its scalar fixture and builds for ARM.
  Native callbacks/child emission, quaternion updates, draw order and 3DS
  blend/depth integration remain to be tested. Neither it nor the guard
  or rate arithmetic is a production render change.
