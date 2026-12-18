# Next Jak checkpoint (source only)

Start from the [verified 64939 source stack](../64939-follow-on/README.md). This does not replace that installer.

`native_d2_archive_alias.py` validates a copy of the existing owner-provided USA Rev 1 D2 archive under its already preferred flat name; it does not change the game, lookup precedence, original nested file, or archive bytes. The archive is not distributed here. A dedicated staging helper for a private package must preserve the original nested member, refuse to replace an existing flat member, and verify both digests before a replay.

In a scoped same-binary Azahar A/B, all 20 D2 stream replies matched. The late chunk's dispatcher timing fell from roughly 265 to 140 ms of guest time. The original Cell, dialogue first-picture trigger, and Village return survived. The remaining skipped artist samples in that short range shrank from seven to three in this traced pair. This adds about 2 MB to the ZIP and 3.9 MB to the owner's SD staging directory. These are emulator diagnostics, not a physical frame-rate or audio-sync measurement. The cumulative next package has not been built or handed over.

Rejected: exact previous-frame terrain visibility reuse had zero hits across 439,020 enabled range checks in matched Geyser Rock windows. No approximate camera cache was applied.

`verify_new3ds_profile.py` checks flags in the built executable container, not just the input configuration. The delivered 64939 executable requests 804 MHz, L2 cache, the 178 MB memory profile and affinity mask 3, with the CPU flags granted in its access descriptor. Future package and replay staging reject missing settings. This is metadata verification, not a claim about realized clock speed or FPS. The field layout matches [Azahar's NCCH parser](https://github.com/azahar-emu/azahar/blob/master/src/core/file_sys/ncch_container.h).
