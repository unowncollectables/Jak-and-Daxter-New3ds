# Private New 3DS preview 64869

The [source patch](build-64869-source.patch) applies to the exact 64868 source. It reads large terrain objects directly into a checked staging span and indexes the original runtime names without changing their IDs, offsets, or lookup order. Both changes are in one build. No asset changes: the private Builder uses the same 612 matching files as 64868. There are no assets, saves, or installers in this checkpoint.

## Verified in Azahar

- The exact application content extracted from the Builder ZIP cold-booted with only its matching staged files. The original menu and opening ran through the Misty coastline and into the first Sage scene; the original two-layer clouds loaded.
- A separate disposable Geyser Rock save verified movement, walking, jumping, landing, and punching in the exact same build. Both emulator runs exited normally. This is not a full game or Training route certification.
- In a matched timing experiment, the Village setup dispatch dropped from 2,585 ms to below the 50 ms reporting threshold after indexing names. Direct staging separately reduced four checked file reads by about 15%; all 192 original object-link receipts were unchanged.
- In the Geyser Rock replay, the median sampled frame interval shifted from 50.14 ms (64868) to 33.43 ms (64869) in Azahar. The same controller script was used; changing frame cadence means the log windows are not identical game instants. These are emulator figures, not physical handheld FPS.

The private Builder ZIP has one code-only CIA and 612 locally supplied SD files. The title ID remains `0004000004A4D000`; build/version is 64869. The actual console, hardware frame pacing and later game areas still need testing.
