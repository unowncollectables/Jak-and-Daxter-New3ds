# JAK AND DAXTER — Build 73 HARDWARE VERDICT: **FULL PASS**

Run by Nate on his real New 3DS, Dec 8, 2026. Evidence returned:
the console log (`jakp0-s2-log-9e84f0a7.txt`, 718 lines) **and** the
SD Witness file (`jak-73-witness.log`, 145 lines) — the card's full
send, so the Witness reading list is scored this time (B71/B72 left
it unscored for lack of exactly this file). Scored line by line
against `builds/TEST-CARD-BUILD73.md` and `phase1/build73-worklog.md`.

The session holds **two complete boot cycles** in one app run:
cycle 1 auto-launch, cycle 2 `BOOT run=2 trigger=menu-start-game`
(console line 366). Every scored item below reproduces in **both**
cycles unless noted.

## 1. The proof burden — B72's GK record under the bridge fix: EXACT

Console lines 78 and 426, identical in both cycles:

```
GK init ee=0x8167000 size=33554432 symtab_off=0x1000 syms=4824 funcs=4398 types=524 statics=604796 fixups=12589
```

The bridge fix changed a kernel-wide pointer convention (bridges
allocate size+4, stamp at base, return base+4; the free path
translates back). Identical numbers are the receipt it broke
nothing, and hardware now carries that receipt in both cycles: the
statics build completes with no fault — the phase that segfaulted
every bad-define gate corpus — and the Witness GK_INIT stamps
(witness lines 31–34, 131–134) carry the same five numbers from
outside the engine. EE headroom 28,835,840 B (console lines 251,
599), unchanged.

## 2. *texture-pool* ADMITTED on hardware: CONFIRMED

`GK new-method size=688 -> off=0x6d6884` at console line 246,
immediately before `GK top-level ran` (line 247); cycle 2: line
594 → 595. The offset matches the Azahar gate record exactly. The
688 B construction that segfaulted every un-deny retest since B67
now runs through the whole top-level on the console, in both
cycles, with no fault after it. The first of the five denied
globals is in — on hardware, not just in the gates.

## 3. DGO link verdicts: TIT / VI1 / INT all reproduce B72 exactly

- **TIT.DGO** (lines 293, 641): objs=15 linked=13 partial=0 code=2
  fixups=7100 sym=110 typ=1094 miss=0; `BOOT verdict=DGO-LINKED`
  verbatim in both cycles. Cycle 1 intern_sym=15 intern_typ=3;
  cycle 2 reads 0/0 — already-interned state, the same shape as
  B70/B72's second cycles, not part of the exact-match line.
- **VI1.DGO** (lines 352, 700): objs=55 linked=43 partial=0
  code=12 fixups=35929 sym=2500 typ=19994 miss=0, intern_sym=105
  in both cycles — matching B72 (B71 read 107; the corpus-growth
  effect the B72 verdict already explained). The 896 B
  placed-byte census difference reproduces identically
  (bytes=11241184; bookkeeping, zero partials, zero misses).
- **INT.DGO** (lines 363, 711): objs=8 linked=7 partial=0 code=1
  fixups=4205 sym=52 typ=2083 miss=0 — the B72 stretch, now
  routine: three game files link co-resident in one arena, in
  both cycles, with identical placement cursors
  (heap_cur 0xe40870 → 0x18f92e0 → 0x1a89b80).

Still linking only — no level code called. That remains the road,
not a defect of this build.

## 4. Null-parent wart: exactly 8 per cycle, children match the named set

Lines 104–112 (cycle 1) and 452–460 (cycle 2): exactly 8
`[STATE ERROR] inherit-state got a null parent state` per cycle,
identical offset multiset and order in both: **28120 ×1,
21896 ×1, 11688 ×3, 0 ×3**. These are the same offsets the B73
gate decoded to the named set — 'wait' ×1, 'notice-blue' ×1,
'pickup' ×3, #f ×3 — so the hardware children match the gate's
newly named set offset-for-offset. (The console log prints the
name-field offsets, not the names; the decode is the worklog's,
and the offsets agree exactly.)

Nine consecutive boot cycles across five builds (B68 ×2, B70 ×2,
B71 ×1, B72 ×2, B73 ×2) now produce the same 8 deterministically.
As the card predicted and B72 established: the parents are NOT
missing defstates — every defstate gap is closed. The count to
beat remains 8 → fewer, by mechanism, not by closing gaps.

The one `GK method-set BADTYPE off=0x390b0 id=17` per cycle
(lines 245, 593) is the standing part-id-table spray wart —
mechanism convicted in the B73 worklog, expected, not a failure.

