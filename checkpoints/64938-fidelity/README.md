# Jak fidelity checkpoint (not a release)

Use the exact 64936 source baseline. Apply `00-64937-cumulative-source.patch`, then `01-hide-native-test-load-ui.patch`, `02-exact-static-camera-ray-cache.patch`, and `03-spatial-water.patch` in order. Keep the normal heap configuration and leave diagnostic flags off. Set `JAK_PACKAGE_BUILD` to the next actual build identifier. This branch contains source and tests, not an installer or game data.

- Loading UI: targeted Azahar Load Game to Geyser Rock kept the stock menu and Field Journal without the internal Geometry/Textures/Characters progress panels.
- Eye animation: use `stage-original-cinematic-eyes.py OLD_OWNER_LOCAL_ZIP CURRENT_OWNER_LOCAL_ZIP NEW_STAGING_DIR` to validate and stage the 280 eye strips against the current cameras and materials. This is opening cutscene data; gameplay eyes and in-game playback still need separate checks. Do not commit the outputs.
- Camera: normal ARM build and native host/UBSan cache fixture passed. The test verifies exact duplicate input, changed query, new geometry, and no geometry; it does not measure New 3DS FPS or restore the original Training camera path.
- Audio: normal ARM build and extracted scheduling tests passed. The pending-water cap leaves slots for gameplay cues; actual directional output and balance on hardware remain unverified.
- Punch: a scoped Azahar reproduction near the reported Training location confirmed a loss of ground support. Diagnostic work is local; no physics fix is in this checkpoint.

Finish targeted tests before making the one final package. Verify the exact installable ZIP with title, New Game, opening eye/audio output, Geyser Rock, native Orb pickup, and one Journal increment. Measure frame rate on New 3DS only.
