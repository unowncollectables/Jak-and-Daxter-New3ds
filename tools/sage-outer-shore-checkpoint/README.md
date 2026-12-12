# Restore the original rock walls around the Sentinel Beach lighthouse

This adds original solid surfaces cut from the bounded native scene.
The exact camera and source depth comparisons select missing TIE cliffs
and a small amount of original TFrag coast terrain. A shared-edge halo
keeps neighboring faces attached. All appended colors use matching
original FR3 snapshot 4. The original material, UVs, position and
winding are retained. Any triangle that could enter any earlier collector
camera's frustum is excluded to avoid the first trial's floating rocks.

The depth tracer was checked against an independent scalar method on
1,326 synthetic rays. On the original data, independent held-out camera
frames show missing opaque-terrain depth samples drop 10,466 to 1,072
and sky holes drop 4,180 to 264. Earlier collector depths are unchanged
at nine independent poses. This is not proof of fully restored Beach.

Private stage SHA-256:
`71cd263e30d69a1cdcded41408cea78f4c84dc9cf02f49161b0db67f1e3728ab`.
Private emulator CXI SHA-256:
`7b3bd52d1db3897b733042c2a67a8c654259a3db6b1503d4dd889736227c0661`.
A total of 3,954 source triangles, 4,762 source vertices, and 7 draw
groups were added before the unchanged 10 collector draws. The known
ARM cue recognizes 68, 74 and 81 draws, leaving unknown modes unchanged.

Run `restore_cutaway_shore.py BASE_STAGE BEACH_GLB SAISE_CAMERA FR3 OUTPUT`.
Build the tested 81-draw cue with `build_coast_cue.sh BUILD_DIR 81`;
apply with the preceding collector patcher to the same private Voice96
baseline. The ROM-free `test_coast_cue_arm.py BUILD_DIR 81` verifies
all three layouts, the cue timing and unrelated-stage behavior.
`test_ray_grid.py` verifies the tracer without the game.

Azahar ran all authored chunks and returned to normal movement from the
genuinely earned save. The earlier plants and cliff shot stayed intact,
and the later lighthouse scene regained its rocky enclosure. The Field
Journal persisted and holding START did not quit. Water movement,
remaining scene details and hardware verification remain open.
