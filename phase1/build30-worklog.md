# Build 30 worklog — swept landing, bucket stage out, streaming proof 1, TEXPROBE-SELFLOG

Tree: `phase1/spike2-b30/` (full copy of spike2-b29;
build outputs and azahar-run removed, then rebuilt).
Identity frozen as ever: title 0x0004000004A4D000,
CTR-P-JAK1, CIA version 30.0.0. B29's proven set is
carried unchanged: VIS, vrun coalescing, core-2 loader
+ stats writer, affinity, prefetch v2, cmdbuf raise,
walk mode, TEXPROBE-in-level.

The three items are the B29 hardware verdict's own
(phase1/hardware-verdict-build5.md, Build 29 section);
Item 4 is Nate's scope addition of Dec 4, 2026
(texture colour correctness is the Jak priority; the
probe photo failed to materialise across four runs,
so the photo dependency is removed).

## 1. Item 1 — walk landing is SWEPT

B29 trace (verdict): an airborne descent at the west
channel crossed the sampler's own reported support
(−0.32) without landing and fell to the respawn at
−40.12. The grounded rule was never breached (zero
fall-throughs in 725 trace lines) — the gap was
landing detection during airborne descent: B29 tested
only the frame's endpoint (support queried at the
endpoint XZ with the post-step height; land iff the
feet are already at it).

B30's rule (walkUpdate airborne branch, main.c): a
union of three tests, in priority order —

1. **swept (endpoint XZ)**: support under the endpoint
   XZ queried with the frame-START height as reference;
   landable iff it lies inside this frame's vertical
   travel (at/above the endpoint feet −0.02 tolerance,
   at/below the frame-start feet +0.02);
2. **swept-xz (frame-start XZ)**: the same test under
   the frame-start XZ (XZ drift can carry the feet off
   a narrow patch mid-frame — this is the candidate
   that catches the channel case, see the gate);
3. **endpoint (B29's test, verbatim)**: stacked-surface
   falls and everything else B29 landed still land the
   B29 way; the swept candidates only add crossings.

Every landing logs
`WALK land sup= yprev= yend= cross= via= at=` —
cross is the support minus the pre-snap endpoint
height (how far past the surface the frame had
carried the feet), via names the catching test. The
hardware log can therefore prove the fix fired, not
just that no respawn happened.

**Host gate** (phase1/walk/ground_walk_test.py,
mirrored rule-for-rule, `Walker.swept=False`
reproduces B29; output
phase1/walk/ground_walk_test_b30.out):

- The three proven routes are byte-identical to
  B29's gate: fields loop COMPLETE (17.6 s, 0
  blocked, 0 respawns, max step 0.295 m);
  Keira→Samos hut COMPLETE (1.9 s); sea wade-in
  fires the deep-water respawn, no fall-through.
  The two west legs still block at the same spots
  with the same counts as B29 (pre-existing
  grounded-rule walls, unchanged). Hole grid
  identical (3941 land / 2165 holes).
- **Case 4 (new)** — the channel descent. Host
  geometry check first: the bank lip the device
  sampler reported as −0.32 reads −0.28 in the
  shipped bundle at (−41.0, −17.0), and west of the
  lip the corridor has NO walkable surface at fall
  heights — so the crossing frame's endpoint XZ is
  already past the lip, the endpoint-only rule's
  exact blind spot. The case starts over the lip at
  the trace's height (0.63), already falling
  (vy = −8 m/s, ~1.5 m of fall behind it), on the
  trace's heading (−3.6, +4.6) m/s:
  - B29 rule: landings=[], fell-out respawn at
    (−46.8, −9.6) — the trace's corridor (trace:
    −48.8, −9.0).
  - B30 rule: **lands on −0.28 via swept-xz,
    cross +0.04, no respawn.**

## 2. Item 2 — skinning bucket stage OUT

