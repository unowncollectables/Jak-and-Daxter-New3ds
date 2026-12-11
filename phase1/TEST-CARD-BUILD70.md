# JAK AND DAXTER — Build 70 test (DGO linker + Witness)

Install `JakP0-Build70.cia` (version 63.7.0) with FBI. SD data
is already on your card — nothing to copy. Boot it and let it
run through the boot ladder (or pick Start game), then send
the log. If you have the Witness app handy, open it before
launch — this is the first build whose Witness sampler should
stay alive on hardware — and send the Ghost Packet + the SD
witness file (`sdmc:/jak3ds/jak-70-witness.log`) with the log.

**Good** (the first level-format load in the port's history):
- `DGO open TIT.DGO objs=15`
- 13 lines `DGOOBJ TIT.DGO … class=V4-DATA … verdict=LINKED`
- 2 lines `… class=V3-CODE … verdict=CODE-MIPS-NOT-EXEC`
  (title-obs + static-screen — expected: MIPS code, placed
  not run)
- `DGO verdict TIT.DGO objs=15 linked=13 partial=0 code=2 … fixups=7100 sym=110 typ=1094 miss=0`
- `BOOT verdict=DGO-LINKED`, then the usual clean EXIT with
  `dropped=0`.

**Bad**: `DGO verdict TIT.DGO FAIL …`, any `verdict=PARTIAL`,
`miss=` above 0, a freeze during the DGO step, or a crash —
send the log (and the dump if Luma offers one) either way.

Witness first-run reading list (design §10), to read in order:
(1) header tag `JAK/70` + probed core (expect core 2, refusals
named); (2) stream-state `stream=on`, `socInit=ok`, any
`W31NETERR` naming step+errno; (3) discovery `discrx=`
counters + adoption line (a counted zero files as the
cross-port discovery defect, with Jak's evidence attached);
(4) net counters climbing, app showing `JAK/…` live, file and
stream cross-checked by sequence; (5) K2 GK stamp and
heartbeat counters agreeing with the log's GK init line; K3
splitting any statics failure; (6) KERNEL.CGO / GAME.CGO /
TITLE.DGO bracket pairs closed, `live=LOAD` through them, no
CRASHED on a healthy boot; (7) K6 stamp and the
`BOOT verdict=` line read together; menu/walk flow
`live=FLOW`, dwell ~0; (8) voluntary exit producing the END
line with final sequence + counters (HOME-park branch named
untested); (9) your verdict tap in the app.
