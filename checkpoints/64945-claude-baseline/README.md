# Build 64945: code and measurement handoff

This branch is for testing Claude's terrain mip idea against the **64945 handheld
baseline**, not the newer FPS patch stack and not an installer. Start with
`source-64945/`, then read [the atlas census](training-atlas-64945.csv) and
[the unmodified handheld timing lines](trainperf-trainqueue-64945.txt).

## Source and build

The included inputs are byte-for-byte copies of the cumulative local 64945
source checkout, with its Makefile, three PICA shaders, and code-generation
headers. The owner-local reconstruction previously checked 113 inputs
against the 64936 source baseline plus the recorded patch stack through
patch 39. The application stamp is a compiler override, not a replacement
of the fallback 64941 definition in the checked-in source.
See `build-64945.md` for the exact flags and SDK identities. See
`source-64945-sha256.txt` for both public and required local input hashes.

Two build inputs are intentionally **not** added to public GitHub:
`source/gkslice.s` (the combined generated guest-code and static-data image,
not a code-only file) and `source/private-coast-authored.inc` (private
original level boundary data). Restore the exact files from the owner's
existing 64945 development tree before linking. They are not placeholders.
The checkout can be reviewed as-is but is not a standalone full build.
No retail data, texture/geometry bytes, saves, or installer were uploaded.

Claude's proposal is in the [FPS review](https://github.com/unowncollectables/Jak-and-Daxter-New3ds/tree/ca1b71b55fb0242122bce8ed16c546174433c92b/checkpoints/claude-fps-review).

## Timing and heap

The handheld log's six 120-frame pairs are verbatim. The moving 720-frame
mean is 194.954 ms cadence (5.129 FPS), 175.953 ms acquisition, with
8.245 ms in the VBlank/API sync and 167.708 ms residual queue fence.
The 189.346 ms previous-queue interval is an overlapping completion
interval. It isn't a measurement of pure GPU raster time and must not be
added to CPU or cadence. The log does not independently attribute it to
texture bandwidth, GPU draw execution, transfer, or relay scheduling.

See [the separate heap measurement](linear-heap-64945.md): one instrumented Azahar Geyser checkpoint measured 7,215,744 bytes free under its smaller 32 MiB linear heap. This is not a handheld result.

The same physical log reports **75,456,512 bytes** granted to the linear
heap and **69,646,336 bytes free after boot graphics**, not after Geyser
Rock. No post-Geyser `linearSpaceFree()` sample is recorded in that
handheld run. Do not use the boot amount as scene headroom. Optional
`measure-post-geyser-heap.patch` adds one log line per native Training load,
after the first frame's rendering setup and submission. It is separate
from the exact baseline; use git apply --ignore-space-change for the
baseline file's original line endings. A console result is still needed for actual
handheld headroom; total free also does not imply the largest allocatable block.

## Texture census

69 slots in the exact base Training terrain atlas. Counts total 702
authored draw descriptors (including sentinels) and 512 submissions in the
one pinned Geyser frame-120 checkpoint. The checkpoint numbers are not a
time series or counts from the handheld log. Every base texture is stored
as RGBA8 without mips; 33 slots qualify for lossless resident RGB8, and the
handheld log confirms 33 conversions and 313,344 bytes saved. The remaining
slots stay RGBA8. The post-actor log's 121 textures include appended actor
art, which is outside the requested terrain atlas. The exporter writes only
metadata, never texels, vertices, indices, or game assets.
