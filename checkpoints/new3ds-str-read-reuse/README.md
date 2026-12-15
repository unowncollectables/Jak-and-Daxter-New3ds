# Keep the active original animation stream open

The synchronous native STR RPC was reopening the same animation archive
and reading its 512-byte index for every part. Retain only the most
recent read-only handle and its index. Payloads still seek/read into the
same caller-owned guest buffer; the game's stream queue, playback clock,
animation linking, and sound remain in control. No look-ahead, effects
cuts, resident copies of entire streams, or new worker threads. Changing
streams, whole-file requests, runtime registration and failed reads
clear the handle. Invalid sizes and offsets are rejected before the seek.

Apply runtime.patch to the matching gklite_dgo.c RPC implementation and
copy the include into source/. The exact patch dry run and full
gklite_dgo.c object build passed against the tracked native SDK baseline;
the current cumulative runtime still needs integration and a spot check.

From the owner's authorized local game input directory, run the fixture
with NDINTRO.STR LOINTRO.STR LOI2.STR LOLOOP.STR in that order. All 39
payloads matched a fresh independent file read byte-for-byte under
ASan and UBSan. The fixture made 4 archive opens and 4 header reads,
versus 39 of each with the original per-part scheme. ARM compilation
also passed. These counts characterize the original startup sequence
in the fixture, not a measured cutscene frame rate or hardware speedup.
No original assets included.
