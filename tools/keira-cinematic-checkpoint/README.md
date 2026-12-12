# Original Keira workshop film: audio verified, camera data prepared

The original Talk interaction in the private Azahar workshop lane requested
and received all 11 chunks of the Blue Eco Switch scene. Its original English
voice ran at 48 kHz and completed with zero remaining blocks. The next
native reminder was requested afterward. This does not establish correct
picture, cast playback, or physical New 3DS behavior. In the test image the
workshop background and camera were still wrong during the film.

The source-only tools prepare the genuine animation and camera workload
offline from a local copy of the user's own disc. Nothing is downloaded
or shared by these files and the disc is opened read-only. The first command
extracts just the specified movie and matching English voice, not the disc:

    python extract_workshop_media.py /path/to/local.iso /private/scene

Use `stage_assistant_annotation.py` with the exact private stream and an
OpenGOAL Jak 1 object map to prepare an isolated original-data-only extractor
input. Run the verified OpenGOAL extractor on that private input, with
data disassembly on and source decompilation and ordinary art output off,
as in the adjacent Sage cast checkpoint. Use `inspect_assistant_scene.py`
to reconcile all 11 linked annotation sets with the original bytes.

`export_assistant_scene.py` requires three exact compatible original rigs
and exports 33 private actor clips. It verifies matching ordered joint
names and seam continuity using quaternion sign-independent orientation.
The Camera and Camera B joints are 30 and 31 on Assistant. Pass these clips,
the verified timeline, the matching original Village entity metadata, and
the known Sage camera/clip fixture to `build_workshop_camera.py`. The writer
was cross-checked against both Sage camera channels across all 1,531 stock
frames, and produces a 1,293-frame, two-channel workshop camera stream using
the original 10 camera changes. This is test data for a subsequent native
render adapter, not shipped rendering.

Primary format references: [OpenGOAL's game 1 VAG directory declarations](https://github.com/open-goal/jak-project/blob/master/game/overlord/jak1/iso.h)
and [its original scene input declarations](https://github.com/open-goal/jak-project/blob/master/goal_src/jak1/game.gp).
Do not commit the original media, extracted annotation output, camera data,
clips, saves, recordings, or binaries.
