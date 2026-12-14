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
