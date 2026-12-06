# Build 28 worklog — vrun coalescing + the stats-print fix

Base: the Build 27 tree, copied whole to `phase1/spike2-b28/`.
Evidence: `phase1/hardware-verdict-build5.md` (Build 27
section). Frozen identity carries (0x0004000004A4D000 /
CTR-P-JAK1, version 28.0.0, data root `sdmc:/jak3ds/`).
B27's set is untouched except where this build's two items
require it: VIS defaults (vis=1 + cull=1/cell=100), the
affinity probe + core-2 loader, prefetch v2, the
command-buffer raise, TEXPROBE-in-level, spike phase tags.

B27's hardware result, restated: VIS culling beat its
prediction on lavatube (drawn 168,784 tris = 15.5% vs
21.8% predicted; cell-only drew 281,504) but total_AVG
rose 32.19 → 39.86 ms — submissions went 536 → 2,622 per
frame (dense openings ~6,650) and the cmdbuf peak hit
361,904 words. The verdict named the fix: frame-time
coalescing of adjacent vruns. The stats print was
convicted in B26 and confirmed in B27 at both magnitudes
(routine 46–57 ms spikes with ph_stats_prev ≈ the excess;
frames 810/2040 at 719/752 ms with ph_stats_prev 703/714).

## 1. COALESCING — design

In `sceneRender`'s composition branch (the only place
vruns are submitted), the per-vrun `C3D_DrawElements` is
replaced by a pending-range accumulator:

- The walk is B27's, unchanged: vruns in list order, the
  same two gates (hoisted cell verdict, sphere verdict).
  A vrun that fails a gate flushes the pending range and
  is skipped, exactly as B27 skipped it.
- A passing vrun EXTENDS the pending range iff it shares
  the pending draw state — same `tex_id` AND same `flags`
  (the only per-draw state the loop sets, via
  `bindDrawTexture` / `applyDrawState`) — AND starts
  exactly where the pending range ends
  (`vr->index_start == coal_start + coal_count`; vruns
  tile the chunk's index buffer contiguously in list
  order, so this is the common case within a draw).
- Anything else flushes the pending range as ONE
  `C3D_DrawElements` and starts a new one. The pending
  range never crosses a chunk boundary (the vertex
  buffer is per-chunk; the accumulator is reset by the
  chunk loop, with a final flush per chunk).
- Structural, not tuned: the rule is per-range and
  level-blind. Citadel — whose pair doesn't exist yet
  and whose predicted load is the worst (~6,252
  submissions/frame) — is handled by the same code path
  as lavatube; the host run below shows it merging
  hardest there (12.48×).

