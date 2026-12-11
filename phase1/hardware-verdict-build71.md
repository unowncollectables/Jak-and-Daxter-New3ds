# JAK — Build 71 HARDWARE VERDICT

**Run:** Nate, real New 3DS, Dec 8, 2026 (log returned ~10:05 EST).
**Evidence returned:** the console SD log
(`jakp0-s2-log-95a44602.txt`, 348 lines, one complete boot cycle).
No Witness packet or SD witness file accompanied this run, so the
card's Witness reading list (items 1–9) is unscored here — the
console log was the card's required send, and every console-side
item on the card is scored below from it. Nothing in the log
contradicts the Witness items; they simply have no evidence in
this return.
**Gate record checked against:** `builds/TEST-CARD-BUILD71.md`,
`phase1/build71-worklog.md`.

## Headline: B71 PASSED on hardware — FULL PASS on every scored item

The retried ladder's GAME image reproduces its record on the real
console to the digit, the TIT.DGO link reproduces B70 exactly, and
the headline stretch — **a real level file, VI1.DGO, linked on
hardware with every counter census-exact** — is confirmed. The
null-parent wart is present at exactly the count the card
predicted (8). No crash, no hang, no anomaly anywhere in the
session.

## §1 — The new GK record: REPRODUCED TO THE DIGIT

Console log line 78:

```
GK init ee=0x8167000 size=33554432 symtab_off=0x1000 syms=4722 funcs=4289 types=518 statics=585008 fixups=12193
```

syms=4722, funcs=4289, types=518, statics=585008, fixups=12193 —
the B71 record exactly (B70 was 4570/3999/509/563004/11496; the
jump is the landed ladder + the cpad closures, as the card said).
Corroborated independently at line 238 by the boot census:
`GK CENSUS boot types count=518 … statics off=0xc000
bytes=585008 fixups=12193`. The statics build completed — the
phase where the five denied globals segfaulted the qemu gate —
with no fault shape anywhere in the log.

## §2 — TIT.DGO: REPRODUCES B70 EXACTLY

Console log line 282:

```
DGO verdict TIT.DGO objs=15 linked=13 partial=0 code=2 bytes=1312624 fixups=7100 sym=110 typ=1094 miss=0 intern_sym=15 intern_typ=3 heap_cur=0xe40870
```

Every scored counter matches the card and B70's hardware line:
objs=15, linked=13, partial=0, code=2, fixups=7100, sym=110,
typ=1094, miss=0. The per-object lines agree (13 LINKED + 2
CODE-MIPS-NOT-EXEC). Line 284 carries the verdict text verbatim:
`BOOT verdict=DGO-LINKED (TITLE.DGO loaded+linked; play +
display-loop linked; neither called)`.

One unscored observation, recorded for completeness: this run's
`intern_typ=3` vs B70's hardware run-1 value of 4 (intern_sym=15
in both). Intern counts are runtime interning state — B70's own
second cycle read 0/0 — and are not part of the card's
exact-match line. Not a discrepancy in anything scored.

## §3 — VI1.DGO: THE HEADLINE — LEVEL LINK CONFIRMED ON HARDWARE, EXACT

Console log line 341:

```
DGO verdict VI1.DGO objs=55 linked=43 partial=0 code=12 bytes=11241184 fixups=35929 sym=2500 typ=19994 miss=0 intern_sym=107 intern_typ=27 heap_cur=0x18f92e0
```

Every counter matches the Azahar gate record **and** the
standalone host census: objs=55, linked=43, partial=0, code=12,
fixups=35929, sym=2500, typ=19994, miss=0 — including the
intern counts (107/27) and the arena cursor
(`heap_cur=0x18f92e0`), which are identical to the gate's guest
log, so the linker's placement reproduces across environments
byte-for-byte in its accounting. The per-object lines agree:
43 LINKED + 12 CODE-MIPS-NOT-EXEC. Line 342:
`BOOT dgo VI1 rc=0 linked=43 partial=0 code=12`. The placed-byte
total (11,241,184 vs the census's 11,242,080 — the 896 B
accounting difference the worklog noted) reproduces identically
on hardware; it is a census bookkeeping difference, not a link
shortfall: zero partials, zero misses.

**Village 1 — a real level — has loaded and linked on Nate's
console.** This is the first level file linked on hardware in
the programme; the linker is now proven on both its files (the
title file and the largest level file) in both environments.

## §4 — The cpad define at boot: CLEAN

The define logs no line of its own, so its hardware evidence is
the boot itself: statics build completed (the phase that killed
every gate corpus carrying a bad define), the GK numbers include
the closures it unblocked (target 11/11 + target2 9/10 defstates
compiled — funcs 3999 → 4289 against B70), and the run proceeded
through both DGO links to a clean EXIT. The shape proven from
source in the worklog (`pad.gc:260`) executes on hardware
exactly as it did in both gates.

## §5 — The null-parent wart: 8 — EXACTLY AS THE CARD PREDICTED

Eight `[STATE ERROR] inherit-state got a null parent state`
lines (log lines 104–112), with the identical child multiset and
order as B68 and B70: 28120 ×1, 21896 ×1, 11688 ×3, 0 ×3. Five
consecutive boot cycles across three builds now produce exactly
the same 8 deterministically. The card told Nate to expect 8;
the cpad family is acquitted as the source on hardware as it was
in the gates. This is a standing known defect with a named
suspect pool — the 26 defstate gaps remaining in the 87 — not an
evidence gap and not a B71 regression.

## §6 — Session shape: ONE CLEAN CYCLE, dropped=0

This log carries a single boot cycle (B70's carried two — that
is how many times the build was booted, not a difference in the
build). The cycle is complete end to end: header self-identifies
as Build 71 (line 1), KERNEL.CGO (8 objs) and GAME.CGO (328
objs) probed and walked, GK init, both DGO verdicts, then the
close at lines 343–348: `LOGWRITER stop: dropped=0 bytes
sync_timeouts=0`, the full TEARDOWN sequence, `EXIT clean`.

Anomaly scan: no FAIL verdict, no PARTIAL, no nonzero DGO miss,
no crash/hang signature anywhere in the 348 lines. The one
`miss=` token outside the DGO verdicts is line 264's standing
boot-walk receipt (`BOOT walk … miss=1 kdisp=1 play=1`) — the
long-standing boot-walk shape (the uncalled title-start path),
unchanged since B68 and unrelated to either link, both of which
read miss=0.

## Road position after B71

- **The 87-gap GAME image is hardware-confirmed.** B72 (in
  flight, the method-slot/global family) builds on a record
  whose numbers now reproduce in all three environments —
  host census, Azahar, and the real console.
- **The linker is done as a question.** TIT and VI1 are proven
  on hardware with census-exact counters; B72 inherits a level
  loader that works, so its stretch — stepping one notch deeper
  into the game's own load sequence after a level links —
  starts from receipts, not hopes.
- **The wart stays at 8, and its suspect pool is B72's
  workload.** The 26 remaining defstate gaps are the prime
  suspects; if B72's closures move the count, the pool convicts
  itself. The count to beat is 8 → fewer.
- **The five un-deny globals stay denied.** Their only road
  back is B72's method-slot registration work plus the same
  addendum + boot retest that judged them here.
- **Statics headroom watch:** B71's record leaves 21,200 B of
  the 606,208 B statics region. B72's closures will grow
  statics further; the region is a named budget line for that
  lane, not a surprise.
