# Test card: Build 63

**Install:** `JakP0-Build63.cia` only (FBI). Nothing changes on the SD card.

**Run:** Launch it and let the boot run by itself. When the menu shows,
press START to exit, then send the log.

**Look for in the log:**
- `GK init ... syms=3217 funcs=2673 types=335 statics=151972 fixups=4298`
- `BOOTARM have play` and `have on`, `identity(42)=42 ... OK`
- Misses still expected: `display-loop` and `title-start`
- `BOOT verdict=PLAY-LINKED (not called; display-loop pending)`
- `GK kmalloc4` lines and `mips2c-lookup ... -> stub` are normal
- `dropped=0` and a clean EXIT

**Bad signs:** a freeze or crash during boot, `BADTYPE`, `BADID`,
`GK BAD statics`, or `GK mips2c-stub call`.
