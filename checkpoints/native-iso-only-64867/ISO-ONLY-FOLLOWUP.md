# Cold ISO-only follow-up for Build 64867

The private 64867 handoff is not proof of a first-time ISO-only build. Do not enable a public Builder entry yet.

1. In a fresh owner-local folder, run the pinned Build 64864 ISO conversion recipe under its verified Windows toolchain. Treat the old recipe's private working folders as intermediates: `disc` and `build-owned/converted/*`. Do not use an existing preview ZIP or cache for the next intake. The old packager may also create a temporary verification ZIP; that ZIP is not an input.
2. Run this checkpoint's `prep-scoped-windows-exports.py`, passing the root of those fresh intermediates as the first argument (the legacy ZIP argument still works for older private test runs). Use `--check-inputs-only` to hash the 19 intake files before starting OpenGOAL; for conversion use a new extraction project and a new workspace as before.
3. Produce the seven additional direct inputs and the 129 scoped opening/hero/scenery conversions with the pinned 64867 tools. Use the authored launcher config. Point the existing 64867 collector at `disc`, `build-owned/converted`, and those new outputs. It can match legitimate basename aliases by bytes.
4. Require all 612 exact files and an exact CIA. Build one local ZIP outside input trees, check every member, and smoke-test its exact CIA from a clean temporary SD profile. Do not publish retail inputs or modify the owner's working SD.

The source-only inventory audit accounts for all 612 paths. Of the 475 reused inputs, 437 are old recipe conversion products and 38 are direct or WAD voice extractions; 12 move from a flat name into the STR or VAG folder. Seven direct extents, 129 conversions, and one config are outside the older recipe. Real first-time Windows packaging and handheld verification remain separate gates.
