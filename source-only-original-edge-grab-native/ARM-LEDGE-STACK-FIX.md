# Keep the original ledge filter's ARM stack balanced

Enabling the original ledge search exposed an older ARMv6 lowering bug.
In an ordinary Azahar run, the first real candidate entered the original
ledge eligibility check and returned to address zero. The two generated
128-bit right byte-shifts in that filter reserved 32 bytes, read the
source half instead of the result half, and returned only 16 bytes each.
They also used the opposite byte direction.

The clean compiler patch fixes where both shifts read and restores the
whole stack frame. The scoped filter script produces the correct
right-by-four bytes and preserves each ARM instruction address with
padding. The source-only compatibility stitch takes just those two
corrected blocks from a new native build and checks their offsets and
sizes against the exact approved baseline. This retains the rest of the
linked game's code and original runtime symbol locations without edits
to game content, player positioning, saves, hints or collision geometry.

The host test reproduces the two old results and verifies the new
byte order, original stack pointer, and scratch register values. A
devkitARM build compiled the two replacements. The complete ELF symbol
table for the byte-exact combination was compared to the baseline.
Cold runtime, a real ledge grab and complete return still require the
same-executable playthrough. This is not a New 3DS hardware result.
