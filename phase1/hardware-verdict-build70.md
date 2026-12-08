# JAK — Build 70 HARDWARE VERDICT

**Run:** Nate, real New 3DS, Dec 7, 2026 ~21:50 EST.
**Evidence returned:** Ghost Packet `ghostpacket-JAK-70-20261207-215022.zip`
— the Witness app's received-stream log (65 lines, 54 samples),
`summary.txt`, `digest.txt`. **Amendment (Dec 7 ~22:02 EST):** Nate
then sent the two files that close the packet's evidence gap — the
console SD log (`jakp0-s2-log-1a64b20b.txt`, 548 lines) and the SD
witness file (`jak-70-witness.log`, 90 lines). Every item that was
"unconfirmed, not failed" is now scored from those files in the
sections below; the original stream-only scoring is preserved
where it stands.
**Gate record checked against:** `builds/TEST-CARD-BUILD70.md`,
`phase1/build70-worklog.md`.

## Headline: B70 PASSED on hardware — FULL PASS, no open evidence items

*(Amended: the console log confirms every counter the packet could
not. The DGO verdict line reproduces the host census exactly, in
both boot cycles; the BOOT verdict text line is present verbatim;
EXIT is clean with dropped=0; the sampler was granted core 2; the
file/stream cross-check is exact. The B68 wart is present again,
unchanged — scored in §5, a known defect, not an evidence gap.)*

Everything the packet can prove, it proves clean:

- **The Witness STREAMED on hardware — a Jak first.** Azahar's soc
  layer refused the bind and every send; on the real console the
  stream came up (`stream=on`, `bound=1`), 64 packets sent, **zero
  errors, zero packet loss**, and the session closed with a clean
  `W31END`. The B69 boot-killer (raw-thread sampler) is dead on
  hardware, not just in the emulator: the sampler stayed alive for
  the whole session.
- **The DGO load attempt ran on hardware inside a completing boot
  ladder — twice.** The session carries two complete boot cycles
  (the B68 two-run shape): both close the KERNEL.CGO / GAME.CGO /
  TITLE.DGO brackets and reach the K6 `BOOT_VERDICT` stamp. The
  TITLE.DGO bracket closed in 99 ms with `LOAD_END` after it.
- **GK numbers reproduce to the digit, again:** syms=4570
  funcs=3999 types=509 statics=563004 fixups=11496,
  `statics_ok=1` in every sample — identical to the host census,
  the B68 hardware record, and B70's Azahar readback.
- **No crash, no hang, no episode.** The digest reads: *the engine
  never parked*, outcome **ended clean**, packet loss none.

**The one gap — now closed (amendment):** the packet was the
stream log only, so the literal console-log lines the card's
"Good" list is written in were initially **unconfirmed, not
failed**. Nate sent the console SD log from this same run (no
re-run); §1, §2 and §5 below now score them, and **every one
confirms exactly**.

## (1) DGO verdict counters — CONFIRMED EXACT, both boot cycles

The console log carries the literal verdict line twice, once per
boot cycle (run=1 auto-launch, run=2 menu-start-game), and both
reproduce the host census to the digit:

- Run 1 (console log line 277): `DGO verdict TIT.DGO objs=15
  linked=13 partial=0 code=2 bytes=1312624 fixups=7100 sym=110
  typ=1094 miss=0 intern_sym=15 intern_typ=4 heap_cur=0xe40870`
- Run 2 (line 540): identical counters, `intern_sym=0
  intern_typ=0` (already interned by run 1 — the expected
  second-run shape).

Card target was objs=15 linked=13 partial=0 code=2 fixups=7100
sym=110 typ=1094 miss=0 — **exact match, both cycles**. The 15
per-object `DGOOBJ` lines are present in each cycle with the
card's split: i=0 `static-screen` and i=1 `title-obs`
`verdict=CODE-MIPS-NOT-EXEC` (V3-CODE, placed and counted, never
executed), i=2–14 thirteen `verdict=LINKED` objects, every
placement address and per-object counter identical across the
two runs.

