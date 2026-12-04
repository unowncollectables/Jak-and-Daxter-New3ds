# Jak Build 5 hardware verdict — Nate's log, Dec 3, 2026
bundle_textures=667 LOADED. Full scene + real textures: 3,156 frames,
total AVG 28.52 ms (~35 fps), total MAX 32.54 ms — FASTER than Build 4's
checker build (39.95 ms): the checkerboard was pathological for texture
sampling; real textures with mipmaps are cheaper. Windows tight
(27.6-31.5 ms AVG) — no hitch spikes. ETC1A4 alpha verdict awaits Nate's
eyes on the named cutout/fade textures (not in the log).

# Jak Build 6 hardware verdict — Nate's logs, Dec 3, 2026
SOAK-REAL (real Sandover mix, C baseline): 1.103 ms/frame — INSIDE the
4.0 ms budget (predicted 1.13). Old invented mix re-ran at 14.931 for
comparability. ARMv6 backend checks: vector-dot PASS, vector-length
PASS, then the process died INSIDE goal_vector_cross — the breadcrumb
("ARMV6 calling vector-cross" is the log's last line) named the faulting
function exactly as designed; sentinel + dump 00000020 confirm. Outcome B
per the test card: a successful experiment. Fix pass dispatched.

# Jak Build 7 hardware verdict — Nate's log, Dec 3, 2026
ARMV6 summary fails=0 verdict=ALL-PASS — all 10 generated-code checks
PASS on real hardware (dot, length, cross, vector+!, vector+*,
normalize incl. zero-NaN policy, vector-matrix*, quaternion*, matrix*).
Spike 1 CLOSED: GOAL-compiled code runs correctly on the New 3DS.
The trampoline class-fix is hardware-proven. Next flight build adds the
converted shrub layer (Build 8).

# Jak Build 8 hardware verdict — Nate's log, Dec 3, 2026 (correct data)
Shrub bundle loaded: 264 draws / 508,695 tris / 650,215 verts.
FINAL total_AVG 35.88 ms (~27.9 fps), total_MAX 39.88 — the +101,419
tris of unculled alpha-tested vegetation cost ~7.4 ms vs Build 5
(28.52 ms / ~35 fps), landing in the predicted high-20s. Complete
static Sandover (tfrag+tie+shrub, 667 real textures) runs at ~28 fps
worst-case-uncullled on hardware. ETC1A4 alpha eyes verdict still open.

# Jak Build 9 hardware verdict — Nate's log, Dec 3, 2026
Full scene + Samos (sage-lod0, 4,156 verts, 75 bones, procedural idle):
total_AVG 38.51 ms (~26 fps) vs Build 8's 35.88 (~28 fps). Skinning
measured on device: 2.237 ms avg — the design model (0.2-0.5 ms) was
FALSIFIED ~5-10x; all-in cost of one character ~2.6 ms/frame. Fine for
a hero, too expensive to scale to a cast without optimisation.
Eyes verdicts (Samos look/motion, ETC1A4 alpha) still open.

# Jak Build 10 hardware verdict — Nate's log, Dec 3, 2026
Skinning A/B: skin_total_avg 0.927 ms vs Build 9's 2.237 — 2.4x faster,
but ABOVE the modelled 0.37-0.45 (and the 0.55-0.6 pessimistic floor);
device stalls exceed the model. Frame total 37.32 ms (~26.8 fps) vs
38.51. Optimisation direction proven, model recalibrated: at 0.93 ms a
7-character cast prices ~6.5 ms — still over the 5 ms actor reserve;
further skinning work remains a live item, not a closed one.

# Jak Build 11 hardware verdict — Nate + log, Dec 3, 2026
NATE SAW THE ANIMATION: Samos playing the REAL sage-idle-ecorocks-
breathe clip from the disc, on hardware. Log: anim_total_avg 0.260 ms
(inside the predicted 0.15 nominal / 0.35 worst band), skin_total_avg
1.068 ms, frame total 37.44 ms (~26.7 fps) — real animation playback
costs ~1.33 ms/character all-in, inside budget. (Log banner reads
"Build 10" — the flight harness's header string wasn't bumped; the
anim lines prove the Build 11 binary ran. Banner discipline noted.)
Next: Jak (eichar) + Daxter (sidekick) conversions and playback.

# Jak Build 12 hardware verdict (log side) — Dec 4, 2026
THREE characters animating with real clips on hardware: Samos
(skin 1.065 + anim 0.258), Jak/eichar (0.928 + 0.284), Daxter/sidekick
(0.493 + 0.165). All-in cast cost ~3.2 ms; frame total 39.63 ms
(~25.2 fps) vs Build 11's 37.44 — the two added characters cost
~2.2 ms. One 89 ms max frame (phase transition suspected). Banner
correctly reads Build 12. Eyes verdicts (Jak's size, Daxter's perch,
foliage alpha) still open — Nate sent the log without comment.

# Jak Build 13 hardware verdict — CRASHED, Dec 4, 2026
Nate's run died before the first frame; crash_dump_00000025.dmp.
Symbolication (phase1/crash-analysis-build13.md): data abort,
alignment fault (DFSR=1, read), PC = vldr in loadAnimFor's invbind
transpose, FAR = buf+297 = sage joint 3 ('chest')'s matrix offset
exactly. J3DA joint records are packed without alignment padding;
most matrices in EVERY cast file are misaligned (sage 56/74, eichar
66/83, assistant 74/96...). Build 13's compile lowered the copy to
vldr on the file pointer; Builds 11/12's compiles of the identical
source used scalar ldr, which tolerates it — latent since the J3DA
loader first ran, armed by a recompile. NOT a MAX_CHARS / Keira-96 /
camera / sharkey / fold bug: death was in the FIRST loadAnimFor
call, before any Build 13 content executed.
FIX SHIPPED IN BUILD 14: matrix staged via memcpy into an aligned
stack copy before the transpose (compiled form verified in-ELF),
and the same class closed in mtxFromStorage (frame matrices now
stage through an aligned local too). Build 14 = Build 13's content
unchanged otherwise. Awaiting Nate's run: 13 merc lines + the cast
cost curve are the verdict.

# Jak Build 14 hardware verdict (log side) — Dec 4, 2026
ALIGNMENT FIX PROVEN: banner Build 14, all 13 merc models loaded
(Build 13 died on #1), 13 FINAL merc lines, full run completed.
Frame total_AVG 53.61 ms (~18.7 fps) with the full 13-character
cast vs Build 12's 39.63 (3 chars) — the population cost curve is
now measured on hardware. total_MAX 236 ms (transition outlier).
Eyes verdicts (Keira upright, evilplant size, foliage alpha) still
open — log sent without comment.

# Jak Build 14 eyes verdict — Nate, Dec 4, 2026
General visual pass on the populated village: "the rest looked good
to me" — no anomalies seen (no headstands, no giant plant, nothing
out of place). The two specific trap-checks (Keira upright, evilplant
~0.66 m) were NOT individually watched for, so they stand as
no-anomaly-reported rather than confirmed; the foliage-alpha question
remains genuinely open.

# Jak Build 15 hardware verdict (log side) — Dec 4, 2026
TEXCACHE PROVEN ON HARDWARE, EXACTLY AS DESIGNED: hits=574,853,
misses=0, loads=737 (predicted 737), resident=3,108,544 B (predicted
3.1 MB), purges=0, peak within the 16 MiB budget. Rock Village full
scene: 269 draws / 590,437 tris, total_AVG 42.12 ms (~23.7 fps),
MAX 44.20 — the tightest frame pacing of any flight yet (no
transition outliers). Eyes verdict (Rock Village look, checkerboard,
foliage alpha) still open.

# Jak Build 15 eyes verdict — Nate, Dec 4, 2026
"Colors on stuff were starting to be right but not everything was
there still obv" — Rock Village reads partially correct: colours
landing on many surfaces, but content visibly incomplete. Note the
Build 15 harness flew with chars=0 (no cast) and the texcache log
showed all 737 textures loaded with 0 misses, so "not everything
there" is most plausibly the empty village + any shading/colour
gaps on specific surfaces, not missing texture loads.

# Jak Build 16 run 1 (Sandover re-issue) — log side, Dec 4, 2026
Corrected bundle flew: chunks=17, draws=265, tris=508,695 exact,
13 merc lines, total_AVG 53.49 ms (in line with Build 14's 53.61).
Eyes on the previously-corrupt structures still open.
NATE'S STANDING FEEDBACK (same message): (1) he does NOT like
swapping config files between runs — the build should select the
level itself; (2) he wants a startup loading bar / progress
indication on the ports ("or something lol") — the long black
loads need a visible pulse.

# Jak Build 19 hardware verdict (log side) — Dec 4, 2026
Log: jakp0-s2-log-eb9254b6.txt. Selector found all 4 levels. TWO
flights exercised: village1 (full 90 s bench) and village2 (cut at
1,710 frames, still in tour phase A — no FINAL, no EXIT line; Nate
stopped it or pulled the log live). Citadel and Lavatube were NOT
flown, and cull=on appears NOWHERE (0 occurrences) — the culling
A/B from the Build 19 card remains untested, as do both new casts.

SANDOVER: FINAL total_AVG 50.02 ms, 1,801 frames, 508,695 tris,
cull=off, drawn full soup every frame. Vs Build 17's 53.53 ms with
the SAME 13-char cast, same geometry, cull off in both: -3.51 ms,
attributable to skinning round 2 (below) — nothing else in the
frame changed class. Loading bar staged correctly (Geometry 17/17,
Textures 1013/1013, Characters 13/13). The FINAL line's
win_frames=1 / FPS=6.4 is the exit-frame partial window, benign;
the last full STAT window reads total_AVG 49.96.

ROCK VILLAGE: STAT total_AVG 49.61 ms at the cut (last full window
AVG 49.63, MAX 90.74 — a transition-class outlier), 590,437 tris,
cull=off, texcache=1. Vs Build 17's 50.02 ms flown with chars=0:
Build 19 holds the same frame cost while carrying a cast — but
only PART of it (defect, next paragraph). No FINAL texcache line
(flight cut before exit), so the cache's per-level counters for
village2 are unrecorded this run; the config line confirms the
corrected village2.j3dt loaded its real 737 textures.

DEFECT — village2 cast 5 of 9: warrior, gambler, geologist and
sharkey printed "merc FALLBACK: not loaded -- character absent
this run" and never appeared. Loaded clean: sage-bluehut,
assistant x2 (hut + lev), flutflut, oracle. This was the cast's
first completed hardware flight (Build 17's was superseded before
Nate ran it). A fix lane is open (fallback-investigation.md).
Village1's cast loaded 13/13 in the same run, so the mechanism is
village2-specific: bundle content, cast-table names, or a loader
condition — not the renderer (the FALLBACK string itself says so).

SKINNING ROUND 2 — HARDWARE PRICED (village1 FINAL sub-timers):
full 13-char cast, per-frame amortised skin_total_avg sums to
~6.02 ms (sage 1.051, eichar 0.916, Keira 0.649, sidekick 0.487,
farmer 0.395, explorer 0.382, yakow x5 ~0.380 each, sharkey 0.163,
evilplant 0.073) plus ~2.11 ms anim_total — cast all-in ~8.1 ms,
at or better than the night shift's ~9.4 ms model and well under
Build 14's ~14 ms frame-delta era. The mechanisms show in the
counters exactly as designed: rate_div=2 with skip_rate=900/1801
on all 8 background characters (heroes stay rate_div=1),
skip_pose firing (sidekick 89, explorer 14), b1_unit=1 on every
row (unit-weight asm path active). Per-call sub-timers: bucket
dominates (0.43-0.78 ms of each ~0.9-1.3 ms hero call), then walk
(0.09-0.26), flush 0.06-0.11, tq/fold small — the bucket stage is
the named next target if skinning is optimised again. Village2's
5 loaded chars price at ~3.76 ms skin_total on the same basis.

ETC1A4 CORRECTED BUNDLES: both flown levels loaded the re-issued
bundles with real texture counts (village1 combined.j3dt 1,013 via
the legacy loader, texcache=0; village2 737 via texcache) — no
checker stand-in anywhere. The bundles load and fly; whether the
alpha now RENDERS as authored remains Nate's eyes verdict (not a
log question) and is still open.

ERROR/FAIL MATCHES (6 in the raw file): 2 are the config line's
standing boilerplate ("0 = bundle missing/failed...") — benign,
prints on every run; 4 are the village2 FALLBACK lines above —
the real defect. Nothing else in the file matches.

ADDENDUM (same day, fix lane): the village2 FALLBACKs are
CONVICTED — linear-memory exhaustion in loadMercFor. Village2's
residency (27.84 MB geometry buffers + 3.11 MB texcache payload in
linear memory) leaves the default 32 MiB linear heap too small for
the cast's tail: the first four characters fit (583 KB cumulative),
warrior (105 KB) is the first that doesn't; a leak in
loadMercFor's failure branches then compounded each later failure.
The control case proves it: oracle (140 B of buffers) loads BETWEEN
failures while sharkey (smaller than every character that loaded)
fails — no data defect produces that pattern, an empty pool does.
Not packaging: the bundle parses clean to EOF with all 9 models
present, byte-identical across the b16-b19 trees. Also on record:
the Build 17 log shows the identical four FALLBACKs — the defect
predates Build 19 and sat unnoticed in that log. Fix ships as
Build 20 (spike2-b20): linear heap 32 -> 48 MiB via a verified
crt0 patch step, LOADFAIL stage logging, failure-branch leak
plugs. Full evidence: phase1/village2/fallback-investigation.md.
Nate's next village2 flight should show 9/9 merc model lines.

# Jak Build 20 hardware verdict (log side) — Dec 4, 2026
Log: jakp0-s2-log-a03e6045.txt (2,640 lines). ALL FOUR levels were
selected this run — village1, village2, lavatube, citadel, in that
order, one launch. The 48 MiB linear heap did NOT refuse at boot.
Headline: the village2 cast defect SURVIVED the heap raise (6/9,
not 9/9), lavatube's geometry load FAILED outright, and the
citadel capture truncates mid-load. Details per level:

SANDOVER: FINAL total_AVG 50.02 ms, 1,801 frames, 508,695 tris,
cull=off — identical to Build 19 to the digit, 13/13 cast, no
LOADFAIL. The baseline is boring in the best way.

ROCK VILLAGE — the owed clean-exit FINAL landed: total_AVG
50.26 ms over 1,791 frames, 590,437 tris, cull=off. FINAL
texcache: hits=687,744 misses=0 loads=737 resident=3,108,544
purges=0 — the cache is exact again, counters now on record.
CAST: 6 OF 9. Loaded: sage-bluehut, assistant (hut), assistant
(lev), flutflut, oracle, sharkey (skin_total sum ~4.04 ms for
the six). Still absent: warrior (vc=2662 ic=10116 dc=19),
gambler (vc=2428 ic=9324 dc=21), geologist (vc=2869 ic=9558
dc=24) — all three LOADFAIL at stage=alloc-pos-sbuf, all three
FALLBACK. Sharkey, a Build 19 failure, now loads: the boundary
moved by exactly one character.

THE EXHAUSTION THEORY IS REVISED. The Build 19 addendum's pool
math does not survive this run. Village2's geometry residency
is 27.84 MB (759,371 verts x 32 B + 1,771,311 idx x 2 B); the
failing combined requests are small (warrior 85,184 B linear
across pos+sbuf, gambler 77,696 B, geologist 91,808 B) and
LATER, smaller requests succeed in the same load (oracle ~140 B,
sharkey 43,448 B). Against a healthy 48 MiB pool with ~18 MiB
nominally free, an 85 KB contiguous request cannot fail — so
the effective pool is not 48 MiB, or its free space is in
fragments under ~78 KB. Cross-check, same run: lavatube died
at 29.91 MiB cumulative geometry (below). Both failures sit
just under a ~30-32 MiB effective ceiling, NOT a 48 MiB one.
The header word in the shipped .3dsx reads 50,331,648 (verified
at packaging), but the runtime grant under the .3dsx loader is
UNPROVEN — and the leak plugs alone can explain sharkey's gain
(the three failures' idx/draws/layout are now freed before
sharkey's attempt). Also corrected from the addendum: the
texcache payload is VRAM-backed (C3D_Tex pool), not linear
residency; it never counted against this pool. Build 21
(spike2-b21, source ready + compiles) carries the instruments
that settle it: linearSpaceFree() logged at every level entry
(HEAP lines), on every LOADFAIL (lfree=), the alloc-pos-sbuf
stage split into alloc-pos / alloc-sbuf / alloc-newslot (the
combined check could not even say WHICH pool failed), and a
GEOFAIL line with chunk count + lfree. The discriminating test
is a COLD boot flying village2 FIRST: 9/9 cold convicts session
residue/fragmentation; the same three failing cold convicts an
intrinsic ceiling.

LAVATUBE — LOAD FAILED at Geometry 20/34, back to selector
(graceful, as designed). The bundle is INNOCENT: parsed
host-side from the shipped Build 20 package, it consumes its
file exactly (50,787,096 B), census-exact at 1,383,066 verts /
3,263,088 indices / 1,087,696 tris. The conviction is
arithmetic: lavatube's geometry alone needs 48.43 MiB of linear
memory (verts x 32 B + indices x 2 B) — MORE THAN THE ENTIRE
48 MiB HEAP, before the batch VBO, before any character. It
cannot load in the keep-everything-resident design even with a
perfect grant and an empty pool; another heap bump is not the
fix. It died at chunk 21 (29.91 MiB cumulative), well before
the theoretical wall — the same effective-ceiling signature as
village2. The real fix is a residency design (chunk streaming
window around the camera), opened as its own lane in
phase1/build21-lane.md. One small conviction in the same pass:
the loader's fail path leaked the in-flight chunk (num_chunks
advances only after a full load, so unloadLevel never freed
the failing chunk's ~2 MiB) — fixed in spike2-b21.

CITADEL — NO VERDICT, capture incomplete. Geometry 17/17 and
Textures 1216/1216 (the full texcache bundle) loaded; the cast
load began (Characters 1/14) and the log file ENDS mid-line
(the last line is the partial word "LOAD"). No FINAL, no merc
lines, no frame data. That is a truncated capture during the
cast load, not a recorded failure — the flight is unmeasured
and needs a re-fly whose log is allowed to close.

CULLING A/B — STILL NOT RUN, now with a named blocker.
cull=on occurs 0 times in the file; both village flights were
cull=off. The A/B's subject is lavatube (the cell-partitioned
level), and lavatube cannot load — the A/B is BLOCKED by the
residency defect above, not merely unflown. It unblocks when
the lavatube residency lane lands.

EYES ITEMS: unchanged and still Nate's — Sandover foliage
alpha (the ETC1A4 fix's rendering verdict), citadel cast look
(its cast never finished loading in this capture), half-rate
background-cast motion acceptability.

# Jak Build 21 hardware verdict (log + photo) — Dec 4, 2026

Log: jakp0-s2-log-07a42407.txt (2,639 lines, 458,752 B).
Photo: Nate's Citadel shot, captioned "This is what happens
before it dies." One launch, four levels selected in card
order except Nate flew village1 before village2.

THE RECONCILIATION (read first — it governs everything
below): the log file is again exactly 458,752 B = 14 x
32,768. The harness log is block-buffered (setvbuf _IOFBF
32768 at log open; logLine never flushes), so the file ends
where the last completed flush left it: mid-line at citadel
"LOADPROGRESS Textures 1104/1" (of 1216). The SCREEN runs
ahead of the file — the bottom-screen progress bar draws
directly — and Nate's photo shows it at "Characters 14/14
(100%)". The unflushed ~32 KB window covers citadel
textures 1104→1216, all 14 cast-load attempts, and the
death itself. Every citadel statement below is made under
that reconciliation: file = floor of what executed, photo
= the screen state before the power-hold.

VILLAGE1 — UNCHANGED. FINAL total_AVG 50.01 ms, 1,801
frames, 13/13 cast, FINAL merc lines nominal. Third build
in a row at the same number.

VILLAGE2 — THE DRAIN IS CONVICTED, byte-exact. The split
LOADFAIL stages + lfree telemetry did their job; two
independent ledgers (source audit,
phase1/build22-village2-drain.md; data census,
phase1/build22-village2-census.md) agree on every
load-bearing number. Entry lfree 31,660,032 collapses to
91,776 at warrior's failure:
  geometry residency (759,371 verts x 32 B + 1,771,311
    idx x 2 B, 18 chunks)               27,842,494 B
  texcache payload (737 textures, full mip chains)
                                           3,108,544 B
  characters 0-3 (sage + assistant x2 + flutflut;
    per char = pos 12*vc + sbuf 20*vc + idx 2*ic)
                                             583,072 B
  allocator slop over ~785 allocs           34,146 B
  (99.89% of the 31,568,256 B delta accounted; the
  census's formula-side residual is 56 B of alignment.)
There is NO staging waste: geometry freads straight into
final buffers, texcache install staging is malloc'd and
freed per texture, all merc parse buffers are regular-heap
and freed — and the identical lfree=91,776 on all three
failures proves Build 21's leak plugs restore the pool
exactly between attempts. The failures are pure
arithmetic: warrior's sbuf (53,240 B) is attempted with
39,600 B left after his idx+pos — short by 13,640 B
(gambler 4,568 B, geologist 19,148 B).
CORRECTION TO THE BUILD 20 VERDICT: its statement that
the texcache payload is "VRAM-backed, never linear
residency" is DISPROVEN. texcache.c installs via
C3D_TexInit/C3D_TexInitMipmap, which pass onVram=false
(verified in the local citro3d headers, c3d/texture.h) —
the payload is linear, and the ledger only closes when
charged there. The Build 20 "VRAM correction" is itself
corrected.
FIX (Build 22, convicted): trim the texcache budget ~1
MiB below full residency. The 16 MiB budget never binds
(resident 3.11 MB, purges=0), so the cap makes the
existing LRU evict ~1 MiB before characters load;
evicted textures reload on demand by design. Result:
1,140,352 B free at warrior, all 9 characters fit
(chars 4-8 need 367,276 B), 773,076 B headroom after.
(A 512 KiB trim also fits; 256 KiB does not.)

THE POOL ITSELF — the grant question, narrowed. Every
level entry in this log reads lfree = 31,660,032 (the
first, village1, reads 31,676,416 — exactly 16,384 B
more, identified to the byte as the 64x64 checker
texture allocated in village1's flight and kept). So
unload fully restores the pool (Build 21's chunk-leak
plug verified in passing: citadel entered at full pool
immediately after lavatube's failed load). But of the
48 MiB header (verified present in the shipped .3dsx,
50,331,648 B), 18,655,232 B is held before the first
entry and app source prices only 1,302,016 B of it
(framebuffers 1,036,800 — gfxInitDefault allocates in
linear, vrambuffers=false; C3D command buffer 262,144;
UI VBO 3,072). 17,353,216 B has NO source candidate.
The consistent reading: the effective runtime linear
region behaves as ~32 MiB, not 48 MiB. Build 22 carries
the discriminator (linearSpaceFree logged at each init
step in main()) — if the full 48 MiB can be made real,
entry lfree rises ~16.3 MB and the budget trim becomes
unnecessary.

LAVATUBE — GEOFAIL, AS DESIGNED. The deliverable line
landed: "GEOFAIL after 20 chunks lfree=291456" — geometry
consumed ~31.37 MB over 20 chunks and died on chunk 21,
matching the census (29.91 MiB cumulative at chunk 20 +
overhead). Graceful return to selector. The fix is the
residency redesign (a separate crew's tree); the cull
A/B remains blocked behind it.

CITADEL — POOL EXHAUSTION CONVICTED; THE HANG IS NOT.
Geometry 17/17 loaded: 832,704 verts x 32 B + 666,996
tris x 3 x 2 B = 30,648,504 B, leaving 1,011,528 B of
the pool. The 1,216-texture preload (payload ~8.79 MB
measured in the conversion analyses) crosses the
remaining free space at about texture 81 — roughly
1,136 of 1,216 C3D_TexInit calls fail. Geo + tex
over-subscribe the pool by 7,787,416 B before the cast
is even attempted.
THE PHOTO, CORRECTED: "Characters 14/14 (100%)" counts
ATTEMPTS, not successes. loadProgress advances
unconditionally; setupCharsCitadel advances the bar
regardless of loadMercFor's return; loadLevelData
discards texcache_activate()'s return and sets
textures_loaded=true unconditionally. The cast-load
arithmetic (phase1/build22-citadel-cast-audit.md)
exhausts the remaining 1,011,528 B at cage-red: rows
10-14 (redsage, cage-yellow, yellowsage, cage-green,
green sage) are predicted LOADFAIL/absent, bluesage and
cage-red in the fragmentation grey zone — the cast that
"completed" was at most ~9 of 14 rows, and its
LOADFAIL lines are in the unflushed window,
unrecoverable.
THE STATIC (first-class symptom): the photo's bottom
screen is rainbow garbage with vertical banding
everywhere except the progress line itself (row 21 —
the only row loadProgress repaints — renders clean on
its black band). Two premise corrections: the bottom
framebuffer is in the LINEAR pool, not VRAM
(gfxInitDefault = gfxInit(BGR8,BGR8,false) in this
libctru), and the texcache pool cap (3072 entries) was
never the wall. Pool exhaustion is convicted as the
precondition; every harness-side writer suspect is
cleared with evidence (uiPresent renders only to the top
target; linearAlloc returns NULL cleanly at exhaustion;
every harness linearAlloc is NULL-checked; the
entry_load level-0 memcpy formula matches all 1,216
citadel + 737 village2 records). The exact byte-writer
is below the harness — citro3d/libctru/GSP behaviour at
pool exhaustion — and is NOT convictable host-side.
Discriminators ride in Build 22 (framebuffer
address/checksum canary per stage; capped-preload A/B
subsumed by the F-1 reserve policy).
THE DEATH: precondition convicted, mechanism not. The
cast-data audit is an explicit NONE-FOUND: no
non-termination mechanism in the cast data, the anim
evaluator, skinning, or texcache paths; degenerate
clips excluded (placed clips are 8-151 frames; max 94
joints vs the 96 cap; max palette 95 vs 128); the green
sage's 1.5x trap was already disarmed in B21 source
(all citadel rows apply_mtx=false); the first frame
prices at ~60-65 ms, finite. Failed rows alone don't
hang — village2 flew 1,791 frames in this same log
carrying three. The remaining live suspect is a
GPU/SYNCDRAW stall on the first frame of the largest
scene yet, with the pool at <=5 KB free; a priced
contributor is texcache's missing negative cache —
every bind of a missing texture re-runs malloc + SD
fread + a failing TexInit, up to ~200 SD reads on
frame 0 — and source cannot separate that crawl from a
permanent stall. CORRECTION TO THE BUILD 20 VERDICT:
its "died mid-cast at ~1-2/14" was the same truncated-
capture artifact; both builds show ONE hang at/after
the cast load.
BUILD 22 FIXES RIDING ON THIS VERDICT: F-1 bound the
texture preload by real free space (stop at a cast
reserve; the rest stream on demand); F-2 count
successes, not attempts (CAST loaded=n/N line;
textures_loaded reflects reality); F-3 negative-cache
failed textures in texcache (no per-frame retry
storm); Lane C's load-phase flush gating (the whole
death window would have been on the card); class-67
log retention (EXIT clean marker + preserve-on-next-
launch); init-step linearSpaceFree trace; stage
largest-block probe at LOADFAIL; framebuffer canary;
flushed frame-0/1/2/5/10 brackets + miss counter.

EYES ITEMS: unchanged and still Nate's — Sandover
foliage alpha, half-rate background-cast motion. The
citadel cast look is no longer an eyes item: the cast
never honestly loaded. It returns when a citadel flight
survives its first frames.
