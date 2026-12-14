# Restore original swim steering and present the stock swim animation

The prior exact candidate entered the genuine Training pond and ran its
original swim state. It was not a successful swim: four independent dry
stick-axis diagnostics from the same genuinely earned pond checkpoint
had identical endpoints, and Jak's rendered fallback was upright.

- The original behavior selected `*swim-surface*`. Original surface
  source defines it as `*stone-surface*`, but the early AOT link tried to
  assign it before stone was installed. Rebind the missing alias once,
  after the original top level, checking type and leaving existing
  nonmatching definitions alone. The original stock post step continues
  to own the swimming steering, speed and collision.
- In the live hero renderer, use the original active swim clip's
  evaluated world-space joint matrices when the native source pose
  validates. Skin with the original inverse bind, not a manually tilted
  standing pose. Other animations remain unchanged in this checkpoint.

Apply with the script to a new local candidate source folder; it
requires the preceding integrated pond-state checkpoint. No original
assets are shipped. The boot log verified the surface alias; fresh
physical and normal pond-to-portal tests did not pass yet at this snapshot.

The first two changes by themselves were not enough: the repaired
surface was live, but swim-walk's original speed dropped to zero as its
alignment delta flattened. The original GAME art group independently
contains a moving M0 matrix on the swim-walk track. The subsequent
stroke alignment patch reads that authentic native interpolated M0 for
the original swim alignment node, preserving the original calculation
of swimming speed. It also excludes unused zero-initialized bones from
the presentation check while still requiring all weighted bones and
the shoulder attachment.

In a new staging directory, apply the scoped surface/pose bridge,
then `apply-original-swim-registered-align.py`. This registers a
narrow wrapper after the original symbol resolves and delegates all
unmatched calls to the original function. It preserves the exact
already-patched AOT object. The older direct-assembly injection is
retained for diagnosis only: rebuilding that slice faulted before
title. The registered candidate cold-booted through the menu and read
the original native save in Azahar. Steering, visible strokes,
and the normal route through the portal remain separate checks.


## Aligned packet and complete draw-only palette

The registered candidate can call the right function but its guest heap
placed the authored sample at an address eight bytes off a 16-byte
boundary. Its live palette was also missing native weighted bone 7.
The renderer was showing its standing fallback, not swimming.

After the registered bridge, apply
`apply-original-swim-aligned-pose.py` to a new local source snapshot.
Rebuild both the game-world joint object and the renderer object; the
includes are part of those object dependencies. This preserves the
exact patched AOT object. It aligns the original native decode buffers
and reconstructs missing specialty paths from the original evaluated
transformqs in a separate draw-only palette. It does not fill the
game's own collision skeleton or move the player by a fixture.
The normal Training-to-Sandover route and physical hardware remain
separate verification gates.


## Original whole-body pose at the live key

The active clip in the engine and its published draw pose could disagree
during dive entry and resurfacing. The coherent body stage takes the
stock draw root and assembles one complete native frame-packet pose.
An independent follow-up draws the eight originally authored swim clips
at the exact current native animation key. Do not force the body flat:
the original surface stroke is about 44–48 degrees above horizontal,
while the original dive tips nose-down. There are no new hardcoded poses.

Apply `apply-coherent-original-swim-body.py` after the aligned decoder,
then `apply-original-swim-live-key-pose.py`. Rebuild both joint and
renderer objects. The draw-only key bank must be reconstructed locally
by `rebuild-jak-original-swim-tracks.py`, using the owner's original
GAME.CGO, original linked annotations and original hero rig. No original
assets are included here. The known-good steering stays on original
native state logic; the new view does not set position or velocity.
This is an in-progress visual comparison, not a passed route.
