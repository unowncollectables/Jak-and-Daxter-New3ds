# Keira workshop picture checkpoint

This is source for a **warm Azahar QA** preview of the original Blue Eco Switch scene, not an installable port update. Use the exact private build and owned game inputs; do not add the generated patch plan, the game data, or snapshots to Git.

- The original stream identity and the live Keira joint track are the clocks for the 1,293-frame camera fixture. Slot 7 is private to this scene; the normal slots and Sage face path are left alone.
- The original three cast models get separate animation instances with all 11 clip groups per model. The official Beach cutaway uses artist frames 734–944. Workshop interior, all three actors, and Beach geometry were observed in Azahar. The warm run reached the final authored shot; original dialogue separately completed all 11 chunks.
- The eye exporter creates local tiles from the original frames and palettes. It depends on `export_scene_e_eyes.py` and `inspect_sage_animation.py` from the existing Sage tools (set `PYTHONPATH` accordingly). Successful export does not imply the renderer draws them.
- Still to verify/fix: original eyes and stage polish, full cold boot into this exact picture path, post-scene movement, and physical New 3DS. `check_workshop_full_cast.py` asserts sample alignment through the cutaway and final shot and probes movement, but does not assert movement success.

Run `build_workshop_camera_cast.py PROGRAM VILLAGE1_ACTORS_JSON PRIVATE_PLAN` with devkitARM or compatible ARM GNU tools. The builder hashes the local readable executable section, validates every original patch site and each unused code range, and emits expected/replacement words for a preview runner. That runner must check every live old value or reserved zero range before writing anything and must never run on a user's save. The cast probe admits the exact Keira actor for this disposable warm fixture only. Do not treat it as a production spawn fix.
