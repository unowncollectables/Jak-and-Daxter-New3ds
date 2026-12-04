# Jak 1 New 3DS — Phase 1 status at a glance

Dec 3, 2026. Both Phase 0 spikes are **closed with hardware verdicts**.
This page is the programme state in one read; the evidence lives in
the verdict files and work logs it points at.

## Spike 1 — GOAL compiler (ARMv6 backend): CLOSED ✅

GOAL-compiled code runs correctly on Nate's real New 3DS.

- Build 7 (Dec 3, 2026): **ARMV6 summary fails=0, verdict=ALL-PASS** —
  all 10 generated-code checks pass on hardware (vector dot / length /
  cross, vector+!, vector+*, normalize incl. the zero-NaN policy,
  vector-matrix*, quaternion*, matrix*). Evidence:
  `hardware-verdict-build5.md` (Build 7 section).
- The road there: Build 3 died silently in the check section; Build 6's
  breadcrumbs named the faulting function (`vector-cross`); the root
  cause was the C inline-asm call wrapper clobbering a register before
  reading its operands — a class bug in all 5 multi-operand call sites,
  fixed as a class with real AAPCS trampolines (`goal_trampoline.s`).
- Real-mix performance: SOAK-REAL (re-derived Sandover frame math mix)
  = **1.103 ms/frame on hardware**, inside the 4.0 ms budget — the
  game's actual math load is cheap; the scary 14.9 ms figure was an
  invented mix and is retired.
- Backend coverage: 40 of 42 IR ops lowered. The 2 stubs are named
  below as a remaining rock, not a surprise.

## Spike 2 — citro3d renderer: numbers stand ✅

Sandover Village (village1) renders from real extracted data on
hardware, in the from-scratch renderer:

| Build | Scene | Result |
|---|---|---|
| 2 | terrain only, 102 draws / 64,404 tris | repeat=1 **~59 fps**; repeat=3 ~44; repeat=6 ~22.5 |
| 4 | full static scene (tfrag+tie), 407,276 tris, checker | ~25 fps, no hitch spikes |
| 5 | same scene, **667 real textures** | **~35 fps** (AVG 28.52 ms, MAX 32.54) — real textures+mips are *cheaper* than the pathological checker |
| 8 | + shrub layer, 264 draws / 508,695 tris | **awaiting Nate's run** — the vegetation price |

Texture pipeline proven end to end: 667 textures → 2.63 MB
(ETC1 412 / ETC1A4 220 / fallback formats 35). One item still rides on
Nate's eyes: the **ETC1A4 alpha byte-order verdict** (smooth fades /
clean cutouts vs blocky scrambled transparency) — asked on the Build 5
and Build 8 cards, not yet answered. It changes nothing structural:
wrong = one converter byte-order flip.

Re-graded odds after real data (Dec 3, 2026): Sandover locked-60
~60%, whole-game locked-60 ~15%, locked-30 ~90%. Nate's gate stands:
60 fps is the pass bar; solid-30 is a stop-and-decide, not a pass.
The formal Phase 0 exit report (scope §4) — verdicts page, fidelity
ledger, re-priced Phase 1 — is still to be written up from these
numbers for his go / redefine / park call.

## What Phase 1 still has on the table (the big rocks)

1. **Characters: the merc layer + animation.** OPENED by Build 9
   (Dec 3, animation lane): the whole village1 merc layer is
   converted census-exact (50 models, 44,080 real tris, full
   skinning data) into `village1-merc.j3dm`, and Samos renders and
   animates for the first time — CPU skinning (design + cost model
   in `phase1/merc/animation-design.md`; modelled 0.2–0.5 ms per
   character per frame, device-timed by the build itself), with a
   procedural idle standing in for real joint-anim clips, whose
   extraction path (DGO `-jg`/`-ja` art groups) is mapped in
   `phase1/merc/real-animation-path.md`. Still inside this rock:
   real animation playback, the rest of the cast placed (needs
   actor positions), blerc faces, envmap effects — and Jak/Daxter
   themselves: their art groups are NOT in the FR3 merc data at
   all (named finding; an art-group extraction problem, not a
   conversion gap). Build 9's hardware verdict: Samos flies at
   ~26 fps in the full scene, but skinning measured 2.237 ms/frame
   — the 0.2–0.5 ms cost model falsified ~5–10×. Build 10 (below)
   is the optimisation pass answering it.
