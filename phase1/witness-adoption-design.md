# Jak — WITNESS ADOPTION DESIGN

**Purpose.** The design for folding The Witness into Jak, written
against the **returned tree** (branch `proper-handover`, Build 68
state) now that Grok's tenure has ended and Nate's rollout order —
Sam → Star Wars → Jak — reaches its third step. It follows
`~/workspace/the-witness/ADOPTION-KIT.md` Phase 0–6 in order and
supersedes the spec-only notes in `RETURN-PACKAGE.md` §4, whose
sequencing (adoption after the claims audit and the colour build)
it preserves.

**Sources.** `phase1/return-claims-audit.md` (Dec 7, 2026 — the
returned tree's verified state), Grok's handover
(`~/workspace/user/files/JAK-HANDOVER-2026-12-07.md`), the adoption
kit (current version, read whole at design time), the client
contract (`~/workspace/the-witness/client/` — Jak note: C
translation of the reference, tag `JAK/<build>`, same receiver, no
PC-side work), and the wire authority
(`~/workspace/programme-support/witness-protocol.md`). Paper only:
no code was written, nothing was built.

**State this design assumes** (from the audit; re-verified at
Phase 0, §2): the proper line is a gk-lite kernel + the game's own
GOAL compiled for ARMv6, hosted in the harness C process; the
ladder covers all of game.gd (5,590 forms, 311 gaps); the display
loop is *linked but never called*; no visible proper-line output
exists yet; everything since B58 is gate-tier pending the B68
hardware boot test. The harness line (Ghost's citro3d renderer,
real frame loop, walk mode) lives in the same host process and
remains the only Jak surface that has ever shown the game.

---

## 1. Where the client lives — C-side only, one cell, two stamp populations

**The client is a C module in the host process**
(`source/witness_jak.c` + the renamed reference header, §2.4),
beside `main.c`/`gklite.c` in the per-build tree. It is never
GOAL code, and no part of it is generated.

Why not GOAL-side:

- **The ladder regenerates the corpus.** GOAL sources are walked
  and recompiled by the patched goalc; stamps planted in GOAL
  would be edits to game code the compiler programme is still
  changing (311 gaps open), and every ladder rerun would have to
  re-prove them. The witness must live in code that is stable
  under the ladder.
- **GOAL "processes" are not OS threads.** The gk-lite scheduler
  runs GOAL processes cooperatively on the host thread. A stamp
  from GOAL would execute on the very thread whose stalls the
  witness exists to narrate — the narrator-dies-with-the-patient
  failure in a new costume (kit 1.3).
- **Sockets and threads are C-side facilities** in this tree
  (libctru); a GOAL-side stamp would need a foreign-function
  bridge per call site, adding work and state to the hot path
  the budget forbids (kit A2/A3).
- **Everything GOAL does is already mediated by C.** The host
  loads the CGOs, verifies the statics image, spawns processes,
  runs the scheduler, and (when it lands) calls into the display
  path. Every milestone worth stamping has a C-side site that
  already exists. GOAL-side *events* surface through the C host
  counters that mediate them (§5), not through GOAL stamps.

**One cell, two stamp populations.** The single host process
carries both Jak lines, so one snapshot cell serves both:

- **Kernel population (proper line) — stamps now** (§3.1): boot,
  GK init, statics verdict, CGO load brackets, boot verdict.
  This is where the programme's risk currently lives (the B68
  boot test's good/bad lines are kernel lines).
- **Frame population (harness line) — stamps now** (§3.2): the
  standard five engine waypoints + backend layer on the
  harness's real frame loop, exactly as the kit numbers them.
  The harness is a live, hardware-verdicted surface; it gets
  the full treatment immediately, not when the proper line
  catches up.
- **Proper-line frame population — sites reserved, armed later**
  (§8): when the display-loop call lands, the five engine
  waypoints map onto the proper frame path at the C choke
  points the host already owns. The cell, sampler, heartbeat,
  and network are already proven by then; arming is stamp
  placement only, under the kit's growth discipline (2.3).

The receiver treats every port alike because the numbering
means the same thing everywhere (kit 1.1); Jak's kernel stamps
take backend-layer ids and new ids append — existing ids never
change meaning.

---

## 2. Phase 0 — before any code (Jak readings)

- **0.1 RSF / exheader (HARD, verify — do not assume).** The
  lineage tree's `jak-178.rsf` already grants `soc:U`
  (ServiceAccessControl, verified in `spike2-b37`). Grok-era
  packaging may have regenerated the RSF or the exheader, so
  the adoption build's first act is to re-read the returned
  tree's RSF for `soc:U` **and** confirm the exheader still
  declares the 178 MB mode (APPMEMALLOC limit 186,646,528 B —
  return package §1.1). If either differs, the grant/mode fix
  goes in as its own named change, never silently inside the
  witness diff.
- **0.2 Tag and the CIA-major trap (HARD).** Tag is
  `JAK/<build>`. **Jak cannot source the tag from the CIA
  version the way JK does:** the audit verified that from B64
  the CIA major caps at 63 (B68 ships as 63.5.0), so the CIA
  field no longer equals the build number. The tag, the
  witness filename, and the on-screen/log build stamp all
  source from the **build stamp itself** — the single value
  that names the build's log file, status entry, and test
  card. The impl doc states the stamp's source line
  explicitly; a tag that disagrees with the card is a failed
  integration. (The handover's "new scheme before Build 127"
  deadline is a packaging problem, noted here because the tag
  design must not deepen it — sourcing from the build stamp
  survives any version-field scheme Nate later picks.)
- **0.3 Clock (HARD).** One clock, and it is **Jak's own
  instrument clock: `svcGetSystemTick()`** (268,123,480 Hz;
  ms = ticks / 268123.480). The harness's instruments already
  read it everywhere (`main.c`'s load/frame timing), so
  witness times cross-reference the Jak log exactly — the
  kit's rule is "the clock the port's other instruments
  already use," and for Jak that is *not* Sam's `osGetTime()`.
  The cell stores tick-derived ms from this clock only.
- **0.4 Copy the reference.** Start from
  `client/Witness_CTR.h` and
  `client/gfx_ctr_witness_block.inc.cpp`; rename the `Sam3DS`
  prefix. Inside the fence, the Jak glue to re-derive is:
  tag source (0.2), clock (0.3), GK/heartbeat counters (§5),
  core-grant probe (§4).
- **0.5 File paths.** SD root is `sdmc:/jak3ds/` (frozen).
  Witness file: `sdmc:/jak3ds/jak-<build>-witness.log`,
  beside the harness log (`jakp0-s2-log.txt`), per-line
  flushed, named from the same build stamp as the tag. The
  optional `witness.cfg` override lives in the same root and
  never appears in the normal setup path (§6).

---

## 3. Stamp map v1

### 3.1 Kernel population — the first stamps

In execution order. All are plain volatile stores from C code
that already runs at these points; none is in generated code.

| # | Stamp | Site (returned tree) | Why first |
|---|---|---|---|
| K1 | BOOT / header anchor | host `main` entry, before GK init | The sampler (§4) starts before the kernel does; a death inside GK init — the B68 test's named bad line is `GK BAD statics image` — must still be narrated and file-flushed. A witness that starts after init cannot see the failure the next boot test is *for*. |
| K2 | GK_INIT | the `gk_logf("GK init …")` site in `gklite.c` | The proper line's birth certificate: syms/funcs/types/statics/fixups are stamped here and mirrored as heartbeat counters (§5). |
| K3 | STATICS_VERDICT | the statics-image verification outcome in the kernel load path | Splits "kernel died validating the image" from "kernel died later" — the two halves of the B68 bad-line space. |
| K4/K5 | CGO brackets | entry/exit of the KERNEL.CGO and GAME.CGO loads | These **are** Jak's synchronous loads today (§5.2). Class 81 coverage from the first build. |
| K6 | BOOT_VERDICT | the site that prints `BOOT verdict=…` | The designed good line (`DISPLAY-LOOP-LINKED`, `dropped=0`) gets a stamp twin, so the file/stream record carries the verdict even if the harness log's tail is lost. |
| K7 | DISPLAY_CALL | *reserved* — placed when the display-loop call lands (§8) | The roadmap's step 3. Reserved now so its id is never reused; not stamped by any code that exists at B68. |

### 3.2 Frame population — harness line

The kit's standard map, unchanged: engine layer 1–5 (frame
begin → render start → render end → swap call → swap return)
on the harness frame loop; backend layer at the harness's real
choke points (frame open, per-draw submit, texture upload,
texcache/staging rewind, fence/sync wait in+out, frame close)
— named from the harness's actual functions at implementation
time; a choke point that doesn't exist is not invented.

### 3.3 Growth discipline

Per kit 2.3: when a verdict narrows a park to a segment, the
*next* build fills the segment — never a fix in the build that
indicts an occupant. The ladder's load path and the level
loader (§8) are the expected growth directions; ids append.

---

## 4. The sampler thread — Jak placement

- **Its own libctru thread** (kit 1.3, HARD). Not the loader
  thread: the harness's window loader thread **is joined
  across loads** — disqualified by the kit's first survival
  rule, and the return package's standing note. Not the
  log-writer thread either: it is the right *pattern* (see
  below) but the witness never shares a thread with another
  system, however idle that system looks.
- **Created before GK init and before the first load** —
  in fact the sampler starts immediately after the SD/file
  channel can be opened, ahead of K1's successors, so the
  entire kernel bring-up is inside its narration. Joined
  **only** on the voluntary-exit teardown path, stopped
  first (the proper line has clean EXITs on file — B40/B41
  hardware verdicts — so the END receipt has a proven route;
  the HOME-park branch remains untested, class 44, and the
  card says so).
- **Core: probe, never assume (HARD).** Jak's own history
  under this title: core 1 REFUSED, core 2 GRANTED (B26),
  proven via raw `svcCreateThread` with Result codes logged
  because libctru's `threadCreate` hides them — the
  log-writer thread's probe in `main.c` is the in-tree
  precedent and the sampler reuses its shape. Probe order
  2 → 1 → 0; the chosen core and every refusal Result print
  in the header line. **Re-probe on the returned tree**: the
  audit could not verify Grok-era exheader state, and the
  kit's rule is that an emulator's grant (Azahar granted
  core 1) proves nothing about hardware.
- **Contention, stated honestly:** core 2 may also host the
  log-writer thread. Both are near-idle (the sampler wakes
  every 250 ms; the log writer drains a ring), the sampler
  runs at the creating thread's priority per the kit, and
  the acceptance run (§9) includes the no-frame-time-delta
  check with both threads live. If a future verdict ever
  prices contention, the log writer is the one that moves —
  the sampler's placement is the kit's, not negotiable per
  build.
- Priority = creating thread's; stack 256 KiB; snapshot
  retries bounded (2); socket non-blocking; failed sends
  count only. Emission **only** from the sampler thread,
  through its own file handle and socket — never through
  `gk_logf` or the harness log funnel (kit 1.5).

---

## 5. Phase 2 — heartbeat and load coverage (not optional)

### 5.1 The heartbeat reads Jak's counters directly

The sampler reads these from host memory each sample —
read-only, lock-free, bypassing the stamp path (kit 2.1):

- **GK state:** the GK-init fields (syms/funcs/types/statics
  bytes/fixups) once init lands; thereafter the kernel's
  live counters — spawned-process count (`gk_spawn`'s
  recycling made this a real number in PROPER-2) and the
  scheduler-switch counter. A compiled-GOAL hang that
  freezes the frame path while the scheduler still switches
  is exactly the MOVE/STILL discrimination the heartbeat
  exists to make.
- **Load progress:** the harness loader's own progress
  struct (the `main.c` progress machinery that already
  tracks load phases) and CGO bracket state (§5.2).
- **Frame counters:** the harness renderer's frame/draw
  counters, for the frame population's FLOW reading.

Emitted as the paired heartbeat line with
`live=FLOW|LOAD|MOVE|STILL`, bracket state, and load
progress, under the kit's evidence rule: movement counts
only when it post-dates the stamp path's last progress.

### 5.2 Load brackets — Jak's loads are the CGO loads (for now)

Jak's frame loop is suspended by synchronous loads in two
places, and both get brackets at every entry point, with
stage lines via one helper site (kit 2.2):

1. **CGO loads** (KERNEL.CGO, GAME.CGO) — the proper line's
   whole "load" at B68. Bracket begin/end per CGO, stage
   lines at the load's own phase boundaries (read / fixups /
   statics verify — the phases K3 already splits).
