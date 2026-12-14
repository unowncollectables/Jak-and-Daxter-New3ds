# Cumulative Geyser Rock Orb source attribution

This source-only checkpoint goes on top of the cumulative v162 HUD and visibility work.
Cold v162 reproduced the original waiting Orb changing to its stock HUD animation by
ordinary controls, then retiring without an exception. The lifetime count stayed zero.
The regular collection path needs the actual original source handle, which has an EE
ppointer in the low 32 bits and the process's current PID in the high 32 bits.

The v163 candidate restores the pair through the live money event, the exact native
fact method, and the exact native game-info adjust method. It leaves other virtual
dispatch and the original pickup animation, sounds, event decisions, and all stock
counter writes intact. No extra award or fallback is introduced. The observer only
reads lifetime, spendable, and the original level remap for the Geyser ledger. This
checkpoint records a compiled candidate, not an assertion of console qualification.

Apply the included source patch to v162 or generate it with the Python transformer.
The ARM and Azahar executables, disc files, retail assets, logs, and saves are excluded.
The separate stack-observer patch is read-only host-side QA for the fresh opening.