2. **Texture streaming for the heavy levels.** Village1 is resident
   whole (2.63 MB of textures) and that does not scale: Citadel's
   texture set is ~35.4 MB and lavatube's geometry runs ~2.4×
   village1's. Levels bigger than Sandover need a streaming/residency
   policy designed before they can fly at all.
3. **The ARM backend's last 2 IR ops.** `IR_Int128Math3Asm` /
   `IR_Int128Math2Asm` (GOAL's 128-bit integer ops, `.paddw` family)
   are stubbed — the math slice uses none, so the spike didn't need
   them. Lane-wise 32-bit adds/subs over register pairs; estimated
   small. Implement only when real game code reaches for them, and
   let a failing check name the day.
4. **Carried debts, named in the scope and still open:** dynamic
   time-of-day (lighting is baked at midday; restoring the cycle is a
   measured Phase 1 cost, not yet paid), VIS culling (the flight
   harness still draws everything unculled — the 60 fps road runs
   through it), the GOAL process model (Spike 1's stretch slice —
   suspend/resume processes — was not needed to close the spike and
   remains unconfronted), and audio (untouched by Phase 0 entirely).

## Current test

**Build 9** — the first character (see `builds/TEST-CARD-BUILD9.md`):
Build 8's full scene (508,695 tris) + Samos skinned and idling in the
village (5,163 tris), with a Phase B close-up camera on him after
45 s. It prices CPU skinning on device and re-asks the alpha
question. Build 8 (full vegetation) remains the scene-cost baseline.

**Build 10** — the skinning A/B (see `builds/TEST-CARD-BUILD10.md`):
Build 9 with only the skinning implementation replaced — load-time
SoA bucket layout, precomposed 3x4 palette, split position/static
buffers, VFP assembly for the hot buckets, hoisted composeBones
(`phase1/merc/skin-optimisation.md`). Host evidence: bone palettes
bit-identical to Build 9, asm bit-identical to the C path under
qemu-arm, positions within 7.6e-06 m of Build 9 over the full idle
cycle. Modelled skinning ≈0.37–0.45 ms vs Build 9's measured
2.237 ms; Nate's run is the verdict.

**Build 11** — the first REAL animation (see
`builds/TEST-CARD-BUILD11.md`): the art-group extractor spike landed
(`phase1/artgroup/` — census, J3DA format, 4,162/4,162-block
reconciliation), the playback design was resolved against real data
(`phase1/merc/real-anim-runtime-design.md` §7: bones 1/2 identity —
the clips' constant 1.5× frame matrices stay out of the walk;
placement compensated in the palette fold), host-validated for pose
coherence (`artgroup/validate_sage_anim.py`, PASS; C evaluator
agrees to 0.001 mm). Samos plays `sage-idle-ecorocks-breathe`, his
real 1.87 s default idle, through Build 10's skinning slot; anim
eval is timed separately (`anim_total_avg`). **Nate's verdict
(Dec 3): he saw the animation** — anim 0.260 ms, skinning ~1.07 ms,
frame 37.44 ms, all inside budget. (Its log banner wrongly read
"Build 10" — BUILD_NUM wasn't bumped; fixed in Build 12.)

**Build 12** — the heroes (see `builds/TEST-CARD-BUILD12.md`):
Build 11's flight + Jak standing in Sandover playing
`eichar-stance-loop` (11 f, 1.485 s), Daxter riding his left
shoulder playing `sidekick-stance-loop`, Samos still breathing.
Lane A converted eichar/sidekick geometry from GAME.fr3 (new
`--tex-offset` in the merc converter; Jak 3,328 verts / 3,593 tris,
Daxter 1,311 / 1,296, census-reconciled in
`phase1/merc/game-merc-conversion.md`) and merged a combined
1,013-texture bundle (`phase1/textures/combined.j3dt`). Lane B
(`phase1/artgroup/hero-anim-validation.md`) measured the frame
matrices instead of assuming Samos's trap: Jak's M0/M1 = diag(1.4)
are REAL (his bind skeleton carries the 1.4; identity treatment
shrinks him to 0.714×), so the harness gained per-character frame-
matrix support (`fmtx=FULL` for Jak, `ident` for Samos/Daxter —
extraction byte-verified against Lane B's numbers); Daxter's
stance is a perch pose (nothing plants at y=0, legs dangling,
39.7° lean), so he attaches to Jak's Lshould bone 14 with offset
(−0.108, +0.003, +0.026). Jak's spot (34.09, −19.35), ground
−0.355 m, placement Y +0.678, 1.5 m from Samos. Banner discipline:
BUILD_NUM=12 verified in the compiled ELF at both banner sites.
**Hardware verdict (Dec 4, log-filed):** all three heroes animate
with real clips — cast all-in ≈3.2 ms (Samos skin 1.065 + anim
0.258; Jak 0.928 + 0.284; Daxter 0.493 + 0.165), frame 39.63 ms
(~25.2 fps) vs Build 11's 37.44; one 89 ms max frame. Nate's eye
verdicts (Jak's size, Daxter's perch, foliage alpha) still open.

**Build 13** — populate the village (see
`builds/TEST-CARD-BUILD13.md`): every placeable Sandover character
stands at its REAL actor position playing its REAL janim clip —
13 characters in all. Lane A (`phase1/population/
lane-a-placements.md`) proved the game→harness transform is
IDENTITY (10 ground anchors ≤0.024 m) and produced the placement
table from the retail entity dump; Lane B
(`phase1/population/lane-b-clips.md`) chose clips by the heroes'
janim method and measured per-character treatments. Headlines:
**Samos moves to sage-23's real hut position** (−132.66, 46.20,
213.47 — Build 12's spot was 285 m away); Jak + Daxter move with
him (no actor trans; Jak keeps the +1.49/−0.15 offset and his
+1.033 placement-Y invariant on the hut floor). Keira on the hut's
lower floor, evilplant on its ledge, explorer in his house, farmer
(sitting janim) + 5 yakows in the fields, sharkey at its verbatim
sea-surface swim origin. Two new traps measured and handled:
evilplant's M1 = diag(6) is a Samos-pattern trap (apply_mtx=false),
and the invmain fold itself traps Keira/explorer (~176° flip
mains) and the yakow (104.6° pitch main) — the harness gained a
per-character `fold_invmain` flag plus a feet-centre correction.
Oracle is a named non-placement (dummy-quad model; the real statue
is baked tfrag, already in the scene). Sharkey's janim loop seam
doesn't close in the source data (9.4 cm RMS) — shipped as-is,
flagged. Camera is a 5-shot tour (route/fields/explorer/Keira/
hut). Census flight: per-character costs + frame total in the log
price the full cast (Build 12 baseline: 3 chars ≈3.2 ms, frame
39.63 ms). BUILD_NUM=13 verified in the compiled ELF at both
banner sites. Awaiting Nate's hardware verdict.

**Build 14** — Build 13's census flight with its startup crash
fixed (see `phase1/crash-analysis-build13.md`). Nate's Build 13 run
crashed before the first frame (crash_dump_00000025): alignment
fault in loadAnimFor's invbind transpose — J3DA joint records are
packed without alignment padding, most matrices in every cast file
sit at non-4-aligned offsets, and Build 13's compile read them with
vldr where Builds 11/12 happened to use scalar ldr. Fix: the matrix
stages through an aligned stack copy via memcpy (verified in the
Build 14 ELF), and mtxFromStorage got the same treatment for frame
matrices. Content identical to Build 13 (13 characters, real
placements, janim clips, 5-shot tour). BUILD_NUM=14 verified in
the compiled ELF at both banner sites. Awaiting Nate's hardware
verdict.
