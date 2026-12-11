# Test card: Build 68 (optional hardware test)

qemu runs the whole game.gd top-level (all 327 objects) plus the 8-arg call checks.
Nothing new shows on screen. A run is optional. It would show that the larger
image (statics 550 KiB, ~4,000 functions) boots on the device.

If you do run it: install `JakP0-Build68.cia` (FBI shows **63.5.0**), launch it,
let the boot run, press START, and send the log.

**Good:** `GK init ... syms=4570 funcs=3999 types=509 statics=563004 fixups=11496`
(statics must NOT be 0), `have display-loop`, the inspector `OK` line,
`BOOT verdict=DISPLAY-LOOP-LINKED`, `dropped=0`, and a clean EXIT.

**Bad:** `GK BAD statics image`, a freeze or crash (especially during top-level,
after a `GK new-method` line), BADTYPE/BADID, or `mips2c-stub call`.
