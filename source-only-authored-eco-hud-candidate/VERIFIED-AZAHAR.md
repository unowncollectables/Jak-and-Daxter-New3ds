# Original Blue Eco dial and sound in the cumulative 3DS build

Azahar verified this exact cumulative build:
`d769c565506d14aea2e85b406eda8747468699578b5deb20c4ebbb1a7ab02beb`.
Cold original title and Load Game, disposable earned Training slot,
ordinary pad inputs to the original first Blue Eco (AID 17618).
The original target state reported kind 3, level 1, 1,500 tick duration,
then 1,465 remaining at pickup observation and 1,325 at the settled view.
The HUD was absent before charge and reached original visible offset 0.
The native Azahar framebuffer at frame 22,222 showed the circular dial
in the lower-right of the top screen and the existing Journal below.
The image SHA-256 is
`32279f32fb1f79403ed16a669a502d1d548bbf566a3ed0be9d25dacbd9ffe9fb`;
the separate image is not in the source archive.

The emulator audio service accepted both original pickup voices
(24,836 samples at 17,484 Hz and 39,144 at 22,028 Hz). No native route
or snapshot state writes were used to trigger the pickup. The emulator
and route validator each exited successfully, and the copied native
save hashes were unchanged. No physical New 3DS performance or final
area-acceptance claim. The source helpers adjacent to this proof are
asset-free; the actual original-game content stays private.

The original Training exit and death/restart remain separate open tests
on the same cumulative build. A checked CPU context in the earlier
matching death failure identified original animation `death-0181` at
the genuine spool wait. Checking the ISO resource and normal respawn is
not the same as verifying that adding a file fixes restart.
