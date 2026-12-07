# Test card: Build 65 (batch build; no hardware test needed)

The qemu gate covers this build. Nothing new shows on screen. Only run it if a
later build asks you to.

If you do run it: install `JakP0-Build65.cia` (FBI shows **63.2.0**), launch it,
let the boot run, press START, and send the log.

**Good:** `GK init ... syms=3445 funcs=2988 types=367 statics=182992 fixups=5037`,
`have display-loop`, the `*entity-debug-inspect* ... OK` line,
`BOOT verdict=DISPLAY-LOOP-LINKED`, `dropped=0`, and a clean EXIT.

**Bad:** a freeze or crash, BADTYPE/BADID, `GK BAD statics`, `mips2c-stub call`, or UNSET.
