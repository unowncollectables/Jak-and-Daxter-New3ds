# Keira workshop original eyes and control return

This is a warm Azahar QA checkpoint, not a console build. It extends the
separately verified camera/cast patch from `keira-picture-checkpoint`. Use the
original private eye fixtures exported by the existing workshop eye tool.

- Workshop's three actors use a separate palette cache and their exact
  1,293-frame eye tracks. The original D2 and Sage paths keep the existing
  frame contracts, slots and palettes. Those earlier scenes were not
  rerun in the combined warm test.
- Use `build_workshop_eyes.py PROGRAM PRIVATE_PLAN` with compatible devkitARM.
  The private manifest requires the exact known baseline and checks every
  stock code word, the workshop adapter, and empty data/cache before writing.
  Never commit the generated plan or run the isolated hooks on a user save.
- `check_workshop_eyes_control.py` uses an instrumented Azahar preview runner.
  It observes every actor's eye indices, checks camera alignment through the
  original Beach window and final shot, then presses real controls after
  the scene until native coordinates confirm movement. No save edits.
- Verified the combined preview to the final shot, all three loaded palettes,
  Keira and Daxter's original changing tile IDs, and return to walk input
  after the short post-scene transition. The original Jak eye track is
  constant in this sequence. No physical New 3DS or cold gameplay claim.
- Remaining workshop mouth/stage refinements were parked to prioritize
  playable later areas. No game data, test runner binaries or saves included.
