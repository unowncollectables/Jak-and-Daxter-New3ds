# Original title text and timing recovery
Apply only to the recreated fixed-static-pairs/shoreline title diagnostic,
after the build-64865 original startup coast and exact-draw-path recovery.
This is not an installer or a replacement for the cumulative gameplay build.

Copy the authored native-stock-common-text.inc and native-title-prompt.inc
from checkpoints/build-64865 into source. In the diagnostic project root,
apply title-glyph-and-timing-recovery.patch with patch -p1 --fuzz=0.
Use only the already-authorized original localized TEXT input; the default
English 0COMMON.TXT must be staged at the game data directory root. See
checkpoints/build-64865/original-title-text-and-menu.md for its checksum
and staging. The loader keeps game-owned text and blinking; the title
probe leaves the stock GS progress/menu fallback intact while a progress
process owns the screen. Unlike the older integrated native journey this
diagnostic does not carry the gameplay Field Journal.

The diagnostic emits summary median/tail timings once every 120 intervals
on the ordinary buffered log, grouped by the startup render phase. No
new flush, Witness network diagnostic, or per-frame file write is added.
Do not infer hardware FPS from emulator timings.

Full devkitARM compile/link and standalone ASan/UBSan tests of the GS
overlay alpha/crop/gating and frame-window percentiles passed. Live
confirmation on the exact diagnostic stage is separate from those tests.
No game assets, screenshots, executable, log, or save are included.