## 5. Session shape: two clean cycles, clean EXIT

Full TEARDOWN, `LOGWRITER stop: dropped=0` (line 713),
`EXIT clean` (line 718). No crash, hang, or anomaly anywhere in
the 718 lines.

## 6. Bridge / free path on hardware: silent, as required

The fix's residual hazard lived in `gk_heap_free`'s
object-pointer translation. On hardware: **zero DOUBLE-FREE
lines, zero OOM lines, zero heap faults** across both cycles —
the free path produced no output at all, which is the pass
condition. The catch-arm consumer (`bridge_catch_arm_pre`, moved
to the frame−4 stamp) likewise produced no lines and no faults
on this path. The pointer convention change is invisible on the
console except for the one thing it was for: §2's construction
running clean.

## 7. The Witness, scored (the card's reading list, in order)

1. **Header:** `JAK/73 W31HEAD … core=2` — tag and probed core
   as expected.
2. **Stream state:** attempt 1's socket failed and the log says
   so in the card's own format — `W31NETERR attempt=1
   step=socket errno=-115` — the retry ladder caught it, and
   `W31NET stream=on (ladder attempt=2) … bound=1` follows.
   From there the stream ran the whole session: the net counter
   climbs monotonically across both cycles to **124 packets
   sent / 0 errors**, with the load brackets recorded for every
   load in both cycles (KERNEL.CGO 61/69 ms, GAME.CGO 814/849 ms,
   TITLE.DGO 99/100 ms).
3. **Session end:** `JAK/73 W31END t=42293 seq=19 net=124/0` —
   present, clean. The app-side outcome line is not in the
   returned files (this return was console log + SD witness
   file, no Ghost Packet); everything the SD file can prove is
   proven from it.
4. **Discovery: DID NOT FIRE — NO, with the numbers.**
   `discrx=0(b0 a0 m0 o0)` in every one of the session's
   samples, including W31END; the target never left broadcast
   (255.255.255.255:39731). This is a **counted zero** — the
   reading B71/B72 couldn't take — and it files exactly where
   the card says it files: the standing cross-port discovery
   defect, open on every port, not a Jak failure. Jak hardware
   discovery readings now stand at B70 discrx=0, B73 discrx=0;
   the unicast-adoption test still needs Nate's hands during a
   run.

## Road position — what the next Jak rung inherits

- A **hardware-confirmed bridge fix**: the kernel's pointer
  convention now matches the compiler's, proven by an unchanged
  GK record and a newly admitted global, in two boot cycles.
  The un-deny programme is unblocked at the mechanism level.
- **Heap geometry is the next wall, priced by B73's own
  retest:** *sp-particle-system-2d*, *sp-particle-system-3d*,
  and *backup-load-state* each convicted individually on
  global-heap exhaustion at end of top-level (52 B and 2,092 B
  object OOMs; particle-array asks of 442,368 B and
  3,336,192 B). The EE layout is fixed-region (global 8 MiB);
  resizing means moving regions — the next rung's deliberate
  decision.
- **The mood-context wild store** (compiler lane): a store
  through a computed address inside `(method new mood-context)`,
  gdb-bounded to between its 32 B and 1940 B allocations,
  corrupts the `array` symbol cell and is what keeps
  *matrix-engine* out. Silent in the shipped corpus; fatal only
  to that admission.
- **The part-id spray** (compiler lane): the *part-id-table*
  init chunk runs ~212,000 asm lines before the table's own
  define and sprays six stores across the symbol table;
  process-drawable's cell never self-heals, which is the one
  BADTYPE line per boot. Ladder top-level ordering is the fix
  site. The refreshed null-parent suspect pool points at the
  same order-of-initialisation family, plus the three #f-named
  states as a statics-baking gap.
- Statics headroom after B73's raise: 66,948 B margin over the
  shipped image (region 671,744 B vs 604,796 B used) — the
  raise held on hardware; admission deltas measured 0 B.
- Carried, unchanged: the DGO baked-pointer reconciliation
  waits on the call-play rung; Witness discovery awaits the
  unicast test; the Jak ETC1 converter check
  (`fr3_to_tex.cpp`) remains in the held register for the next
  colour/converter build.

**Verdict: FULL PASS.** The bridge fix — the deepest kernel
change since the ladder completed — is proven on hardware by
the strongest evidence the programme produces: the same
numbers, a construction that used to crash now running clean,
and a free path that stayed silent, twice in one session.