2. **Harness level loads** — bracketed at the loader's entry
   points, stage lines from the loader's phase helper.

When DGO level loading lands on the proper line (roadmap
step 2), it enters through the same helper by construction —
the acceptance rule is the kit's: **no synchronous load in
the port is a stamp hole**, every second covered by a
bracket, a stage line, a hook pulse, or climbing heartbeat
counters. The B68-era boot is short; the rule is written
for the loads that are coming, because retrofitting
coverage after a nine-minute hole is how Sam got class 81.

---

## 6. Phase 3 — the network, with the receive counter built in from day one

All of the kit's Phase 3 HARD rules apply verbatim; the
Jak-specific readings:

- **3.1 socInit** runs on the sampler thread, once, at
  witness start, **for the witness only** (kit A6). Buffer
  kept for process life. Every failure degrades to the file
  channel and is reported in the stream-state line — never
  silent, never fatal. For most ports this is their first
  socket init; Jak's RSF already grants the service (§2.1),
  which makes discipline here *more* important, not less:
  nothing else in the tree may quietly start depending on
  the witness's init.
- **3.2 Retry ladder with named errnos** — socket creation
  is a bounded ladder on the sampler's cadence; every failed
  attempt emits its `W31NETERR`-shape line with step +
  errno. (M5B12's one-shot silence is the conviction; Jak
  does not re-live it.)
