# Geyser Rock: original morning sky proof

This checkpoint adds the original Geyser Rock sky colors in a bounded native
view. Use local owner-supplied Training textures, in the `training-vis-alpha`
directory extracted from the original TRA.DGO with the pinned OpenGOAL
texture extractor. The exact script verifies its two palette inputs and reuses
the already recovered original sky fan, with a finite renderer-scale and rim
adapter. It uses the original hour-7 snapshot interpolation and GS rounding,
evaluated at 07:24:04. It does not replace the terrain textures, collision,
gameplay, saves, controls, or Field Journal.

Earlier natural-view experiments wrote depth nearer than the cliffs or
interfered with the first terrain batch, and were rejected. The validated
alternative appends one bounded background fan to the always-available
cliff package with its original draw flags, with the old textures, vertex
records and draw order preserved. It places the original-shape roof farther
than the cliffs and extends only the distant rim to close the test horizon.

The private headless Azahar run used a cold copy of a normally written
save and captured both screens after the game returned to Training. In the
matched stopped view all 4,365 pixels of flat clear color were replaced, the
cliff band remained pixel-identical, and the entire bottom Field Journal
remained pixel-identical. The game moved using ordinary controls; the saved
bank was unchanged. This does not imply full camera coverage, stock animated
clouds, live time-of-day transitions, or physical New 3DS qualification.

Usage with local private inputs:
`python3 make_training_morning_sky.py ../village-sector-checkpoint ORIGINAL_SCENE ORIGINAL_SKY_FAN ORIGINAL_TEXTURE_DIRECTORY NEW_PRIVATE_SCENE`.
Stage the output in the isolated Training scene slot only. Comparison:
`python3 verify_training_view.py BEFORE_NATIVE_CAPTURE AFTER_NATIVE_CAPTURE`.
No authored stand-in images and no game assets are tracked in this folder.
