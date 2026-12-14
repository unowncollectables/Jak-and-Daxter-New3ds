# Native first autosave on New 3DS

The game's original first-autosave Continue screen is a real modal, not a delay or dropped controller input. Render that stock progress screen into the Field Journal instead of relying on the old PS2 top-screen graphics path. Confirmation is still the game's ordinary A/B input; the port does not dismiss it or force gameplay to resume.

The card says “Saving to your New 3DS” with a wait message only while the real typed autosave process is in a working state. The stock first-save Continue screen says “Saved to your New 3DS.” Both cards preserve readable New 3DS text and the native Field Journal frame.

Generate the two authored art files before building:

    python3 make_autosave_notice.py source/native_autosave_notice.raw
    python3 make_autosave_notice.py source/native_autosave_wait.raw --saving

The generator uses ordinary OFL fonts (Eczar and DM Sans) supplied locally; use --fonts if your font folders are elsewhere. Apply both source patches to the same accumulated build. The ARM candidate compiled. This is a reset-safe source checkpoint; do not treat it as a completed test, final level, or playable handheld build.
