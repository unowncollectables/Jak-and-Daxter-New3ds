# Build 26 worklog — affinity evidence, probe-in-level, spike phase tags

Base: the Build 25 tree, copied whole to `phase1/spike2-b26/`.
Frozen identity carries (0x0004000004A4D000 / CTR-P-JAK1, version
26.0.0, data root `sdmc:/jak3ds/`). Build 25's two proven items are
untouched: the command-buffer raise (B25's worst frame 66,146 words
ran at 6.3% of the 1M cap, splits 0) and prefetch v2 (GEOMISS 11.6%
strict vs 35.1% loose). No skinning code changes this build.

## 1. AFFINITY, round 3 — evidence first, placement second

**Ground (B25 verdict):** the RSF mask change LANDED in the shipped
CIA (exheader byte diff vs B24: AffinityMask 0x34→0x3c, cores 1+2
declared) yet `threadCreate(core 1)` still returned NULL and the
loader fell back (`thread_core=-2`). The B24 mechanism ("mask 1
confines the process") is falsified as the complete explanation:
the declared mask is no longer the open variable. What nobody has
measured is what the kernel actually GRANTS this title under its
exheader (SystemModeExt 178 MB mode carries core reservations), so
Build 26 stops editing masks and reads the grant back.

**The probe** (`affinityProbe()`, runs once at boot, before the
window system exists):

- Declared mirrors in code (`AFF_DECLARED_MASK 3`,
  `AFF_CORE2_ACCESS 1`) restate what jak-178.rsf declares, so the
  log line is self-contained. The RSF itself is UNCHANGED in B26 —
  verified at package time: the B26 exheader's affinity byte
  (offset 0x20E) is 0x3c, identical to B25; the only exheader diffs
  vs B25 are size/hash churn.
- `svcGetProcessAffinityMask` readback: the granted mask bytes and
  the call's Result, printed next to the declared mask.
- `svcGetProcessIdealProcessor` readback.
- Raw `svcCreateThread` attempts on cores 1 and 2 (bypassing
  libctru's threadCreate, whose NULL return conflates every failure
  mode): each attempt's Result is logged as GRANTED/REFUSED with the
  code. Probe threads do nothing but exit; each is waited on with a
  bounded 200 ms sync so a granted-but-unschedulable core cannot
  hang the boot.
- Verdict line: `AFFINITY verdict loader_core=%d` — the first core
  (1, then 2) the kernel actually granted, or −1.

**Placement, designed to both outcomes:**

- If a non-zero core is grantable, `geoWindowOpen` creates the
  loader thread on it (the harness's own threadCreate, unchanged)
  and the WINDOW line reports the real core in `thread_core=`.
- If none is grantable, the loader stays on the fallback branch
  (`thread_core=-2`) AND the design changes around that fact
  instead of pretending otherwise: `win_sliced_reads` engages —
  every payload read is sliced into ≤64 KiB chunks with a
  `svcSleepThread(0)` yield between slices, so the co-resident
  loader can never monopolise core 0 for a whole bundle read. The
  read-ahead budget is re-stated in the log at window open: horizon
  (4..8 s) and install-cap tiers (256 KiB..2 MiB) are unchanged —
  they are denominated in seconds and bytes, not in core-time —
  but the WINDOW line gains `sliced=%d` so every later read of the
  log knows which regime produced its numbers.

Which branch B26 flies is decided by the hardware log, not by this
worklog: the code supports both and logs which.

## 2. TEXPROBE-IN-LEVEL — the probe moves into the flight renderer

**Ground (B25 verdict):** the boot-stage probe executed perfectly —
16/16 census declared==passed, 1,563 present frames — and displayed
NOTHING, not even the untextured magenta backdrop. Textures,
converter and upload are acquitted; the failure is frame-level, in
the first-presenter slot the dedicated stage occupied. The fix
shape the verdict named: draw the panels through the renderer that
provably presents — the flight renderer — inside a real level.

**Design:**

- `probeStage()` becomes `probeLoad()`: identical bundle parse and
  census lines (the census is the contract; it does not change),
  but no present loop. Textures and the panel VBO stay resident.
- In `flightLoop`, when the flying level is lavatube (the level
  whose colour symptoms are on record) and the probe loaded, the
  overlay is armed for the first 10,000 ms of flight or until KEY_A.
  Each frame, after `sceneRender` and before `cmdbufFrameDone`
  (inside the cmdbuf gauge, so the overlay's words are counted),
  `probeDrawOverlay()` draws the same 16 panels with B25's exact
  recipe minus the three things the flight frame already owns:
  FrameBegin, the clear, and DrawOn.
- Two deliberate deviations from the B25 stage, both forced by
  sharing a frame: (a) the magenta backdrop quad shrinks from
  full-screen to the grid rect (72,56)-(328,184) so the flight
  stays visible around the panels — the backdrop is the grid's
  backing, not a screen takeover; (b) on window end the overlay
  invalidates the renderer's cached state (`bound_tex_id = -2`,
  `applied_state = 0xFFFFFFFF`) so the next scene frame re-binds
  its texture and re-applies its state instead of trusting values
  the probe overwrote, then releases the probe's GPU objects.
- The bottom screen names the panels as before: a numbered map
  (matching `texprobe-map.txt` / the reference decode PNG in the
  B25 worklog), printed at first draw and re-printed after every
  `printStats` while the overlay is up (printStats owns the
  console from row 0 and would otherwise erase it).
- Window end is logged flushed: `TEXPROBE flight done frames=%d
  reason=key|timeout`.

Nate's one photo of the panels over the flight is the colour
investigation's separator (encoder vs decoder vs format-flag vs
colour-space), judged against the two symptoms his B25 video
already split: black = absent sampling, rainbow = sampled noise.

## 3. SPIKE PERIODICITY — phase tags, attribution only

**Ground (B25 verdict):** nine SPIKE lines on an exact 420-frame
grid; the three largest (805.63 / 785.53 / 768.75 ms at frames
420 / 840 / 1260) carry ZERO window/install/cell activity — the
window is acquitted and the mechanism is unconvicted. Candidates
the verdict names: bench bookkeeping, log flush, texcache
housekeeping — none of which the old line measured.

**The tags** (appended to every SPIKE line):

- `ph_win` / `ph_render`: live timers around `geoWindowUpdate`
  and around the FrameBegin..FrameEnd span of the spike frame
  itself.
- `ph_stats_prev` + `stats_fired`: the PREVIOUS interval's
  printStats cost, banked. The sampling point matters: STATS are
  printed mid-frame, so work the print itself triggers (stdio
  buffer flush to SD) lands AFTER the call returns — inside the
  next interval, invisible to any same-frame timer. Banking the
  cost and charging it to the interval that actually contains the
  tail is what lets a flush convict or clear itself.
- `ph_spikewrite_prev`: the same banking for the SPIKE line's own
  write+fflush — the harness's other periodic SD writer.
- `logbuf_pos`: cumulative log bytes mod 32,768. B25's flight
  wrote ~190 KB of STAT text through a 32 KB stdio buffer (~6
  wraps); a flush-boundary spike shows `logbuf_pos` hugging a
  wrap at spike frames, a bookkeeping spike does not.
- `ph_tail`: the residual (interval − render − win − stats −
  spike-write, clamped ≥ 0) — whatever is left is the unmeasured
  remainder, sized honestly instead of hidden.

No fix is attempted: the tags attribute first, per the scope. If
they convict something cheap, that is a Build 27 line.

## Package + verification

- `make` clean (only pre-existing warnings); `patch_linear_heap`
  applied (32→48 MiB; CIA ELF heap words verified 25,165,824 /
  50,331,648).
- CIA parse: TMD title 0x0004000004a4d000, version 26624 =
  **26.0.0**; ExeFS icon 14,016 B, byte-identical to `jak.icn`;
  new log strings present in the ELF (`AFFINITY verdict`,
  `TEXPROBE flight showing`, `ph_stats_prev`,
  `WINDOW shared-core placement`, `sliced=%d`).
- SD package: `builds/jakp0-build26-sdcard.zip` (59,154,025 B).
  CRC diff vs the B25 zip: 46 entries each; after name
  normalization 43 byte-identical, the ONLY content change is
  `jak3ds/config.txt` (header line: "JakP0 Build 26 config"), and
  the CIA/.3dsx carry the new build names. All bundles and
  `probe.j3dt` are byte-identical to B25's package.
- Azahar smoke: see the status file (the VM has starved the last
  three smokes; hardware is the verdict either way).

## Carried open

- Village1's cast = sub_bucket's second data set (B26 card);
  foliage eyes still open since B23.
- Citadel CAST 14/14 / Village2 CAST 9/9 regression — no B25 data
  exists; the B26 card collects both in passing.
- Class 42 (texture colour): the probe photo is the separator.
- Class 44 parked-exit branch: still unexercised by design.
- The Jak Phase 0 gate decision remains Nate's, no clock.