Stream-side context from the original scoring stands: the
linker's first hardware run happened inside cycle 2's ladder
(`W31LOAD … load=TITLE.DGO … dur=99`), followed by `LOAD_END` →
`STATICS_VERDICT` → `GK_INIT` → `BOOT_VERDICT` with no FAIL or
PARTIAL stamp anywhere. Hardware load durations vs Azahar guest
times: KERNEL.CGO 69 ms (43), GAME.CGO 813 ms (301), TITLE.DGO
99 ms (55) — hardware slower in every case, the expected
direction; emulator timing is not evidence and none is claimed
from it.

## (2) BOOT verdict=DGO-LINKED — CONFIRMED, text line present

The console log carries the literal text line in both cycles
(lines 279 and 542):

`BOOT verdict=DGO-LINKED (TITLE.DGO loaded+linked; play +
display-loop linked; neither called)`

The K6 `BOOT_VERDICT(25)` stamp also fired in **both** cycles
carrying `verdict=DISPLAY-LOOP-LINKED` — which is, per the
B69/B70 judgment call recorded in the worklog, exactly the
witness-enum stamp a DGO-LINKED boot produces (the enum has no
DGO-LINKED id; the text line asserts the distinction). Stamp and
text line agree, and both agree with the Azahar gate's outcome.

## (3) The Witness on hardware — the readings Azahar could not give

- **Stream flow: YES.** First line received is the stream's own
  `W31NET stream=on (ladder attempt=3) tgt=255.255.255.255:39731
  (base) bound=1`; `net=` climbs 1/0 → 64/0 across the session,
  the second figure (errors) never leaves 0; the app logged 65
  lines / 54 samples with **packet loss: none**. Attempt=3 is the
  retry ladder catching the recurring transient boot socket
  failure (~5 s in) — the same failure shape JK's M5B13 ladder
  caught; here it is Jak's own receipt that the ladder works on
  hardware. No `W31NETERR` line reached the app.
- **Auto-discovery: DID NOT FIRE.** `discrx=0 (b0 a0 m0 o0)` in
  every one of the 65 lines including the final `W31END`; the
  target never left the broadcast base — no beacon was ever
  received, no adoption line exists. Per the card's own
  instruction, this counted zero **files as the cross-port
  discovery defect, with Jak's evidence now attached**: the
  fourth consecutive broadcast-only run of the programme
  (Sam B34/B35/B36, now Jak B70), and the first from Jak's
  client, whose receive census existed from day one. The console
  side received zero datagrams of any kind, again — the ranked
  suspects stand (PC egress interface for limited broadcast;
  AP not relaying broadcast to wireless clients). The one-tap
  unicast W2PING test and the phone-hotspot split remain the
  decisive experiments, still unrun.
- **W31END clean close: YES.** `W31END t=27072 seq=19 net=64/0
  discrx=0` is the session's last line; the app's outcome is
  **ended clean**. The voluntary-exit path produces its END line
  on hardware.
