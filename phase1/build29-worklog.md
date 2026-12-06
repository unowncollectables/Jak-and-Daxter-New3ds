# Build 29 worklog — walk mode merged onto Build 28

Base: the Build 28 tree, copied whole to
`phase1/spike2-b29/`. Inputs: the walk branch
(`phase1/spike2-walk/`, base B27; design
`phase1/walk-mode-design.md`) and B28's full set
(coalescing, stats writer thread, VIS defaults).
Frozen identity carries (0x0004000004A4D000 /
CTR-P-JAK1, version 29.0.0, data root `sdmc:/jak3ds/`).

Nate skipped B28's hardware test by design (Dec 4,
2026) — its reads (COALESCE arithmetic, ph_stats_prev
collapse, LOGWRITER receipt) ride this build's log
and card instead.

## 1. THE MERGE — three-way, zero conflicts

`git merge-file` with B27's main.c as the ancestor,
B28's as ours, the walk branch's as theirs. The design
(SS6) mapped the merge points as disjoint — flightLoop
untouched, printStats +1 field, sceneRender +1 camera
branch, the selector list, main()'s dispatch — and the
merge bore that out exactly: **clean, no conflict
markers**, and arithmetically exact in both directions:

- merged = B28 + the walk change set, to the line
  (882 added / 10 removed vs B27 — identical counts
  for walk-vs-B27 and merged-vs-B28);
- merged = walk + the B28 change set (373 added /
  55 removed — identical counts for B28-vs-B27 and
  merged-vs-walk).

Spot-verified in the merged source: LOGWRITER /
logWriterStop / logFlush (B28), COALESCE vruns_in
(B28), walkLoop / walkSupport / clipSnapshot /
clipCommit / walk_banks / t_override (walk),
irrstCstickRead + `WALK CSTICK first=` (walk), and
`runmode=%s` in the STAT/FINAL format with g_runmode
set to "walk" only inside walkLoop — the SS6 field
discipline verbatim (the existing `mode=` field keeps
its data-bundle meaning; walk numbers can never read
as bench numbers). BUILD_NUM 28 → 29 is the only
other source change; Makefile APP_DESCRIPTION and
build-cia.sh follow.

Build: `make` clean. Warnings are the pre-existing
set only (strncpy truncations, the GNU-stack note,
and `mRotPivot` unused — defined once in B27, B28
and walk alike; nothing new from the merge).

## 2. Host gate — re-run against the merged tree

`phase1/walk/ground_walk_test.py` (the SS4 rules
mirrored in Python) re-run with its bundle pointed at
the merged build's shipped village1 bundle
(`builds/sdcard-b29/jak3ds/village1-full-shrub-geo0.bin`,
sha256-identical to the B27/B28 staging bundles).
Output: `phase1/walk/ground_walk_test_b29.out` —
**byte-identical to the branch's v3 proof.** The
three proven routes stay proven:

- fields loop (spawn → farmer → yakow-9 → spawn):
  COMPLETE, 17.6 s, 0 blocked steps, 0 respawns,
  max ground step 0.295 m;
- Keira → Samos hut on the correct stacked layer:
  COMPLETE, 0 blocked;
- sea wade-in from (-40, 100.86): the deep-water
  respawn fires, never a fall-through, 0 blocked.

(The west legs still block at the stream channel —
the named v1 limit, on the card as such.)

## 3. Azahar smoke — attempted once, starved

`phase1/spike2-b29/azahar-run/azahar-b29.sh`
(autowalk=1, 300 s wall): Azahar produced **no
harness log at all** — the evidence dir holds only
Qt startup noise, the same VM-starved outcome as
B23–B28 and the walk branch's own attempt. Stated
plainly: the merged binary has no emulator run; it
ships on the host gate. Hardware is the verdict,
and Nate is waiting.

## 4. Package + verification

- CIA parse-back (parser calibrated on B28's CIA,
  reproducing its known values first): title ID
  0x0004000004A4D000 in both ticket and TMD,
  product code CTR-P-JAK1, TMD version **29696 =
  29.0.0**, ExeFS icon byte-identical to `jak.icn`.
  The shipped ELF carries the merged string set
  (runmode= format, COALESCE line, LOGWRITER line,
  `WALK CSTICK first=`).
- CIA 249,792 B (B28: 240,064 — the delta is the
  walk code). .3dsx 311,932 B, linear heap patched
  32 → 48 MiB by the Makefile as usual; the CIA's
  ELF carries the same 48 MiB request via
  build-cia.sh.
- SD package: `builds/jakp0-build29-sdcard.zip`
  (59,733,163 B). Entry diff vs the B28 zip: 46
  entries each; the ONLY changes are the CIA, the
  .3dsx and `jak3ds/config.txt` (header + a Build 29
  note; the knob lines are byte-identical). All 43
  data files are byte-identical to B28's package.
- Card: `builds/TEST-CARD-BUILD29.md` — leads with
  the walk (spawn, fields loop, C-stick orbit with
  the CSTICK first= proof line, a jump, the sea
  dunk/respawn, foot-slide + steering-sign eyes),
  then the lavatube flyover in passing carrying
  B28's arithmetic and the TEXPROBE photo ask. The
  v1 limits are named on the card (west stream
  channel, house footprints as walls).

## Carried open

- B28's hardware verdict (coalescing arithmetic,
  stats fix) — rides this build's lavatube FINAL.
- The texture-colour question (class 42, Jak cell):
  TEXPROBE photo still owed; it rides the card's
  lavatube opening again.
- Walk v1 limits per the design's SS8 (collide-mesh
  extractor is the long-term fix for the ground
  limits; other levels' walk entries are future
  lanes — lavatube's needs the window keyed to the
  player, which is the streaming proof's build).
- Steering sign (WALK_RIGHT_SIGN) and run-cycle
  stride (WALK_RUN_CYCLE_DIST) are hardware-eyes
  items by design; the card asks for both reads.