- **3.3 Stream defaults ON by construction** — socInit ok +
  socket open ⇒ stream on; no config presence, probe, or
  environment check may vote it off (class 82). The
  stream-state line states the state and, if off, the
  specific reason; "off despite socInit=ok" is impossible
  by construction, not by care.
- **3.4 Discovery over config, observable from the console —
  with the receive counter Sam and JK taught us to demand.**
  Beacon adoption exactly per the kit (bind 39731 at
  stream-up; drain ≤4 datagrams per sampler wake,
  non-blocking; adopt the beacon's source verbatim; back-
  channel datagrams are hints only; ~10 s of silence reverts
  to cfg/broadcast). Jak adds, from its **first** build, the
  instrumentation whose absence cost the other ports whole
  runs:
  - a **received-datagram census on every sample line**
    (`discrx=`-family counters, split by class: beacon /
    ack / mode / other) — Sam B35 proved a counted zero is a
    finding while an uncounted zero is a shrug, and JK's
    debut client shipped with **no receive counter at all**
    (convicted in its discovery audit). Jak never flies that
    blind.
  - a **receipt line per datagram class** (count + first
    tag), an explicit **adoption line** when the target is
    adopted and when it reverts, and the current target
    state carried on the sample lines (kit 3.4 HARD).
  - `witness.cfg` (`sdmc:/jak3ds/`, `ip=`/`port=`) is an
    optional override for exotic networks only — never
    required, never on a test card. Nate does not edit
    configs.
  - The known open wound is named, not hidden: **discovery
    adoption has never fired on hardware on any port**
    (Sam B34/B35 counted zero; JK likewise), with the
    surviving suspects off-console (PC egress interface,
    AP broadcast relay). Jak's client is built so that
    whichever way that resolves, Jak's first run *reads* it
    — and the app-side durable fix (unicast the beacon to
    the address the console's own stream reveals) is
    receiver work that neither blocks nor is blocked by
    this client.

---

## 7. The tiny-client budget — restated against Jak's memory map

Kit A1–A6 are the acceptance criteria; here they are priced
against Jak's actual map (178 MB mode, APPMEMALLOC limit
186,646,528 B):

