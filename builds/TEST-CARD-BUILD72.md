# JAK AND DAXTER — Build 72 test (CL1+CL2 folded in; the ladder is COMPLETE — 0 gaps left; second level links)

Install `JakP0-Build72.cia` (version 63.9.0) with FBI. SD
data is already on your card — nothing to copy (VI1.DGO
and INT.DGO both came in the Dec 7 package). Boot it and
let it run through the boot ladder (or pick Start game),
then send the log. If you have the Witness app handy,
open it before launch and send the Ghost Packet + the SD
witness file (`sdmc:/jak3ds/jak-72-witness.log`) with
the log.

What's new in this build: the GAME image is complete.
December's compiler work (the CL1 lane: 128-bit math and
wide shifts in the ARMv6 backend) is folded in, plus a
second compiler fix (CL2) found this build — and the
ladder that compiles the whole game has reached the end:
**every one of the 5,898 forms of the game now compiles.
Zero gaps remain** (B71 had 87). The boot still links
the title and Village 1 exactly as B71 — and then, one
notch deeper, it links a second level file, INT.DGO
(the intro level), into the same arena. Nothing is
called or displayed yet; this is link-proof only.

**Good**:
- GK init line with the NEW numbers:
  `GK init … syms=4824 funcs=4398 types=524 statics=604796 fixups=12589`
  (B71 was syms=4722 funcs=4289 types=518 — the jump is
  the last 44 forms landing)
- The TIT lines exactly as B70/B71:
  `DGO verdict TIT.DGO objs=15 linked=13 partial=0 code=2 … fixups=7100 sym=110 typ=1094 miss=0`
  and `BOOT verdict=DGO-LINKED`
- The VI1 lines exactly as B71:
  `DGO verdict VI1.DGO objs=55 linked=43 partial=0 code=12 … fixups=35929 sym=2500 typ=19994 miss=0`
  and `BOOT dgo VI1 rc=0 linked=43 partial=0 code=12`
- Then the new stretch lines:
  `DGO verdict INT.DGO objs=8 linked=7 partial=0 code=1 … fixups=4205 sym=52 typ=2083 miss=0`
  and `BOOT dgo INT rc=0 linked=7 partial=0 code=1`
- Then the usual clean EXIT with `dropped=0`.

**Expected, not a failure**: the 8 lines
`[STATE ERROR] inherit-state got a null parent state`
still appear, same as B68/B70/B71. Correction to what
the B71 card said: their parents are NOT in defstates
still gapped — as of this build there are no gapped
defstates left anywhere in the game image, and the
count did not move. The 8 are named and tracked; their
source is still open, but it is not missing code.

**Bad**: any DGO verdict reading FAIL or `partial=`
above 0 or `miss=` above 0, the GK numbers not matching
the line above, a freeze during any DGO step, or a
crash — send the log (and the dump if Luma offers one)
either way.

Witness reading list (same shape as B71), to read in
order: (1) header tag `JAK/72` + probed core (expect
core 2, refusals named); (2) stream-state `stream=on`,
`socInit=ok`, any `W31NETERR` naming step+errno;
(3) discovery `discrx=` counters + adoption line (a
counted zero files as the cross-port discovery defect,
with Jak's evidence attached); (4) net counters
climbing, app showing `JAK/…` live, file and stream
cross-checked by sequence; (5) K2 GK stamp and heartbeat
counters agreeing with the log's GK init line; K3
splitting any statics failure; (6) KERNEL.CGO /
GAME.CGO / TITLE.DGO bracket pairs closed, `live=LOAD`
through them, no CRASHED on a healthy boot; (7) K6
stamp and the `BOOT verdict=` line read together;
menu/walk flow `live=FLOW`, dwell ~0; (8) voluntary
exit producing the END line with final sequence +
counters; (9) your verdict tap in the app.