Accounting: `cull_stat_tris` increments per passing vrun
as before (the drawn set is unchanged, so drawn_tris_avg
is directly comparable to B27's). `cull_stat_draws` now
increments per SUBMISSION, so drawn_draws_avg reads the
merge on the card's existing metric. New counters
`coal_vruns_in` / `coal_subs_out` (composition arm only,
reset per level visit in `unloadLevel`) feed a new
COALESCE line in every STAT/FINAL block while nonzero:
`COALESCE vruns_in=%llu submissions=%llu merge=%.2f`.

Two behaviour notes, stated plainly:

- `bindDrawTexture` is now called per submission, not
  per vrun. On the texcache path it re-resolves per call,
  so coalescing also removes ~2,000 redundant re-resolves
  per frame on lavatube; the texture bound at each merged
  draw is the run's shared tex_id — the same texture B27
  had bound for every constituent vrun.
- `applyDrawState` is called at every flush; its internal
  masked-key cache (flags & 0xFF07) makes repeats no-ops,
  so the GPU state sequence at each submission equals
  B27's state at the corresponding vrun.

## 2. Host proof — the drawn set is B27's, exactly

`phase1/spike2-b28/host_coal.cpp` (derived from the VIS
lane's `vis_proto.cpp`: same bundle parser, partitions,
cameras, and BOTH gate) runs the merge rule over each
frame's visible vrun list and proves, per chunk-frame:

1. **Partition** — the merged ranges consume the visible
   vrun list in order, whole vruns only, no gaps or
   overlaps; every vrun inside a range shares the range's
   (tex_id, flags) key and is index-contiguous with its
   neighbour; each range's extent equals the sum of its
   vruns.
2. **Drawn-set equality** — merged index total == visible
   vrun index total == the frame's BOTH tri count.
3. **Maximality** — no two consecutive merged ranges are
   themselves mergeable (same key AND contiguous): the
   pass merges everything the rule allows.

Run against the shipped B27 bundles (the B28 package's
bundles are byte-identical). The B27 columns reproduce
the VIS spec §6 table exactly (drawn shares
45.4 / 59.2 / 76.2 / 21.8%, vrun counts
5,512 / 4,341 / 8,514 / 16,309, submissions
2,147 / 2,260 / 6,252 / 3,804):

| level (camera) | B27 subs/frame | B28 subs/frame | merge | drawn tris/frame |
|---|---|---|---|---|
| village1 (tour) | 2,147 | **353** | 6.08× | 231,088 |
| village2 (orbit) | 2,260 | **526** | 4.30× | 349,672 |
| citadel (orbit) | 6,252 | **501** | 12.48× | 508,170 |
| lavatube (tiled, far 600) | 3,804 | **567** | 6.71× | 237,632 |

**PROOF: 101,550 chunk-frames checked, 0 violations —
PASS on all four levels.** Every level's coalesced
submission rate lands in the hundreds, citadel included.

(Hardware caveat, as with B27's prototype: the prototype
cameras are the harness's own for the tour/orbits, but
lavatube's hardware flight follows the window route, not
the prototype orbit — B27 hardware drew 168,784 tris at
2,622 draws where the prototype said 237,632 at 3,804.
The proof's claim is per-camera exactness of the merge,
not a hardware frame-time prediction; the card judges
lavatube against B27's hardware FINALs.)

## 3. STATS-PRINT FIX — the log writer thread

Mechanism (from the verdicts): printStats runs after the
frame-timing snapshot, so its cost is charged to the
next frame. Its log output fputs'es into the 32 KB stdio
buffer; when a STAT block pushes the buffer over a
rollover, stdio performs a physical FatFs write on the
render thread, mid-printStats. That write is the spike.

Design (all in main.c, around `logLine`):

- **Ring + writer thread.** Flight-regime `logLine()`
  copies the line into a 64 KiB power-of-two ring
  (mutex-guarded memcpy, nothing else) and returns. A
  writer thread — created once at boot, right after the
  affinity probe, on the probe's grantable core (core 2
  on hardware) at the loader's priority (0x30; its duty
  cycle is ~4 KB per STAT window, and the proven
  priority on the proven core avoids a new kernel
  question) — polls the ring on a 2 ms sleep, drains in
  ≤4 KiB batches, and fflushes after every batch. The
  render thread performs no stdio and no SD write for
  log output in flight.
- **Two locks, never nested.** `log_ring_lock` guards
  the ring + counters (held for a memcpy);
  `log_file_lock` guards `logFile` (held for one write
  batch). Producers wait on an SD write only at the
  deliberate sync points below.
- **The deliberate sync points keep B22's semantics.**
  `logFlush()` replaces the flight loop's raw
  `fflush(logFile)` calls (FRAME brackets ×3, SPIKE,
  TEXPROBE ×2, window drain, probe-load census): it
  waits — bounded at 1 s — until the writer has written
  and flushed every byte handed in so far, then flushes
  stdio. Those points are rare and already paid for
  their flush in B27 (the SPIKE line's cost is still
  banked into ph_spikewrite_prev and reported).
- **Load / FINAL regime is unchanged in semantics.**
  With `log_flush_load` set (loads, and printStats'
  FINAL block), `logLine` still puts the line on the
  card before returning — one ordering guard added: it
  first syncs the ring past everything queued before
  the line, so a FINAL can never overtake its own
  flight's STAT lines in the file.
- **Exit.** `logWriterStop()` (called after the
  selector loop, before the TEARDOWN block) sets the
  stop flag; the writer drains the ring empty and
  exits; main joins it (2 s bound) before the teardown
  writes its own direct lines. EXIT clean remains the
  last bytes before fclose, as B23 established.