| Item | Cost | Where it lives |
|---|---|---|
| Snapshot cell + 32-entry ring | ≈0.85 KB | C host memory (BSS/static) |
| Sampler scratch | ≈1.5 KB | C host memory |
| Sampler stack | 256 KiB reserved | libctru thread stack |
| soc context buffer | 1 MiB, process life | C host allocation at witness start |
| **Total (lines-only client)** | **≈1.3 MB, all one-time** | — |

Against the tightest measured point in the programme —
PROPER-1's `ee_headroom = 28,835,840` B with a fully loaded
village coexisting with the kernel — ≈1.3 MB is under 5% of
the *headroom*, and the B68 GAME image's growth (~45% over
the B58 era) is the reason the figure is stated against
headroom rather than against the 178 MB mode's gross size.

Three Jak-specific budget laws, beyond the kit's:

- **The GOAL heaps are never touched.** The gk-lite kernel's
  allocator is itself a gate-measured surface (kmalloc
  first-fit/coalesce values are PROPER-1 check values). The
  client allocates **nothing** from the kernel's heaps, the
  statics region (606,208 B at B68), or the types region —
  every witness byte is a C-host allocation, taken at
  witness start, before GK init where the item allows.
  A witness that perturbs the allocator it narrates is a
  class-64/66 instrumentation defect waiting for a name.
