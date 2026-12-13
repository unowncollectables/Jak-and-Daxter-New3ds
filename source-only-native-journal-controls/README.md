# Mirror the real pause and save screens in the Field Journal

Apply after `source-only-native-beach-stock-touch`. The native pause
process still owns all inputs, transitions, file choices and writes.
Its live screen, cursor, overwrite choice and native settings are read
in the Field Journal while the upper display keeps the game scene.
No Start-hold exit was added. The existing first-save notice and HOME
handling are unchanged.

Generate the glyph coverage header provisionally before building:

```sh
python3 make-native-progress-glyphs.py Eczar_700Bold.ttf DMSans_400Regular.ttf native-progress-glyphs.h
```

Use the Eczar Bold and DM Sans Regular fonts used for the existing
Field Journal art. They are licensed under the bundled OFL notices.
The archive includes no font binaries, generated art, game assets,
device executable, or save banks.

## Integration verification

Exact candidate SHA-256: `371f52e31af0ad56616590fcf1c1663afea685a31e073b69987956ace64dc211`. A cold title loaded the actual
previously played Beach file 2. The native cursor and displayed
selection reached the real save selector; the overwrite choice was
canceled and the original bank was unchanged. A normal button saved
to the previously empty file 3, with a 67,584-byte stock bank. After
leaving the menu, ordinary input moved Jak **1.4409078996937992 m** in the same
Beach session. Existing slot 1 was also unchanged.

This is verification in Azahar only, not physical New 3DS hardware.
