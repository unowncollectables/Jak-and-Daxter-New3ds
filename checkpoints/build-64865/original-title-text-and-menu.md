# Original localized title prompt and native menu handoff

The port's startup path used a stub for `load-level-text-files`. With no
original common text table, the game's real title state asked to draw a
missing string. This source restores loading of the original local V2 text
object, keeps the live game's lookup and blinking, and composites the
original PS2 font quads over the native title flyover. The composite shader
uses the Citro3D top-screen tilt and the correct texture origin. It does not
draw an authored replacement string or alter the logo, camera, coast, audio,
or title input. The actual GOAL progress process still owns the menu, inputs,
save slots, and transitions. The native Field Journal mirrors its controls
on the bottom screen while the genuine title frame stays above it.

Apply after the original startup/culling, coast and scenery layers:
1. Copy `native-stock-common-text.inc`, `native-title-prompt.inc`,
   and `native-source-progress-panel.inc` from this folder into the native
   source folder alongside `gklite_dgo.c` and `main.c`.
2. Apply `native-original-title-and-menu.patch` with `patch -p1 --fuzz=0`
   from that native source folder. It folds in the GS overlay changes and
   replaces the temporary pre-menu declaration; do not stack an earlier
   experimental glyph or menu patch on top.
3. If the recovered source does not already have `native-progress-glyphs.h`,
   generate it with the existing
   `source-only-native-journal-controls/make-native-progress-glyphs.py`
   and its documented licensed local fonts.
4. In a private local build, stage the owner's original `TEXT/0COMMON.TXT`
   (English; tested) at `jak3ds/0COMMON.TXT`. Matching original numbered
   text files are supported by the loader, but the English emulator path
   is the checked path in this increment. Do not publish original text,
   fonts extracted from the disc, or media. No original assets are present
   in this code checkpoint. No unrelated SD files need to change.

The loader checks the original object format, applies the normal V2
relocations in a bounded alternate bank, and publishes the result only
after checking the type, language, record ordering, string bounds, and
the required original title string. Original files or saves are not
written by this code. The fixture's exact English text object is 29,488
bytes, SHA-256
`16cd0d1060a128e1b353a82f051e04a69676278b03ce881201d48100019b7dc5`.

The runtime reported 629 original entries and zero partial V2 links.
Do not treat emulator evidence as handheld verification, or the title
repair as a full story/playability acceptance test.

Live Azahar verification: cold-boot executable
`2c5fb99fc68a346e5192671f4a993274d29abaf3443bf070f3c5f9f38d69aa31`
draws the authentic upright English PRESS START over the cumulative
Sandover coast at captured frames 2600 and 3200. The title's game-owned
blink is still in the original GOAL code. ARM build and zero-fuzz replay
passed. Original gameplay and physical hardware still require the
combined acceptance run.