- **Zero per-frame allocation, zero frame-loop work beyond
  stamp stores** (kit A1/A2) — on the harness line this is
  the same rule Sam/JK ship; on the proper line it is what
  keeps the ladder's numbers comparable across builds.
- **Stripping is whole** (kit A4): `JAK_WITNESS` /
  `JAK_WITNESS_NET` compile-time gates, default ON in dev
  builds; gates-off leaves empty entry points and nothing
  else. No runtime cvars, no menus.

Frames are **not** in this budget or this design's first
build: stills/live view inherit kit Phase 4 whole when they
come (§8), including the +96,000 B live-view cap — priced
then, against the then-current headroom.

---

## 8. Sequencing — what rides, what waits

**Untouched by this design:**

- **The B68 hardware boot test.** It is a receipt *of Grok's
  tree as shipped*. No witness code rides it, and its result
  (good line / `GK BAD statics image` / freeze / crash)
  files against the unmodified build. The witness's first
  kernel stamps (K1–K6) are chosen precisely so the *next*
  boot test narrates what B68's cannot.
- **The colour build** (return package §8 step 6) remains
  the first code item on return — one variable per build is
  a standing red line, and the witness does not queue-jump
  it. Adoption is step 7 in that sequence: the build after
  the colour build is in flight or filed.

**The adoption build (first Ghost build carrying the
witness)** contains, complete: Phase 0 verifications (§2),
the cell + sampler (§4), stamp map v1 (§3 — kernel
population + harness frame population), heartbeat + brackets
(§5), and the network with every Phase 3 HARD rule including
the receive census (§6), behind the §7 gates. Lines only —
no frame sender. Its gate and first-hardware-run acceptance
are §9/§10.

**What waits, and for what:**

| Waits | For | Why |
|---|---|---|
| Proper-line engine waypoints 1–5 (K7 arming) | The display-loop call (roadmap step 3) | There is no proper frame loop to stamp until `play`/display runs; placing the sites is part of *that* build, with the cell/sampler already proven. |
| DGO level-load brackets on the proper line | Level loading (roadmap step 2) | The bracket helper (§5.2) lands with the adoption build; the DGO entry points adopt it when they exist. If step 2 lands before the adoption build, the helper ships with step 2 instead — the rule (no stamp hole) outranks the order. |
| Stills (§6 family) | Lines proven on hardware **and** discovery fired on hardware | Kit 4.3/4.5: frames are unicast-only in practice, and no port's adoption path has fired yet. Shipping a sender on an unfired path is the named failure. First still is channel-census-verified, per kit 4.3. |
| Live view (§7 family) | Stills proven | Kit Phase 4 ordering; video is a monitor, never evidence. |
| GOAL-side waypoint bridge | A verdict that needs in-GOAL resolution | Only under stamp-map growth discipline (§3.3), as C-mediated counters (§5.1) — never stamps in generated code (§1). |
| Gap-retry / ladder work | — | Independent lane; the witness neither helps nor hinders it, except that K4/K5 brackets make future ladder-adjacent *runtime* loads narratable. (The audit's housekeeping item — committing Grok's 14-line ladder edit — is a provenance task, not a witness dependency.) |

---

## 9. The gate — what it certifies for Jak