**Flush policy vs class 67 (a crash must not lose the
record), stated explicitly:** in flight, the writer
drains on a 2 ms poll and flushes per batch, so a hard
crash loses at most the ring residue — under a second
of lines at flight logging rates (~2.5 KB per STAT
window against a 64 KiB ring) — strictly less than
B27's up-to-32 KB unflushed stdio tail. Loads keep
per-line durability (unchanged). The FRAME brackets
(frames 0–10, the B24 crash-localisation tool) keep
their flush-before-continuing guarantee through
`logFlush()`. Overflow drops whole lines only (never
torn), counts them, and the writer reports the loss
in-band on its next batch and at stop
(`LOGWRITER dropped ...` / the stop summary) — at
flight rates a drop means the writer was wedged for
~25 STAT blocks, and the report says so in the log
itself. Sync timeouts are counted and reported the
same way.

**Fallback.** No grantable core, or a failed
threadCreate: the writer stays off, the boot log says
so (`LOGWRITER off ... -- Build 27 discipline`), and
every path degrades to B27's buffered stdio — now
under the file lock (in B27 the render thread and the
window loader thread, which logs its drain line,
fputs'ed concurrently with no lock; the race is gone
in both modes).

Boot receipt: `LOGWRITER on core=%d ring=64 KiB ...`
is the writer's first ring line, so every B28 log
self-describes the regime it ran under. The SPIKE
line's `logbuf_pos` tag keeps its meaning (bytes handed
to the log mod 32768 — the writer is the only flight
fputs'er, so its stdio position tracks the same
counter), and `ph_stats_prev` remains the instrument:
post-fix it measures printStats' formatting + console
cost only, and the card reads its collapse as the
fix's verdict.

## 4. Deltas vs B27 (complete list)

1. Composition arm submits coalesced ranges (above);
   `drawn_draws_avg` semantics change from vruns to
   submissions — deliberate, and the COALESCE line
   carries the vrun denominator so B27 comparisons
   stay arithmetic.
2. New log lines: `LOGWRITER on/off ...` at boot,
   `COALESCE ...` in STAT/FINAL blocks, and the
   conditional `LOGWRITER dropped/stop` reports
   (absent on a clean run). No existing line's format
   changed.
3. Flight-regime logging moves to the writer thread
   (above). All other log call sites are byte-identical
   except the seven raw `fflush(logFile)` evidence
   points, which now call `logFlush()`.
4. `host_coal.cpp` (host proof tool) added to the
   tree; `azahar-run/azahar-b28.sh` carried from B27's.
5. BUILD_NUM 28; build-cia.sh / Makefile description
   follow. Bundles, textures, mercs, clips, probe.j3dt:
   byte-identical to B27's package.

## 5. Package + verification

- `make` clean (only the pre-existing strncpy and
  GNU-stack warnings; no new warnings from the
  coalescing or writer code); `patch_linear_heap`
  applied (32→48 MiB).
- CIA parse-back (parser calibrated on B27's CIA,
  reproducing its known values first): TMD title
  0x0004000004A4D000, version 28672 = **28.0.0**;
  ExeFS icon byte-identical to `jak.icn`. New log
  strings present in the ELF (`LOGWRITER on core=%d`,
  `COALESCE vruns_in=`).
- SD package: `builds/jakp0-build28-sdcard.zip`
  (59,717,515 B). CRC diff vs the B27 zip: 46 entries
  each; the ONLY changes are the CIA, the .3dsx and
  `jak3ds/config.txt` (header + a Build 28 note; the
  file still carries neither knob).
- Azahar smoke: see the status file (the VM has
  starved the recent smokes; hardware is the verdict
  either way — and the writer's core placement is a
  hardware question by construction, the B26 lesson).

## Carried open

- The texture-colour question (class 42, Jak cell)
  stays open on B23–B25 evidence; TEXPROBE rides
  lavatube's opening again on the B28 card — the
  photo is still the missing reading.
- The streaming scope's proof 1 (lavatube texture
  streaming, `phase1/streaming-scope.md`) was queued
  behind B27's verdict; B28's slot went to the
  verdict's own named fixes (coalescing + stats), so
  proof 1 remains the next Jak lane after B28's
  verdict.
- Village1's skinning second data set and the
  foliage eyes ride the B28 card's village flights.
- Class-44 parked exit: still unexercised by design.
