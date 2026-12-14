# Native pause and save readability checkpoint

The exact Training native runtime already accepted pause, menu navigation,
and save/load. The failing renderer emitted zero menu draws in the observed
save-screen frames. This checkpoint provides a deliberately narrow native
screen overlay, with original menu input, options, saved-bank status, memory
card handling and persistence still driven by the game. It does not replace
the 3DS HOME exit or change the bottom Field Journal, save table, game rules,
or other stage rendering.

The scoped screens include the three pause summary headings, Options, Load
Game, Save Game, the original save overwrite and return-to-title choices,
and the native save/load progress/error views where reached. The top summary
directs players to the live totals already drawn on the lower screen; it is not
a substitute for the original per-level detail. Unimplemented settings
submenus and unsupported states retain the old renderer. Confirmation keeps
the left-to-right Yes/No positions and never intercepts or sends a choice.

The hand-drawn plate and antialiased lettering share the Field Journal's visual
language. It is rendered on-device from source-generated textures and the
live native screen/selection and save-presence state. Art input is DM Sans and
Eczar (SIL Open Font License, same upstream inputs as
`precursor-journal-checkpoint`); no retail textures or fonts are shipped.

The exact-image QA adapter audits one original top-screen framebuffer flush
and the one call to a diagnostics-only function. The compact function retains
native frame, process, transition and selection telemetry. It changes no GOAL
gameplay code. It verifies the original image hash, original branch words,
old executable references, layout and checksums, and that all unlisted bytes
are unchanged. Outputs are private emulator candidates, not release builds.

Required: the same locally supplied exact first-Orb candidate, the ARM
compiler used by the neighboring checkpoints, Python, Pillow, NumPy, and
the exact font files. Use `bash build_pause_candidate.sh ARM_PREFIX BASE_CXI NEW_DIR`.
`menu_probe.py` drives only stock controller input against the private
Azahar QA frontend, using disposable copies of game-earned saves. It is
not an installer. Console proof remains separate.

In Azahar this exact candidate drew the Selection and Save screens at the
native resolution and wrote Slot 2 to the game's own checked save format.
It preserved both Slot 1 banks when selecting the original No response for
an overwrite. The separate post-save resume check found the same existing
black top screen and native invalid progress state as the unchanged
baseline. A verified save is not a claim that resuming immediately works.

A fresh Azahar process cold-loaded the exact Slot 2 bank, returned to the
world, moved Jak using ordinary controls, and showed the real saved status
and remembered selection in the in-game Load menu. It did not modify the
bytes of the loaded bank. This is not a physical console result.