Jak's qemu hostgate earned real trust on the kernel line
(PROPER-1 matched hardware value-for-value), so Jak's gate
certifies **more of the file channel** than most: hostgate
ALL-PASS shape preserved (23 W64 + A8 at B68) with the
witness gates ON, plus — file channel end-to-end: header
line with probed core (the *emulator's* grant), K1–K6
stamping in order, CGO brackets opening/closing, heartbeat
discriminating FLOW/LOAD/STILL through the boot, `W31END`
on a clean gate exit, and the gates-off build linking with
empty entry points.

It certifies **nothing** about: stream-on (emulated soc:U
cannot fail the hardware way), the core grant (emulator
granted the core hardware refuses), discovery adoption
(the sandbox is not Nate's LAN), any timing number, and —
Jak-specific — **memory residency**: qemu models neither
the 178 MB mode's limits nor the GAME image's footprint,
which is the B68 boot test's whole open question. The test
card states this in the kit's words: a green gate certifies
the file channel and the code's shape; the stream,
discovery, and every timing/residency claim are certified
by the first hardware run or not at all.

---

## 10. First hardware run — reading list (Jak edition)

Read against this list, in order (kit Phase 6, adapted):

1. **Header line:** tag `JAK/<build>` matching the card's
   build stamp (not the CIA's 63.x field, §2.2); chosen
   core printed — expect the probed core 2, with any core-1
   refusal Result named.
2. **Stream-state line:** `stream=on`, `socInit=ok`; any
   `W31NETERR` lines name step + errno (the ladder working
   is a pass; silence is not).
3. **Discovery receipt:** `discrx=` counters moving, the
   adoption line present, sample lines showing the adopted
   target. A counted zero is filed as the cross-port
   discovery defect with Jak's evidence attached — not as a
   Jak shrug.
4. **Net counters:** sent climbing; early association
   failures in the counter are normal. App shows `JAK/…`
   live; file and stream cross-check by sequence.
5. **Kernel narration:** K2's GK-init stamp and the
   heartbeat's GK counters agree with the log's GK init
   line (syms/funcs/statics/fixups); K3 splits any statics
   failure from a later death.
6. **Brackets:** KERNEL.CGO and GAME.CGO bracket pairs
   closed, stage lines present, heartbeat reading
   `live=LOAD` through them — no CRASHED call on a healthy
   boot (the B32 test, Jak form).
7. **Boot verdict in both channels:** K6's stamp and the
   `BOOT verdict=` line read together; harness menu/walk
   flow reading `live=FLOW` with dwell ~0.
8. **Exit:** voluntary exit produces the END line with
   final sequence + net counters (route proven B40/B41);
   the HOME-park branch is named untested on the card.
9. **Nate's verdict tap** in the app — the human receipt
   that files the run.

---

## 11. Build-ready first integration step

One step, end-to-end, in the adoption build (§8). Each item
is checkable; the step is done when its gate and acceptance
both read green.

1. **Verify Phase 0 on the returned tree:** RSF grants
   `soc:U`; exheader declares the 178 MB mode; record both
   in the build's worklog. Any miss is its own named change
   first (§2.1).
2. **Land the module:** copy `client/Witness_CTR.h` +
   `client/gfx_ctr_witness_block.inc.cpp` into the build
   tree's `source/` as the Jak witness module; rename the
   `Sam3DS` prefix; fill the fence with Jak glue only —
   tag from the build stamp (§2.2), `svcGetSystemTick`
   clock (§2.3), core probe (§4), GK counters (§5.1).
   Gates `JAK_WITNESS` / `JAK_WITNESS_NET`, default ON.
3. **Place stamp map v1:** K1–K6 at their §3.1 sites;
   harness engine 1–5 + backend layer at the harness's real
   choke points (§3.2). Stamps are unconditional volatile
   stores; nothing else in engine or kernel code changes.
4. **Start the sampler** per §4: own thread, created after
   the file channel opens and **before GK init**; core
   probe 2 → 1 → 0 with Results logged; header +
   stream-state lines first out.
5. **Wire the heartbeat + brackets:** §5.1 counter reads
   (GK fields, spawn/scheduler counters, loader progress,
   frame counters); §5.2 brackets via the single stage
   helper at both CGO loads and the harness loader entries.
6. **Wire the network** per §6: socInit on the sampler
   thread; retry ladder with named errnos; stream ON by
   construction; discovery drain with the receive census,
   per-class receipts, and adoption/revert lines from the
   first boot; `witness.cfg` override read if present,
   never required.
7. **Gate:** hostgate ALL-PASS shape preserved with gates
   ON; file channel certified per §9 (header, stamps,
   brackets, heartbeat discrimination, END on gate exit);
   gates-off build links and boots with empty entry
   points. Gate limits written on the build doc (§9).
8. **Card:** the adoption build ships with a test card
   whose acceptance is §10's reading list verbatim, the
   Witness app asked for before launch, and the Ghost
   Packet + SD witness file as the return. One variable:
   this build changes nothing but the witness.

*End of design. Prepared Dec 7, 2026 — paper only, against
the returned B68 tree as audited. When the adoption build
ships, this document's §11 is its brief; any hardware lesson
the debut teaches gets written back into the kit, per the
kit's own closing rule.*

---

## Implementation status (Dec 7, 2026 — appended by the impl lane)

**Implemented, host-verified, staged — not yet landed.**
The §11 module exists as `phase1/witness-impl/witness_jak.h`
+ `witness_jak.c`, with the landing procedure in
`phase1/witness-impl/INTEGRATION.md`. It implements §11
exactly: C-side only (never GOAL), the snapshot cell + 32-entry
transition ring, kernel stamps K1–K6 at their §3.1 sites
(K7 DISPLAY_CALL reserved, unstamped), the sampler on its own
thread created before GK init, the core probe 2 → 1 → 0 by
raw `svcCreateThread` with refusal Results recorded (the
tree's own throwaway-create probe shape — see the defect note
below), `svcGetSystemTick()` as the only clock, tag
`JAK/<build>` from the build stamp passed by `main`
(`BUILD_NUM`, never the CIA's 63.x field), heartbeat with
`live=FLOW|LOAD|MOVE|STILL` reading the GK counters through
`gklite.h`'s exported accessors, CGO + harness load brackets
with stage lines through the `loadProgress` helper, the
socket retry ladder with named errnos, stream ON by
construction, beacon discovery, and the receive census
(`discrx=` split beacon/ack/mode/other + per-class first
receipts + adoption/revert lines) from day one. Gates
`JAK_WITNESS` / `JAK_WITNESS_NET`, default ON; gates-off
leaves empty entry points. Budget as §7: cell ≈1.5 KB C
static, sampler stack 256 KiB, soc buffer 1 MiB, all C-host,
nothing from the GOAL heaps.

**Phase 0 (§11 item 1), the parts readable without building:**
RSF `soc:U` VERIFIED in the returned tree's
`spike2-b68/jak-178.rsf` (ServiceAccessControl, line 244 as
read). The 178 MB mode rides the frozen `jak-178.rsf` + the
runtime heap pin (`main.c`'s HEAPGRANT line); the exheader
parse-back is part of the adoption build's own gate and was
not re-run here (see the block below).

**Host verification (this lane's gates — the file-channel
gate of §9 in host form; harness in
`phase1/witness-impl/hosttest/`):** the module compiled
against a stub `3ds.h` (pthreads + monotonic clock) and was
driven through a scripted boot — K1, a KERNEL.CGO bracket
with stage + progress, K2 with the B68 GK values, K3, K6,
a flowing frame run, a MOVE window, a STILL window, clean
shutdown. Results, all PASS:

- Header: `W31HEAD … core=2`, tag `JAK/69` from the stamp.
- Core-refusal run (stub refuses core 2): header reads
  `core=1` with the refusal Result recorded verbatim —
  the 2 → 1 → 0 probe works and names its refusals.
- Brackets: `W31LOAD begin/stage/end` for KERNEL.CGO, stage
  lines from the progress helper, heartbeat reading
  `live=LOAD` throughout the bracket.
- Heartbeat discrimination in one run: `live=FLOW` while
  frames stamped, `live=MOVE` when frames stopped but
  `gk_switches()` kept advancing, `live=STILL` when both
  stopped; GK payload in the sample lines reads back
  exactly what K2 stamped (syms=4570 funcs=3999 types=509
  statics=563004 fixups=11496, verdict=DISPLAY-LOOP-LINKED,
  statics_ok=1); ring dump fired once at 2 s of stillness.
- Discovery census: real UDP is unavailable in this sandbox
  (sends fail EPERM, even loopback — the witness's own sends
  were counted and named by its `W31NETERR` line, as
  designed), so the drain was exercised through link-time
  `recvfrom` interposition feeding scripted beacons:
  `W31DISC first class=beacon` + `adopt` lines printed,
  census counting (`discrx=6 (b6 …)`). The 10 s revert path
  is code-reviewed only. On an unrestricted host the same
  harness covers the path over a real socket (the test's
  live beacon thread).
- Gates-off build (`JAK_WITNESS=0`) links, runs, and creates
  no witness file; NET-off build emits the compiled-out
  `W31NET` line. Both as §7 requires.

**Defect found and fixed during verification:** the first
cut created the sampler thread itself as the probe — the
sampler could read the core/Result globals before the
creating thread stored them, and the host header duly
printed `core=-1` on a healthy start. Fixed by adopting the
tree's own precedent in full: a throwaway-create probe per
core completes before the sampler exists, so every header
field is final before the sampler reads it. (Filed here
because it is exactly the §10 item-1 failure — a header that
disagrees with reality — caught by the gate instead of by
Nate.)

**BLOCKED — landing and the in-tree gates.** The returned
tree (the local `returned/` clone of `proper-handover`)
failed an execution-risk check on this lane's arrival:
its content can run code during ordinary processing, so
nothing in it was run, built, edited, or git-operated —
it was read as plain text only, which is how every site in
INTEGRATION.md was grounded. Consequently:

- The module is **not landed** in a `spike2-b69` tree, and
  no branch was created. Landing is the mechanical procedure
  in INTEGRATION.md (copy two files, twelve anchored call
  sites, no Makefile edit) and waits on Nate's explicit
  go-ahead for work inside the returned tree.
- The §9/§11-item-7 gates that live in the tree — the qemu
  hostgate ALL-PASS shape (23 W64 + A8) with gates ON, the
  gate run's own file-channel certification, the gates-off
  boot, the `nm` drift check and CIA parse-back — are
  **not run** and are listed on the adoption build's gate
  list in INTEGRATION.md §4. What this lane certifies is
  the module's host behaviour only; per §9, a green gate
  of any kind certifies nothing about stream-on, the core
  grant, discovery adoption, timing, or residency.
- No CIA was assembled or delivered (per instructions and
  per §8: the B68 boot test and the colour build stay
  untouched; this is one variable in its own build).

**Which build it rides:** the adoption build of §8 — the
first Ghost Jak build after the colour build, tree
`spike2-b69` from `spike2-b68`, BUILD_NUM 69. Its test
card's acceptance is §10's reading list, which its first
hardware run must produce, in order:

1. Header: tag `JAK/69` matching the card's build stamp (not
   the CIA 63.x field); chosen core printed — expect probed
   core 2, any core-1 refusal Result named.
2. Stream-state: `stream=on`, `socInit=ok`; any `W31NETERR`
   lines name step + errno (the ladder working is a pass;
   silence is not).
3. Discovery receipt: `discrx=` counters moving, the
   adoption line present, sample lines showing the adopted
   target. A counted zero files as the cross-port discovery
   defect with Jak's evidence attached.
4. Net counters: sent climbing; app shows `JAK/69` live;
   file and stream cross-check by sequence.
5. Kernel narration: K2's GK-init stamp and the heartbeat's
   GK counters agree with the log's GK init line; K3 splits
   any statics failure from a later death.
6. Brackets: KERNEL.CGO and GAME.CGO pairs closed, stage
   lines present, heartbeat `live=LOAD` through them — no
   CRASHED call on a healthy boot.
7. Boot verdict in both channels: K6's stamp and the
   `BOOT verdict=` line read together; harness menu/walk
   reading `live=FLOW` with dwell ~0.
8. Exit: voluntary exit produces `W31END` with final
   sequence + net counters; the HOME-park branch is named
   untested on the card.
9. Nate's verdict tap in the app.
