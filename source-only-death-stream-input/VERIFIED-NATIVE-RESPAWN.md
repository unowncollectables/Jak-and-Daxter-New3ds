# Geyser Rock death sequence replay

Stock normal pad input reproduced death at the original lower Geyser
ledge. A native Azahar diagnostic traced the game thread to the
authentic POV camera waiting on `death-0181` (original data key
`DE0181.STR`). Restoring the same trapped Azahar snapshot with the
matching original clip available on its actual private QA SD mounted
path allowed stock restart without a synthetic notification or actor:
the old dying state cleared, Jak returned to the Geyser Rock checkpoint,
and ordinary Circle Pad input moved him about 1.35 m. Both validator
and emulator exit status were zero, and copied native save hashes matched.

This proof used the preceding exact executable 0eaa6c573f225b8ef6b1c6d2ceda2020454e6991808740e674fdf14576313d97.
It is controlled emulator evidence, not an end-to-end current build
or a physical New 3DS result. The newest build is in an independent
cold regression run with original private data staged from launch.

`stage-native-death-animations.py` stages the eleven original standard
archives for the existing ports builder from a matching, read-only local
image. It preflights all files, is idempotent, and never replaces an
existing nonmatching asset. The stage does not change the ISO or a
save. No game files are included in this source checkpoint.
