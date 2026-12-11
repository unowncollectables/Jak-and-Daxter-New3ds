# JAK — Build 72 HARDWARE VERDICT

**Run:** Nate, real New 3DS, Dec 8, 2026 (log returned ~11:58 EST).
**Evidence returned:** the console SD log
(`jakp0-s2-log-4e525f63.txt`, 716 lines, two complete boot
cycles). No Witness packet or SD witness file accompanied this
run, so the card's Witness reading list (items 1–9) is unscored
here — the console log was the card's required send, and every
console-side item on the card is scored below from it. Nothing
in the log contradicts the Witness items; they simply have no
evidence in this return.
**Gate record checked against:** `builds/TEST-CARD-BUILD72.md`,
`phase1/build72-worklog.md`.

## Headline: B72 PASSED on hardware — FULL PASS on every scored item

The completed ladder's GAME image — all 5,898 forms, zero live
gaps — reproduces its record on the real console to the digit.
The TIT.DGO and VI1.DGO links reproduce their standing verdicts
exactly, and the stretch is confirmed on hardware: **INT.DGO,
the intro level, links into the same arena behind Village 1,
census-exact** — title plus two levels co-resident on Nate's
console. The null-parent wart is present at exactly the count
the card predicted (8 per cycle). No crash, no hang, no anomaly
anywhere in the session.

## §1 — The new GK record: REPRODUCED TO THE DIGIT, BOTH CYCLES

Console log lines 78 (cycle 1) and 425 (cycle 2), identical:

```
GK init ee=0x8167000 size=33554432 symtab_off=0x1000 syms=4824 funcs=4398 types=524 statics=604796 fixups=12589
```

syms=4824, funcs=4398, types=524, statics=604796,
fixups=12589 — the B72 record exactly (B71 was
4722/4289/518/585008/12193; the jump is the last 44 forms
landing, as the card said). Corroborated independently in both
cycles by the boot census: `GK CENSUS boot types count=524 …
statics off=0xc000 bytes=604796 fixups=12589`, with
`ee_headroom=28835840`. The statics build completed — the phase
where bad defines segfaulted every gate corpus that carried
one — with no fault shape anywhere in the log.

## §2 — TIT.DGO: EXACT, BOTH CYCLES

Console log line 292 (cycle 1; line 639 in cycle 2):

```
DGO verdict TIT.DGO objs=15 linked=13 partial=0 code=2 bytes=1312624 fixups=7100 sym=110 typ=1094 miss=0 intern_sym=15 intern_typ=3 heap_cur=0xe40870
```

Every scored counter matches the card and the B70/B71 hardware
lines: objs=15, linked=13, partial=0, code=2, fixups=7100,
sym=110, typ=1094, miss=0. The per-object lines agree (13
LINKED + 2 CODE-MIPS-NOT-EXEC), and the verdict text follows
verbatim: `BOOT verdict=DGO-LINKED (TITLE.DGO loaded+linked;
play + display-loop linked; neither called)`.

One unscored observation, recorded for completeness: cycle 1's
`intern_typ=3` vs B70's hardware run-1 value of 4 (intern_sym=15
in both), and cycle 2 reading intern_sym=0 intern_typ=0. Intern
counts are runtime interning state — already-interned on the
second pass — and are not part of the card's exact-match line.
Not a discrepancy in anything scored.

## §3 — VI1.DGO: EXACT, BOTH CYCLES

Console log line 351 (cycle 1; line 698 in cycle 2):

```
DGO verdict VI1.DGO objs=55 linked=43 partial=0 code=12 bytes=11241184 fixups=35929 sym=2500 typ=19994 miss=0 intern_sym=105 intern_typ=27 heap_cur=0x18f92e0
```

Every counter matches the Azahar gate record and the standalone
host census: objs=55, linked=43, partial=0, code=12,
fixups=35929, sym=2500, typ=19994, miss=0. The per-object lines
agree: 43 LINKED + 12 CODE-MIPS-NOT-EXEC. `BOOT dgo VI1 rc=0`
follows in both cycles. The placed-byte total (11,241,184 vs
the census's 11,242,080 — the 896 B accounting difference
noted since B71) reproduces identically on hardware; it is a
census bookkeeping difference, not a link shortfall: zero
partials, zero misses.

One named reading, matching the gate exactly: hardware
intern_sym=105, the Azahar gate's value — not B71's 107. The
worklog predicted this: the enlarged corpus already knows two
of the symbols VI1 used to intern fresh. The link counts all
match; this is corpus growth showing up in an unscored counter,
in the direction and size the gate recorded first.

## §4 — THE STRETCH, ON HARDWARE: INT.DGO LINKS, EXACT, BOTH CYCLES

Console log line 362 (cycle 1; line 709 in cycle 2):

```
DGO verdict INT.DGO objs=8 linked=7 partial=0 code=1 bytes=1640416 fixups=4205 sym=52 typ=2083 miss=0 intern_sym=8 intern_typ=3 heap_cur=0x1a89b80
```

Every counter matches the worklog's gate record: objs=8,
linked=7, partial=0, code=1, fixups=4205, sym=52, typ=2083,
miss=0. The per-object lines agree: 7 LINKED + 1
CODE-MIPS-NOT-EXEC (evilbro). `BOOT dgo INT rc=0 linked=7
partial=0 code=1` follows in both cycles. The arena cursor
walks exactly as the gate recorded — TIT ends at 0xe40870, VI1
carries it to 0x18f92e0, INT opens there and ends at
0x1a89b80 — with identical placement addresses in both cycles.

