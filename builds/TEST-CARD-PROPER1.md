# JAK AND DAXTER — PROPER-1 test (Build 35)

**Your turn.** One install, one launch, one menu pick.
This is rung 1 of the proper programme. PROPER-0
proved the GOAL compiler and a minimal kernel; this
build grows the kernel into the thing real game code
will need: a real free-list kmalloc (PROPER-0's
allocators only ever bumped), per-process catch
frames that a `throw` actually lands in (PROPER-0's
throw killed the process by design), a GOAL-visible
`format`, type construction with `new`, and the
record-fixing pass for statics that carry symbol /
function / type records — the common case in game
code.

It also closes PROPER-0's open item. Last build, the
level-resident census never happened: village1's load
failed after the kernel proof, deterministically, and
the log said nothing about why. We found it in the
source: the proof called the loader without the
selector's setup step, so the loader went looking for
a geometry file under its compile-time default name —
a file that isn't in the package (the package ships
the shrub variant). The kernel was innocent. This
build's proof loads village1 through the selector's
own path, once before the kernel boots and once after
the checks, and the census runs with the level
resident. The loader also names its failure stage in
the log now (`LOADFAIL` lines), so a silent load
failure can't happen again.

## The package

Extract `jakp0-build35-sdcard.zip` to the SD root.
Install `JakP0-Build35.cia` with FBI — same title
(0x4A4D0 / CTR-P-JAK1), version **35.0.0**, it
overwrites (Build 34, the colour-lane build, is still
out there unrun — this does not replace it; install
order between 34 and 35 doesn't matter, they're the
same title at different versions, so install this one
last if you run both). Launch **JakP0**. No config
edits. Every data bundle is byte-identical to Build
33's; only the CIA, the .3dsx, and `config.txt`
changed.

## The run (~2 minutes)

1. At the selector, pick **PROPER-1: GOAL kernel
   proof (rung 1)** (it's always listed, under the
   levels).
2. That's the whole interaction. The proof runs from
   the log: village1 loads, the kernel boots, the
   rung-1 checks run, PROPER-0's math and process
   checks re-run as regression, village1 loads again,
   and the census prints with the level resident. It
   returns to the selector when done.
3. Send the log (`sdmc:/jak3ds/jakp0-s2-log.txt`).

What I'm reading in the log: `PROPER load-split
pre-kernel village1=OK`, the `PROPER alloc ...` /
`PROPER statics ...` / `PROPER format ...` /
`PROPER new ...` lines ending in PASS, `PROPER math
...` (the same ten checks as PROPER-0, bit-exact),
`PROPER proc ...` for the three PROPER-0 checks plus
the new catch-frame, catch-nested, catch-miss, and
pool-freelist checks, the `GK CENSUS level-resident`
block, and a final `PROPER summary ...
verdict=ALL-PASS`.

Nothing about the walk/flight tests changes in this
build — the harness content is all still there if
you feel like a walk afterwards, but it's not part
of this ask.