- **§10 nine-item reading list, scored:**
  1. *Header tag + probed core* — **PASS (amended).** The SD
     witness file's header reads: `JAK/70 W31HEAD
     file=sdmc:/jak3ds/jak-70-witness.log core=2 res2=00000000
     res1=00000000 t=9509 build=70 clock=svcGetSystemTick` —
     **the sampler was granted core 2 on hardware**, both probe
     Results 0. The console log's AFFINITY lines corroborate the
     probe order: `AFFINITY create core=1 res=0xe0a01839
     REFUSED`, `AFFINITY create core=2 res=0x00000000 GRANTED`.
  2. *Stream-state* — **PASS.** `stream=on`, `bound=1`, ladder
     attempt=3 named; no W31NETERR.
  3. *Discovery* — **COUNTED ZERO** (above). Files as the
     cross-port defect with Jak's evidence attached.
  4. *Net counters / app live / cross-check* — **PASS, now
     two-sided (amended).** Stream counters climb monotonically,
     zero loss, app shows the live `JAK/70` session. The
     file-vs-stream cross-check is now possible and **exact**:
     all 65 lines the app received appear byte-identically in
     the SD witness file (the app's copy carries CRLF endings;
     content identical), including the final `W31END t=27072
     seq=19 net=64/0 discrx=0`. The file's 25 additional lines
     are exactly the pre-stream window the stream never carried
     — the `W31HEAD`, the three `W31NETERR` ladder attempts, and
     the early LOAD samples before `stream=on` — so the file is
     the strict superset, as designed.
  5. *K2 GK stamp vs the log's GK line* — **PASS, two-sided
     (amended).** The K2 stamp carries 4570/3999/509/563004/
     11496 exact from seq=9 onward, `statics_ok=1` throughout;
     the console log's own line agrees in both cycles (lines 78
     and 341): `GK init ee=0x8167000 size=33554432
     symtab_off=0x1000 syms=4570 funcs=3999 types=509
     statics=563004 fixups=11496`.
  6. *Bracket pairs / live=LOAD / no CRASHED* — **PASS.**
     KERNEL.CGO (69 ms), GAME.CGO (813 ms), TITLE.DGO (99 ms)
     begin/stage/end all closed in cycle 2; `live=LOAD` through
     the GAME.CGO walk; no CRASHED state in any sample. Cycle
     1's brackets predate app reception (first received line is
     seq=8) — a reception-window fact, not a console gap.
  7. *K6 + BOOT verdict together; FLOW* — **PASS on the verdict
     pair (amended); FLOW still a road position.** K6 fired in
     both cycles and the console log's `BOOT verdict=DGO-LINKED`
     text line is now in hand (§2) — stamp and text agree.
     `live=FLOW` never appeared — `frames=0 draws=0` in all 54
     samples: the display loop is still linked, not called, so
     there is no menu/walk flow to read yet at this road step.
     Not a failure; a road position.
  8. *Voluntary exit → END line* — **PASS.** W31END with final
     seq + counters (above). The HOME-park branch was not
     exercised (no park episode; the digest records none) and
     remains named-untested, as the card allowed.
  9. *Nate's verdict tap* — **NOT SET** (summary and digest both
     record it). His to set or not; not nagged.

## (4) Session health

Clean throughout. Two complete boot cycles in one 14 s streamed
session (~14.3 s of console tick, t=12801→27072), both reaching
BOOT_VERDICT; dwell at the final verdict ~5.5 s before the clean
END — the selector-idle shape, matching the Azahar gate's
selector-return. No episodes, no parks, no susp/rec/thr events
(all counters 0 in every sample), no packet loss. The only
wrinkle is the attempt=3 socket ladder (above) — a recovered
transient, working as designed.

**Exit lines (amended, from the console log):** the session
closes with the full teardown sequence — `BOOT dgo TITLE rc=0
linked=13 partial=0 code=2 heap_cur=0xe40870`, `LOGWRITER stop:
dropped=0 bytes sync_timeouts=0` (line 543), `TEARDOWN begin` →
`TEARDOWN gfxExit done`, and `EXIT clean` (line 548). The
console-side clean exit and dropped=0 the card asked for are
both present verbatim.

## (5) B68 wart — the 8 null-parent inherit-state errors: PRESENT AGAIN, UNCHANGED

The console log settles it: **16 `[STATE ERROR] inherit-state
got a null parent state` lines — exactly 8 per boot cycle, in
both cycles**, with the identical child multiset and order B68
recorded: child 28120 ×1, 21896 ×1, 11688 ×3, 0 ×3 (console log
lines 104–112 and 367–374). That is now four consecutive boot
cycles across two builds (B68 ×2, B70 ×2) producing the identical
8 errors deterministically — **not worse, not fixed, not
noise**. The wart stays open exactly as B68 left it and remains
the first place to look when `play` is called; the gap-retry
lane's census (34 defstate gaps, target/target2 families) is
the standing suspect list, and the retry's outcome is now the
thing that can move it.

## Road position

- The DGO linker's first hardware run is **fully confirmed** —
  the attempt executes on the real console inside a completing
  ladder, the Witness narrated it live, and the console log's
  counters reproduce the host census exactly in both cycles
  (§1). No evidence items remain open on B70.
- `play` was **not** called and the display loop did not run
  (frames=0, draws=0, live never FLOW) — B70 changes neither
  gate. The road order from B68 stands: the 311 gaps (retry lane
  in flight with the verified frozen compiler), then level
  loading beyond TIT.DGO, then calling play. B70 unblocks the
  *linker's* hardware story; the next step now waits only on
  the gap retry's outcome.
- Discovery remains the programme-wide open defect, now with
  four broadcast-only hardware runs across two ports as its
  evidence base.
- The null-parent wart (§5) is the standing known defect
  carried forward, unchanged, with the gap census as its
  suspect list.
