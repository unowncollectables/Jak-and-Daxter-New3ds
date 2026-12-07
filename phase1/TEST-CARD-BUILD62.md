# Test card: Build 62

**Install:** `JakP0-Build62.cia` only (FBI). Nothing changes on the SD card.

**Run:** Launch it. The game boot runs by itself. It may take a few
seconds longer than B61, because it now loads about 4x more game code.
When the menu shows, press START to exit, then send the log.

**Look for in the log:**
- `GK init ... syms=2896 funcs=2319 types=318 statics=129872 fixups=3499`
- `BOOTARM have play`, `have on`, `have lookup-level-info`,
  `have level-update-after-load` (all were misses in B61)
- `BOOTARM have execute-process-tree` and `identity(42)=42 ... OK`
- Only two misses expected: `display-loop` and `title-start`
- `BOOT verdict=PLAY-LINKED (not called; display-loop pending)`
- A few `GK kmalloc4 ...` lines and one `GK mips2c-lookup` line are normal
- `dropped=0` and a clean EXIT

**Bad signs:** a freeze or crash during `gk_init` / boot, any
`GK BAD statics`, `BADTYPE` or `BADID`, or `GK mips2c-stub call`
(a stub actually got called).
