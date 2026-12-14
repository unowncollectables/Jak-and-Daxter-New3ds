# Original stop and punch recovery clips

Apply after native-action-phase-fallback. The real crate-area replay
identified run-to-stance-loop and attack-punch-alt-end as unbanked.
The owner-local converter adds those original tracks, the associated
run-to-stance track, and the two original run-squash variants for both
Jak and Daxter. The runtime accepts verified 22-, 26-, and 27-clip
packs and keeps the same live-pose priority and bounded fallback.

Use the matching owner's GAME.CGO, annotation dump, and verified
four-track rigs as documented in original-training-action-tracks.
The updated converter verifies exact SHA-256 pins against the recorded
27-track inputs to place alongside the original rig files in a private
builder stage. No retail game data is included here. Original SD and
saves are untouched. Sanitized host tests of valid and damaged packs
and ARM compilation passed. Motion and timing still require live QA
and installation is a separate check.
