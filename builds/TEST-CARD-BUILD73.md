# JAK AND DAXTER — Build 73 test (the bridge pointer fix; one of the five denied globals admitted)

Install `JakP0-Build73.cia` (version 63.10.0) with FBI. SD
data is already on your card — nothing to copy. Boot it and
let it run through the boot ladder (or pick Start game),
then send the log. If you have the Witness app handy, open
it before launch and send the Ghost Packet + the SD
witness file (`sdmc:/jak3ds/jak-73-witness.log`) with the
log.

What's new in this build: a kernel-wide pointer fix. The
game's own compiler expects every constructed object to sit
4 bytes past its allocation, with the type tag in front of
it; our kernel was handing objects back at the allocation
itself, so the first time anything used a freshly built
object through its methods, it read garbage as the type and
jumped into empty space. That is the crash that has blocked
the five denied globals since B67. The bridges now allocate
and return objects the compiler's way, the one C-side check
that read the old spot was moved, and object frees translate
back. To prove the fix changes nothing else, the whole game
image was re-run against it in the host gate: every count
reproduces B72 exactly. The statics region also got more
headroom (it was down to its last 1,412 bytes).

With the fix in, the five denied globals were retested one
at a time. **One is in: `*texture-pool*`** — the texture
system's central object now constructs during boot. The
other four are still out, each for a named reason that is
NOT the pointer bug (details in the worklog): the two
particle systems and the backup-load state now die on
plain memory — the global heap is full by the end of boot
setup — and `*matrix-engine*` dies on a separate symbol
corruption traced to a mood-context constructor (also the
family behind the one BADTYPE line, whose full mechanism
got convicted this build: an init table spraying six values
across the symbol table because its own define runs later
in boot order — compiler-lane work, named and filed).

**Good**:
- GK init line with the SAME numbers as B72:
  `GK init … syms=4824 funcs=4398 types=524 statics=604796 fixups=12589`
- A new line just before `GK top-level ran`:
  `GK new-method size=688` — that's the texture-pool
  constructing. In B72 that construction did not exist; in
  every build before the fix it would have crashed.
- The TIT lines exactly as B70–B72:
  `DGO verdict TIT.DGO objs=15 linked=13 partial=0 code=2 … fixups=7100 sym=110 typ=1094 miss=0`
  and `BOOT verdict=DGO-LINKED`
- The VI1 lines exactly as B71/B72:
  `DGO verdict VI1.DGO objs=55 linked=43 partial=0 code=12 … fixups=35929 sym=2500 typ=19994 miss=0`
  and `BOOT dgo VI1 rc=0 linked=43 partial=0 code=12`
- The INT lines exactly as B72:
  `DGO verdict INT.DGO objs=8 linked=7 partial=0 code=1 … fixups=4205 sym=52 typ=2083 miss=0`
  and `BOOT dgo INT rc=0 linked=7 partial=0 code=1`
- Then the usual clean EXIT with `dropped=0`.

**Expected, not a failure**: the 8 lines
`[STATE ERROR] inherit-state got a null parent state`
still appear, same as B68–B72, and the one
`GK method-set BADTYPE` line still appears — both are
named, mechanism-convicted, and tracked in the worklog;
neither is missing code and neither is this build's fix
target. The children behind the 8 STATE ERRORs are now
named too ('wait', 'notice-blue', 'pickup', and three
unnamed), with a refreshed suspect list in the worklog.

**Bad**: any DGO verdict reading FAIL or `partial=`
above 0 or `miss=` above 0, the GK numbers not matching
the line above, the `size=688` line missing, a freeze
during any DGO step, or a crash — send the log (and the
dump if Luma offers one) either way.

Witness reading list (same shape as B72), to read in
order: (1) header tag `JAK/73` + probed core (expect
core 2, refusals named); (2) stream-state `stream=on`,
`socInit=ok`, any `W31NETERR` naming step+errno;
(3) discovery `discrx=` counters + adoption line (a
counted zero files as the cross-port discovery defect,
still open on every port — not a Jak failure).
