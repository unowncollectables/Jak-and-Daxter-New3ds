# ARM byte-shift compatibility checkpoint

The original New Game replay passed the foreground Y probe after the eight-site correction but hit a second invalid return while the Misty DGO was loading. The last caller was `fill-using-bounding-box`. The exact malformed four-byte logical shift was still emitted in 62 other sites, including both foreground collision methods and routines for view-frustum tests.

This follow-up corrects all 70 matching blocks in the linked opening slice, or the 62 remaining after the earlier fix. It uses a strict pattern from the old compiler, correct little-endian shift semantics, and a balanced stack without clobbering scratch registers. It retains the word count of each block and fails closed on a different layout. All 24,942 ARM symbol lines match the unmodified candidate.

The host fixture ran 256 reference inputs against each of the 70 exact repaired blocks. It checks register preservation, a negative control using the broken expansion, unchanged lines outside the matched code, and failure on an unexpected expansion or reapplication. Run `python test-byte-shifts.py original.s repaired.s` on a local owner-built slice. The original generated slice and proprietary inputs are not included. This is a source-only checkpoint, not a CIA, handheld benchmark, retail asset bundle, or change to the default main build.
