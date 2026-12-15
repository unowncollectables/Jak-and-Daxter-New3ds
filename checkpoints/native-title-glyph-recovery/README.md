# Original title text and frame-pacing recovery
This source checkpoint is for the reconstructed startup diagnostic, not
the integrated playable preview or a replacement installer. The builder
and playable test package are unchanged.

For the fixed-static-pairs diagnostic with the original coast and
shoreline already restored, copy the two native .inc files beside
main.c. Apply title-glyph-and-timing-recovery.patch with patch -p1
--fuzz=0 from the diagnostic project root. Stage only matching,
owner-local original data. The English original TEXT/0COMMON.TXT
must be staged as 0COMMON.TXT at the game data root; its SHA-256 is
16cd0d1060a128e1b353a82f051e04a69676278b03ce881201d48100019b7dc5.

The original table loaded all 629 localized text records, and Azahar
showed the game-owned blinking PRESS START over the live original
title flyover. The menu handoff still needs work: the original loader
can stall after early controller input in the reconstructed build.
The host tests cover GS font alpha, crop, non-font rejection, and
frame-window percentiles; the diagnostic also built with devkitARM.

The regular buffered log samples startup frame cadence in separate
phases. It adds no network transport, per-frame file writes or flushes.
Emulator timings do not establish physical New 3DS performance.
No original game content, rendered captures, binaries or saves are
included here.
