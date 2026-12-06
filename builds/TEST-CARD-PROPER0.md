# JAK AND DAXTER — PROPER-0 test (Build 33)

**Your turn.** One install, one launch, one menu pick.
This is the first build of the proper programme: the
harness stops being the destination and becomes the
foundation. Inside this build, a minimal GOAL kernel
(gk-lite) boots in the harness process, and real GOAL
code — compiled by goalc itself from plain GOAL source,
the same compiler the PC port uses — runs under it:
the math slice Build 7 proved from the standalone
backend, now produced by the real compiler, plus the
first process-model checks (spawn / suspend / resume /
throw / exit), priced before any game code depends on
them.

## The package

Extract `jakp0-build33-sdcard.zip` to the SD root.
Install `JakP0-Build33.cia` with FBI — same title
(0x4A4D0 / CTR-P-JAK1), version **33.0.0**, it
overwrites. Launch **JakP0**. No config edits. Every
data bundle is byte-identical to Build 32's; only the
CIA, the .3dsx, and `config.txt` changed.

## The run (~2 minutes)

1. At the selector, pick **PROPER-0: GOAL kernel
   proof** (it's always listed, under the levels).
2. That's the whole interaction. The proof runs from
   the log: the math checks, the three process
   checks, and a heap census — the census runs twice,
   once bare and once with Sandover resident, so the
   kernel's heaps are measured coexisting with the
   renderer's. It returns to the selector when done.
3. Send the log (`sdmc:/jak3ds/jakp0-s2-log.txt`).

What I'm reading in the log: `PROPER math ...`
lines ending in PASS (Build 7's ten checks,
bit-exact), `PROPER proc ...` lines for
suspend/resume, throw, and pool+exit, the two
`GK CENSUS` blocks, and a final
`PROPER summary ... verdict=ALL-PASS`.

Nothing about the walk/flight tests changes in this
build — B32's content is all still there if you feel
like a walk afterwards, but it's not part of this
ask.