SKINOPT_R3_BUCKET=0 in skin_opt.h:
skinopt_layout_sort_runs() early-returns (source
order, has_runs=0), and skinChar's dispatch loses
its round-3 branch — what ships is the round-2
bucket dispatch exactly as Build 23 had it. The
sort/run code stays in the tree behind the flag for
the record. The walk stage (composeBonesFor) is
untouched.

**Host gate** (hostgate_r3.c, outputs
hostgate_r3_b30_on.out / _off.out):

- Flag ON (B24–29 behaviour): GATE PASS — all seven
  models bit-identical (diffs=0), affine walk 20,000
  trials memcmp-clean.
- Flag OFF (B30 shipped): every model diffs=0,
  runs=0/0/0, affine walk clean. The gate's 1,674
  FAIL lines are exclusively its stage-PRESENCE
  assertions (has_runs, run-length sums, b1 sorted
  order) — the gate asserting the thing B30
  deliberately removed. Zero value failures.

**Cast skin total expectation, honestly:** removing
the bucket stage is expected to change cast skin
totals by ~nothing — that is why it is out (its
modelled win never appeared on hardware: lavatube
B25 flat-to-worse, village1 B29 flat, bucket
dominant for 11/13 mercs at 3–8× sub_walk in the
same band the round-2 loops read in B19/20). The
saving on record is sub_walk's alone (B29 village1
full-cast skin_total_avg ≈ 6.17 ms vs B19's ~8.1 ms
all-in).

## 3. Item 3 — streaming proof 1 (lavatube textures)

Per phase1/streaming-scope.md SS3–SS4, behind
`texstream=` (config.txt, vis= pattern; this package
carries no line, so the level default rules: stream
ON for the window level, preload elsewhere;
texstream=0 forces the B29 preload bit-for-bit — the
in-build A/B arm).

- **Demand index**: per-tile deduplicated tex_id
  union (win_tile.texset), built at tile install
  (winFinishInstall) or by a draws-only completion
  scan for tiles the entry drain didn't install
  (reads draw records only, never geometry). Survives
  eviction; freed at window close.
