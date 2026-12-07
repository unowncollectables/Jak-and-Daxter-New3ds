# Test card: Build 67 (batch build; no hardware test needed)

The qemu gate covers this build, and nothing new shows on screen. Only run it if a
later build asks you to.

If you do run it: install `JakP0-Build67.cia` (FBI shows **63.4.0**), launch it,
let the boot run, press START, and send the log.

**Good:** `GK init ... syms=4038 funcs=3327 types=461 statics=482220 fixups=8911`
(statics must NOT be 0), `have display-loop`, the inspector `OK` line,
`BOOT verdict=DISPLAY-LOOP-LINKED`, `dropped=0`, and a clean EXIT.

**Bad:** `GK BAD statics image`, a freeze or crash (especially during top-level,
after a `GK new-method` line), BADTYPE/BADID, or `mips2c-stub call`.
