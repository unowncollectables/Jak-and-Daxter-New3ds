# Jak 1 New 3DS — Phase 1 status at a glance

Updated Dec 4, 2026 (night shift 1). Both Phase 0 spikes are
**closed with hardware verdicts**, and the formal Phase 0 exit
report is written: `phase1/phase0-exit-report.md` — Spike 1 PASS,
Spike 2 STOP-AND-DECIDE on Nate's 60 fps gate, decision asked:
go / redefine / park. This page is the programme state in one
read; the evidence lives in the verdict files and work logs it
points at.

**Build 19 hardware verdict landed Dec 4, 2026** (log side;
`hardware-verdict-build5.md`, Build 19 section): Sandover 50.02 ms
with the round-2 skinning priced at ~8.1 ms all-in for 13 chars;
Rock Village 49.61 ms with a **5-of-9 cast (defect — fix lane
open)**; Citadel/Lavatube and the cull A/B still unflown.

**Build 21 hardware verdict landed Dec 4, 2026** (same file,
Build 21 section; log + Nate's Citadel photo): Sandover
unchanged (50.01 ms, 13/13). **The village2 drain is
convicted byte-exact** — geometry 27.84 MB + **texcache
payload 3.11 MB, which is LINEAR, disproving Build 20's
"VRAM-backed" correction** + 583 KB of characters; warrior
misses by 13,640 B of pure arithmetic, no staging waste
anywhere. Fix: a ~1 MiB texcache budget trim (Build 22).
The pool itself is the deeper story: entry lfree is
31,660,032 B at every level, but only ~1.3 MB of the
~18.7 MB held against the 48 MiB header has a source
candidate — the effective linear region behaves as
~32 MiB; Build 22 carries the init-step trace that finds
the clamp. Lavatube GEOFAIL'd exactly as designed
(lfree=291,456 after 20 chunks; residency crew's tree is
the fix). **Citadel: pool exhaustion convicted** — its
geometry (30.65 MB) leaves 1.01 MB, textures fail from
~#81 of 1,216, and the photo's "Characters 14/14" counts
attempts, not successes (cast reality ≤9 of 14); the
bottom-screen static's writer is below the harness, and
the hang's live suspect is a GPU/SYNCDRAW stall on frame
0 at ≤5 KB free. Build 22 (spike2-b22) carries the
convicted set: budget trim, preload reserve, negative
cache, success counting, load-phase flush gating
(class 7) + failure-log retention (class 67), and the
discriminator instrumentation.

**Build 20 hardware verdict landed Dec 4, 2026** (same file,
Build 20 section): all four levels selected in one launch.
Sandover identical (50.02 ms); Rock Village got its clean-exit
FINAL (50.26 ms, texcache exact) but the cast is **6 of 9 — the
48 MiB heap raise did NOT close the defect**, and the exhaustion
theory is revised (effective ceiling behaves like ~32 MiB; the
runtime grant is unproven). **Lavatube cannot load at all**:
its geometry alone is 48.43 MiB of linear memory, more than
the whole heap — a residency redesign lane, not a heap bump
(`phase1/build21-lane.md`). Citadel's capture truncated
mid-cast-load (no verdict). The cull A/B is now BLOCKED on
lavatube loading, not merely unflown. Build 21 source
(spike2-b21) carries the pool telemetry + split LOADFAIL stages
that settle the grant question; packaging is the parent step.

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
| 8 | + shrub layer, 264 draws / 508,695 tris | **~27.9 fps** (AVG 35.88 ms, MAX 39.88) — the vegetation price is ~7.4 ms vs Build 5 |
| 15 | village2 static via texcache, 590,437 tris | ~23.7 fps (AVG 42.12 ms), texcache hardware-proven exact |
| 17 | selector: village1 (13-char cast) then village2 (9-char cast), one launch | village1 FINAL AVG 53.53 ms; village2 FINAL AVG 50.02 ms — selector hardware-proven |
| 19 | village1 + village2 (cull off), corrected ETC1A4 bundles, skinning round 2 | village1 FINAL AVG **50.02 ms** (−3.51 vs B17, same cast — the round-2 dividend); village2 STAT AVG 49.61 ms with a partial cast. **Defect: village2 cast 5 of 9** (warrior/gambler/geologist/sharkey FALLBACK, fix lane open). Citadel/Lavatube flights and the cull=on A/B from the B19 card were NOT exercised |
| 20 | all 4 levels in one launch; 48 MiB linear heap + LOADFAIL stages + leak plugs | village1 FINAL **50.02 ms** (13/13); village2 FINAL **50.26 ms**, texcache exact, cast **6 of 9** (sharkey gained; warrior/gambler/geologist still fail — heap raise insufficient, theory revised); **lavatube LOAD FAILED** (geometry 48.43 MiB > heap — residency defect); citadel capture truncated mid-load (no verdict); cull A/B blocked on lavatube |

Texture pipeline proven end to end: 667 textures → 2.63 MB
(ETC1 412 / ETC1A4 220 / fallback formats 35). One item still rides on
Nate's eyes: the **ETC1A4 alpha byte-order verdict** (smooth fades /
clean cutouts vs blocky scrambled transparency) — asked on the Build 5
and later cards, still not answered as of Dec 4. Night shift 1
closed it host-side: the converter had packed alpha nibbles
transposed with flipped polarity (witness pixels decode at the
intended values after a one-loop fix), and all bundles were
re-issued — Build 19's hardware log confirms the corrected bundles
load and fly on both village levels. What remains open is only
Nate's eyes confirming the fades/cutouts now *look* as authored.

