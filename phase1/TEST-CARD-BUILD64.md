# Test card: Build 64

**Install:** `JakP0-Build64.cia` only (FBI). Nothing changes on the SD card.
FBI shows version **63.1.0**. That's expected: the 3DS version number can't
go past 63, so Build 64 is 63.1.0. It still installs over Build 63.

**Run:** Launch it and let the boot run by itself. When the menu shows,
press START to exit, then send the log.

**Look for in the log:**
- `JakP0-Build 64` on the first line
- `GK init ... syms=3306 funcs=2765 types=348 statics=164016 fixups=4536`
- `BOOTARM have display-loop`, `have play`, `have on`
- `BOOTARM sym *entity-debug-inspect* val=0x500060 OK (global heap)`
- Only one miss expected: `title-start`
- `BOOT verdict=DISPLAY-LOOP-LINKED (play + display-loop linked; neither called)`
- `dropped=0` and a clean EXIT

**Bad signs:** a freeze or crash during boot, `BADTYPE`, `BADID`,
`GK BAD statics`, `GK mips2c-stub call`, or the inspector line saying `UNSET`.