**The intro level has loaded and linked on Nate's console**,
behind the title and Village 1, in the same arena. The stretch
is no longer a gate-only result: the linker is now proven on
three files on hardware, and three game files are co-resident
in the level arena at once. Where it stops is unchanged and
stated plainly: linking is all it does — no level code is
called or displayed yet.

## §5 — The null-parent wart: 8 PER CYCLE — EXACTLY AS THE CARD PREDICTED

Eight `[STATE ERROR] inherit-state got a null parent state`
lines per cycle (log lines 104–112 in cycle 1, 451–459 in
cycle 2), with the identical child multiset and order as every
prior build: 28120 ×1, 21896 ×1, 11688 ×3, 0 ×3. Seven
consecutive boot cycles across four builds (B68 ×2, B70 ×2,
B71 ×1, B72 ×2) now produce exactly the same 8
deterministically.

The card's corrected framing holds on hardware: the count did
not move even though every defstate gap in the game image is
now closed. The wart's parents are **not** missing defstates —
that theory is dead in all three environments. This is a
standing known defect with the worklog's narrowed suspect pool
(states whose parents live outside the ladder's game.gd walk,
or parents that are #f at that point in the real game too),
not an evidence gap and not a B72 regression.

## §6 — Session shape: TWO CLEAN CYCLES, dropped=0

The log carries two complete boot cycles in one session:
`BOOT run=1 trigger=auto-launch` (line 16) and `BOOT run=2
trigger=menu-start-game` (line 364). Both cycles run the full
sequence — header self-identifies as Build 72 (line 1),
KERNEL.CGO (8 objs) and GAME.CGO (328 objs) probed and walked,
GK init, all three DGO verdicts — and the session closes at
lines 711–716: `LOGWRITER stop: dropped=0 bytes
sync_timeouts=0`, the full TEARDOWN sequence, `EXIT clean`.

Anomaly scan: no FAIL verdict, no PARTIAL, no nonzero DGO
miss, no crash/hang signature anywhere in the 716 lines. The
named standing items all appear in their expected shape and
are not anomalies:

- `GK method-set BADTYPE off=0x390b0 id=17` (lines 245, 592)
  — the do-joint-math! registration wart from B72's held
  register, now confirmed present on hardware in both cycles;
  it belongs to B73's lane, alongside the pointer fix.
- `BOOTARM miss title-start` (lines 272, 619) — the standing
  boot-walk shape, unchanged since B68; the only `miss`
  outside the DGO verdicts, all of which read miss=0.
- The mips2c bridge stubs (`draw-string`, `set-sky-vf27`,
  `__pc-upload-collide-frag`, `set-sky-vf23-value`) — bridge
  lookups resolving to stubs, the standing runtime shape, not
  faults.
- Core 1 REFUSED (`0xe0a01839`), core 2 GRANTED — the standing
  affinity shape since B70; the loader ran on its own core.

## §7 — Witness: NO EVIDENCE IN THIS RETURN (unscored, not failed)

The console log carries no Witness stream lines — no W31
header, no `stream=` state, no `discrx=` counter — and no
Witness packet or SD witness file (`jak-72-witness.log`) came
back with this run. The card's Witness reading list (items
1–9) is therefore unscored, the same evidence note as B71.
Discovery's status for B72 on hardware is **unmeasured** from
this return — not a counted zero: there is no stream evidence
either way. The last hardware discovery reading remains B70's
(discrx=0, broadcast-only), and the unicast/hotspot tests
remain Nate's two-minute calls during a future run.

## Road position after B72

- **The complete GAME image is hardware-confirmed.** The
  ladder is finished — 5,898 forms, 0 live gaps — and its
  record now reproduces in all three environments: host
  census, Azahar, and the real console, to the digit, twice in
  one session. B73's kernel work starts from a record that is
  no longer a gate claim.
- **The linker is proven on three files on hardware.** TIT,
  VI1, and INT all link census-exact, co-resident in one
  arena. The road's next step after B73's kernel fix remains
  the one the worklog named: calling play.
- **B73 inherits the bridge-pointer conviction with its
  falsifier built in.** The fix (bridges allocate size+4,
  stamp, return base+4) moves every basic pointer in the
  kernel; its proof burden is this verdict's numbers — GK
  init, all three DGO verdicts, both cycles' shapes —
  reproducing, or every delta named. The five DEFER_DENY
  globals' admission retest rides it, and the do-joint-math!
  BADTYPE wart — confirmed on hardware here — is in the same
  lane.
- **The statics raise is mandatory in B73's step, now
  hardware-priced.** The console confirms statics=604796 of
  the 606,208 B region: 1,412 B of headroom. Any statics
  growth in B73 must raise GK_STATIC_REGION in the same step
  or the build refuses the image.
- **The wart stays at 8, with a dead theory and a narrowed
  pool.** Seven identical cycles acquit missing code entirely;
  B73 inherits the corrected suspects — parents outside the
  game.gd walk, or #f in the real game at that point. The
  count to beat is still 8 → fewer, but not by closing gaps;
  there are none left to close.
- **Witness discovery remains the open cross-port item.**
  No Jak hardware reading since B70; the next run that
  returns the SD witness file scores it.
