# Test card: Build 66 (batch build; no hardware test needed)

The qemu gate covers this build, and nothing new shows on screen. Only run it if a
later build asks you to.

If you do run it: install `JakP0-Build66.cia` (FBI shows **63.3.0**), launch it,
let the boot run, press START, and send the log.

**Good:** `GK init ... syms=3734 funcs=3275 types=391 statics=295616 fixups=6284`
(statics must NOT be 0), `have display-loop`, the inspector `OK` line,
`BOOT verdict=DISPLAY-LOOP-LINKED`, `dropped=0`, and a clean EXIT.

**Bad:** `GK BAD statics image`, a freeze or crash, BADTYPE/BADID, or `mips2c-stub call`.