- **Entry preload** = entry demand (resident tiles'
  union) + cast set (union over loaded chars' draws),
  full chains, byte-granular LOADPROGRESS. The
  TEXSTREAM line prints entry / referenced / cast /
  budget / full_preload side by side.
- **Budget** = referenced (whole-level union) + cast,
  set after the cast preload (a provisional
  full-total budget covers the entry preload so it
  cannot evict against an unpriced budget).
- **Service**: queued pass in the window's pre-frame
  slot (geoWindowUpdate, after the geometry service —
  geometry keeps queue priority), demand = wanted/
  resident tiles + cast + drawn-absent extras, cap
  512 KiB/frame (the scope's measured cap): full
  installs first, mip-0 partials when only those fit,
  partial upgrades in pass 2.
- **Bind**: non-blocking (new texcache surface:
  texcache_set_active / resident_state /
  record_bytes / install / bind_resident — the
  preload path is untouched). Resident binds
  (partial binds as-is; its upgrade is the service's
  job), absent draws the checker and counts TEXMISS;
  negatively-cached ids count but are never
  re-requested. TEXMISS rides the window STAT/FINAL
  lines next to GEOMISS (totals + per-window deltas)
  and a FINAL TEXSTREAM summary carries
  entry_preload / referenced / cast / budget /
  served / tex_res_peak / texmiss totals.

Card reads (TEST-CARD-BUILD30.md): entry
LOADPROGRESS total vs 1,358,944 B, tex_res_peak,
texmiss_frames vs geomiss_frames, total_AVG
non-regression vs B27 39.86 / B26 32.19 ms.

## 4. Item 4 — TEXPROBE-SELFLOG

The probe now records its own evidence into the log;
a log alone separates the three candidate layers
(converter / upload / sampling):

- **(a) expect**: FNV-1a 32 over the panel's payload
  bytes in probe.j3dt, computed in probeLoad before
  upload.
- **(b) readback**: the same checksum folded over the
  uploaded texture's own memory extents after the
  copy (DEMOTECHK discipline — checksum the
  destination, not the staging), logged per panel as
  `TEXPROBE-SELF i= name= expect= readback= match=
  bytes= copied=`.
- **(c) framebuffer sample**: once the overlay has
  presented 5 frames, flightLoop (right after
  C3D_FrameEnd) reads the presented top framebuffer
  (GSP_BGR8_OES rotated layout, the FB canary's
  mapping) at each panel's centre + four inset points
  and logs `TEXPROBE-FB` RGB hex per panel.

Host reference filed at
phase1/texprobe-selflog-reference.md: per panel, the
expect FNV (pure file arithmetic) and the five RGB
points from the generator's software decode of the
same payloads, composited over magenta as drawn.
Regenerating probe.j3dt with texprobe_gen produces
a byte-identical file (md5 19d2ab3c039445c75431f939a1875ee7)
— the shipped bundle is exactly the generator's
output, so the reference describes the shipped data.
Readings: expect≠readback → upload; expect==readback
but FB garbled → sampling/TEV; the reference RGB is
what the payloads mean, so garbage there would have
reopened the converter lane (it is clean).

**Eyes observation (Nate, Dec 4, 2026 ~11:34 PM,
via the parent agent):** he has no probe photo
because the probe panels THEMSELVES "look the same
garbled rainbow puke that they did" — the
known-answer panels (solid primaries, ramps,
checker) present with the same rainbow-garble as
the in-world textures. Attribution is loose: the
B29 log he sent was village1-walk only, so this is
recorded as his standing observation of probe /
in-world appearance, NOT a B29-log fact. Its weight:
the symptom reproduces on known-answer content
through the flight renderer, which further
exonerates game-data content/references and points
at the shared texture path — exactly what
SELFLOG's three layers separate. If the FB samples
come back garbled while the destination readbacks
match expect, the TEV/sampling configuration is
the convicted layer and the fix conversation starts
there.

## 5. Azahar smoke — attempted once

`phase1/spike2-b30/azahar-run/azahar-b30.sh`
(autowalk=1, 300 s wall): Azahar produced **no
harness log at all** — the evidence dir holds only
Qt startup noise, the same VM-starved outcome as
B23–B29. Stated plainly: the binary has no emulator
run; it ships on the host gates. Hardware is the
verdict, and Nate is waiting.

## 6. Package + verification

- CIA parse-back (parser calibrated on B29's CIA,
  reproducing its known values first): title ID
  0x0004000004A4D000 in both ticket and TMD,
  product code CTR-P-JAK1, TMD version **30720 =
  30.0.0**, ExeFS icon byte-identical to jak.icn.
  The shipped ELF and .3dsx carry the B30 string
  set (TEXPROBE-SELF, TEXPROBE-FB, WALK land,
  TEXSTREAM, texstream=, texmiss_draws).
- CIA 251,840 B. .3dsx 314,620 B, linear heap
  patched 32 → 48 MiB by the Makefile as usual; the
  CIA's ELF carries the same 48 MiB request via
  build-cia.sh. All artifacts rebuilt from the final
  source before packaging.
- SD package: `builds/jakp0-build30-sdcard.zip`
  (59,736,745 B). Entry diff vs the B29 zip: 46
  entries each; the ONLY changes are the CIA, the
  .3dsx and jak3ds/config.txt — every data bundle
  byte-identical (probe.j3dt included).

## Carried open

- B29's lavatube flight reads never arrived (the
  B29 log was village1-walk only): coalescing on
  lavatube, GEOMISS non-regression and the flight
  total_AVG baseline ride B30's card — joined now
  by the streaming reads, which subsume them.
- Walk eyes from B29 still open if Nate wants to
  comment: foot-slide direction, steering sign.
- The west channel still doesn't CROSS (banks
  exceed the step rule — a v1 limit, not the
  landing bug): what B30 fixes is falling through
  it on the way down.