Nate's gate stands, and the exit report grades it exactly that
way: 60 fps is the pass bar; solid-30 is a stop-and-decide, not a
pass. **No full-scene configuration has met the 60 fps pass bar,
and none of the flights culls yet** — every number above is
unculled. The earlier re-graded odds (Sandover locked-60 ~60%,
whole-game ~15%, locked-30 ~90%) are **retired**: they were a
Dec 3 judgement with no record behind them, and the exit report
replaces them with the measured position — sub-30 with casts,
~25–35 fps static unculled, 60 unproven with the culling road
unbuilt. The go / redefine / park call is Nate's, on the exit
report.

## What Phase 1 still has on the table (the big rocks)

1. **Culling / LOD — now the centre of gravity.** The flight
   harness still draws everything unculled; VIS traversal, tfrag
   LOD bias, lowres-tree substitution and fog-as-cap (scope
   §2.4 knobs) are unbuilt. Lavatube's host bench shows
   chunk-level culling alone barely helps there (99.4% of tris
   still drawn on the orbit), so this is tfragment-granularity
   VIS work. It is the only item that can move the 60 fps gate.
   Lane B (lavatube cast + culling) is in flight on night
   shift 1 — no results claimed yet.
2. **Characters: the merc layer + animation.** The village1 merc
   layer is converted census-exact (50 models, 44,080 real tris,
   full skinning data), and **real animation playback is done**:
   the art-group path is extracted and reconciled (4,162/4,162
   blocks village1), Samos plays his real idle (Build 11, seen
   by Nate), and Jak + Daxter — whose art groups turned out to
   live in GAME.fr3, converted in Build 12 with the merc
   converter's `--tex-offset` — animate with real clips at real
   placements alongside the full 13-character village1 cast
   (Build 14) and village2's 9-character cast (Builds 16–17).
   Citadel's cast landed on night shift 1 (Lane A: 14 rows,
   host-validated PASS 14/14, `citadel/cast-integration.md`),
   awaiting convergence + hardware. Still inside this rock:
   skinning cost at cast scale (Build 9 measured 2.237 ms/char;
   Build 10's optimisation brought the class to ~0.93 ms/char —
   still ~+14 ms for a 13-char cast over the empty scene;
   round 2 is Lane C, in flight), blerc faces (converted
   nowhere yet — faces stay neutral, eyes render but blinking
   does not happen), and envmap effects (24 in the layer, base
   draws only).
