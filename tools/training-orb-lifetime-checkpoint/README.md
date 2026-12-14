# First Geyser Rock Orb: original lifetime attribution

The first Orb's real native pickup, disappearance, and sound were working
in the preceding contact checkpoint, but the spendable count became 1
while the original lifetime and Geyser Rock counts remained 0. The Journal
correctly reads lifetime, so changing its label or substituting the wallet
would conceal the missing game accounting.

The old ARM path lost the high PID word of the GOAL source handle. The
money branch could resolve the low pointer, but rejected the real Orb
as its current PID could not match the synthesized high word. This exact
replacement preserves ordinary PID validation and recovers attribution
only for the verified native money type / first original Orb AID and a
live handle cell linked back by the process. It does not modify any money,
progress, collision or save bytes itself. The existing game code adjusts
the wallet, lifetime, and area; the original Journal only reads the
result.

Eleven exact ARM checks cover the accepted source, ordinary handle
behavior, foreign actors, stale handles and bounded invalid inputs. On
an isolated genuine generation-5 Azahar run with normal controls, wallet,
lifetime and Geyser Rock each went from zero to one and stayed at one
through continued gameplay. The Journal displayed one. The original
pickup sound ran once; input banks were untouched. Save and reload and
physical hardware were not qualified in that run.

Build the standalone private helper with ARMv6K GNU assembler and linker,
text base 0x3c2d34, entry training_orb_handle, stock_continue=0x3c2dc8.
Extract .text and pass it to the exact-hash patcher and the ARM fixture.
Only the verified positive money handle block and content hashes change.
No private retail data, exact executable or save is included.