3. **Texture streaming for the heavy levels.** LANDED in
   Build 15 and hardware-proven (`phase1/streaming/`): per-level
   J3DT bundles with a (slot, local id) remap pool and a 16 MiB
   LRU budget; texcache exact on hardware twice (Builds 15, 17:
   737 loads, 0 misses, 3,108,544 B resident on village2).
   Citadel is converted (1,216 textures / 35.4 MB source,
   ~8.09 MiB ETC est.; 666,996 tris) and lavatube too
   (1,087,696 tris) — both flew as static first flights in
   Build 17's package, with no hardware FINAL logged for either
   yet. Still open inside this rock: async/DMA loads, texture
   crossfade, and neighbour pre-load / prediction in a real
   multi-level harness.
4. **The ARM backend's last 2 IR ops.** `IR_Int128Math3Asm` /
   `IR_Int128Math2Asm` (GOAL's 128-bit integer ops, `.paddw` family)
   are stubbed — the math slice uses none, so the spike didn't need
   them. Lane-wise 32-bit adds/subs over register pairs; estimated
   small. Implement only when real game code reaches for them, and
   let a failing check name the day.
5. **Carried debts, named in the scope and still open:** dynamic
   time-of-day (lighting is baked at midday; restoring the cycle is
   a Phase 1 cost, not yet measured or paid), the GOAL process
   model (Spike 1's stretch slice — suspend/resume processes — was
   not needed to close the spike and remains unconfronted),
   collision/gameplay logic (no GOAL game code runs yet), and
   audio (untouched by Phase 0 entirely).

## Current test

**Build 9** — the first character (see `builds/TEST-CARD-BUILD9.md`):
Build 8's full scene (508,695 tris) + Samos skinned and idling in the
village (5,163 tris), with a Phase B close-up camera on him after
45 s. It prices CPU skinning on device and re-asks the alpha
question. Build 8 (full vegetation) remains the scene-cost baseline.
**Hardware verdict (Dec 3): ~26 fps, skinning 2.237 ms/frame — the
cost model falsified; Build 10 is the answer.**

**Build 10** — the skinning A/B (see `builds/TEST-CARD-BUILD10.md`):
Build 9 with only the skinning implementation replaced — load-time
SoA bucket layout, precomposed 3x4 palette, split position/static
buffers, VFP assembly for the hot buckets, hoisted composeBones
(`phase1/merc/skin-optimisation.md`). Host evidence: bone palettes
bit-identical to Build 9, asm bit-identical to the C path under
qemu-arm, positions within 7.6e-06 m of Build 9 over the full idle
cycle. **Hardware verdict (Dec 3): skin_total_avg 0.927 ms — 2.4×
faster, above the modelled 0.37–0.45; frame 37.32 ms.**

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
banner sites. **Hardware verdict (Dec 4): crashed before frame 1 —
see Build 14.**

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
the compiled ELF at both banner sites. **Hardware verdict
(Dec 4, log side): alignment fix PROVEN — all 13 characters load
and animate; full-cast frame total_AVG 53.61 ms (~18.7 fps).**
Nate's eyes (Dec 4): general visual pass — "the rest looked good
to me"; Keira/evilplant trap-checks not individually watched, so
they stand as no-anomaly-reported; foliage alpha still open.

**Build 15** — the second level + texture streaming (see
`builds/TEST-CARD-BUILD15.md`, `phase1/build15-worklog.md`).
Rock Village (village2) converted census-exact (269 draws /
590,437 tris; 737 textures → 3,108,544 B payload, +18% over
village1) after a real converter fix: the sky-tree skip's
hard-coded village1 anchor silently dropped 57% of village2
(fixed to a data-derived anchor; village1 reconversion
byte-identical). The streaming design landed
(`phase1/streaming/`): per-level J3DT v1 bundles + (slot, local
id) remap into a shared pool, 16 MiB LRU budget — forced by the
corrected census (citadel is 1,216 textures / ~8.09 MiB ETC,
and VRAM is only 6 MiB total, so VRAM residency is arithmetically
dead). texcache is host-verified byte-exact and integrated into
the harness behind `texcache=1`; Build 15 flies village2's static
scene through it (config-driven level select + generic orbit
camera). Village2's cast is converted and placed on paper
(169 actors, identity transform confirmed) but its J3DA clips are
not extracted yet — characters are the named next step, not in
this build. BUILD_NUM=15 verified in the compiled ELF at both
banner sites. **Hardware verdict (Dec 4): TEXCACHE PROVEN —
737 loads, 0 misses, resident 3,108,544 B, purges 0; frame
AVG 42.12 ms (~23.7 fps), MAX 44.20, tightest pacing yet.**
Nate's eyes: colours "starting to be right but not everything
was there" — most plausibly the empty village (chars=0) plus
per-surface colour gaps, not missing texture loads.

**Build 16** — the re-issue + Rock Village populated (see
`builds/TEST-CARD-BUILD16.md`, `phase1/build16-worklog.md`,
`phase1/reissue/`). Nate approved re-issuing the shipped bundles
with the converter's `--split-big-draws` fix: village1 chunk 8 had
25,862 corrupt tris on disk, village2 chunks 4/6/13 were wrapped
(210,252 tris in affected chunks). Both bundles re-issued and
census-proven (tri totals exact, soup equality vs the unwrapped
originals, every chunk ≤ 60,000 verts with distinct_indices ==
vcount); the split is now the converter DEFAULT with five
byte-exact regression gates. Village2's cast integrated per
`phase1/village2/cast-integration.md` (additive
setupCharsVillage2, cast=village2 config key, texcache force-off
lifted for this cast only): 9 characters with real janim clips at
retail placements. One binary, two runs (village1 A/B vs Build 14,
village2 + cast vs Build 15). BUILD_NUM=16 verified in the
compiled ELF at both banner sites. **Hardware verdict (Dec 4, run
1 log): re-issued Sandover flew exactly (chunks=17, 508,695 tris,
13 mercs, 53.49 ms). Nate's UX feedback in the same message —
no config swapping; wants a loading bar — became Build 17.**

**Build 17** — self-selecting levels + the loading bar (see
`builds/TEST-CARD-BUILD17.md`, `phase1/build17-worklog.md`,
`phase1/build17/`). Nate's rules landed: the harness scans
sdmc:/jakp0/ for level bundles and offers what it finds in a
boot selector (D-Pad + A; START after a flight returns to the
selector, so all levels are visitable in one launch / one log);
config.txt is defaults-only. Every load stage reports real work
units (geometry chunks, textures converted, texcache entries via
the new progress callback, characters) to a top-screen bar filled
by exactly done/total, throttled to ~120 ms presents, mirrored as
LOADPROGRESS log lines. Lavatube (34 chunks / 1,087,696 tris) and
citadel (17 chunks / 666,996 tris) join the package and the
selector as first flights — static scenes, no casts yet, orbits
derived from their bundles' vertex bounds. BUILD_NUM=17.
**Hardware verdict (Dec 4, Nate's log): SELECTOR PROVEN — both
villages flew in ONE launch, no config swapping. village1 FINAL
total_AVG 53.53 ms (in line with Build 14's 53.61), village2
FINAL total_AVG 50.02 ms populated. Texcache exact again:
737 loads, 0 misses, resident 3,108,544 B. No FINAL lines for
lavatube/citadel in the log — his tries on those, and the
loading-bar / selector-feel eyes items, stay open.**

## Night shift 1 (Dec 4, from ~02:41 EST)

- **Lane A — citadel cast: LANDED.** CIT.DGO extracted
  (2,434/2,434 blocks exact), 14-row cast integrated in
  `spike2-b18-citadel`, host validator PASS 14/14
  (`citadel/cast-integration.md`). Awaiting convergence into a
  numbered build + Nate's hardware verdict.
- **Lane B — lavatube cast + culling: IN FLIGHT** at status
  write time. No results claimed.
- **Lane C — skinning cost round 2: IN FLIGHT.** No results
  claimed.
- **Lane E — Phase 0 exit report: WRITTEN**
  (`phase1/phase0-exit-report.md`); this status refresh is
  part of the same lane.
- **Lane F — ETC1A4 alpha host-side audit: IN FLIGHT.**
- Queue item 4 (selector/bar polish from Nate's Build 17
  comments) stays armed for his eyes verdicts when they land.
