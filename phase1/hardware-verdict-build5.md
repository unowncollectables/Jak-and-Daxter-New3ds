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

# Jak Build 22 hardware verdict (log side) — Dec 4, 2026

Log: jakp0-s2-log-4a808ba2.txt, 1,861 lines, banner
"JakP0-Build 22", ends EXIT clean. Nate flew the card's
sequence minus Sandover: village2 FIRST, lavatube second,
citadel last. Village1 was not selected this run.

VILLAGE2 — CAST 9/9. THE TRIM WORKS. TEXBUDGET reads
exactly as designed (total=3,108,544 budget=2,059,968
reserve=2,073,952); preload latched at the reserve with
TEX resident=323/737 and the rest streamed (FINAL:
hits=721,589 misses=139 loads=462, resident peak
1,895,648 <= budget). Zero LOADFAILs. Warrior, gambler
and geologist — the three failures of Builds 19/20/21 —
all loaded and skinned (FINAL merc blocks present for
all 9). Post-cast lfree=1,117,184 against Build 21's
failure point of 91,776. Flew 1,611 frames, total_AVG
55.88 ms cull=off at the full 590,437 tris — slower
than Build 21's 50.26, and that is the full 9-char cast
skinning (bucket still dominant, 0.38–0.79 ms/char),
not a regression: Builds 19–21 priced a partial cast.
The village2 cast defect is CLOSED.

INITSTEP POOL TRACE — the clamp is localized, and it is
not staged consumption. pre=0 (counter not yet live),
gfx=31,941,632, c3d=31,679,488 (−262,144), scan
unchanged, bootgfx=31,676,416 (−3,072); level entry
reads 31,676,416 at village2 and 31,660,032 at the
later levels. The traced steps together spend ~265 KB.
~18.39 MB of the 48 MiB header never appears in lfree
at all: the pool is already ~31.94 MB at the first
post-gfx read. The effective ~32 MiB region is set at
or before gfx init reporting — region setup / loader
grant, below the harness. No further INITSTEP step can
find more; the next probe would be crt0/loader-side.

LAVATUBE — GEOFAIL as designed: after 19 chunks,
lfree=2,295,552, graceful LOAD FAILED return to the
selector. (Build 21: 20 chunks at lfree=291,456 — the
one-chunk/higher-lfree difference is in-flight chunk
accounting variance; the deliverable, a graceful
GEOFAIL with the pool intact, is identical.) The
residency merge (Build 23) replaces this path.

CITADEL — IT FLEW. THE DEATH IS GONE. 1,129 frames,
total_AVG 79.76 ms cull=off, 666,996 tris, EXIT clean.
FRAME brackets 0/1/2/5/10 all present, mretry=0
everywhere, fbinds climbing 180→2,690 — frame 0
renders; Build 21's frame-0 stall suspect is dead.
FBCK canary sums identical at all three stages
(39738 / 37518 / 37518, the same values village2
produced): the bottom framebuffer was never touched,
and no hang occurred, so there was no static event to
photograph this run. CAST loaded=8/14, success-counted
as built: the 5 Babaks, Keira (assistant-lavatube-end),
the blue cage and bluesage. The six failures — red
cage, redsage, yellow cage, yellowsage, green cage,
green-sagecage — all stop at lfree=33,536 lmax=16,768,
identical after every attempt: the failure plugs
restore the pool exactly, no leak. The mechanism is
now clean arithmetic on the geometry side: citadel
geometry leaves 1,010,048 B; the reserve latched the
texture preload fully off (TEX resident=0/1216, all
streamed on demand — FINAL hits=171,529 misses=150
loads=79, resident peak 144,576; the negative cache
holds, no retry storm), so the cast attempted against
the full ~1 MB — and the first 8 characters consume
it. What remains for citadel is geometry residency
(30.65 MB), the same class of problem lavatube just
got a window for; it is not a texture problem and not
a cast-loader problem. (Session note: FINAL merc
skin_frames=2740 is session-cumulative — 1,611
village2 + 1,129 citadel frames.)

LOG RETENTION (class 67) — PROVEN ON HARDWARE, both
directions. This run's third line: "preserved previous
run as jakp0-s2-log-crash.txt (no clean exit)" — Build
21's hang log survived this launch instead of being
overwritten. And this run ends EXIT clean, so its own
log stays live. The evidence-eating defect is closed.

SANDOVER — not flown; Build 19's 50.02 ms stands as
the last Sandover figure. The foliage-alpha eyes item
and the half-rate background-cast motion check remain
open and fold into Build 23's run.

FLAGS FOR BUILD 23 (carried to its card/merge):
(1) Village2 is closed — no trim-driven sequencing
needed; lavatube-first is the right card order.
(2) Citadel in B23 behaves exactly as here — CAST
8/14, clean flight — unless geometry residency
changes; the lavatube window is lavatube-only and
citadel geometry still resident-loads. The card must
promise 8/14 + a clean exit, not 14/14.
(3) The lavatube window's 20 MiB arena is carved from
the same ~31.66 MB effective pool the trace just
convicted — B23's memory budget must be stated
against 31.66 MB effective, not the 48 MiB header,
and its Azahar proof ran under the emulator's pool.

---

## Build 23 hardware verdict (Dec 4, 2026 — CIA build, lavatube residency)

Log: `jakp0-s2-log-845ee617.txt` (5,590 lines, from
`jak3ds/`). One launch, card order followed exactly:
lavatube → village2 → village1 → citadel, ending EXIT
clean. All four levels flew; no GEOFAIL anywhere; zero
LOADFAILs in the whole run; FBCK canary sums identical
at every stage of every level (39738 geometry / 37518
textures+characters) — the bottom framebuffer was never
touched.

### THE POOL EXPERIMENT — CONVICTED: the .3dsx grant was the clamp

Same 48 MiB heap request, new grantor. Build 22 (.3dsx
under the Homebrew Launcher) read lfree=31,660,032 at
every level entry. Build 23 (CIA, own exheader:
SystemModeExt 178 MB, 804 MHz, L2) reads:

- INITSTEP gfx lfree=83,022,848 (B22: 31,941,632)
- HEAP level=lavatube lfree=82,757,632
- HEAP level=village2/village1/citadel lfree=82,741,248

That is +51,081,216 B at level entry — 2.61× the .3dsx
pool. The ~32 MiB "effective region" was never a harness
or header problem: it was the launcher's grant, exactly
where the Build 22 INITSTEP trace localised it ("set
at/before gfx init, below the harness — region setup /
loader grant"). Every budget written against 31.66 MB
(the texcache trim, the cast reserve, the 20 MiB
lavatube arena pricing) is now conservative by ~51 MB;
re-statement belongs to the next build, with this log
as the evidence. One consequence landed in this very
run: see Citadel.

### LAVATUBE — LOADS AND FLIES ON HARDWARE (first time)

- WINDOW open tiles=78, arena=20,480 KiB, far=600,
  D_load=200 / D_evict=300 — as designed.
- Drain before frame 1: wanted=28, resident_tiles=28,
  resident=18,788 KiB. ✓
- CAST loaded=5/5 — Keira (assistant-lavatube-start) +
  energyhub + energybase + the two energydoor set-piece
  rows (bind pose by design, janim one-shot).
- Flight: 3,031 frames, FINAL total_AVG 29.70 ms
  (vs the Azahar proof's 18.54 — hardware is slower, as
  expected, and this is the first hardware number).
  total_MAX 826.40 is a single spike in one ~frame-480
  window (that window AVG 63.13); all other windows sit
  36–42 ms early, improving to ~37–40 late.
- Window FINAL: resident=17,022 KiB, peak=19,773 KiB —
  inside the 20 MiB arena ✓; loads=150, evicts=123,
  streamed=79.41 MiB; install_avg 0.579 ms,
  install_max 59.034 ms (the known spike shape).
  Texcache 268/268 resident, misses=0. Stage-end lfree
  after characters: 59,866,752 — the level that needed
  48.43 MiB whole now flies with ~60 MB to spare.
- Drawn share vs prediction (~335k / 30.8% at far-600):
  steady-state STAT windows drew 419k–445k tris
  (~40% of the 1,087,696 soup — ABOVE prediction); the
  whole-flight FINAL average is 266,648 (~24.5%),
  dragged by the orbit's sparse segments. Orbit-
  dependent; neither number matches the bench's 30.8%
  exactly, and the drawn cost is not the bottleneck
  either way at 29.70 ms.
- GEOMISS — the one miss against the card. Prediction
  was "small after the opening seconds" (Azahar read
  0). Hardware: geomiss_tiles=9,434,
  geomiss_frames=1,063 of 3,031 (35.1%). Zero through
  ~frame 90, then ~30 miss-frames per 30-frame window
  for the rest of the flight — the prefetch/lookahead
  does not keep up with the orbit on hardware (streamed
  rate decays 15.60 → 0.88 MiB/s across the flight;
  the 256 KiB/frame install cap plus real SD throughput
  is the priced suspect). By design a miss never stalls
  — it clamps the draw — so the flight is complete and
  stable, but visible holes en route are Nate's eyes
  call, and the window policy (lookahead distance /
  install cap / eviction aggressiveness: 123 evicts
  against 150 loads is churn) is the open lavatube
  item. NOT a flight failure; a policy-tuning lane.

### VILLAGE2 — regression clean

CAST loaded=9/9 (warrior/gambler/geologist included),
TEXBUDGET as carded (total=3,108,544 budget=2,059,968
reserve=2,073,952), FINAL 1,620 frames total_AVG
55.56 ms (B22: 55.88), cull=off. The Build 22 fix
holds under the CIA and the bigger pool.

### SANDOVER — timing only

CAST loaded=13/13. FINAL total_AVG 53.14 ms vs Build
19's 50.02 (+3.12 ms on the log's numbers; the full
13-char cast skins every frame). The foliage-alpha
verdict remains Nate's eyes — the log carries no
evidence either way and none is claimed here.

### CITADEL — 14/14: the promise is beaten by the pool

Carded at 8/14 + clean flight, because geometry
residency left ~1 MB under the .3dsx pool. Under the
CIA pool the arithmetic inverted: TEX resident=
1216/1216 (the full preload fit — B22 latched it
fully off), CAST loaded=14/14 — all five Babaks,
Keira, and all four cage/sage pairs including the
red/yellow/green sages that failed in B21/B22, every
one skinned in the FINAL merc list. Flight: 1,426
frames, total_AVG 63.13 ms, cull=off, full 666,996-tri
scene. Characters-stage lfree after the full cast:
41,661,952. The "citadel geometry streaming" future
lane is DEMOTED: with the pool convicted, citadel
does not need a window — it needs nothing; it is
complete as resident-loaded. Clean exit (below).

### TEARDOWN (class 44) — fix proven on hardware, voluntary path

The run's tail, verbatim order: TEARDOWN begin →
TEARDOWN appExit done → TEARDOWN C3D_Fini done →
TEARDOWN gfxExit done → EXIT clean. The marker now
sits AFTER the teardown it certifies, and the
brackets flushed. This was a voluntary (START) exit;
the parked path (TEARDOWN SKIPPED lines on a HOME
exit) was not exercised this run and remains the one
untested branch. Registry class-44 Jak cell updated
accordingly. Class 59 also confirmed in passing:
bench_seconds=90 appears in every level's config line
as the compiled default at work (each flight auto-
exited on the bench clock, no config edit).

### Class 38 / transitions

Four level transitions in one launch (lavatube →
village2 → village1 → citadel), every cast loaded
fresh with its own anims, no stale-pointer or
predecessor-anim evidence anywhere in 5,590 lines —
the unloadLevel resets are doing their job in the
exact sequence the audit feared. No retention line at
boot: Build 22 ended EXIT clean, so there was nothing
to preserve — class 67 behaving correctly in its
quiet direction too.

### Open items out of this run

1. Lavatube window policy tuning (GEOMISS 35.1% of
   frames): lookahead/install-cap/eviction churn.
   Eyes confirmation of visible holes is Nate's.
2. Class-44 parked branch: untested (needs a HOME
   exit run — folds into any future card, never a
   retest of this one).
3. Budget re-statement against the real ~82.7 MB
   pool (trim/reserve/arena were priced at 31.66 MB).
4. Sandover foliage-alpha eyes — still open.

## Build 24 hardware verdict (Dec 4, 2026 — lavatube prefetch v2, budgets, skinning r3)

Log: `jakp0-s2-log-2390ec1f.txt` (84 lines) + crash dump
`crash_dump_00000031.dmp` (3,068 B, Luma). Nate's whole
comment: "that was a fast one." He was right — this run
lasted one level-load and under ~30 frames of flight.

### Session shape — a clean load, then a hard termination in early flight

One launch, one level: lavatube (the card's first item).
The load was fully clean, stage by stage: INITSTEP pool
healthy (gfx lfree=83,006,464 — the CIA grant again),
WINDOW open (78 tiles, arena=40,960 KiB), initial drain
40/40 wanted tiles resident (24,992 KiB), Textures
268/268, CAST loaded=5/5, every stage's FBCK canary
normal. Flight began; FRAME brackets 0, 1, 2, 5, 10 all
print begin/rendered/end. Then the log stops. No STAT
line (first STAT is due at frame 30), no SPIKE line (no
frame exceeded 100 ms), no LOADFAIL, no EXIT marker.
**Death sits in frames 11–29 of the flight — roughly the
first second.** The dump proves a hard termination, not
a graceful failure path.

### The crash — CONVICTED: libctru GPU command-buffer exhaustion (svcBreak panic)

Dump decoded with the parser calibrated against Build
13's dump (every B13 ground-truth value reproduces).
Header: ARM11, type field 2. Registers:

- **PC = 0x00119CA8 = `svcBreak` itself** (libctru
  svc.s) — the process was stopped BY the break
  instruction, not at a faulting instruction.
- **LR = 0x00113F78, inside `GPUCMD_AddInternal`**
  (libctru gpu.c). r0 = 0 = USERBREAK_PANIC.
- The code dump matches the svc-stub region around PC
  instruction for instruction.
- The stack's return chain is the render path:
  harness draw → `C3D_DrawElements` →
  `C3Di_UpdateContext` → `C3Di_SetTex` → `GPUCMD_Add`
  → `GPUCMD_AddInternal` → svcBreak.
- FAR = 0xFFFEDEE7 / IFSR / DFSR are **stale residue,
  not a memory fault** — a break carries no fault
  address. Nobody should chase 0xFFFEDEE7; it is not a
  jump target.

The mechanism is in the installed libctru source
(gpu.c): `GPUCMD_AddInternal` calls
`svcBreak(USERBREAK_PANIC)` — commented "Shouldn't
happen" — when the command being added does not fit
the remaining GPU command buffer
(`gpuCmdBufOffset + paramlength + 1 > gpuCmdBufSize`).
The harness initialises citro3d at
`C3D_DEFAULT_CMDBUF_SIZE` (0x40000; main.c:5113).
**During an ordinary textured draw in early lavatube
flight, the frame thread's texture-set command found
the command buffer full.** This is the same panic class
as Serious Sam Build 17's dump 00000030
(GPUCMD_AddInternal guard) — there a draw flood filled
the buffer; here the buffer filled within ~30 frames of
a level B23 flew for 3,031.

Why B24 crossed a line B23 didn't — the honest state of
the evidence: the log carries no draw counts and no
cmdbuf telemetry (Jak's harness has no fill gauge —
Sam's does; that asymmetry is itself a finding), so
per-frame production vs cross-frame accumulation cannot
be split from this log alone. What the delta allows:
the only B24 changes that touch the volume of GPU
commands the render loop produces are the window's —
the initial resident set grew 28 → 40 tiles and the
in-flight wanted set widened (D_load 200→300 m,
lookahead horizon 2 s → 4–8 s), so more chunks stand in
the 600 m frustum from frame 0, each drawn chunk paying
its draws + texture binds (C3Di_SetTex is where the
buffer ran out). The fix (below) covers both readings.

### Suspect triage against the B24 delta

- **Skinning r3 — CLEARED as the crash mechanism.**
  The panic is in GPU command submission on the frame
  thread; skinning is CPU-side vertex work and emits no
  GPU commands. Frames 0–10 rendered the full 5-member
  cast with r3 paths live. Its timers were never
  measured (no STAT printed) — r3's hardware arbitration
  is still owed, but it did not kill this run.
- **Loader-thread core move — NEVER HAPPENED, and
  cleared.** The WINDOW line reads `thread_core=-2`:
  per main.c:1504–1510 that value is set only on the
  fallback branch, i.e. `threadCreate(..., core 1)`
  returned NULL and the loader was re-created with the
  old -2 placement. The refusal is explained by the
  RSF: `AffinityMask: 1` confines the process to
  core 0, so a core-1 thread create is outside the
  process mask. **Prefetch v2's read-starvation fix did
  not run as designed — B24 flew with B23's loader
  placement.** It also cannot be the crash: the
  faulting thread is the frame thread in a draw, and
  the loader thread's source touches only stdio +
  slot state (winLoaderThreadFn reads into staging;
  winFinishInstall runs on the frame thread) — it never
  calls C3D/GPUCMD, so no two-thread command-buffer
  interleave exists to convict.
- **Arena / budget changes — CLEARED by the log's own
  numbers.** Every stage completed with wide margins:
  post-geometry lfree=40,798,208; post-cast
  lfree=38,878,848; arena resident 24,992 KiB of
  40 MiB. No over-commit against the real pool.
- **Two staging slots — cleared with the loader
  thread** (same source reading: slot state machine is
  CPU bookkeeping; install completion is frame-thread).

### What B24 data exists — and what does not

- **GEOMISS: NO DATA.** The counters print only in
  STAT lines; the run died before the first one. The
  stricter visible-&&-!resident definition has never
  been exercised on hardware. Prefetch v2 is
  **unverdicted**, not failed — its one proven element
  is negative (the core placement was a no-op).
- **Skin timers: NO DATA** (same reason).
- Lavatube timing: NO DATA beyond "frames 0–10
  completed; no frame > 100 ms" (no SPIKE line).
- The load itself is a small positive: the enlarged
  drain (40 tiles, 24,992 KiB) and full-residency
  texcache (268/268 at budget=total, reserve=0)
  behaved exactly as priced.

### Class 67 — armed, not yet exercised

This log has no EXIT clean marker, so the retention
logic will rename it `jakp0-s2-log-crash.txt` on the
next launch. That has not happened yet (no relaunch
since the crash; Nate pulled the live-named file).
Expect the rename as the first line of the next run's
story, exactly as B22's run preserved B21's.

### Nate's eyes — texture colour is STILL wrong (second verdict item, UNCLOSED)

Nate, on this run before the crash: "all the textures
were still all rainbowy or dark or not right still" —
the same report he gave after Build 23 ("textures are
still rainbows"), which covered all four levels. Filed
as his eyes verdict on B24 (lavatube seen) and as a
standing defect across builds. Scoping against the
existing evidence:

- **Not the B19 mechanism.** B19's defect was ETC1A4
  *alpha* — nibble permutation + polarity, convicted by
  witness pixels and fixed. This is *colour*: hues
  wrong ("rainbowy") and/or intensity wrong ("dark").
  Different mechanism, still open.
- **Level-dependence: none visible.** Reported on
  every level he has seen (B23: village1, village2,
  lavatube, citadel; B24: lavatube). The defect rides
  the shared texture path, not a level's data.
- **Format-dependence (ETC1 vs ETC1A4): cannot be
  separated from existing evidence.** His view is the
  composite scene; no per-format hardware census
  exists. The two symptom words may be one defect or
  two: "rainbowy" is the shape of block-structured
  colour error (ETC1 endpoint/modifier interpretation
  differing between the converter's model and the
  PICA200 decoder); "dark" is the shape of intensity
  loss (modifier-table intensity selection, a TEV
  combiner scale, or gamma/colour-space handling in
  the harness's texture path).
- **This is the registry's class-42 shape.** The
  bundles verify perfectly against the converter's own
  reference at every gate (census, multiset, bit-exact
  re-issue) — and the hardware-sampled picture is
  wrong, while Azahar has never reproduced it (B24's
  Azahar smoke produced no log at all). Bytes perfect,
  picture wrong, emulator-clean: if the fault is real
  it lives in the gap between the converter's ETC1
  model and the PICA decoder, or in the upload path's
  per-texture format flags. (Distinct from the B21
  "rainbow static" — that was a bottom-screen
  framebuffer event, canary-cleared in B22; this is
  texture colour in the 3D view.)
- **Discriminator for a future build (named, not run
  here): "TEXPROBE"** — synthetic known-answer
  textures (solid primaries, a hue ramp, a grey ramp,
  a checker) pushed through the SAME converter as
  ETC1 and as ETC1A4, drawn 1:1 on hardware and
  photographed, against the converter's own software
  decode of the same blocks; plus an upload census
  line per texture (converter-declared format vs the
  format actually passed to C3D_TexInit). One run
  separates encoder-model vs decoder vs format-flag
  vs colour-space: block-structured hue shift →
  endpoint/modifier interpretation; uniform darkening
  → intensity/gamma; one format clean, the other
  wrong → the format-specific path.

### Fix shape for the next build (fix-forward, no reverts)

1. **Command buffer**: raise the citro3d command
   buffer explicitly above `C3D_DEFAULT_CMDBUF_SIZE`
   at C3D_Init (megabytes are affordable at this pool)
   AND add the missing gauge — per-STAT cmdbuf
   high-water + drawn draws, the telemetry Sam's port
   already carries — so the next run proves the margin
   instead of assuming it. If the gauge convicts
   single-frame production, add a mid-frame split
   (Sam B18's C3D_FrameSplit pattern) rather than a
   bigger buffer alone.
2. **Affinity mask**: RSF `AffinityMask: 1 → 3` so
   the loader's core-1 placement can actually take;
   the WINDOW line's `thread_core=` is the proof on
   the next log. (Independent of the crash; it makes
   B24's headline fix real for the first time.)
3. **TEXPROBE** as scoped above, when the texture
   lane is scheduled — it is the only named route to
   closing Nate's oldest open eyes item.

## Build 25 hardware verdict (Dec 4, 2026 — cmdbuf fix, affinity retry, TEXPROBE)

Log: `jakp0-s2-log-ae85a80d.txt` (1,517 lines) + Nate's
run video. One launch, ONE level: lavatube only — no
village1 / village2 / citadel this run, so their card
items (CAST regressions, Sandover FINAL, village1 skin
timers proper) have **no data** and stay open. Session
shape: TEXPROBE stage (invisible — §5) → lavatube load
clean (drain 40/40 tiles, textures 268/268, CAST 5/5)
→ 2,771 frames of flight → voluntary TEARDOWN brackets
→ EXIT clean.

### LAVATUBE SURVIVAL — the B24 crash is CLOSED

B24 died in frames ~11–29 of this level. B25 flew
**2,771 frames, total_AVG 32.49 ms** (≈90 s — the full
bench), FINAL window resident 27,767 KiB, peak
32,810 KiB inside the 40 MiB arena, texcache
hits=1,694,518 / misses=0 / loads=268. The crash class
is closed on hardware, not just in Azahar. (total_AVG
vs B23's 29.70 ms is not a regression claim either
way: different residency regime — 40-tile arena with
337 loads / 290 evicts vs B23's 28-tile window — plus
the spike train below; total_MAX 805.63 ms is the
frame-420 spike, not a trend.)

### CMDBUF — margin proven; the old cap would have died again

`cmdbuf_run=66,146` words (worst single frame;
`cmdbuf_seg` identical), FINAL window `cmdbuf_hw=
55,394`, `cmdbuf_splits=0`, `cmdbuf_cap=1,048,576`.
The gauge's first hardware read is the conviction:
**the worst frame of this flight produced 66,146
words — 610 words OVER B24's 65,536-word buffer.**
The raised buffer was not headroom luxury; at B25's
residency the old cap panics again on this very
flight. Utilisation of the new cap: 6.3%. The split
guard (75% threshold = 786,432 words) never came
within 12× of firing — it stays as structural
insurance, removable only on future gauge evidence.
INITSTEP prices the fix as designed: gfx
lfree=82,998,272 → c3d lfree=78,803,968 (the 4 MiB
buffer, linear-allocated at C3D_Init).

### GEOMISS — prefetch v2's first verdict: a 27× improvement

Strict counters (visible && !resident — the B24
definition, *stricter* than B23's): **geomiss_tiles=
343, geomiss_frames=321 of 2,771 frames (11.6%)**,
and the FINAL window reads geomiss 0/0 — the tail of
the flight was clean. Against B23's looser-definition
9,434 tiles / 1,063 frames (35.1%), that is ~27×
fewer missed tiles and ~3.3× fewer miss-frames
*despite the stricter counting*. Streamed
168.85 MiB at 1.88 MiB/s. Prefetch v2 is verdicted:
the arena/horizon/cap/slot changes work. One
qualification, next section: they worked without the
core move they were designed around.

### AFFINITY — the mask changed inside the shipped CIA; the kernel still refused core 1

`WINDOW ... thread_core=-2` — again. The code is
unambiguous (main.c:1540–1549): `win_thread_core` is
set to 1 only when `threadCreate(..., core 1, ...)`
returns a handle; -2 is assigned **only** in the
fallback branch after that create returns NULL. So
the core-1 create failed on hardware a second time.

Artifact check, byte-level: the shipped B25 CIA's
exheader differs from B24's at exactly **one**
system-caps byte — 0x20E (the AffinityMask byte),
0x34 → 0x3c — the remaining 10 diff bytes are the
usual section size/hash churn, and the B23→B24 diff
shows **no** caps change at all. The RSF
`AffinityMask: 1 → 3` change therefore *did* land in
the shipped CIA, and the kernel still refused the
thread. **The B24 verdict's mechanism ("AffinityMask:
1 confines the process to core 0") is falsified as
the complete explanation.** What refuses core 1 is
still open. Prefetch v2 has never run on core 1 in
any build; its GEOMISS verdict above was earned
under the default-core placement, same as B23/B24.

Next discriminator (B26): log the granted mask at
boot (`svcGetProcessAffinityMask` — what the kernel
actually gave the process, vs what the CIA declares)
and a logged create attempt on core 2 (the RSF
declares core-2 access). One boot separates
"declaration not granted" from "granted but create
refused."

### TEXPROBE — the stage ran perfectly and presented nothing

Nate: the probe screen **displayed nothing** — no
photo was possible. The log proves the stage itself
executed end-to-end: probe.j3dt parsed, **16/16
census lines, declared == passed on every record**
(ETC1→GPU_ETC1, ETC1A4→GPU_ETC1A4, RMSEs as
generated), `TEXPROBE showing count=16`, and the
present loop ran **1,563 frames** before exiting to
the selector. (The level path's TEXUP census also
ran: 268 lines, one per lavatube texture.)

The decisive detail is *what* was invisible: not
just the 16 textured panels but the **untextured
magenta backdrop quad** — vertex colour only, drawn
first, needing no texture, no upload, no format.
Its absence acquits the textures, the converter and
the upload path in one stroke: whatever failed,
failed at frame level. Static comparison against
`uiPresent` (the hardware-proven boot-UI path)
shows probeStage's loop mirroring it call-for-call
— same target (SetOutput GFX_TOP at creation), same
shader and uniforms, same attribute format, same
winding, same depth/alpha-test disables, same
FrameBegin/FrameEnd. The probe-only deltas are
three: the textured binds, its AlphaBlend/TexEnv
reconfiguration, and its position as the **first
presenter of the boot** (every proven UI present in
this harness — selector pulse, load bar — happens
after probeStage returns). The log cannot separate
(a) probe-only state poisoning its own frames from
(b) a first-presentation timing fault. Mechanism
**not convicted**; the stage is recorded as a
presentation failure, not a texture result.

Fix shape for the next build: move the probe panels
**inside the first level's opening frames**, drawn
by the flight renderer whose presentation is
hardware-proven every build, census lines unchanged
— the discriminator must not depend on a boot-stage
screen presenting. If a boot-stage screen is ever
retried, present one `uiPresent` panel immediately
before it: panel visible + probe black convicts
probeStage's draws; panel also black convicts
boot-order presentation.

### Texture colour — Nate's video: both halves in one flight (class 42)

The video is the strongest texture evidence yet.
Frame at ~5 s: the lavatube geometry renders as
**black silhouettes against the pale-blue clear
colour** — surfaces that should sample textures
render black/absent. Frame at ~11 s: the surfaces
that *do* sample — the energy-hub structures —
render as **rainbow static noise**. Nate's two
words from B23/B24 are two symptoms, now separated
on video in a single flight: "dark" = black/
untextured surfaces; "rainbowy" = noise-sampled
surfaces.

Log side, same flight: texcache hits=1,694,518,
misses=0, loads=268/268 — the cache believes every
fetch lands while the sampled picture is noise or
black. That is registry **class 42** in its purest
record yet (bundles verify against the converter at
every gate; counters perfect; hardware picture
wrong; Azahar never reproduces). Distinct from
B21's "rainbow static" (a bottom-screen framebuffer
event, canary-cleared in B22). Registry note: class
42's Jak branch gains the two-symptom split and
this run's citation. The TEXPROBE failure above
costs exactly here — the instrument built to
separate encoder vs decoder vs format-flag vs
colour-space produced no reading, so the colour
investigation stays open with the probe-in-level
discriminator as its named next step.

### SPIKEs — an exact 420-frame grid; the window is acquitted for the big ones

Nine SPIKE lines, **all on exact 420-frame
multiples** (420, 840, 1260, 1680–82, 2100,
2520–21). The three largest — 805.63 / 785.53 /
768.75 ms at frames 420/840/1260 — carry **zero**
window activity (loads=0, evicts=0, install
bytes=0, cell_ms=0.00, slots idle): the streaming
window did not cause them. The 1680–1682 cluster
*is* install-attributed (a 1,048,576 B install;
install_max 143.759 ms was already set during the
initial drain; cell 37.13 ms at 1682), and 2521
carries a 262,144 B install at 117 ms. The
420-frame periodicity of the idle spikes is an
observed pattern, mechanism unconvicted (STAT
blocks print every 30 frames, so it is not the
STAT write itself; a periodic harness event on a
420-frame cadence — e.g. a stdio flush cycle — is
a candidate, not a claim). B26 discriminator:
phase tags on the SPIKE line so the stalled frame
names what it was doing.

### Skinning r3 — first hardware timers: walk delivered, bucket did not

Lavatube's cast is CAST 5/5, and its two
every-frame mercs give r3 its first hardware read
(first STAT window, same mercs and idle anims,
B23 → B25):

| merc | skin_avg | sub_walk | sub_bucket |
|---|---|---|---|
| assistant (Keira) | 1.293 → 1.303 | 0.253 → 0.213 | 0.760 → 0.813 |
| energybase | 1.224 → 1.296 | 0.062 → 0.052 | 1.017 → 1.099 |

(energydoor sub_bucket at FINAL: 0.317/0.319 vs
B23's 0.215/0.216 — same direction.) The walk stage
delivered (−16% sub_walk on both mercs). The
bucket stage is flat-to-worse everywhere on
hardware, and skin totals are a wash — **the
modelled 0.8–1.6 ms/frame saving does not appear
in lavatube's cast.** INTEGRATION.md named
hardware's sub_bucket as the arbiter; it rules
against the bucket stage for these mercs. (Scope
honestly: idle-anim mercs at the lavatube start,
not the citadel babak case the host gate flagged
at ×1.12.)

### Exit / retention

TEARDOWN begin → appExit → C3D_Fini → gfxExit →
EXIT clean: the class-44 **voluntary** path proven
again. No SKIPPED lines — the parked (HOME-exit)
branch remains untested; the card's optional
fold-in was not taken. Class 67 exercised at
launch: B24's exit-less log was preserved as
`jakp0-s2-log-crash.txt` (header line 3) ✓.

### Open items out of this run

- Texture colour (class 42): probe-in-level
  discriminator is the named next step (B26 shape).
- Affinity: granted-mask readback + core-2 attempt.
- SPIKE 420-grid: phase tags.
- No-data card items: village1/citadel/village2
  (CAST 14/14 and 9/9 regressions, Sandover FINAL,
  foliage eyes) — they ride the next run that
  visits them; no retest of B25 is asked.
- VIS remains the scoped next big lever; Nate's
  Phase 0 gate decision still owed, no clock.

## Build 26 hardware verdict (Dec 4, 2026 — affinity readback, TEXPROBE-in-level, spike phase tags)

Log: `jakp0-s2-log-6823a1ec.txt` (4,310 lines). One
launch, TWO levels: lavatube (full flight) → citadel
(short flight). Village1 and village2 were **not
visited** — their card items have no data again
(below). The three videos Nate uploaded with this
batch are **all JK M4-5 footage** (jkaGL console
lines, M4 frame counters, JK menu labels, texSub
counters — identified frame by frame); **none is
Jak's, and no probe photo was sent.** That fact
decides the TEXPROBE section. Session ends in the
full TEARDOWN bracket → EXIT clean (voluntary path
again; no SKIPPED lines, parked branch still
unexercised).

### AFFINITY — SOLVED: the grantable second core was core 2 all along

The readback probe ends the three-build question
with primary evidence (log lines 9–13):

```
AFFINITY declared mask=0x3 core2_access=1 (jak-178.rsf)
AFFINITY granted res=0x00000000 mask=[3,0,0,0] ideal_res=0x00000000 ideal=0
AFFINITY create core=1 res=0xe0a01839 REFUSED
AFFINITY create core=2 res=0x00000000 GRANTED
AFFINITY verdict loader_core=2 (loader gets a core of its own)
```

And the WINDOW line proves the placement flew:
`thread_core=2 sliced=0` — the loader ran on core
2, its own core, for the first time in the
programme; the sliced-reads fallback never engaged.
What the evidence says about the B24/B25 mystery:
the AffinityMask was never the deciding variable
for core 1 — under this title's exheader the raw
create on core 1 is refused (0xe0a01839) while the
create on core 2, the core the RSF's core-2-access
declaration names, is granted. B24's mechanism
("mask 1 confines") was already falsified by B25;
B26 replaces it: **the second core this title can
have is core 2, and it now has it.** Prefetch v2
finally runs under the placement it was designed
around (B23–B25 all flew it on the fallback
placement and it still delivered — the GEOMISS
numbers below were earned the hard way and now
hold with the loader off the frame core).

### LAVATUBE — survival holds; GEOMISS improves again, loader on its own core

**2,797 frames, total_AVG 32.19 ms** (B25: 2,771
frames / 32.49 ms — a wash on timing, claimed as
nothing more). CAST 5/5, drain 40/40, textures
268/268, texcache hits=1,670,864 / misses=0.
Streamed 168.95 MiB at 1.88 MiB/s (332 loads / 285
evicts), install_avg 1.595 ms, install_max
122.416 ms.

GEOMISS (strict counters, identical definition):
**316 tiles / 292 frames = 10.4% of frames**, vs
B25's 343 / 321 (11.6%) — a further modest
improvement, and the FINAL window again reads
geomiss_win 0/0: the tail of the flight was clean.
Cmdbuf: worst frame `cmdbuf_run=66,102` words
(B25: 66,146 — the same frame shape), 6.3% of the
1,048,576 cap, `cmdbuf_splits=0`. The B24 crash
class stays closed with the loader now competing
for nothing on the frame core.

### SPIKE phase tags — CONVICTED: the 420-frame spike is the harness's own statistics print

Every grid spike carries `stats_fired=1` and a
banked `ph_stats_prev` that accounts for
essentially the whole spike, with `ph_tail=0.00`:

| frame | spike ms | ph_stats_prev | ph_win | ph_render |
|---|---|---|---|---|
| 600 | 741.14 | 721.82 | 0.09 | 19.21 |
| 1020 | 896.23 | 833.16 | 57.17 | 5.88 |
| 1440 | 133.70 | 120.74 | 0.09 | 12.85 |
| 1860 | 133.72 | 115.27 | 0.10 | 18.34 |
| 2280 | 770.99 | 760.53 | 0.08 | 10.36 |
| 2700 | 797.91 | 784.25 | 0.09 | 13.56 |

The mechanism, exactly as the B26 worklog's
sampling note predicted: printStats fires on the
420-frame cadence; its cost — the STAT block's
stdio write + flush to SD — lands after the call
returns, inside the following interval, and the
banked tag charges it to the frame that contains
the tail. That frame is the "spike." `logbuf_pos`
at the grid spikes climbs steadily (~+2,000 per
interval, 20,611 → 30,734) and does **not** hug a
32,768 wrap at spike frames, so this is not a
buffer-boundary effect — it is the print+flush
cost itself, 115–833 ms depending on flush state.
`ph_spikewrite_prev=0.00` throughout acquits the
SPIKE line's own write. **The periodic spike is a
bench-harness artefact — the harness narrating
itself — not window, not render, not game.** The
window is acquitted a second time, now by direct
measurement (ph_win ≈ 0.1 on the pure grid
spikes). Fix shape (cheap, whenever a build wants
it): shrink/defer the STAT print, or move the
flush off the flight path; it is bookkeeping, not
flight behaviour, and no flight verdict in
B23–B26 should be read through it.

Two non-grid spikes, for the record: frame 180
(107.51 ms — mixed early-flight activity:
win_loads=1, a 777,102 B install, cell 18.25 ms,
ph_stats_prev 60.39) and frame 181 (333.77 ms,
the flight's total_MAX). Frame 181's tagged spans
sum to ~26 ms (ph_render 25.96, stats_fired=0),
so ~300 ms sits outside every tagged span — the
tags do not convict it; it falls inside the probe
window (frames ~172–198) but nothing in the log
ties it to the overlay. Recorded as an unexplained
one-off, not part of the grid pattern.

### TEXPROBE-IN-LEVEL — the instrument executed perfectly; the eyes evidence does not exist

Log side, flawless: census **16/16, declared ==
passed on every record** (ETC1→GPU_ETC1,
ETC1A4→GPU_ETC1A4; RMSEs as generated — solids
1.00–1.15, checker 0.00, grey ramp 1.17–1.35,
hue ramp 4.72–5.45, bars+alpha 1.00/3.10). The
overlay armed on lavatube, `TEXPROBE flight
showing` fired, and it ran the **full window:
`TEXPROBE flight done frames=198
reason=timeout`** — the panels were up for the
whole ~10 s (not dismissed by A), drawn by the
flight renderer whose presentation is
hardware-proven, inside the level whose textures
are on record. Every precondition the B25 verdict
named was met.

Eyes side: **nothing.** Nate sent no probe photo,
and the three videos uploaded with this run are
all JK M4-5 footage (see the header) — no frame
of any of them shows the panels, the flight, or
a Jak screen. So the colour separator has
produced **no reading for the second consecutive
build**: B25's probe never presented; B26's probe
presented and was not photographed. The
encoder / decoder / format-flag / colour-space
question stays exactly where B25 left it, and
registry class 42's Jak branch stays
**PRESENT-open** on the B23–B25 evidence (the
two-symptom split) alone. No retest of B26 is
asked: the probe code and `probe.j3dt` ride B27
unchanged, and the photo ask folds into B27's
lavatube opening — one photo in the first ~10 s
of that flight closes this item.

### In passing — citadel holds; village1/village2 have no data

**Citadel: CAST 14/14** (log line 2908) — B23's
count holds in B26. Flight: 1,404 frames,
total_AVG 64.15 ms (B23: 63.13 ms / 1,426 frames
— holds), texcache 1216/1216 loads, misses=0,
cmdbuf_hw=24,826, splits=0, total_MAX 874.89 ms
(one spike of the same bookkeeping family).
Citadel's sub_bucket reads in passing: babak
0.569–0.570 (four instances), sages 0.648–0.822,
cages 0.114–0.115 — the same flat family as
lavatube's, corroboration only.

**Village1: not visited.** The card's named
second data set for sub_bucket (village1's cast)
has **no data** for the second run in a row; the
bucket-stage question stays open on lavatube +
citadel evidence only, and the foliage-eyes item
(open since B23) gets no read either — no
village1 visit, no Jak video. **Village2: not
visited** — the CAST 9/9 regression stays
unverified since B22. All three items fold into
the next run that visits those levels (B27's
card flies every level for its VIS A/B pairs,
which covers village1/village2 by construction).

### Exit / retention

TEARDOWN begin → appExit done → C3D_Fini done →
gfxExit done → EXIT clean: the class-44
**voluntary** path proven again. No SKIPPED
lines — the parked (HOME-exit) branch remains
untested, as designed.

### Open items out of this run

- Texture colour (class 42): the probe photo —
  third build asking, folded into B27's lavatube
  opening. The instrument is proven; only the
  photo is missing.
- Village1 skin timers (sub_bucket's second data
  set) + foliage eyes + village2 CAST 9/9: ride
  B27's all-level card.
- The stats-print spike is convicted and cheap
  to fix (shrink/defer the print or its flush);
  it is harness bookkeeping, sized at up to
  ~0.9 s every 420 frames of bench flight.
- Frame 181's ~300 ms untagged stall: one-off,
  unconvicted; if it recurs with tags in a later
  log it earns a second look.
- Affinity is CLOSED (loader_core=2,
  thread_core=2, sliced=0). No further affinity
  work is queued.
- Nate's Phase 0 gate decision still owed, no
  clock.

## Build 27 hardware verdict (Dec 4, 2026 — VIS integration: culling beats prediction, submissions eat the win on lavatube)

Log: `jakp0-s2-log-1a189693.txt` (1,346 lines). **One
launch, ONE level: lavatube, vis=1 only.** Village1,
village2 and citadel were **not visited**, and the
card's Launch 2 (vis=0) is not in this log — every
pair item for those levels, and every vis=0 arm
except lavatube's standing B25/B26 baseline, is
**no-data** (below). Session ends in the full
TEARDOWN bracket → EXIT clean (voluntary path;
parked branch still unexercised). Affinity holds:
`loader_core=2`, WINDOW `thread_core=2 sliced=0`.

### VIS on lavatube — the headline pair (FINALs, same 90 s orbit bench)

| measure | predicted (spec/card) | B25 cell-only | B26 cell-only | B27 vis=1 |
|---|---|---|---|---|
| drawn_tris_avg | ≈237k (21.8% of 1,087,696) | 287,895 (26.5%) | 281,504 (25.9%) | **168,784 (15.5%)** |
| drawn_draws_avg | ≈3,804 | 550.5 | 536.4 | **2,622.0** |
| total_AVG | — | 32.49 ms | 32.19 ms | **39.86 ms** |
| frames | — | 2,771 | 2,797 | 2,258 |
| cmdbuf peak (words) | — | 66,146 | 66,102 | **361,904** |

**Culling: better than predicted.** VIS drew 15.5%
of the soup against the host prototype's 21.8% —
and a 41% cut against the cell-only arm's own
hardware FINALs (287,895 → 168,784). The visgroup
tables, the sphere tests and the tour/window
composition all do on hardware what the host said
they would, and then some. VIS trailer on the
window path: spheres=12,502, segments=16,184,
vruns_at_drain=10,156, RAM 642,416 B (inside the
spec's ~0.72 MB worst-level accounting).

**Frame time: the named risk is CONVICTED on
lavatube.** By the card's own rule — drawn down
AND total_AVG down = the lane pays; drawn down
but total_AVG up = submissions ate it — lavatube
is the second case: total_AVG **rose +7.67 ms
(+23.8%)** over B26 (32.19 → 39.86) while drawing
113k fewer tris per frame. Submissions went
536 → 2,622 draws/frame on average (4.9×), with
the dense opening windows running a cumulative
~6,650 draws/frame (frames 30–390, the flight's
56–90 ms stretch). The GPU command stream tells
the same story: cmdbuf peak **361,904 words —
34.5% of the raised cap, 5.5× B26's worst frame**
— absorbed with `cmdbuf_splits=0` only because
B25 raised the buffer; at the pre-B25 stock size
this flight is the B24 panic shape several times
over. The tri savings are real and banked; the
per-submission cost is the tax that ate them.
**The named fallback — frame-time coalescing of
adjacent vruns — is the next build's work, on
this evidence, for lavatube at minimum.** The
other three levels' pairs are unmeasured; the
spec predicted citadel as the worst submission
load (~6,252/frame), so coalescing should be
designed against citadel's numbers, not
lavatube's, when those flights exist.

### Lavatube non-regressions

- **GEOMISS: 242 tiles / 227 frames = 10.05%**
  of 2,258 frames (strict counters) vs B26's
  10.4% — non-regression holds; FINAL window
  reads geomiss_win 0/0, tail clean. VIS did not
  starve the window.
- Texcache: hits=6,058,315, **misses=0**,
  loads=268. Window: drain 40/40, resident peak
  32,810 KiB inside the 40 MiB arena, streamed
  162.71 MiB. install_avg 1.829 ms (B26: 1.595),
  install_max 134.325 ms.
- **CAST 5/5** (lavatube's full cast).
- FBCK/pool: INITSTEP gfx lfree=82,990,080 —
  the CIA pool holds.

### TEXPROBE — overlay ran its full window; no photo, again

Census **16/16, declared == passed** on every
record (identical RMSE set to B26). In flight:
`TEXPROBE flight showing` fired after CAST, and
the overlay ran to completion —
`TEXPROBE flight done frames=144
reason=timeout` — the full ~10 s at the opening
flight's heavy frame rate, drawn by the proven
flight renderer. **Nate sent no photo this run
either** (his message with the log: "i dont know
how important they are anymore"). Recorded as
run-state only: the instrument executed, the
reading does not exist. **The colour question
stays open on the B23–B25 two-symptom evidence
alone** — no new evidence for or against any
branch of class 42's Jak cell from this run.

### SPIKE tags — the B26 conviction holds, at both magnitudes

The routine grid spikes sit on the 30-frame STAT
cadence, every one with `stats_fired=1` and
banked `ph_stats_prev` ≈ the spike's excess
(46–57 ms; e.g. frame 240: 107.09 ms with
ph_stats_prev 50.22, ph_win 0.08 — window
acquitted again). The two outsized events are
the same mechanism at flush weight: **frame 810:
718.67 ms, ph_stats_prev=703.40** and **frame
2040: 752.29 ms, ph_stats_prev=713.90**, both
stats_fired=1, ph_tail=0.00. Non-stats spikes
remain install-attributed (frames 154,
1621–1625, 2161: ph_win 26–53 ms on 1.0–2.1 MB
installs). Nothing in the spike record is
window-, render- or VIS-caused; the stats print
remains convicted bookkeeping awaiting its
cheap fix.

### SKIN (lavatube cast only)

Assistant sub_bucket 0.810 / sub_walk 0.213;
energybase sub_bucket 1.104 / sub_walk 0.052 —
the same lavatube family as B25/B26 (bucket
dominant, walk delivered small). **Village1's
second data set: no data** — village1 was not
visited for the third run running.

### No-data register (this log)

- Village1 / village2 / citadel: no flights —
  no VIS pairs, no total_AVG deltas, no CAST
  (citadel 14/14 and village2 9/9 unexercised),
  no village1 skin set, no foliage eyes.
- vis=0 Launch 2: not in this log for any level.
- TEXPROBE eyes: no photo (above).
- Class-44 parked branch: unexercised.

### What B27 proves, stated plainly

VIS works — the culling is real, conservative
(no new holes beyond the GEOMISS rate is
consistent with geomiss_win 0/0 and misses=0),
and cheaper in tris than its own prediction.
What doesn't work yet is paying 2,622
submissions a frame for it on lavatube: the
lane's win is currently spent at the submit
boundary. Coalescing adjacent vruns is the
convicted next step; the remaining levels'
pairs and the citadel submission worst case
are still owed by future flights.

## Build 29 hardware verdict (Dec 4, 2026 — walk mode: Nate in Sandover on foot; B28's contents fly for the first time)

Log: `jakp0-s2-log-ab9730df.txt` — ONE launch,
village1 WALK only, 24,485 frames, EXIT clean.
Nate sent no photo and no walk sentences with
this batch; every eyes item on the card stays
open and is registered as such below.

### WALK MODE — WORKS: the harness is a place now

- walkLoop ran: `WALK ENTER level=village1
  spawn=(0.0,1.85,-30.0)`, support grid built
  from the resident mesh (508,695 tris,
  3,777,974 refs, grid 2026x1344). Every
  STAT/FINAL carries `runmode=walk` — the
  field discipline held; no walk number in
  this log can be misread as a bench number.
- Session shape, from the 1 Hz trace (725
  `WALK pos=` lines): **581 lines (~9.7 min)
  standing at spawn** — dist=0.0, g=1,
  sup=1.85, bank=stance, zero drift, zero
  sink: the grounded rule holds an idle
  player indefinitely. Then ~144 lines of
  play: **dist=670.1 m, jumps=49, air=36.9 s,
  blocked=113**. Banks exercised (trace
  seconds): stance 598 / run 84 / walk 7 /
  air 36 — all four clip banks (stance 11 /
  walk 16 / run 16 / air 8 frames) loaded at
  entry and used.
- **Grounded integrity: across all 725 trace
  lines, ZERO grounded (g=1) lines with
  pos_y − sup > 1.0.** No fall-through while
  grounded, anywhere — not at idle, not on
  the fields loop, not on the west excursion.
  The design's core promise (support is
  ref-relative; no support at destination =
  wall, never a fall) held on hardware for a
  full session.
- `WALK FINAL dist=670.1 respawns=2
  (water=1 fall=1) blocked=113 jumps=49
  air=36.9s frames=24485` — printed at exit,
  matches the trace line by line.
- Frame cost in walk: session total_AVG
  **32.76 ms** over 24,485 frames (idle-
  inclusive — a session average, not a play
  cost); spawn-view STAT windows 29.93–33.49
  ms at drawn_tris_avg 193,693 /
  drawn_draws_avg 495.0, vis=1 + cull on.
  cmdbuf peak 32,250 words (3.1% of the
  raised cap), splits=0 — B25's buffer raise
  is not stressed by ground-level play.

### C-STICK — PROVEN on hardware, the proof line fired

`WALK CSTICK irrstInit=0x00000000 live=1
n3ds=1` at entry, and `WALK CSTICK
first=(33,-11)` during play — the first
post-deadzone nub read (|33| over the 28
deadzone), logged just after his first steps
(first dist>0 trace line precedes it by ~90
log lines). The IRRST analog path is read on
the real unit — not the digital bits, not
just coded. camyaw ranges −2.44…+3.04 across
the play trace: the camera orbited in play.
Whether the orbit *felt* right (direction /
sign) is eyes — no sentence this batch, so
`WALK_RIGHT_SIGN` stays unverdicted, neither
confirmed nor flipped.

### The two respawns — both are the design working; one nuance named

- **Water (n=1), the card's dunk verbatim:**
  jumped from a height west (−27.9, 9.06,
  g=1, stance) → airborne descent with
  seabed support reading −1.13/−2.45 →
  `WALK RESPAWN reason=water
  at=(-33.3,-1.24,10.7)` — feet below sea
  level, dunk, back at spawn.
- **Fall (n=2), the named v1 trap,
  exercised:** he ran/jumped west along the
  channel (airborne hops, sup≈1.3–1.4),
  landed at (−39.6, 1.30, −18.9), then went
  airborne at (−43.0, 0.63, −16.0) where the
  sampler's only support reads −0.32 — and
  descended *past* it (next trace:
  (−46.8, −20.99, −11.2), sup still −0.32)
  until the fall respawn caught him at
  (−48.8, −40.12, −9.0). Two facts, kept
  separate: (1) this is **not** a grounded
  fall-through — g=0 throughout the descent;
  the grounded rule is unbreached in the
  whole trace. (2) The open nuance: an
  airborne descent crossed the sampler's
  own reported support (−0.32) without
  landing on it. A 1 Hz trace cannot say
  whether the landing test is per-frame
  crossing (tunnelled at fall speed) or
  cell-keyed (his XZ had left the cell that
  reported −0.32); recorded as the walk
  lane's open sub-question. The collide
  extractor retires the class; meanwhile
  the respawn is the safety net, and it
  fired.

### Village1 cast — 13/13, and the sub_bucket second data set

- `CAST loaded=13/13`. Full-cast skin cost,
  summed FINAL skin_total_avg ≈ **6.17
  ms/frame** across the walk session, vs
  B19's ~8.1 ms all-in cast pricing —
  direction consistent with skinning r3's
  walk stage delivering; different
  instrument, recorded as consistent, not
  proven.
- **sub_bucket, village1 FINALs — the
  arbiter's second data set:**
  assistant **0.817** (lavatube B25: 0.813 —
  same merc, same number), sage 0.700,
  eichar 0.550, yakow ×5 0.551–0.555,
  farmer 0.504, explorer 0.473, sidekick
  0.250, sharkey 0.238, evilplant 0.039.
  Bucket is the dominant sub-stage for 11
  of 13 mercs, 3–8× sub_walk (0.027–0.209)
  on the same rows. **Both data sets now
  agree: the bucket stage's modelled win
  does not appear on this cast shape on
  either level; sub_walk is the small stage
  everywhere.** The question INTEGRATION.md
  left to hardware is answered — flat on
  lavatube, flat on village1.

### B28's arithmetic — the mechanism runs on hardware; the card's lavatube read has NO DATA

- This log contains **no lavatube flight**
  (no WINDOW lines, no GEOMISS; TEXPROBE
  armed at boot, overlay never flew). The
  card's table — total_AVG < 32.19 vs B27's
  39.86 at drawn ≈169k, draws 2,622 → the
  hundreds — is **unread for the third
  consecutive delivery**. It stays owed by
  a flight, unchanged.
- What the log does prove: **coalescing
  runs on hardware.** Walk-mode FINAL
  COALESCE: vruns_in=38,943,683 →
  submissions=9,554,037, **merge=4.08**
  over 24,485 frames (≈390 vrun
  submissions/frame; drawn_draws_avg 459.8
  includes non-vrun draws). The host
  predicted village1 merge 6.08×; hardware
  walk reads 4.08× from a ground-level
  camera — different view, different mix.
  The mechanism is live and merging; the
  lavatube pass/fail is a separate,
  still-open measurement.
- `LOGWRITER on core=2` at boot ✓. At
  stop: **dropped=0** (no flight lines
  lost), sync_timeouts=2114 recorded —
  no baseline exists (B28 never flew), so
  the number is filed without a verdict.
  Zero SPIKE lines in the log — but SPIKE
  is a flightLoop instrument and no flight
  ran; the stats fix's ph_stats_prev≈0
  read remains flyover-only, no data.

### TEXPROBE / colour — no new evidence, by construction

Census 16/16 declared==passed at boot
(lines 15–30) — fourth consecutive clean
census. The overlay never flew (no
lavatube) and Nate sent no photo: the
colour separator has produced no reading
for the fourth run. Class 42's Jak branch
stays PRESENT-open on the B23–B25
two-symptom evidence; a log cannot speak
to colour and this one does not try. No
registry cell moves on this verdict
(class 44 below is a re-confirmation, not
a state change).

### Exit / retention

Voluntary: TEARDOWN begin → appExit done →
C3D_Fini done → gfxExit done → EXIT clean —
the file's last bytes, with the stats
writer stopped before the TEARDOWN block
(dropped=0). Class 44's voluntary path
re-confirmed on a third straight build
line. Class 67: this log carries EXIT
clean, so it survives the next launch; no
rename note at this launch (B27's log also
ended clean — nothing to preserve). The
parked (HOME) branch remains unexercised.

### No-data register (this log)

- Lavatube flight: none — the coalescing
  lavatube verdict, GEOMISS non-regression,
  the TEXPROBE overlay + photo, and the
  SPIKE/ph_stats_prev read are all unread.
- Village2 / citadel: not visited (CAST
  9/9 and 14/14 unexercised this run).
- Village1 flyover: not flown — walk
  numbers only, kept separate by runmode=.
- Eyes: foot-slide, steering sign, foliage
  alpha, probe photo — none sent.
- Class-44 parked branch: unexercised.

### What B29 proves, stated plainly

Walk mode works on hardware. A player
stood at spawn for ten minutes without
sinking, then ran 670 m of Sandover,
jumped 49 times, got dunked in the sea
and respawned, with the full 13-character
cast placed and skinned around him, the
C-stick provably read through IRRST, the
grounded rule never breached in 725 trace
lines, and a clean exit at the end. The
harness is a place Nate can be in now,
not just fly over. The one behaviour to
carry forward is the airborne-descent
landing nuance out west; everything else
owed — the lavatube arithmetic, the probe
photo, the eyes sentences — is a flight
and a photo away, unchanged.

## Build 30 hardware verdict (Dec 5, 2026 — SELFLOG convicts the sampling layer; swept landing fires; the village load becomes a named defect)

Log: `jakp0-s2-log-6dc06700.txt` — ONE launch,
village1 WALK only, 9,777 frames, EXIT clean.
Nate also sent a walk video (Sandover, on foot)
and one sentence, about the load: "that takes
so long to load that walking test i almost fell
asleep." The card's lavatube half — streaming
reads, TEXPROBE-FB, the coalescing flight table —
produced **no data for the second build running**:
lavatube was not flown. What this log does carry
is the colour case's first on-device separator
evidence, and it is decisive as far as it goes.

### THE COLOUR CONVICTION — converter and upload EXONERATED on-device; the fault is downstream of the uploaded bytes (sampling / TEV)

SELFLOG's design was three legs: expect (bundle
bytes) vs readback (the uploaded texture's own
memory) vs framebuffer (what was presented). Two
of the three legs fired, and both are clean:

- **Converter — EXONERATED.** The host reference
  (`texprobe-selflog-reference.md`) is the
  generator's software decode of the shipped
  payloads, and its RGB columns are what the
  panels mean: solids at FD0000 / 00FD00 /
  0000FD, magenta FF02FF, the hue and grey ramps
  and the checker as constructed — clean. On
  device, every panel's `expect=` (pure file
  arithmetic over the shipped probe.j3dt)
  matches the reference's expect column exactly,
  **16/16** — the bytes on the card are the
  bytes the reference describes. The TEXPROBE
  census's own converter self-check (rmse)
  reads 0.00–5.45 across the 16 panels.
- **Upload — EXONERATED, 16/16.** Every
  `TEXPROBE-SELF` line reads `match=1`:
  expect == readback on all 16 panels, ETC1
  and ETC1A4 alike, `copied=` == `bytes=` on
  every record (1,024 / 2,048 B). The
  destination holds the staged bytes, folded
  over the texture's own memory after the
  copy. The JK programme's failure mode
  (destination reads zeros under a perfect
  staging) does not exist here — Jak's
  textures are linear-resident and the copy
  lands.
- **Framebuffer — NO DATA this run.** There
  are zero `TEXPROBE-FB` lines in the log:
  the overlay only presents inside lavatube's
  opening flight, and lavatube was not flown.
  The third leg did not fire, so this verdict
  does not claim an FB reading.

The classification, stated as precisely as
that allows: with the payload bytes proven to
be the reference's bytes and the uploaded
memory proven to hold them, the garble Nate
sees is produced **between the uploaded
texture and the presented frame** — the
sampling path: the PICA's ETC1/ETC1A4 decode
interpretation of the block data, texture
coordinate / swizzle interpretation, mip-chain
level selection and per-level addressing, and
the TEV combiner stage. That is a conviction
of the layer by elimination, corroborated by
eyes on two builds: Nate's standing observation
that the known-answer panels themselves present
"garbled rainbow puke" (recorded in the B30
worklog, attribution loose), and this run's
video — Jak centre-frame on rainbow-garbled
ground, hut and trees textured-but-noisy, Jak
himself and the yakows noticeably cleaner than
the terrain.

Within the layer, ranked — not convicted:

1. **Mip-chain sampling.** The video's split
   is a minification gradient: worst on the
   large terrain textures (sampled far down
   their chains — village1 records run to
   mips=5), mildest on near-camera character
   textures. A per-level offset/size or
   level-selection fault garbles exactly
   where this run garbles and leaves near-1:1
   sampling readable. It also fits B25's
   two-symptom split (black where a wrong
   level reads empty, rainbow where it reads
   displaced blocks).
2. **Base-level ETC1 decode interpretation**
   (the converter's block layout vs what the
   PICA decoder expects — the census's
   declared==passed proves the format *flag*
   matches the record, not that the payload's
   block order/flip matches the decoder). This
   garbles uniformly at every scale, including
   1:1 — it is the candidate that fits Nate's
   panel observation if those panels were
   drawn near 1:1. Candidates 1 and 2 are not
   exclusive.
3. **TEV combiner / intensity** — the "dark"
   symptom's home (modifier intensity, TEV
   scale), ranked third because darkness has
   always travelled with the garble rather
   than appearing alone on clean geometry.

Registry class 42's Jak cell is updated:
converter and upload move to EXONERATED
(B30, SELFLOG 16/16 ×2); the branch stays
PRESENT-open, re-scoped to the sampling layer,
with the mip-clamp A/B as its named
discriminator (next steps, lane 1). The FB
leg remains the build-after-next's unfinished
business — it must stop depending on a
lavatube flight to fire (lane 1 carries the
fix for that too).

### WALK — the swept landing fires on hardware; the B29 trap does not recur

Session: 253 `WALK pos=` lines, **dist=
927.6 m, jumps=72, air=58.8 s, blocked=312**,
one idle line in 253 — he played continuously
(the wait he complained about was the load,
before frame 1, not idle time). All four
banks used; CAST 13/13 at entry.

- **Landings: 67**, of which 66 via=endpoint
  (B29's test, unbroken — everything B29
  landed still lands) and **1 via=swept-xz**
  (line 5809: sup=0.76, cross=−0.02 at
  (2.0,−21.6)) — the new code path catching
  a crossing the endpoint rule alone would
  have missed, on hardware, in ordinary play.
  Zero landings needed via=swept this session.
- **Respawns: 9 (water=6, fall=3)** — every
  one the design working, none the B29
  defect. The six water respawns are wade →
  dunk verbatim (including a landing *in*
  deep water at (1.6,2.4), sup=−1.04,
  dunked on the spot). The three falls are
  all west/southwest map-edge descents —
  (−55.7,−40.27,−13.4), (−63.9,−40.31,
  −57.0), (−65.0,−40.18,−51.6) — and their
  traces share one shape: airborne off the
  edge with the sampler reporting only the
  departure surface behind him (sup pinned
  at 1.60 / 2.08 / 1.54 through each
  descent), **no landable surface under the
  descent at any height**. The swept tests
  had nothing to catch; the fall plane and
  the respawn net did their job. Kept
  distinct from B29, as B29's verdict kept
  its own facts distinct: the B29 signature —
  a descent crossing a reported support
  (−0.32) without landing — **does not
  recur in any of this session's 72 jumps**.
  The card's exact retest (the channel jump
  at B29's coordinates) cannot be isolated
  line-by-line — his west excursions this
  session ran further west than the trap
  point — but the trap's *mechanism* is
  answered: crossings land now, including
  one only the swept test sees.
- **Grounded integrity: zero in-play
  breaches** in 253 trace lines. One line
  flags on the mechanical scan — the first
  trace line after respawn n=8 reads
  pos=(0.0,1.85,−30.0) (spawn, g=1) with
  sup=−1.00, the dunk site's support value
  carried for one line; the next line reads
  sup=1.33 at his real position. It is a
  trace-field artefact at the respawn
  boundary, not a fall-through: he is at
  spawn's own height, and no grounded line
  anywhere in play sits above its support.
- **C-stick: PROVEN again** — `irrstInit=
  0x00000000 live=1 n3ds=1`, `CSTICK
  first=(40,−3)` in play, camyaw travelling
  with the session. Steering sign and
  foot-slide remain eyes-open: the video
  was offered and is filed as colour
  evidence; no gait sentences came with it,
  so `WALK_RIGHT_SIGN` stays unverdicted.

Frame cost in walk: session total_AVG
**28.99 ms** over 9,777 frames (a play
session, not an idle-inclusive one — not
comparable head-to-head with B29's 32.76);
FINAL drawn_tris_avg **134,243** of 508,695
(26.4% — VIS+cell+coalescing from a ground
camera), drawn_draws_avg 335.1, COALESCE
merge=3.71, cmdbuf peak 32,122 words (3.1%
of the raised cap), splits=0.

### THE VILLAGE LOAD — now a named defect (Nate: "i almost fell asleep")

The log carries no wall-clock load total —
of the whole entry sequence, only the
partition is timed (`partition_ms=1746.8`).
That absence is itself filed as an
instrumentation gap below. What the log
quantifies is the work the load does before
the player exists, all of it up front:

- Geometry: the full village1 bundle —
  23,998,842 B, 17 chunks, 650,215 verts,
  508,695 tris — read and resident before
  spawn, plus the VIS/cell partition over
  it (1,746.8 ms measured).
- Textures: **all 1,013 bundle textures
  installed before spawn** (LOADPROGRESS
  Textures 0→1013, then `STAGE Textures
  done`). The streaming scope measured this
  set at 2,633,920 B, of which the geometry
  actually drawn references 1,002,048 B
  (38.0%) — three-fifths of the texture
  load is for surfaces the spawn view
  never shows.
- Cast: 13/13 models with their textures
  interleaved in the same 1,013.

Lavatube's streamed entry — the comparison
the card asked for — has **no data**: the
level was not entered, so entry total vs
the 1,358,944 B preload baseline,
tex_res_peak and the TEXMISS reads are
unread for the second consecutive build.
The fix is scoped in next steps (lane 2):
the villages get the window treatment
lavatube already has — entry-demand-first
spawn, the rest streamed under the player.
A walk test whose first verb is *wait*
fails its purpose even when everything
after the wait works.

### STREAMING (lavatube) — NO DATA

No WINDOW lines, no TEXSTREAM summary, no
TEXMISS counters: lavatube was not flown
or entered. Streaming proof 1 is therefore
**unverdicted, not failed** — the same
status B29 left the coalescing flight
table in, and for the same reason. Its
reads fold into the next build's card
unchanged; the demand-coverage question
(textures resident when visible) stays
open with them.

### Skinning, bucket stage out — as designed, ≈nothing, no regression

Full-cast skin, summed FINAL skin_total_avg
over the 13 mercs: **≈5.88 ms** vs B29's
≈6.17 ms — ~5% lower, inside the "change
by ~nothing" the worklog promised when the
stage came out; not claimed as a win. The
round-3 sort/runs stage is gone by
construction (SKINOPT_R3_BUCKET=0), and
the `sub_bucket` timer now prices the
round-2 dispatch that remains: 0.205–0.785
across the cast, still the dominant
sub-stage line, in the same band the
round-2 loops read in B19/20 — a timer
name surviving its stage, recorded so
nobody misreads it as the removed stage
still running. sub_walk (0.027–0.213)
remains the only round-3 survivor and the
saving on record. Item closed.

### Exit / retention

Voluntary: TEARDOWN begin → appExit done →
C3D_Fini done → gfxExit done → EXIT clean,
stats writer stopped first (dropped=0;
sync_timeouts=2114 — the identical value
to B29's, filed without a verdict both
times; with dropped=0 on both, it reads
as a writer-wake bound, not lost lines).
Class 44's voluntary path re-confirmed a
fourth straight build. Class 67: this log
ends EXIT clean and survives; no rename
note at this launch (B29's log also ended
clean). AFFINITY loader_core=2 ✓,
LOGWRITER on core=2 ✓. Parked branch
still unexercised.

### No-data register (this log)

- Lavatube, everything: TEXPROBE-FB (the
  colour case's third leg), TEXSTREAM
  entry/residency/TEXMISS, GEOMISS
  non-regression, the coalescing flight
  table (now owed by three deliveries),
  flight total_AVG.
- Village2 / citadel: not visited.
- Eyes: steering sign, foot-slide,
  foliage alpha — open. The video is
  filed as colour evidence only.
- Class-44 parked branch: unexercised.

### Next steps — Nate's trio (Dec 5, 2026: "more textures, more culling, proper colors is next goal"), scoped in his order of emphasis

**Lane 1 — PROPER COLOURS (the convicted
layer's fix).** The sampling path is where
the garble is manufactured; the lane splits
it with one in-build A/B and hardens the
witness so it can never again wait on a
lavatube flight:
- *Mip clamp A/B:* a `texmip=` knob in
  the established pattern — sampling forced
  to level 0 (maxLevel=0, the JK clamp
  lesson) vs the shipped chain, switchable
  in-build, same session. If terrain
  cleans up at level 0, the fault is the
  mip chain (per-level offsets/sizes in
  the texcache upload path) and the fix
  lands there; if level 0 is still
  garbled, the fault is base-level ETC1
  decode interpretation or TEV, and the
  fix conversation moves to block layout
  vs the PICA decoder (with the "dark"
  symptom's TEV-intensity check beside
  it). Either outcome halves the layer.
- *Probe hardening:* the overlay gains
  deliberately minified draws of the same
  panels (0.5× / 0.25×) beside the 1:1
  set, and the FB capture fires in
  whichever level is active — village1
  walk included — after its 5 presented
  frames. One walk session then produces
  the full SELF + FB separation at two
  minifications, no flight required.
- Card reads: TEXPROBE-FB at 1:1 and
  minified, under both `texmip=` arms,
  against the host reference's RGB
  columns; plus Nate's eyes on the same
  Sandover ground that this build's
  video showed garbled.

**Lane 2 — MORE TEXTURES (coverage +
the village load).** Two halves, one
discipline — a texture the game would
show is resident before it is visible,
and nothing else is loaded early:
- *Village streaming (proof 3, pulled
  forward by the load complaint):*
  village1 gets lavatube's treatment —
  a geometry window over its 17 chunks
  and demand-keyed textures on the
  proof-1 machinery, with
  **entry-demand-first spawn**: spawn on
  the entry demand set + cast (the
  streaming scope's village1 referenced
  set is 1,002,048 B of the 2,633,920 B
  preload — and the spawn view's share
  of that is smaller still), the rest
  streamed under the player on the
  loader core. The load's shape changes
  from "everything, then play" to
  "enough, then play."
- *Load instrumentation:* per-stage
  wall-clock timers on the entry path
  (geometry / partition / textures /
  cast), so the next verdict quotes a
  load total in seconds instead of
  reconstructing one from progress
  counts — this build's log could not
  price its own load, and that ends.
- *Lavatube coverage, still owed:*
  proof 1's reads (entry total vs
  1,358,944 B, tex_res_peak,
  texmiss_frames vs geomiss_frames)
  ride the next card again; the
  demand-coverage question — a texture
  counted demanded is resident when its
  surface is drawn, TEXMISS ≈ 0 in
  steady state — is this lane's
  completeness test, on lavatube first
  and on the village window as it lands.

**Lane 3 — MORE CULLING (LOD next;
PVS stays third).** VIS+coalescing are
spent: this build's walk drew 26.4% of
village1 and the flight line drew 15.5%
on lavatube (B27) — what remains in the
drawn set is frustum-visible geometry at
full geo0 density, which is precisely
what LOD attacks and PVS does not.
- *The argument from B30's numbers:*
  the drawn set is no longer dominated
  by off-screen or splintered work
  (coalescing merge 3.71 in walk, 335
  draws/frame) but by *near geometry
  drawn far away at full density*.
  The vis-lod scope's measured bound:
  village1 VIS+CELL drawn falls from
  ~201k (tour) toward **87,753** at the
  far pairing, modelled static cost
  ~14.3 → ~6.2 ms; citadel is the
  strongest LOD case in the set (−76.1%
  at far pairing, where VIS is weakest).
  PVS would cut occluded-but-visible
  geometry — real, but unquantifiable
  until the .VIS parser exists, and
  worth least in Sandover's open
  terrain; its moment is interiors and
  in-level lavatube play. The scope's
  order (VIS → LOD → PVS) stands, and
  streaming has since removed LOD's
  blocker: per-tree swap was the only
  residency-fitting variant, and the
  window's slot-arena + queued-service
  discipline is exactly the machinery a
  swap rides.
- *First step, per the scope:* the
  village1 far-pairing bundle already
  extracted in the vis-lod lane flies
  as a static substitution (no selection
  logic) for a MEASURED-HW frame
  number, before any swap machinery is
  designed; per-tree swap with
  hysteresis follows, villages and
  citadel first, lavatube LOD last by
  the scope's own recommendation.

### What B30 proves, stated plainly

The colour case is two-thirds solved in
one log: the converter's bytes are the
right bytes and the upload delivers them
intact — the rainbow lives in the
sampling, and the next build's first
lane is aimed at it with a discriminator
that cannot miss. The landing fix fired
on hardware and the B29 trap did not
recur in 72 jumps. Walk mode carried a
full, continuous play session (927.6 m,
13/13 cast, C-stick live, clean exit).
And the build names its own two debts
honestly: a village load that made the
player wait for 1,013 textures he mostly
never saw, and a lavatube half of the
card that has now gone unread twice —
both carried, scoped, into the next
build's lanes.

## Build 31 hardware verdict (Dec 5, 2026 — the load-time conviction: a 1-second log tax ate the session; colour discriminator shipped but never fired; Nate's eyes: textures starting to arrive proper, bright, with holes)

Log `jakp0-s2-log-89bd04dc.txt`: one launch, all three
card legs attempted — village1 WALK (10,864 frames),
lavatube FLY (70 frames, aborted), citadel FLY
(1,300 frames) — TEARDOWN ladder complete, EXIT
clean, writer dropped=0. Nate's verdict on the
session, verbatim: **"this took like 2 hours to do
lol waaaaaay to long loading times."** He is right,
and the log proves it in the build's own numbers.
His eyes verdict (Dec 5, verbatim): *"Jaks textures
were starting to load properly we just dont have
them all or pathing so all the background or skybox
still shows. The rest of textures looked like they
were starting to be proper just lighting or
something is missing (they are bright)."* — worked
into §2 below as primary evidence.

### 1. LOAD FORENSICS — the convicted hog is the log itself

**The session timeline, from LOADTIME (the B31
instrument B30 asked for):**

| leg | total | geo | tex | cast |
|---|---|---|---|---|
| village1 walk entry | **617.04 s** | 47.01 | **546.61** | 23.42 |
| lavatube entry | **283.89 s** | 58.33 | 120.32 | 105.23 |
| citadel entry | **1,464.36 s** | 31.38 | **1,406.32** | 26.66 |
| **sum** | **2,365.29 s = 39.4 min** | | | |

Play time in the same log: village walk 10,864
frames × 36.59 ms ≈ 397 s; lavatube ≈ 91 s;
citadel 1,300 × 69.25 ms ≈ 90 s — **≈ 578 s
(9.6 min) of play against 39.4 min of load
screens, a 4.1× ratio.** The log accounts for
≈ 50 min of the ~2 h session; the remainder is
unlogged wall (install, selector, real-world
gaps). Citadel alone — the card's "in passing, if
you have a minute" leg — charged **24.4 minutes**
of load for 90 seconds of flight.

**The mechanism, convicted three ways.** The
texture stage is not doing texture work. Village:
546.61 s for 536 entry TEXUP installs =
**1.020 s per texture**. Citadel (a different
loader — the preload path): 1,406.32 s / 1,216
TEXUP = **1.157 s per texture**. Lavatube's
tex+cast stages: 225.55 s over ~104 TEXUP plus
its LOADPROGRESS lines. Three loaders, one common
factor: every texture install logs one TEXUP line,
and every load-regime log line costs ~1 s.

The source convicts it (spike2-b31/source/main.c,
the B28 log-writer design): in the load regime
(`log_flush_load`), `logLine()` first calls
`logSyncBytes(log_bytes_total − len)` — wait until
the core-2 writer has flushed everything before
this line — then writes the line *directly*
(fputs + fflush), bypassing the ring. But
`log_bytes_total` counts **all** logged bytes
while `log_ring_out` only ever advances by
**ring** bytes. The first direct load line makes
the two counters diverge permanently: every later
load-regime line waits for a ring target that
includes direct-written bytes and can never be
reached, and burns the full bounded wait —
**268,123,480 ticks = exactly 1.000 s** — before
proceeding. The log's own receipt:
`LOGWRITER stop: dropped=0 bytes
sync_timeouts=2534`. 2,534 one-second timeouts
were paid this session; B29's stop line read
sync_timeouts=2114 and was filed as "the same
un-baselined value" — **that was this bug, present
since B28's writer landed.** It retroactively
explains the B30 complaint too (B30's preload
logged 1,013 TEXUP lines through the same path):
the per-line tax, not the data, was always the
load. B31's streaming genuinely reduced the work
(village entry textures 1,013 → 536) and the tax
ate the entire saving.

The tax also reaches into play: `logFlush()` —
the flight evidence-point flush — waits on the
same unreachable target. Lavatube's opening SPIKE
frames show `ph_tail ≈ 3002 ms` (three 1 s
timeouts in the frame tail) on top of window
install work, at 5,042.91 ms for frame 0.

**What did NOT eat the session (acquittals, with
numbers):**
- *Sliced geometry installs:* village in-play
  VSINSTALL avg 56.64 ms, max 202.60 ms; total
  in-play install time ≈ 2.6 s across the walk.
  The 128 KiB/frame slicing works. Entry installs
  (15 chunks, 21,644,234 B) are synchronous by
  design and their VSINSTALL ms sum to ≈ 2.0 s —
  the other ~45 s of village geo_s is the scan/
  partition pass plus ~35 taxed log lines.
- *Texture service starvation:* the service was
  never the limit. It served 195,616 B in play —
  **exactly** the referenced-but-not-entry gap
  (referenced 2,429,120 − entry 2,233,504 =
  195,616). Demand-driven, demand-complete.
- *LOD thrash:* village swaps=18 over ~397 s of
  walk ≈ 2.7/min — not thrash in count. Two
  qualifications: trees 1 and 3 (20–140 tris,
  7,544 B chunks) fluttered geo1↔geo2 four times
  each — trivial bytes, pointless swaps; and the
  big tree-4 swaps (233,086 tris, ~11 MB
  re-install ×3) pushed total install bytes to
  65,666,666 B against a 21.6 MB entry set —
  LOD re-installs, not streaming, are the in-play
  byte hog. Citadel's synchronous swap path:
  24 in-flight installs summing 2,867 ms inside a
  90 s flight (max frame 5,043.48 ms).

**The second in-play hog: WALK GRIDREBUILD.**
49 rebuilds during the walk, each re-scanning the
full resident set (~458k tris), costing
**777–1,739 ms each, 65,168 ms total — 65.2 s of
the ~397 s walk (16%)**, ≈ +6.0 ms/frame against
total_AVG. B30's walk averaged 28.99 ms; B31's is
36.59 ms. The rebuild tax (+6.0) accounts for
essentially the whole regression — LOD's drawn-tri
cut (§4) was spent on grid rebuilds. Rebuilds fire
per install/swap landing (49 rebuilds vs 46
installs) with a 1.0 s throttle shorter than the
rebuild itself, so during active streaming the
walk rebuilds more often than it doesn't.

**Fix scope (next build, lane 1 — budgets in
seconds, from the convicted mechanisms):**
1. *Kill the sync tax at the root:* load-regime
   lines must sync in ring-byte space (track the
   ring target separately from total bytes) or
   skip the wait when the line itself is written
   directly under the file lock. Same fix for
   `logFlush()`. Expected recovery, by the
   arithmetic above: village tex 546.61 → ≈ 5–15 s
   (2.23 MB of memcpy + TexInit), citadel tex
   1,406 → ≈ 15–30 s. **Budgets: village1
   entry-to-playable ≤ 20 s total; lavatube entry
   ≤ 30 s; citadel entry ≤ 45 s;** a load line
   costs ≤ 1 ms, and sync_timeouts returns to 0
   and stays there (it becomes a regression
   counter, reported at stop).
2. *Full-residency budget (village1):* the entry
   set plus demand service should complete the
   route's referenced set within **≤ 60 s of
   walking** (it did, byte-exact — keep it), and
   chunk residency should reach the visible set
   ahead of the player (see §2's coverage item).
3. *GRIDREBUILD:* incremental or sliced —
   per-chunk grid contributions merged on install,
   or the rebuild spread across frames at
   **≤ 50 ms/frame, no frame > 100 ms from
   rebuild**; batch one rebuild per install batch,
   not per install. Budget: rebuild overhead
   ≤ 0.5 ms/frame amortised (from 6.0).
4. *LOD swaps:* slice citadel's swap installs on
   the village discipline (≤ 128 KiB/frame); add a
   dwell rule (≥ 10 s and a minimum-tri floor) so
   20-tri trees stop fluttering; big-tree swaps
   re-install from the resident filebuf only (no
   SD re-read).

### 2. COLOUR — the discriminator never fired; Nate's eyes moved the case anyway

**Instruments: no reading, for the third build
running — this time for named, fixable reasons.**
- *SELF:* **16/16 match** against the B31
  reference's expect column, over the full 3-level
  payloads (ETC1 and ETC1A4). The upload stays
  exonerated, now for whole mip chains.
- *TEXPROBE-FB:* **zero data lines.** In the
  village visit the capture was skipped —
  `TEXPROBE-FB skipped fb=0x14000000 dims=240x400
  (expected 400x240 BGR8 rotated)` — the walk
  path's framebuffer reports portrait dims the
  B30-era check rejects. In lavatube and citadel
  the visits ended at `frames=2 reason=timeout`
  (the visit's wall-clock timeout expires inside
  two ~5 s frames), fb_ship=0 fb_lvl0=0.
- *The Y toggle:* **never pressed.** The log's
  only TEXMIP lines are the three `arm=ship`
  level-load lines; there is no `arm=lvl0` line
  in the session. Nate's play — and both videos —
  are entirely under the **ship arm**. His session
  was consumed by the loads in §1; the A/B asked
  for a spare minute the build never gave him.

**Eyes, and what they do and don't convict.**
Nate: textures *"starting to load properly…
starting to be proper."* The videos corroborate a
changed symptom: B30's rainbow confetti is gone;
the palette is now pale icy blue/white — ground
pale with banded striping, structures washed
blue — with dark triangular shards scattered
across the ground, while Jak and the cast render
in correct colours (the near/pris path, as in
B30's gradient). Three named items, kept separate:

1. **Sampling improved under the ship arm — but
   the mip question stays open.** The picture
   changed between B30 and B31 with the *install
   path* (preload loader → vstream installer) as
   the largest world-path delta; the mip chains
   themselves are the same bundle bytes. A symptom
   that morphs when the install path changes —
   rainbow → pale/dark — is evidence the fault
   lives in the sampling state the install path
   configures (per-texture filter/maxLevel/wrap
   setup differs between the two loaders), not in
   the data. It does **not** split mip-chain from
   base-level: the lvl0 arm has still never been
   seen by eyes or instrument. Class 42's Jak
   branch stays PRESENT-open, narrowed again:
   sampling-state configuration at install is the
   new prime suspect; the discriminator remains
   owed and B32 must run it *for* the player
   (default arm or auto-toggle), not ask him to
   find a spare minute mid-test.
2. **Coverage/pathing gap — convicted, and the
   missing set is named.** Nate: *"we just dont
   have them all or pathing so all the background
   or skybox still shows."* The log splits it:
   (a) **non-resident-yet-visible chunks** — the
   walk ended at chunks=15/17; two chunks never
   installed all session, and non-resident chunks
   do not render, so their surfaces are holes
   showing sky/background. Village GEOMISS
   (FINAL VSTREAM): 1,080 tiles over 351 frames —
   frames where visible geometry wasn't resident.
   Installs are route/proximity-demanded with no
   look-ahead toward the view direction, so the
   world arrives behind the player's eyes, not
   ahead of them. (b) **Texture residency
   574/1013 (56.7%)** at walk end — mostly the
   un-installed chunks' textures by design, but
   their arrival is the same pop Nate saw.
   (c) **Not** demand-index misses and **not**
   negative-cache casualties: texmiss_draws=61
   over 5 frames in 10,864 — the demand queue
   closed its gap byte-exact (§1). The dark
   shards in the videos are therefore *not*
   checker fallback (61 draws can't paint them)
   and *not* missing chunks (those are holes, and
   the ground in the videos is continuous): they
   are resident triangles sampling dark — item 1's
   symptom at draw granularity.
3. **Lighting missing — its own item, opposite
   polarity to B30's "dark."** Nate: arrived
   textures *"looked like they were starting to
   be proper just lighting or something is missing
   (they are bright)."* The mechanism the code
   supports: the harness has **no dynamic
   lighting at all** — the world fragment model is
   TEV stage 0 `GPU_MODULATE` (texture × primary
   colour), where the vertex colour is the
   converter's baked time-of-day colour (midday
   palette-4 bake, a Build 2 stand-in that has
   ridden every build since). If arrived surfaces
   read too bright/washed, the suspects are the
   bake itself (midday palette-4 hotter than the
   game's own time-of-day for these surfaces) and
   the new geometry paths: LOD geo1/geo2 bundles
   and vstream-installed chunks must carry the
   same baked vertex colours as the B30 preload
   path — an unbaked (white, 1.0) colour attribute
   on any of those paths renders exactly
   "texture, proper, but full-bright." B30's
   registry ranking put TEV intensity as candidate
   #3 for a *dark* symptom; Nate now reports the
   arrived-texture symptom as *bright* — recorded
   as a distinct item (lighting/bake), not merged
   into the sampling case. B32 check: dump the
   vertex-colour stream of one streamed chunk and
   its LOD geos against the same chunk on the
   preload path; the bake comparison is a host
   read, no hardware minute required.

**Probe hardening owed (B32):** accept the
240x400 portrait framebuffer (rotate the mapping)
so FB capture fires in walk; make the visit
frame-counted, not wall-clock-counted, so slow
flight frames can't kill it at frames=2.

### 3. Lavatube — the owed reads, finally flown (70 frames of them)

Nate entered lavatube, got ~5 s frames, and left
after 70 frames — the leg is a partial read, and
the reason is in §1 (entry 283.89 s, then SPIKE
frames at 5,042.91 / 5,040.04 / 5,029.16 ms with
ph_tail ≈ 3,002 ms of log-sync timeouts plus
window installs, install_max 2,107.634 ms).
- **TEXSTREAM coverage: PASS on what flew.**
  FINAL TEXSTREAM: texmiss_draws=0,
  texmiss_frames=0; entry preload 578,048 B
  (vs 1,358,944 B full preload), served 27,264 B,
  tex_res_peak = budget 727,808 B. In steady
  state the demand set was complete — zero
  checkers in 70 frames. The completeness test
  passes; its sample is short because the frames
  around it were unplayable.
- **Coalescing flight table: delivered.**
  FINAL COALESCE merge=7.68× (200,606 vruns →
  26,118 submissions); drawn_draws_avg=373.1 vs
  B27's 2,622 submissions/frame — draws are in
  the hundreds, as the card asked. total_AVG
  1,295.12 ms is **not** a flight number: it is
  install stalls + sync-timeout tails over 70
  frames, and no honest B27 comparison exists
  until a flight survives its opening seconds.
- **GEOMISS:** 526 tiles / 69 frames (window
  FINAL) — the opening window demand outrunning
  installs, in a leg that never reached steady
  state; non-regression vs B27's 10.05% can't be
  judged on 70 frames. Carried, again, with the
  reason named.

### 4. The rest of the card

- **Walk integrity: holds.** 66 landings (65
  endpoint + **1 via=swept-xz** at (30.8,−138.8) —
  the B30 fix firing again), 69 jumps,
  dist=1,000.2 m, blocked=130, air=55.5 s,
  respawns=6 (water 3, fall 3 — map-edge/water
  class, no crossing-a-reported-support
  signature), CSTICK first=(35,−12) live,
  CAST 13/13. No fall-through in 287 pos lines.
- **LOD reads (village):** FINAL drawn_tris_avg
  **117,207** vs B30 walk's 134,243 (−12.7%) at
  FINAL histogram geo=[4 2 2], swaps=18. A real
  cut, well short of the host model's ~87,753
  tour bound — the route kept most trees near
  band, and §1's rebuild tax spent the frame win.
  **Citadel:** drawn_tris_avg 483,750 (72.5% of
  666,996), swaps=17, geo=[4 2 0], CAST 14/14,
  coalescing merge=12.33×; total_AVG 69.25 ms
  over 90 s of flight — its LOD far-pairing model
  (−76.1%) is a tour number the flight path
  didn't reproduce.
- **Skinning:** village full-cast skin totals in
  family with B30's ≈ 5.88 ms expectation
  (per-merc FINALs in the log); nothing regressed
  with the bucket stage out.
- **Exit:** TEARDOWN ladder complete → EXIT
  clean; class 44 voluntary path re-confirmed;
  writer dropped=0 (sync_timeouts=2534 is §1's
  conviction, not a writer loss).

### Next steps (in order)

1. **Load-time fix (§1 scope)** — sync-target
   accounting, GRIDREBUILD incremental/sliced,
   citadel swap slicing, LOD dwell floor.
   Budgets: village entry ≤ 20 s, lavatube
   ≤ 30 s, citadel ≤ 45 s, sync_timeouts = 0.
   This is the build's first lane by a mile:
   it returns ~35 minutes of every test session
   to playing.
2. **Lighting/bake item (§2.3)** — host-side
   vertex-colour comparison (streamed + LOD paths
   vs preload) and the bake's own calibration;
   ships with the load fix so Nate's next look
   judges colour and light together.
3. **Colour discriminator, run by the build
   (§2.1)** — FB capture fixed (portrait dims,
   frame-counted visits) and the texmip arm
   exercised by the probe visit itself in walk,
   so one run finally splits mip-chain vs
   base-level without asking Nate for a toggle.
4. **Coverage look-ahead (§2.2)** — demand
   installs biased toward the view/move
   direction so visible chunks arrive before
   they're seen through; residency target:
   chunks 17/17 on the walked route.

## Build 32 hardware verdict (Dec 5, 2026 — the log tax is dead and the budgets pass; the colour A/B fired at last and its framebuffer leg invalidated itself; Nate's eyes: Jak clean, the world still bright blue with dark shards)

Log `jakp0-s2-log-1da0af6b.txt`: one launch, two
card legs flown — village1 WALK (11,153 frames) and
lavatube FLY (2,370 frames captured) — **citadel
was not visited**, and the log ends mid-STAT in
lavatube: no FINAL for the flight, no TEARDOWN
ladder, no EXIT line, no LOGWRITER stop line. The
tail is lost (class-67 pattern; the file was pulled
mid-run or the stop never wrote). The last evidence
in the log is a healthy in-flight STAT. Everything
below is weighed with that truncation in mind —
in particular, class 44's voluntary exit path is
**not** re-confirmed by this log, and the
sync_timeouts counter cannot be read from its stop
line because there isn't one (§1 reads the tax's
death by arithmetic instead).

### 1. LOAD — budgets pass; the tax is dead by arithmetic

LOADTIME, the instrument B31 added and B32 was
built to satisfy:

| leg | total | geo | tex | cast | budget | B31 |
|---|---|---|---|---|---|---|
| village1 walk entry | **16.20 s** | 6.63 | 5.07 | 4.50 | ≤ 20 s **PASS** | 617.04 s |
| lavatube entry | **11.36 s** | 8.32 | 1.26 | 1.78 | ≤ 30 s **PASS** | 283.89 s |
| citadel entry | — | — | — | — | ≤ 45 s **NO DATA** | 1,464.36 s |

Session totals: **27.56 s of load screens against
≈ 427 s of play** (village 11,153 frames × 32.31 ms
≈ 360 s; lavatube 2,370 × 28.12 ms ≈ 67 s) — loads
are **6.1%** of the session. B31 was 2,365 s of
loads against ≈ 578 s of play (80.4%, loads 4.1×
play). The ratio has inverted by two orders of
magnitude: play is now 15.5× loads.

**sync_timeouts — the counter itself is NO DATA**
(the stop line is in the lost tail), and the
tax's death is proven functionally instead, three
ways. (a) The word "timeout" appears **zero**
times in 13,684 lines. (b) The stage arithmetic:
village's tex stage installed 537 entry textures
in 5.07 s ≈ **9.4 ms per texture**; under the B28
accounting bug every one of those lines cost a
1.000 s bounded wait (B31 measured 1.020 s/texture
on this exact stage) — a live tax would put the
tex stage alone above 537 s and the village total
above B31's. The whole village load is 16.20 s.
(c) Lavatube's SPIKE lines carry ph_tail ≈
0.00–0.02 ms; B31's lavatube spikes carried
ph_tail ≈ 3,002 ms of sync timeouts in the
following frame. The fix (sync targets in
ring-byte space) holds on hardware. The counter
read directly off a stop line is still owed —
it rides the next complete log (§6).

The remaining load is real work, honestly
distributed: village geo 6.63 s (the scan/partition
of 23.9 MB) and cast 4.50 s are now the largest
village stages, not the texture installs the tax
impersonated.

### 2. COLOUR — SELF clean a third time; the FB leg fired and invalidated itself; the A/B did not execute

**SELF: 16/16, over the full 3-level chains.**
Every panel's on-device `expect=` equals the B31
reference sheet's expect column exactly (all 16
FNVs), every `TEXPROBE-SELF` reads match=1 with
copied == bytes (1,344 B ETC1 / 2,688 B ETC1A4 —
the whole 3-level payload). The upload is
exonerated for whole mip chains, third
consecutive build. The bytes are the right bytes
and they arrive.

**The visit machinery now works.** B32's
hardening did everything it promised: the FB
capture accepted the walk framebuffer (dims
240x400 logged, not rejected), the visit ran
frame-counted and completed — `TEXPROBE visit
done frames=80 reason=done fb_ship=1 fb_lvl0=1` —
and the visit drove the world arm itself
(`TEXMIP arm=ship` → `arm=lvl0` → restored to
ship), sampling at frame 5 (ship) and frame 45
(lvl0) across all three grids. Nate pressed
nothing. As instrumentation plumbing, this is
the first complete probe visit in the programme.

**The numbers it produced convict nothing —
because they are not samples of the panels.**
Read against `texprobe-b31-reference.md`:

- **Solids, scale=1, both arms:** the centres of
  the red, green, blue and magenta ETC1 panels
  all read **203040** — identically. The
  reference expects FD0000 / 00FD00 / 0000FD /
  FF02FF. Four different-coloured solid panels
  cannot share a centre value if the samples
  land on them.
- **The checker split — the reference's cleanest
  discriminator — is flat:** at scale 0.5 the
  checker:etc1 centre reads **32334C in both
  arms**. Ship should read the mip levels' own
  checker (centre 000000); lvl0 should read the
  flat footprint average 7F7F7F. It reads
  neither, and the arms agree.
- **Greyramp, scale 0.5, both arms:** centre
  30314B against ship's expected 828282 and
  lvl0's expected 7E7E7E — far from both and
  off the grey diagonal (blue-heavy), where the
  reference requires the ramp to stay on the
  diagonal at every scale and arm.
- **Arm separation is noise, not signal:** ship
  vs lvl0 differ at a handful of inset points
  (e.g. barsalpha:etc1 centre at scale=1: ship
  2B2830 vs lvl0 757575) with no pattern across
  panels, scales or formats — while the sampled
  field itself drifts smoothly with grid
  position (minified centres walk 2B2C41 →
  31324C across panel index), the signature of
  a scene-like gradient, not of texels.

**Classification, as precise as this allows:**
the FB capture's sample geometry — the portrait
offset mapping over the 240×400 store, accepted
by B32 but never validated against a known
presented pattern in any build — does not land
on the panels. The samples read the scene
behind/around the grid (or a frame rotated away
from where the panels are). Therefore the
texmip A/B, though mechanically executed end to
end, **did not run as a discriminator**: mip
chain vs base-level/TEV remains **OPEN**, third
build running, and no FB number from this log
may be used to convict or acquit either arm.
The next iteration's first job is not another
A/B — it is proving the mapping (present a
full-screen known pattern, dump the framebuffer
coarsely, locate the pattern in the store, fix
the offsets against that evidence). Until then
the FB leg is retired from verdicts. Registry
class 42's Jak cell is updated to match: the
branch stays PRESENT-open, narrowed by SELF to
downstream of upload, with the FB sample
geometry now a named defect of the instrument,
not of the game path.

What the log *does* add on colour is §5's eyes
evidence — which, unlike the FB, is about the
world itself.

### 3. Grid and frame — the rebuild tax is gone; the drawn-tris win is not proven on this average

WALK FINAL carries the new counters:
`grid_adds=21 grid_removes=5 grid_ms_sum=4993.6
grid_ms_max=1277.56 grid_refs=3715989`. The adds
equal the FINAL install count exactly (21) — the
incremental grid tracked every install and the
five LOD frees. Amortised, the grid cost
**0.448 ms/frame** over 11,153 frames, inside
the ≤ 0.5 ms/frame budget and a different world
from B31's 49 full-resident rescans (65.2 s,
≈ +6.0 ms/frame). The one large op,
grid_ms_max=1,277.56 ms, is the WALK ENTER
initial build (458,775 tris linked at entry,
before play); no in-walk rebuild spikes of the
B31 kind appear (post-entry STAT MAX values sit
at 124–168 ms, and the walk's total_MAX of
1,963.29 ms aligns with the entry window, not
with mid-walk hitches).

Walk frame: **total_AVG 32.31 ms** — 4.28 ms
better than B31's 36.59, still 3.32 ms short of
B30's 28.99 card target. **PARTIAL.** And the
drawn side moved the wrong way on the FINAL
average: **drawn_tris_avg 148,204 vs B31's
117,207** (+26%) and B30's 134,243. Filed
honestly, with its confound named: B32's
visible set is resident from entry (16 chunks at
the first STAT; the first window draws 170,373),
so the early walk draws the full near field at
the entry geo distribution, where B31's average
was depressed by a world still arriving. The
late-walk windows settle to ≈ 127–130k drawn,
in B31's neighbourhood. So: LOD's frame win
survived as *time* (via the grid), its
drawn-tris win is **not proven** on this log's
average, and the swap discipline itself
improved measurably — village swaps=4 (B31:
18) under the dwell floor and 256-tri floor,
and re-install churn fell to 7,866,844 B over
the entry set (FINAL install_bytes 29,514,646
vs entry 21,647,802) against B31's ≈ 65.7 MB
total. Full-cast skin_total_avg ≈ 5.80 ms
(sum of the FINAL merc lines) ≈ B30's 5.88 —
unchanged, as the build promised.

### 4. Coverage, streaming, walk integrity

**Coverage — the named hole closed; a new
holdout stands.** The card's target was chunks
17/17; the FINAL reads **16/17 — MISSED**, but
the missing chunk is not the one B32 was built
to close. Chunk 2 — B31's hole, censused at
97.1 m and 3,568 B — installed **at entry**:
`VSINSTALL chunk=2 geo=1 bytes=3568` is in the
entry list, byte-exact against the worklog's
census. The 110 m radius fix worked on its
target. The chunk that never installed is
**chunk 13**: absent from the entry list
(0,1,2,3,4,5,6,7,8,9,10,11,12,14,15,16) and from
all 21 installs across a 912.6 m walk. The log
names no reason — whether its AABB never entered
D_load of the walked route or it falls outside
the wanted-set rule is a host-census question,
scoped in §6. GEOMISS for the walk: **78 tiles /
61 frames** (B31: 1,080 / 351 — 14× fewer tiles),
accrued mid/late walk after clean early STATs
(0/0), consistent with chunk 13's tiles being
counted when its AABB entered the wanted radius
while the chunk itself stayed non-resident.

**Texture demand — steady state clean on both
legs.** Village TEXMISS: 61 draws / 5 frames,
all accrued by ≈ frame 120 and frozen for the
remaining 11,000 frames — an entry transient,
zero in steady state; the identical total to
B31's 61 marks it as the same entry-demand set,
not a regression. tex_served closes byte-exact:
195,296 B = referenced 2,429,120 − entry
2,233,824, resident 574/1013. Lavatube:
TEXSTREAM entry **578,048 B vs 1,358,944 B full
preload** (the proof-1 number, held a third
time) and **texmiss_draws=0 / texmiss_frames=0
on every window line** — the completeness test
passes for the captured flight. Window GEOMISS
231 tiles / 220 frames cumulative with
geomiss_win 0/0 in the tail windows;
coalescing merge 6.31×; flight total_AVG
28.12 ms over the 2,370 captured frames with
drawn ≈ 176,405 — better than B27's 39.86 and
B26's 32.19 on a partial flight (no FINAL; the
log's tail is lost, §1 header).

**Walk integrity — clean, third build on the
new landing rule.** 59 landings logged: 55
via=endpoint, **4 via=swept-xz**, 0 via=swept;
61 jumps, 44.5 s airborne, **912.6 m** walked,
blocked=74. Respawns: **4, all water, fall=0** —
the B29 crossing-without-landing signature is
absent again (no descent past a reported support
without a landing). CAST 13/13 (village) and
5/5 (lavatube). C-stick proven a third time:
irrstInit=0x00000000 live=1 n3ds=1,
first=(45,18) in play.

### 5. Eyes — Jak is right and the world is still blue (photo + 2 videos, frames sampled)

Nate's B32 media: one photo (village walk) and
two videos (17.1 s and 14.1 s, frames sampled at
three points each). The read, consistently
across all three:

- **Jak himself is correct.** Yellow hair, tan
  skin, blue tunic, white shorts, Daxter's
  orange on his shoulder — palette-clean in the
  photo and both videos. The cast around him
  reads the same way (the yakow in video 1 is
  white/cream as it should be).
- **The world is a bright icy blue.** Terrain
  is a saturated blue gradient with low-contrast
  mottling where Sandover's warm sand and grass
  should be; structures read as pale blue
  shapes. The warm palette survives only in
  accents — the photo's top-right structure
  carries a correctly warm yellow-orange roof
  band in the same frame as the blue terrain.
- **Dark navy shards persist.** Scattered
  single triangles across the ground (the photo
  shows dozens, including a foreground trail of
  larger ones; video 1 the same on open ground),
  and in video 2 whole shrub/tree crowns read
  as dark navy-black masses.

Correlation, against what the builds have
proven:

**(1) The palette-4 stand-in explains a cold
cast — not this brightness, and not this
selectivity.** kPalette=4 is the game's own
PackedTimeOfDay midday slice, baked at convert
time into the *world* vertex colours (tfrag,
tie and shrub paths all bake it); the merc path
never takes it (B32's worklog grep: the only
`->color` writes in main.c are the merc path's
rgba/255 and the UI/probe quads). Jak-clean is
therefore exactly what any world-bake fault
predicts — it acquits the merc/pris path and
says nothing about the world path. B32's host
dump gives the bake's actual content for
village1 geo0: mean vertex colour
**(0.1467, 0.1446, 0.2048)** — dark overall,
blue the heaviest channel (B/R ≈ 1.40). Under
the harness's TEV MODULATE (texture × baked
colour, its only lighting), that predicts
*dark* blue-grey terrain. The screens show
*bright* icy blue, and B31's eyes independently
reported arrived textures "too bright." Hue is
wrong toward blue; light is wrong toward
bright; a dark blue multiply explains the first
and forbids the second. The bake is a real
contributor, not the whole mechanism — and the
cast is surface-selective besides (a correctly
warm roof band in the same frame as blue
terrain is not something one global tint can
produce). The shape that still fits all of it
is the B31 verdict's prime suspect — per-draw /
per-surface state on the world path (what the
install paths configure differently from each
other) — now with the bake's measured content
bounding how much of the symptom it may claim.

**(2) The dark shards are B31's item, on two
surface classes.** Same signature as B31's
"resident triangles sampling dark" — not
checkers, not holes (the geometry is present
and resident; GEOMISS's whole account is 78
tiles). The B32 media clusters them: scattered
single triangles on **tfrag ground**, and whole
crowns on **shrub** geometry. Not on mercs, not
on the warm structure. No log counter speaks to
per-draw darkness, so the cluster read is
eyes-only and is filed as such; a per-draw
witness is scoped in §6.

**(3) The probe does not reconcile this — and
must not be used to paper over it.** §2's FB
samples never demonstrably landed on the
panels, so the probe neither acquits the shared
sampler nor isolates the fault to per-surface
world state. What stands, jointly: upload is
exonerated (SELF 16/16 over full chains), the
merc path is exonerated by eyes, and the fault
lives in the world surfaces' sampling/fragment
region — per-surface state first, bake second —
with both of B32's colour instruments (FB,
and the eyes-vs-palette arithmetic) agreeing
only that it is downstream of the bytes. The
LOADTIME result in §1 is the build's headline
and it is earned; colour was the programme's
lane 1 and it is **still open**. This verdict
does not close it.

### 6. Next steps (in order)

1. **Validate the FB sample geometry before
   any further A/B.** Present a full-screen
   known pattern, dump the framebuffer coarsely,
   locate the pattern in the store, and fix the
   portrait offset mapping against that evidence.
   Only then re-run the dual-arm visit. Until
   the mapping is proven, FB numbers stay out of
   verdicts.
2. **The bright-blue discriminator, host-side
   first:** render one known village1 chunk
   under (a) the shipped palette-4 bake, (b) a
   white bake, (c) the bake with the game's own
   time-of-day arithmetic, and compare against
   the B32 photo's ground hue/brightness; in the
   same pass, census the per-draw sampler state
   (filter/maxLevel/wrap) each install path
   leaves on the world's draws — the
   sampling-state-at-install suspect, enumerated
   across preload / vstream / LOD installers.
3. **Chunk 13 census (host):** its AABB against
   D_load over this log's walked route and the
   wanted-set membership rule; the fix (ordering
   or membership) rides the next build.
4. **Citadel, still owed in full** — entry
   against the ≤ 45 s budget and the sliced-swap
   / dwell reads — plus a *complete* lavatube
   flight with its FINAL and a captured
   LOGWRITER stop line, so sync_timeouts is read
   directly and class 44 gets a voluntary-exit
   reading again. One card, no re-tests of B32.
5. **Dark-shard witness:** a per-draw darkness
   log on the ground/shrub texture sets (sampled
   centre texel near-black on resident draws),
   or fold the question into item 2's census if
   it convicts a state class first.

## PROPER-0 (Build 33) hardware verdict (Dec 5, 2026 — the kernel proof passes on hardware exactly as gated; the level-resident census never happened because village1 would not load behind the kernel)

Log: `jakp0-s2-log-06d47ed0.txt` (127 lines, one launch).
Banner `JakP0-Build 33` — this is **PROPER-0 (v33.0.0)**,
not Build 34: there are no FBMAP, TEXUP, or VSVOID lines
anywhere in the file, and Build 34 remains unrun. In the
one session Nate selected the PROPER-0 proof **twice**
(two complete cycles, identical results), each time
followed by a village1 selection for the level-resident
census — which failed both times (§3).

### 1. Math — 10/10 on hardware, bit-exact vs the qemu gate

Both cycles print all ten `PROPER math` lines PASS and
`PROPER math summary fails=0 verdict=ALL-PASS`. Every
value matches the host gate's, including the deliberate
divergence the gate itself convicted: normalize-zero
reads `bits=0x00000000` with the log's own note
"(goalc div semantics: +0 expected)" — the game's
division semantics, not the ARM default NaN, on real
hardware through goalc-compiled code under the kernel's
own call path. The rung-0 exit evidence is now
hardware-proven, not emulator-proven.

### 2. Process model — 3/3 PASS, both cycles, host values verbatim

- **Suspend/resume: PASS** — state RETURNED,
  retval=222, cell=222, suspends=1.
- **Throw/catch: PASS** — state THREW, code=77,
  cell=333.
- **Pool-alloc + exit: PASS** — state EXITED,
  cell=0x280000 (the process' own pool base),
  pool_used=64.

`PROPER proc summary fails=0 verdict=ALL-PASS` ×2. The
scope's top risk — the GOAL process model on ARMv6,
unpriced until this rung — is retired at synthetic
scale on hardware, with the same numbers qemu produced.

### 3. Census — pre-level matches the gate; the level-resident census is NO DATA, and the load failure is a finding

Pre-level `GK CENSUS` (both cycles, identical):
EE size 33,554,432 ✓; symtab 18 slots / 144 B ✓;
stacks region 524,288 ✓; EE headroom 28,835,840 ✓ —
all exact against the host gate. One field differs:
common heap size 1,048,576 with **used=0** on hardware
vs the gate's 784 B used. That is a measurement-point
difference, not a functional divergence: the gate's
census was taken with 784 B of bump allocations live;
the hardware pre-level census reads the heap before
any allocation. Recorded so nobody chases it.

The second census — kernel heaps coexisting with
village1 resident, the card's coexistence measurement
— **was never taken**:

```
SELECT level=village1 geo=village1-full-shrub-geo0.bin
LOADARM level=village1 vstream=1 lod=-1 texmip=-1
HEAP level=village1 lfree=45031168
LOAD FAILED: village1-full-shrub-geo0.bin did not load -- back to selector
PROPER census level-resident SKIPPED (village1 load failed)
```

Twice, deterministically, in one session. The log names
no cause — the LOAD FAILED line carries no error detail
(the loader's failure reason is not logged; that gap is
itself worth closing). This is the first village1 load
failure in the programme's recent builds, and it happens
only in the sequence *kernel first, level second*: the
GK EE block (32 MiB at ee=0x154000) is resident when the
load is attempted. That is a suspect by construction,
not a conviction — the log cannot say whether the
failure is memory-shape, the vstream path under the
kernel's footprint, or something in the PROPER build's
own loader state, and it cannot say whether village1
loads in this build *before* the PROPER entry runs
(Nate went PROPER first both times). Until one of those
is read, kernel+renderer coexistence in a single
measurement stays **unproven on hardware**, and rung 1
inherits the question.

### 4. The rest of the run

Boot TEXPROBE-SELF: **16/16 match=1** over the full
3-level chains — the upload exoneration extends to this
binary (no probe visit ran; no colour read is claimed
from this log, and class 42's Jak cell is unchanged).
Exit: `LOGWRITER stop: dropped=0 … sync_timeouts=0`
(the B32 log-tax fix holds on the B33 binary), full
TEARDOWN ladder, `EXIT clean` — class 44's voluntary
path re-confirmed. Affinity/LOGWRITER lines as B32's
(loader_core=2, writer on core 2).

### 5. Next steps (in order)

1. **The village1-behind-the-kernel load failure.**
   Diagnose with one cheap split: in the PROPER build,
   select village1 *before* ever running the PROPER
   entry (loads → the failure is the build's loader;
   fails → the failure predates the kernel). Then the
   loader's failure reason gets a log line — a silent
   LOAD FAILED is not an acceptable instrument.
2. **The level-resident census**, once village1 loads
   in this build: the coexistence number rung 1's heap
   discipline is priced against.
3. **Rung 1 proceeds on the proven base** (per-process
   catch frames as GOAL objects, GOAL-visible `format`,
   real kmalloc discipline, `new`/type construction) —
   none of it blocked by §3's open item, which is a
   harness-sequencing question, not a kernel one.

## Build 34 hardware verdict (Dec 5, 2026 — the colour lane run in full: FBMAP fails to prove any mapping, the flush's only witness is Nate's eyes, and the missing terrain is convicted as swap-window absence)

Log `jakp0-s2-log-c197ecce.txt`: one launch, all
three card legs in order — village1 WALK (4,876
frames), lavatube FLY (3,020 frames, complete),
citadel FLY (1,651 frames, its first full leg) —
closing with the full TEARDOWN ladder and
`EXIT clean`. This is the first B34-binary log;
Build 34's items were the C3D_TexFlush on every
texture upload, the FBMAP self-calibration, and
the VSVOID chunk-13 accounting.

### 1. FBMAP — the calibration failed, and its failure is itself the finding

The probe visit ran in all three levels (village
lines 700–708, lavatube 6090, citadel 8961) and
the calibration scored **all 8 candidate mappings
identically: blocks=1/6, ramp=0/2**, in every
visit. `FBMAP chosen=0 proven=0`, and the six
centre reads are **the same value, 0B0E14, at all
six positions** — against wants FFFFFF / 0000FF /
FF00FF / 00FFFF / 000000 / FFFF00. Six different
known colours (three pure quadrant blocks, two
corner markers, one black marker) cannot read
identically under *any* orientation of the right
buffer. B32's problem was an unvalidated mapping;
B34's calibration proves the stronger statement:
**the sampled memory does not contain the
presented calibration pattern in any of the 8
orientations** — the open question is no longer
which mapping, but which buffer
`probeSampleFramebuffer` is actually reading
(a stale or never-presented surface, not the
displayed top-screen frame). The TEXPROBE-FB
pairs that follow in both arms are flagged
`mapping=0 proven=0` and, per the standing
discipline, stay out of verdicts: **the
mip-chain vs base-level discriminator remains
OPEN, still without a single trustworthy FB
read.** SELF repeated **16/16 match=1** over the
full 3-level payloads, every expect equal to the
B31 reference table (fourth consecutive build:
converter and upload exonerated). Next step for
the instrument, named plainly: prove the FB
source before any further A/B — a coarse
whole-store dump whose signature can be matched
against the known pattern's coarse structure.
More candidate mappings are not the answer; the
candidate set is not the problem.

### 2. TEXUP receipts vs the statedump table — the acquittal holds on device, with one correction

1,894 TEXUP lines. The installed state is a pure
function of the record, never of the path:
`param`'s bit 24 (mip filter) is set exactly when
the record carries a chain — the 197 lines
without it are precisely the single-level records
(8×8 effects/common/pris sprites, maxlvl=0) in
the citadel preload and lavatube texcache paths,
matching the statedump's single-level row — and
`maxlvl` equals the highest copied level
everywhere (the B34 clamp invariant holds on
device). One correction to the worklog's literal
prediction ("every world texture should read
param=01002206"): the on-device param carries a
**format-correlated bit (0x20)** the host model
did not reproduce — ETC1 records read …226,
ETC1A4 / RGB565 / RGBA5551 / RGBA8 read …206 —
identically in all three install paths (vstream,
preload, texcache). The acquittal's substance is
therefore *confirmed on device* (sampler state is
a property of the texture, never of the
installer; no path divergence exists), while the
statedump model is incomplete by that one bit.

### 3. The flush — no log witness exists; the only admissible one is eyes

Nothing in the log attests `C3D_TexFlush` — it
has no log line by design, and SELF's CPU-side
readback is structurally blind to it (that
blindness was the conviction's premise). What
the log does establish: the B34 installers ran
(§2's receipts are the B34 format, with the
param/maxlvl witnesses the build added), and the
flush is in every installer's tail in the
shipped diff (build34-worklog.md item 1). The
flush's hardware verdict therefore rests on
Nate's eyes, §4(1): directionally consistent,
formally unconvicted. Class 42's Jak cell stays
PRESENT-open on the sampling/fragment region
downstream of an exonerated upload.

### 4. Nate's eyes (verbatim, Dec 5, 2026) — two claims, two different fates in the log

> "jaks colors are getting better too! but still
> alot of missing terrain and what ever."

**(1) Colours improving — the programme's first
positive colour movement.** Correlates: the
flush (§3) is the only colour-relevant change
in the build, and his play sat entirely under
the **ship arm** — both TEXPROBE arm lines in
every visit state `world arm is texmip=1`; the
visit's lvl0 arm re-filters the probe panels
only, never the world. So the improvement was
seen at texmip=ship, and because §1 produced no
trustworthy FB pair, no arm is convicted or
acquitted by it. Filed as: symptom improving
under the flush build, mechanism unconvicted —
an eyes movement, honestly weighed, not a
conviction.

**(2) Missing terrain — convicted, and it is
not missing chunks.** The residency evidence
splits the defect cleanly:

- *Not chunks-never-installed.* Village FINAL:
  `chunks=16/17 void=1` — resident plus the
  VSVOID-accounted slot (`13(tree5@geo1)`, §5)
  is full coverage; installs=31; tex_resident
  grew 566 → 574/1013 across the walk;
  texmiss_draws=61 confined to 4 frames (entry
  and swap transients), steady state clean.
- *The convicted set is swap-window absence.*
  GEOMISS was **0 in every STAT until the first
  LOD swap** (line 1955, tree5 → geo2) and
  accumulated only around the walk's four swaps
  (1955; 2969 tree4 → geo1, 6 chunks / 233,086
  tris; 3544 tree4 → geo0, 7 chunks / 258,282
  tris; 5124) to **716 tiles / 195 frames** by
  FINAL (B32's walk: 78/61 — but B32's route
  swapped smaller trees; the mechanism, not the
  magnitude, is the route-independent part).
  B32's discipline — sceneRender skips
  non-resident LOD chunks — works exactly as
  designed, and its price is a terrain hole for
  the sliced-install duration of each swapped
  tree. The swap's other currencies moved with
  it: install churn 46.5 MB total (21.6 MB of it
  entry), grid adds/removes 31/15 (B32: 21/5),
  grid amortised **1.73 ms/frame** this route
  (B32: 0.448; over the ≤0.5 budget, swap-driven
  — the two tree4 payloads are the largest in
  the level), while walk total_AVG held at
  32.71 ms (B32: 32.31).
- *Lavatube's form of the same defect* is the
  streaming horizon: geomiss 322 tiles / 303
  frames across the flight, final window 1/1 —
  terrain arriving behind the flight path, by
  design, visible as pop-in. Citadel (preload,
  no residency gaps possible) ran 20 LOD swaps
  in flight under the same skip discipline.

Next step, sized by the convicted set: the hole
is per-swap, per-tree, and lasts that tree's
sliced install at the new geo (worst village
case: tree4's geo0 payload, 7 chunks / 258,282
tris). The fix direction: **do not free or skip
the old geo's payload until the new geo's is
resident** — draw the stale geo through the swap
(a wrong-LOD tree for some frames beats a hole
in the ground), in village and citadel alike;
the lavatube horizon form is the same item at
lower priority (install-rate/horizon tuning).

### 5. The rest of the card — budgets, the owed legs, integrity

- **Loads, all inside budget:** village1
  **16.45 s** (≤20; B32 16.20, B31 617.04),
  lavatube **11.36 s** (≤30; identical to B32),
  citadel **34.55 s** (≤45 — its first LOADTIME
  on hardware; tex stage 22.68 s is the giant).
  Session loads ≈ 62 s against 9,547 frames of
  play. `LOGWRITER stop: dropped=0 …
  sync_timeouts=0` — the direct read owed since
  B32's lost tail is now closed; the log tax
  stays dead.
- **Coverage accounting:** VSVOID printed at
  entry (`13(tree5@geo1)`) and every VSTREAM
  STAT/FINAL carries `void=1` beside
  `chunks=16/17` — chunk 13's file is closed:
  a void slot, never a hole.
- **Lavatube, complete at last** (B32's leg
  died at 70 captured frames): 3,020 frames,
  total_AVG **29.81 ms**, drawn 201,270,
  TEXSTREAM **texmiss_draws=0 texmiss_frames=0
  across the whole flight**, entry preload
  578,048 B vs the 1,358,944 B full preload
  (held a fourth consecutive run),
  tex_res_peak = the 727,808 B budget exactly,
  CAST 5/5.
- **Citadel, first full leg:** 1,651 frames,
  total_AVG **54.59 ms**, drawn 327,705,
  CAST **14/14**, LOD swaps=20, coalescing
  merge 11.35×.
- **Walk integrity:** 33 landings, all
  via=endpoint (no swept/swept-xz case arose on
  this route; B32 had 4), **453.7 m**,
  respawns 2 — both water, **fall=0** —
  blocked=163, jumps=34, CAST 13/13.
  drawn_tris_avg 110,302 (B32: 148,204; the
  route/residency confound cuts both ways and
  no regression is claimed either direction).
- **Exit:** full TEARDOWN ladder → `EXIT
  clean`; class 44's voluntary path re-confirmed
  (B32's truncated log could not confirm it).

### 6. Next steps (in order)

1. **FB source proof** — establish what
   `probeSampleFramebuffer` reads (coarse
   whole-store signature vs the known pattern)
   before any further texmip A/B. The
   discriminator stays parked until the
   instrument can see.
2. **Terrain coverage** — kill the swap-window
   hole: old-geo payload stays drawable until
   the new geo is resident (village + citadel);
   lavatube horizon tuning rides along.
3. **Colour, remainder** — class 42 stays open
   on the sampling/fragment region; if item 1
   lands, the A/B finally reads and the flush
   gets its conviction test. The palette/
   lighting real step remains scoped-not-built
   (build32-worklog.md) and is the largest
   remaining colour item after coverage.

## PROPER-1 hardware verdict (Dec 5, 2026 — Build 35: the census PROPER-0 couldn't produce prints, and rung 1 reproduces the qemu gate on hardware value for value)

Log `jakp0-s2-log-d7ccc187.txt`: one launch,
banner `JakP0-Build 35`, one PROPER-1 proof
cycle selected at the selector. Boot
TEXPROBE-SELF 16/16 (fifth consecutive build —
converter + upload exonerated). Full TEARDOWN
ladder → `EXIT clean`; `LOGWRITER stop …
sync_timeouts=0`, dropped=0 (the log tax stays
dead).

### 1. The load split and the level-resident census — the headline

PROPER-0's open item is closed. The proof now
loads village1 through the selector's own path
twice, and **both loads succeed**:

- `PROPER load-split pre-kernel village1=OK`
  (LOADTIME total 16.31 s — inside the ≤20 s
  budget, B34-family numbers).
- Post-checks load: LOADTIME total 16.24 s;
  summary records `load_pre=OK load_post=OK`.
- **Zero `LOADFAIL` lines in the whole log** —
  the loader's new failure naming never had to
  fire; the PROPER-0 failure (a silent fopen on
  a file the package doesn't ship) does not
  recur, because the proof now goes through
  applyLevel like everything else.

And the census PROPER-0 had to print as
SKIPPED now prints, with village1 resident
(chunks=17):

- `GK CENSUS level-resident ee_size=33554432
  symtab_slots=39 symtab_bytes=312` — identical
  to the pre-level census in the same run and
  to the host gate.
- Types 5 / 160 B; statics 104 B, fixups=4 —
  gate values verbatim.
- Common heap used=856 of 1,048,576 (the
  checks' residue; pre-level read 0), one free
  block, largest_free=1,047,712.
- Per-process pools enumerated for all seven
  synthetic processes (256 KiB each; pool-test
  used=72, pool-fl-test used=96 — the priced
  free-list header accounting, see §3).
- Stacks 524,288; **ee_headroom=28,835,840** —
  the gate's number, on hardware.
- Harness side of the same moment:
  `PROPER census level-resident heap
  lfree=19905664 chunks=17`.

That is the coexistence measurement the
programme owed: the kernel's 32 MiB EE block,
its heaps, symbols, types and seven process
pools resident **in the same process** as a
fully loaded level (geometry + textures +
13/13 cast residency from the load), with
28.8 MB of EE headroom still standing. Kernel
+ renderer coexistence is no longer an
assumption; it is a printed number.

### 2. Rung-1 checks — hardware reproduces the gate exactly

- **Free-list kmalloc:** `alloc first-fit
  A=0x10008 B=0x10110 C=0x10218` (want
  identical) PASS; `coalesce D=0x10008`
  (coalesced 520-byte block, no split) PASS;
  `restore E=0x10008` PASS; `churn+oom
  churn-stable=1 oom=0x0 want oom=0` PASS.
  Every address is the qemu gate's address.
- **Catch frames as GOAL objects:**
  `catch-frame state=RETURNED retval=777
  cell=777 hits-delta=1` PASS; `catch-nested
  retval=999 cells=(555,666)` PASS;
  `catch-miss state=THREW code=888 cell=0`
  PASS; accounting `throws=5 hits=3 exits=1`
  PASS. The throw now lands in the catching
  process's own frame — PROPER-0's
  scheduler-landing form is superseded.
- **Format:** the rendered line is byte-exact
  `PROPER-FMT val=4242 hex=abc str=jak-one
  end`, `len=43 want 43` PASS.
- **Types / gk-new / statics:** statics fixup
  PASS — `rec=0xc000 hdr=0x8060 sym=0x1038
  fn=… ty=0x8040 num=1234`, and `gk-rec-num =
  1234` read back through the kernel call
  path. `new pair p1=0x10008 p2=0x10020
  hdr=0x8040` PASS; freed-slot reuse
  `p3=0x10008 == p1` with fields intact PASS.
- `PROPER rung1 summary fails=0
  verdict=ALL-PASS`.

### 3. Regression — PROPER-0's checks, same values

- **Math 10/10 PASS**, bit-exact, including
  normalize-zero at `bits=0x00000000` (+0 —
  goalc's division semantics, not the ARM
  NaN).
- **Proc 3/3 PASS:** suspend/resume RETURNED
  (retval 222, cell 222, suspends=1);
  throw/catch THREW (code 77, cell 333);
  pool+exit EXITED. The one value that moved
  is the one the rung-1 worklog priced in
  advance: `cell=0x280008 pool_used=72`
  (PROPER-0: 0x280000 / 64) — the free-list
  header costs 8 B, so the first block sits
  at pool_base+8. Recorded here so nobody
  chases it as a divergence; the check's own
  expectation was written against the new
  allocator.
- Final line: `PROPER summary math_fails=0
  proc_fails=0 rung1_fails=0 load_pre=OK
  load_post=OK verdict=ALL-PASS`.

**Gate-vs-hardware divergence: none.** Every
check value, address, and census figure in
this log matches the qemu-arm gate's, with
the single pre-priced exception above. The
host gate is now a trustworthy predictor for
the kernel line — rung 2's synthetic work can
be priced host-side with confidence.

### 4. Next steps (in order)

1. **Rung 2** per the PROPER-1 report: the
   process-mix soak (many synthetic processes,
   interleaved suspend/catch/pool churn —
   frame-time composition pricing).
2. **goalc regeneration debt** — the ARMv6
   target clone lived in /tmp and is gone;
   rung 1's functions are hand-emitted in the
   generator's style with corpus.gc as the
   regeneration source of truth. Rebuilding
   goalc in the workspace proper gates
   compiler-emitted catch forms and record
   statics.
3. Format with GOAL's real ~-syntax and
   destinations; level heaps + the two-slot
   lifecycle price at rung 3, when game code
   arrives.

## Build 36 hardware verdict (Dec 5, 2026 — stale-LOD closes the resident-slot swap hole, FBSIG retires the FB leg with evidence, and the dark shards are separated from the terrain item for good)

Log `jakp0-s2-log-cbd8aecf.txt`: one launch, all
three card legs in order — village1 WALK (7,065
frames), lavatube FLY (3,024 frames, complete),
citadel FLY (1,622 frames) — closing with the
full TEARDOWN ladder and `EXIT clean` (line
12949); `LOGWRITER stop: dropped=0 …
sync_timeouts=0` read directly from line 12944.
Build 36's items were stale-LOD (the old geo
stays drawable until the new geo is resident),
the lavatube horizon floor 4 → 6 s, and FBSIG
(framebuffer source identification). Nate's
eyes: three videos of the village walk, same
session (§5).

### 1. Terrain — the swap-window hole is closed for resident slots; the residue is a first-install window

B34's convicted signature was GEOMISS 0 until
the first LOD swap, then accumulating around
every swap of a resident tree to **716 tiles /
195 frames**. B36's walk contains exactly one
swap, and its anatomy is fully logged:

- Line 5820: `LOD swap tree=5 cat=1 geo=0
  chunks=2 tris=84590`. Line 5853: `LOD commit
  chunk=12 geo=0 (stale geo replaced
  atomically)`. FINAL LOD (8076): `swaps=1
  stale_commits=1 stale_frames=17` — the
  resident chunk of the pair **drew its stale
  geo for 17 frames and was replaced in one
  step**. GEOMISS attributable to that slot's
  swap window: **zero**. The B34 mechanism —
  resident payload skipped/freed at swap time,
  a hole for the sliced-install duration — does
  not occur.
- The walk's total GEOMISS is **30 tiles / 30
  frames** (FINAL VSTREAM, 8075), and the STAT
  series pins the entire accrual to one step
  (5823 → 5857): the same step in which
  installs went 16 → 18 and chunks 16/17 →
  17/17. The swap's second chunk belonged to a
  slot **not resident before the swap**, so it
  installed directly, B34-style, and its sliced
  first-install window is the 30 frames. That
  is the coverage/first-install family, not
  the swap-window mechanism — there was no
  stale payload in existence to draw. Chunks
  end **17/17, void=0** (the B34 void slot's
  region fully resident at this geo mix).
- Route confound, stated plainly: B36's walk
  (385.4 m) crossed only tree5's swap country;
  B34's (453.7 m) triggered four swaps
  including tree4's two largest (233,086 /
  258,282 tris). The 716 → 30 magnitude drop is
  therefore route-bound and is **not** the
  verdict; the verdict is per-swap and
  mechanism-level: for a resident slot, the
  swap-window hole is gone.
- **Citadel** exercised the machinery hardest:
  FINAL LOD (12915) `swaps=19 stale_commits=39
  stale_frames=441` (B34: swaps=20, no stale
  counters existed), with the event lines
  showing atomic commits and the void-settle
  path firing as designed (`LOD settle
  chunk=4: void at geo=1, stale payload
  dropped`, line 9694; chunk=3 at geo=2, line
  11171). The preload path carries no GEOMISS
  counter in either build (searched: the log's
  344 `geomiss` lines are village VSTREAM,
  lavatube window/SPIKE, and FINAL lines only),
  so citadel's receipt is the stale pair
  itself: 441 frames with a tree mid-swap, all
  of them drawn. total_AVG 55.51 ms (B34
  54.59), drawn 354,613 (B34 327,705) — route
  confound, no regression claimed.
- **Cost of the fix: the grid got cheaper, not
  dearer.** Village grid amortised
  `grid_ms_sum=1905.4` / 7,065 frames =
  **0.270 ms/frame** — under the ≤ 0.5 budget
  and far under B34's swap-driven 1.73;
  grid adds/removes 18/1 (B34 31/15). One
  single-frame `grid_ms_max=733.43` sits in
  the sum, unlocalized by the FINAL line; with
  exactly one grid remove all walk it is not a
  pattern of swap commits, and it is named
  here rather than charged. Walk frame cost
  overall: total_AVG **42.21 ms** at
  drawn_tris_avg **167,776** — the heaviest
  village residency yet (17/17, no void)
  against B34's 32.71 ms at 110,302 drawn /
  16/17. Per the standing discipline no
  regression is claimed either direction; the
  number on record is that full residency
  costs frame time and drawn load is now the
  walk's frame driver.

### 2. FBSIG — no store contains the presented frame; the FB leg retires with its evidence

The identification ran at the village probe
visit (lines 700–733) and missed the adoption
rule (centres 6/6 AND grid ≥ 54/60) by an
order of magnitude:

- **gfx-left** (8 candidates): centres=1/6,
  grid=0/60, every candidate identical.
  **gfx-right** (8 candidates): the same.
- **gfx-bottom**: signature only, as designed
  (fnv=DA0E7DC5, distinct=3) — the pattern is
  never presented there.
- **rt-color** (16 candidates — the render
  target's own colour buffer, captured from
  `C3D_GetFrameBuf()` while the calibration
  frame drew on it): centres=0/6 everywhere,
  grid 1–4/60, best 4/60 on the chan=1 rows.
  Even the surface the pattern was drawn onto
  does not score.
- Line 733: `FBSIG no store contains the
  pattern (best centres=1/6 grid=0/60) --
  TEXPROBE-FB RETIRED: the presented frame is
  unreachable from CPU in this architecture;
  named alternative: a GPU-side copy of the
  presented frame into a CPU-readable buffer`.
  `FBMAP chosen=0 proven=0 src=gfx-left
  retired=1`; both arm lines print the
  retirement instead of numbers (`arm=ship
  frame=7`, line 734; `arm=lvl0 frame=47`,
  line 768).

Consequences, stated plainly. (a) The
**mip-chain vs base-level question remains
OPEN** — B36 produced no arm reads at all, by
design once the source failed. (b) The
CPU-readback instrument line is now formally
closed across three builds, each failing one
level deeper: B32 an unvalidated mapping, B34
a wrong buffer (six known colours, one
identical read), B36 no CPU-visible store —
including the render target itself — contains
the presented frame at scoring time. More
candidate mappings are not the answer; the
candidate set was never the problem. The only
road back to the discriminator is the
retirement line's named alternative: a
GPU-side copy of the presented frame into a
CPU-readable buffer at visit time. (c) The
upload leg repeated its acquittal: SELF
**16/16 match=1** (lines 16–46, fifth
consecutive build) and 1,894 TEXUP lines —
the same count as B34, receipts consistent.
Class 42's Jak cell stays PRESENT-open on the
sampling/fragment region downstream of an
exonerated upload, now with its discriminator
instrument retired pending the GPU-copy build.

### 3. Lavatube horizon — the floor raise measured nothing; arrival rate is the binding constraint

The 6 s floor was live: WINDOW open (line
8108) prints `horizon=6..8s`, and the first
STAT window (8332) ran at horizon=6 with
geomiss 0/0. By the second STAT (8349) the
adaptation had already climbed to **8 s**,
where it stayed. FINAL window (9645):
**geomiss_tiles=356 geomiss_frames=335**
(B34: 322/303) on a flight of essentially
identical length (3,024 vs 3,020 frames;
total_AVG 29.77 vs 29.81 ms), and the
final-window measure is **6 tiles / 6 frames**
(B34: 1/1). Verdict: **no improvement** — the
totals are marginally worse on a same-length
flight, and since the horizon spent nearly
the whole flight adapted to 8 s anyway, the
floor was barely the operative value. The
pop-in's binding constraint is arrival rate
against flight speed (install_avg 1.614 ms,
read_avg 98.01 ms, streamed 1.88 MiB/s), not
the horizon floor; the floor item is closed
as ineffective at this knob. The rest of the
lavatube leg is clean: TEXSTREAM texmiss 0/0
across the whole flight, entry preload
578,048 B held a fifth consecutive run, CAST
5/5.

### 4. Loads, integrity, exit — the card's receipts

- **Loads, all inside budget:** village1
  **16.37 s** (≤20; B34 16.45), lavatube
  **11.80 s** (≤30; B34 11.36), citadel
  **34.77 s** (≤45; B34 34.55 — tex stage
  22.80 s remains its giant). sync_timeouts=0
  read directly from the stop line; the log
  tax stays dead.
- **Walk integrity — the cleanest village
  walk on record:** 17 landings (16
  via=endpoint, 1 via=swept-xz, line 2109)
  against jumps=17 — every jump landed;
  **385.4 m, respawns=0 (water=0 fall=0)**,
  blocked=27. B34 had 2 water respawns; B36
  has none.
- **CAST:** village 13/13 (line 644),
  lavatube 5/5 (8212), citadel 14/14 (11061).
- **Exit:** full TEARDOWN ladder → `EXIT
  clean`; class 44's voluntary path
  re-confirmed.

### 5. Nate's eyes — three videos of the village walk, and what they do and don't convict

Visible across all three videos: Jak walking
Sandover on foot; the terrain still carries
the **pale ice-blue cast**; **dark navy/black
triangular shards scattered across the ground
throughout the walk** (the B32/B34 symptom);
Jak and the yakows read clean and
palette-correct.

**The shards are not the terrain item — the
log excludes both of B36's mechanisms.**
(a) Not swap-window holes: the walk's only
swap window occupied 17 stale frames in one
spot (0.24% of the walk), its resident chunk
drew complete stale triangles throughout, and
GEOMISS's sole accrual (30/30) is pinned to
one first-install step (§1). A symptom visible
in every area for the whole walk cannot be a
17-frame local event. (b) Not stale-drawn
geo: a stale payload is the tree's own
previous-detail triangles carrying their own
textures — it reads as a briefly simpler
tree, not as black shards lying on open
ground. The shards are the **resident
dark-triangle population** identified in the
B31 and B34 verdicts (resident triangles
sampling dark; B34: clustered on tfrag ground
and shrub crowns while the cast reads
correct) — geometry that is resident and,
per SELF 16/16 across five builds, uploaded
byte-exact. B36 changed LOD timing and FB
instrumentation only; the shard population is
untouched and unchanged. Filed accordingly:
what Nate reported in B34 as "alot of missing
terrain" was two different defects sharing a
sentence — swap-window absence, now **fixed
for resident slots**, and the resident dark
shards, **still open** as part of class 42's
symptom set.

**The cast is unchanged under the ship arm.**
All play sat at texmip=0 (every VSTREAM
STAT/FINAL); the lvl0 arm never touched the
world, and with TEXPROBE-FB retired no FB arm
read exists in this run at all. B34's
flush-era improvement neither advanced nor
measurably regressed here — there is no
instrument read to say more, and the eyes
evidence shows the cast still present. Class
42 stays PRESENT-open; the palette/lighting
real step remains the largest scoped-not-built
colour item (build32-worklog.md).

### 6. Next steps (in order)

1. **GPU-side framebuffer copy** — the FBSIG
   retirement's named alternative: copy the
   presented frame into a CPU-readable buffer
   at visit time, restoring the texmip
   discriminator. The CPU-readback line is
   closed; do not reopen it with more
   mappings.
2. **Lavatube arrival rate** — pop-in is now
   an install-throughput-vs-flight-speed item
   (read_avg ~98 ms, install caps), not a
   horizon item. Tune there or accept it as
   the window system's known price.
3. **First-install window (30/30)** — a
   swapping tree's non-resident slot has
   nothing stale to draw; the lever is install
   priority for swap-adjacent slots. Small.
4. **Colour, remainder** — class 42 open on
   the sampling/fragment region (the resident
   dark shards are its most visible face);
   the lighting step stays scoped-not-built
   behind it.

## Build 38.1 hardware verdict (Dec 5, 2026 — the heap pin is proven, the GX copy of the presented frame calibrates and is live on hardware, and the mip chain is acquitted: the colour fault is base-level/TEV)

Log `c101491a….txt` (9,085 lines): one launch of Build 38.1. Village1
WALK leg complete (6,360 frames, with the TEXPROBE visit, GXCAL,
GXAB and the eyes leg), then lavatube FLY, which ended without
warning about 2,670 frames in (line 9085). Citadel was never reached.
No TEARDOWN, no `EXIT`, no crash dump came with the log. Nate
(verbatim): *"it crashed at the lava tube test but lets be real here
thats almost at the end of the game and the tests are defunct af now
since we are pushing for the real game to be going right"*. That
makes this the **last harness-line verdict**: the programme moves
to PROPER.

### 1. Heap pin — PROVEN
Line 2: `HEAPGRANT remaining=185106432 heap=100663296 linear=84443136`
(libctru 2.7.0 would have asked for heap=151552000). The grant is
the 178 MB mode, the heap is exactly 96 MiB, and linear is 80.5 MiB.
That is B36's split, now measured rather than inferred, and village
`HEAP lfree=78581504` matches B36. B38.0's launch crash (class 80)
is closed.

### 2. GXCAL — the GPU-side copy works on hardware
Lines 701–709: the presented copy (`fmt=1 bpp=3 vaddr=0x1408ca00`)
scores **centres 6/6, grid 60/60, PASS**; RT-XFER also scores 6/6
and 60/60. It was adopted `proj=tilt src=presented proven=1`, and
the liveness check reads `centres=1/6 grid=2/60 -> LIVE` (the copy
follows the screen). The lavatube visit repeats all of it
(7695–7709).

**Correction to the B36 verdict §2:** the FBSIG retirement line
said *"the presented frame is unreachable from CPU in this
architecture"*. That is over-broad. Only **CPU readback of the
framebuffer mapping** is unreachable. A GX copy of the framebuffer
reported by `GSPGPU_ImportDisplayCaptureInfo` into a CPU-readable
buffer reaches the presented frame exactly. The retirement of the
CPU-mapping line stands. The "FB unreachable" claim is withdrawn.

### 3. GXAB — MIP CHAIN ACQUITTED (village1)
Line 992: `GXAB verdict world n=96 dmean=0.00 moved=0 blue_shift=+0.00
-> MIP-CHAIN ACQUITTED`.
- Stability is 160/160.
- Terrain n=88, shrub n=8 and cast n=5 all have mean_abs_delta 0.00.
- The world mean is 26273D, the blue cast, in both arms.
- The arm was real: `TEXMIP … bundle_tex_with_mips=462/1013` with the
  level-0 clamp toggling.

So forcing mip level 0 does not move a single sampled pixel. **The
blue/dark colour fault lives at base level or in TEV/combiner (or the
data feeding them), not in mip sampling.** Class 42's open region
narrows to texture base-level decode/format and fragment combine.

The lavatube GXAB (line 7952, "ACQUITTED", n=23) is **not
evidence**. Its TEXMIP lines read `bundle_tex_with_mips=0/0`, so
the arm toggled nothing on that bundle path. Its terrain samples are
000000, and shrub n=0. Only the village verdict counts.

### 4. Eyes leg
The orange/cyan flips ran 4/4 segments in both visits. No eyes report
came with the log, and the log has no witness of its own.

### 5. No-data / open register
- **Lavatube crash: cause unknown, not chased.** The log stops
  mid-flight at about 2,670 frames. The last STAT windows are
  unremarkable:
  - 33–42 fps, resident 23 MiB (peak 32.8 MiB), cmdbuf_hw 24k of 1 MiB;
  - read_avg rising to 76 ms, stream cap stepping 256 KiB → 2 MiB, horizon 8.

  There are no error or alloc-fail lines. The log is a 64 KiB ring
  written from core 2, so the last moments are probably still in the
  ring and lost. B36 flew the same leg to completion (3,024 frames),
  and B38.1 differs from B36 only in the instrument, the library
  match and the heap pin (linear identical). The prime suspect is
  therefore the lavatube visit's GX instrument residue or the window
  streamer. Both are harness-only and neither exists in PROPER. No
  dump means no conviction. If the PROPER line ever streams through
  the window system, re-read this entry.
- Citadel leg and full TEARDOWN/EXIT: never reached (no data).
- Nate's eyes on the flips: not reported (no data).

### 6. Next steps (in order)
1. **PROPER-2 (Build 37)** — the harness test line is closed per Nate.
   The real game is the target.
2. Colour (class 42): when rendering returns under PROPER, look at
   base-level texture decode/format and TEV combine. Mip sampling is
   off the suspect list.

## Build 39 (PROPER-2) hardware verdict (Dec 5, 2026 — the rung-2 proof ran clean as far as it reported, but the summary's ALL-PASS was a false pass: the log ring dropped the soak's verdict lines and nothing counted the missing evidence)

Log: `hw-logs/build39-log.txt` (2,911 lines), Nate's hardware run,
Dec 5, 2026. AI-assisted analysis.

**What passed (with evidence lines present).** Every PROPER-1
regression check (rung-1 alloc/statics/format/new, math 11, proc 9)
PASS; PROPER2 statics rec2, format-tilde ×2 and catch-form ×2 PASS;
the village1 loads before and after the kernel OK; level-resident
census `lfree=19893376 chunks=17`; `EXIT clean` (line 2911).

**a. `GK spawn FAIL: no free process slot` (line 772) is designed
behaviour, not a bug.** It follows the eight RECYCLE lines for
`soak-w0-0..7` (lines 756–771, pools 0x200000…0x3c0000): wave 0
spawns a ninth worker while all eight slots are live and the design
says that spawn must fail (`ninth=NULL`). The qemu gate prints the
same line (its line 106).

**b. False pass: the soak / rung-2 verdict lines are missing, yet
line 2905 says `PROPER summary ... rung2_fails=0 ... ALL-PASS`.**
The 64 KiB log ring (line 15: `LOGWRITER ring=64 KiB`) filled during
the soak: the kernel logs every pool-alloc/pool-free/suspend/sched
(~240 KB for 600 activations) faster than the core-2 writer drains to
SD, and the flight regime drops lines when the ring is full
(`LOGWRITER dropped 46850 / 51895 / 71823 bytes` at lines 883, 970,
1053; `LOGWRITER stop: dropped=170568 bytes sync_timeouts=1` at line
2906). The dropped bytes included all three `PROPER2 soak wave=`
lines, the common-heap line and the rung-2 summary. The summary only
counted **fails that reported**, so absent evidence scored as a pass.
The soak itself is **unproven on hardware** (not failed): the
surviving per-op lines are consistent with correct switching (see c).

**c. Every soak line names `soak-w0-7` (then w1-7, w2-7): a stale
name pointer, not broken switching.** The pool-alloc offsets in those
lines lie in each worker's own pool (0x200000, 0x240000, … — one per
slot), so the scheduler switched correctly; only the label was wrong.
`gk_proc.name` was a `const char*` that pointed at the caller's
`snprintf` buffer, which the spawn loop overwrote eight times, so all
live processes read the last name. The qemu gate printed the same
wrong names (576× `soak-w0-7` per wave) but nothing checked them.

**d. HEAPGRANT `remaining=151531520 linear=50868224` vs B38.1's
`185106432 / 84443136`: 33,574,912 bytes less, the PROPER kernel's
32 MiB EE block in `.bss`.** `arm-none-eabi-size`: B38.1 bss 934,648;
B39 (spike2-b37) bss 34,488,824; B35 bss 34,488,912. The program image
(including .bss) is committed before `__system_allocateHeaps`, and the
heap pin gives the heap its fixed 96 MiB, so the whole 32 MiB came out
of linear. Not a regression of the PROPER line (present since
PROPER-0/B35), but it matters: with village1 resident only 19.9 MB of
linear was left, and the real game needs linear for GPU data.
**Fixed in Build 40** (EE block from the app heap, below).

**Ring and qemu root causes.** The ring drops by design in the flight
regime; the PROPER proof was running in that regime with a per-op
logging kernel. qemu passed because the host gate printed straight to
stdout (no ring), counted only failing checks, and never compared the
per-op names with pool ownership.

**Fixes (Build 40, tree `spike2-b40`).**
- Lossless log regime for the whole PROPER proof: the ring push waits
  (1 ms sleeps, counted as `lossless_waits`) instead of dropping.
- Soak quiet mode: `gk_quiet` suppresses the kernel's per-op `GK `
  lines (not FAIL/BAD lines) during the soak and reports the count.
- Expected-evidence accounting: every check prefix has a required
  count; a missing line is a FAIL (`PROPER evidence MISSING ...`), as
  is any `verdict=FAIL` line and any ring drop during the proof.
- Process names are copied into the struct (`char name[24]`).
- EE block: `memalign(4096, 32 MiB)` from the 96 MiB app heap at
  `gk_init`; bss back to 932,024 (B38.1-class). The proof aborts with a
  named line if the allocation fails, and logs mallinfo after it.
- Host gate: mirrors the evidence accounting, checks every pool-op
  line's name against the pool's spawned owner (3,461 lines checked),
  and models the 64 KiB ring (device-visible proof bytes must fit with
  zero drain: 10,218 bytes). Negative tests prove each guard fires: a
  B39-style stale name → 3,461-line mismatch FAIL; skipping the soak →
  `evidence MISSING` ×3 FAIL; unquieted soak → ring-model 251,716 bytes
  FAIL.

## Build 40 (PROPER-3) hardware verdict (Dec 5, 2026 — ALL-PASS on hardware; every B39 false-pass fix proven; rung-3 math 25/25 bit-exact)

Log: `hw-logs/build40-log.txt` (1,426 lines; SHA1
4B3143EF64EC5FFAC924DA8C351D1CC073102ADD from the SD copy), Nate's
hardware run, Dec 5, 2026. Banner: `JakP0-Build 40 (PROPER-3 rung 3
+ PROPER-2 fixes; heap pin + B36-matched libctru, as 38.1)`. One
launch, PROPER-3 menu pick, `EXIT clean`. AI-assisted analysis.

**Headline: `PROPER summary ... evidence_missing=0 log_dropped=0
lossless_waits=0 load_pre=OK load_post=OK verdict=ALL-PASS`.**
61 `verdict=PASS` lines on device (the host gate's 64 includes three
GATE/name/ring lines that only the qemu harness prints). Zero
`verdict=FAIL` / `HAS-FAILS` / non-zero evidence_missing. Rung
summaries: rung1 ALL-PASS, math ALL-PASS, proc ALL-PASS, rung2
ALL-PASS, rung3 `checks=25 fails=0 ALL-PASS`.

**a. B39 false-pass CLOSED.** The soak's three wave lines, the
common-heap line and the rung-2 summary are all present
(`PROPER2 soak wave=0/1/2 ... verdict=PASS`;
`suppressed=5112`; `rung2 summary fails=0 verdict=ALL-PASS`).
`log_dropped=0`, `lossless_waits=0` (quiet mode kept the proof
inside the 64 KiB ring with room to spare — host gate modelled
10,218 device-visible proof bytes). Missing evidence would have
been a FAIL; none was missing.

**b. Soak names CLOSED.** Level-resident census lists
`soak-w2-0` … `soak-w2-7` on distinct pools
(`0x200000`…`0x3c0000`). B39's every-line-`soak-wN-7` stale
pointer is gone; `char name[24]` copy proven.

**c. Designed ninth spawn still present.** `GK spawn FAIL: no free
process slot` immediately before wave 0's `ninth=NULL` — same
designed behaviour as B39 / the qemu gate, not a defect.

**d. HEAPGRANT / EE `.bss` CLOSED.**
`HEAPGRANT remaining=184995840 heap=100663296 linear=84332544`
(B38.1-class; B39 was `linear=50868224`). Proof line:
`GK init EE block 33554432 bytes at 0x83c4000 (app heap)` and
`PROPER heap app-heap arena=37478400 in-use=33676080 free=3802320
after EE block`. The 32 MiB EE array no longer sits in `.bss`.

**e. Rung 3 on hardware.** All 25 gmath checks bit-exact vs the
host reference words (sin×2, cos, tan, sin-rad, cos-rad, radmod,
deg-, deg-diff, seek-with-smooth, eight vector ops, two length
ops, quaternion-dot / normalize!, matrix-3x3-determinant,
matrix-rotate-y!). Census: `syms=278 funcs=231 types=6
statics=1744 fixups=17` — matches the host gate's slice.

**f. Coexistence.** Village1 loads OK pre-kernel (LOADTIME
16.24 s) and post-checks (16.17 s); CAST 13/13 both times;
level-resident census `lfree=53357696 chunks=17` (linear headroom
≈2.7× B39's 19.9 MB with the level resident — the EE fix's real
dividend). TEXPROBE-SELF 16/16. `LOGWRITER stop: dropped=0
sync_timeouts=0`. TEARDOWN → EXIT clean.

**Next.** Rung-3 gap inventory G1–G5 in `build40-worklog.md`
(Int128 lowering, remaining 64-bit cases, `pp`, method tables /
type objects). Colour / base-level TEV stays parked until the
real renderer is back on the menu after the PROPER line.

## Build 41 (PROPER-3 G1–G5) hardware verdict (Dec 6, 2026 — ALL-PASS on hardware; every rung-3 gap closed on device)

Log: `hw-logs/build41-log.txt` (1,433 lines; SHA1
14DC4B0481C0E97FE75612AD05C3DFD955B136F6 from the SD copy), Nate's
hardware run, Dec 6, 2026. Banner: `JakP0-Build 41 (PROPER-3 gaps
G1-G5; heap pin + B36-matched libctru)`. One launch, the
"PROPER-3: GOAL kernel + gaps G1-G5 (rung 3)" pick, EXIT clean.
AI-assisted analysis.

**Headline: `PROPER summary ... rung3_fails=0 fail_lines=0
evidence_missing=0 log_dropped=0 lossless_waits=0 load_pre=OK
load_post=OK verdict=ALL-PASS`.** 63 `verdict=PASS` lines on device;
zero FAIL/HAS-FAILS/non-zero evidence_missing. All five rung-3 gaps
now proven on hardware:

**a. G1 (Int128) — the three new gmath checks bit-exact on device.**
`matrix-transpose!` #25 (16 words, exact), `vector-deg-diff` #26,
`vector-rad<-vector-deg!` #27 (ROT_TO_RAD 0x38c90fda) — the
scalarised-lane lowering plus the pext*/pcpy* stack unpacks run
correctly on the ARM11. Rung 3 summary: `checks=28 fails=0
verdict=ALL-PASS` (the 25 B40 regression checks all still exact).

**b. G2 (64-bit) — rand-uint31-gen, vector=, matrix-axis-sin-cos!,
deg-seek all compiled and linked; sin/cos/tan and the deg- family
(that depend on the 48-bit shift path) remain bit-exact, so the
extended high-word domain (or hi+lo, mixed ADD, hi-vs-zero compares,
abs of a hi value, umull park/pop for imul64) is exercised on device
without a single divergence.

**c. G3 (pp)** — quaternion-validate linked through `with-pp`; no
fault, no divergence.

**d. G4 (method tables)** — the kernel's `method-set!` bound and the
defmethods registered on device (`GK method-set` lines; zero BADTYPE/
BADID). Type objects carry the GOAL method table at 16+4*i.

**e. G5 (type objects + global heap) — first device proof.**
`GK new-method size=8 -> off=0x500008` (*random-generator*) and
`size=64 -> 0x500018` (*identity-matrix*) — the `(new 'global X)`
dispatch through X's type-object `new` method out of the dedicated
global heap worked on hardware, and the two new evidence lines
verify the results in EE memory: `PROPER5 g5 seed=0x666edd1e
want=0x666edd1e verdict=PASS` and `PROPER5 g5 identity verdict=PASS`.

**f. Everything else holds.** Census: `symtab_slots=307`, `types
count=20 region bytes=1600`, statics 2448, fixups 37; common heap
pristine after the top-level (used=856 — the global heap took the G5
allocations, as designed). HEAPGRANT `linear=84320256` (B38.1-class,
the EE fix holding). Village1 loads pre/post OK (16.24 / 16.22 s,
CAST 13/13 both); level-resident census with `lfree` printed.
LOGWRITER `dropped=0 sync_timeouts=0`; TEARDOWN → EXIT clean. Soak
timing 59.51 ms / 600 activations (~99 us) vs B40's 61.73.

**Next.** The PROPER line is now feature-caught-up with the harness.
The named open rock beyond it stays the base-level texture/TEV
colour bug (class 42, mip acquitted in B38.1 — base-level or TEV)
once the real renderer work resumes.

## Build 42 (colour lane) hardware verdict (Dec 6, 2026 — the harness ran clean and ALL-PASS, the FB mapping finally proved itself, and a PATCH BUG orphaned the ETC1 half of the A/B)

Log: `hw-logs/build42-log.txt` (8,298 lines), Nate's run. Version
42.0.0 banner correct, EXIT clean, zero crash. PROPER full ALL-PASS
(`evidence_missing=0 log_dropped=0`, rung3 `checks=28 fails=0`), so
the flush restoration rode a clean build. Village1 loaded 6 times
(16.29–16.38 s each) — the run was long and repeated from the
selector.

**a. TEXPROBE-FB FINALLY PRODUCED A MAPPING.** Line 2113:
`mapping=BGR8-rotated off=(sx*240+(239-sy))*3 bytes=B,G,R` — the
first proven framebuffer mapping in the programme (B34/B36/B38 all
tied on unproven mappings). The GXCAL-style path here is the CPU
mapping under a 240x400 portrait store, and it is now repeatable:
the same mapping line and value distribution recur on the second
visit (5,806). This is usable instrument from here on.

**b. The A/B did not discriminate, and the cause is a patch bug of
mine.** Both bundles installed 16 panels each, but every
`TEXPROBE bundle … : 0 panels (count now 16)` line and a final
`armed count=16` show `probeLoadOne` reset `probe_count = 0` at its
top, so the RGBA8 twins overwrote indices 0-15 and the ETC1 set was
left with no index (its textures were initialised but never drawn).
Same for the second bundle: `probe_names` and the FB block therefore
read `probe:*:rgba8` for every index (192 rgba8 FB lines, 0 etc1).
So the FB block measures the RGBA8 twins only — useful, but not the
comparison. Fixed in Build 43 (the reset moved to `probeLoad`, the
loop bounds against `PROBE_MAX_TEX`).

**c. FB values on the twins are still not clean panel colours.**
With rgba8 panels: red centre reads 203040 at scale 1 (expected its
own red), p1/p2 show 1B1E3C / 4F4218 on the second panel — i.e. the
sampler lands inside the grid but the value varies per panel rather
than reading each panel's flat colour, and 203040 recurs as a
backdrop-ish value. Consistent with a ~1 panel-wide offset plus the
magenta backdrop showing between. It is close enough to be worth one
more build with the index fix, and the photo is still the primary
evidence.

**d. Performance/regression:** no regression in the PROPER or level
paths; the walk ran 3,780 STAT lines over six visits.

## Build 43 (colour lane fix) hardware verdict (Dec 6, 2026 — the A/B index fix is PROVEN; both sets measure, and the FB leg splits ETC1 from RGBA8: the ETC1 panels barely draw at 1:1)

Log: `hw-logs/build43-log.txt` (4,563 lines), Nate's run on SHA1
5ac46195 (the A/B-fix build). Banner 43.0.0, EXIT clean, PROPER
ALL-PASS, SELF 32/32 clean.

**a. The index fix is PROVEN on device.** `TEXPROBE bundle ship: 16
panels (count now 16)` then `bundle rgba8: 16 panels (count now 32)`,
`armed count=32`, and the FB block reads both sets (etc1=48 lines,
rgba8=96). No override, no orphaning.

**b. The split is real and it points at the ETC1 base-level path.**
Clear-colour (203040) share of the five FB samples per panel:

| arm / scale | ETC1 clear% | RGBA8 clear% |
|---|---|---|
| ship / 1x | **52.5** | 8.8 |
| ship / 0.5x | 0.0 | 31.2 |
| lvl0 / 1x | **51.2** | 8.8 |

At 1:1 — the scale that matters for base-level decode — the
known-answer ETC1 panels read as background over half their samples
(the red/blue/hueramp solids read pure clear colour at all five
points), while their RGBA8 twins of the same images read actual panel
colours. The twins overwrite the backdrop; the ETC1 panels largely do
not. **So the ETC1 path yields little/no visible fragment at 1:1 while
an RGBA8 upload of the same pixels does** — base-level ETC1 is the
convicted direction, not TEV (TEV is shared and the twins report
through it fine).

Caveats, stated plainly: at 0.5x the ordering flips (ETC1 0.0% clear
vs RGBA8 31.2%), so the minified read is not clean; the sampler also
lands about one cell off (per-panel drift); and no photo came with the
log, so this is the FB leg only — a photo is still owed. Both texmip
arms read the same (52.5 vs 51.2), so mip sampling stays acquitted.

**c. Instrument gap in this log: `param=`/`maxlvl=` absent from TEXUP**
(1,648 TEXUP lines, 0 with `param=`) — B34's sampler-state witness,
lost in the same PROPER merges as the flushes. Restored in this build
on both census paths so the next run records the sampler state each
ETC1 install actually carries.

**d. Non-regressions:** loads 16.3 s, CAST 13/13, GEOMISS 0/0,
SELF 32/32, `log_dropped=0`, EXIT clean.


## Build 43c (layout-fixed rebuild SHA1 390ec4fd) hardware verdict (Dec 6, 2026 — ALL-PASS; the ETC1-vs-RGBA8 split was a ROW-POSITION artifact)

Log: hw-logs/build43c-log.txt (5,786 lines), SHA1 455A3B2E. Banner 43,
EXIT clean, PROPER ALL-PASS, SELF 32/32. Layout-fixed CIA (390ec4fd).

**a. Layout rebuild is on device.** Grids B/C at 0.5/0.25 now both read
0% clear (previously the twin half of B/C was never drawn). Grid A
fits on screen.

**b. The prior ETC1-bad / RGBA8-good reading does not survive the
fixed layout.** Per-panel at 1x (ship arm): almost every top-row panel
— ETC1 and the red/blue/magenta RGBA8 twins — reads 5/5 clear
colour (203040). Bottom-row RGBA8 (hueramp/greyramp/checker/bars)
draws. Clear% at 1x: ETC1 ~82%, RGBA8 ~29%. That is a vertical
position effect, not a clean format split. The B43 convict-base-level-ETC1
claim is withdrawn pending a side-by-side discriminator.

**c. param= still absent** — every TEXUP in this run is the
(vstream) path, which still lacked the witness. Fixed in Build 44.

**d. Next:** Build 44 puts each ETC1 panel beside its RGBA8 twin,
adds backdrop-gap canaries (expect magenta), and restores param=
on the vstream TEXUP line.

## Build 44 hardware verdict (Dec 6, 2026 — ALL-PASS; TEXUP param= proven; probe overlay NEVER presents)

Log: hw-logs/build44-log.txt (7,749 lines), SHA1 5FB5A767. Banner 44,
EXIT clean, PROPER ALL-PASS. SELF 32/32.

a. vstream TEXUP witness works. Lines carry param=/maxlvl= (e.g. ETC1
param=01002226 maxlvl=5). The B43 instrument gap is closed.

b. Canary convicts the overlay path. Both arms: outside=203040
(expected) and backdrop-gap=203040 (expected magenta FF00FF). The
magenta backdrop never landed — no photo could settle class 42.
Probe overlay PARKED in Build 45 (TEXPROBE_ENABLE 0).

c. World path non-regressions. village1 vstream chunks 16/17, geomiss
0, tex_resident ~574/1013 (referenced union), CAST 13/13.

d. Direction. Drop the probe-photo chase; Build 45 starts the shared
bottom UI + game-first menu.

## Build 45 hardware verdict (Dec 6, 2026 — menu PASS; colour FAIL / rainbow regression)

Log: hw-logs/build45-log.txt. Banner 45, Walk path, EXIT path present.
Bottom UI and load bar: Nate confirms nice. Textures: rainbow puke
returned. Chunks 16/17, geomiss 0, tex_resident ~574/1013 unchanged
from B44 world path. Cause filed in build46-worklog (bottom-only GSP
swap vs C3D dual swap). Fixed in Build 46.

## Build 46 hardware verdict (Dec 6, 2026 — blank UI FAIL)

Log: hw-logs/build46-log.txt (21 lines). Banner 46, selector found
4 levels, then EXIT clean — Nate never got a visible menu. Paint-once
+ C3D dual-swap left the alternate bottom buffer blank. Fixed in 47.

## Build 47 hardware verdict (Dec 6, 2026 — crash FAIL)

Log: hw-logs/build47-log.txt. Banner 47, then parked teardown. Luma
ARM11 dump hw-logs/build47-crash.dmp. Every-frame CPU framebuffer
writes after C3D_Init. Nate: no menu, crashed the 3DS.

## Build 49 hardware verdict (Dec 6, 2026 — menu visible, flash FAIL)

Log: hw-logs/build49-log.txt. Walk completed, EXIT clean. Nate: menu
is there but the text flashes every frame while loading. Two bottom
swaps per progress tick, the first revealing the unpainted buffer.

## Build 50 hardware verdict (Dec 6, 2026 — menu PASS; colour FAIL)

Log: hw-logs/build50-log.txt. Banner 50. Nate: 45 menus are back
perfect; Walk colours are not Build 44. Post-load C3D_TexFlush of
every resident texture did not repair the session. The menu still
called gfxFlushBuffers + one bottom swap during load.

## Build 54 hardware note (Dec 6, 2026 — PACKAGING FAIL, not Nate)

CIA stamped tmd 54.0.0 but packed spike2-b45.elf. Log correctly
said Build 45. Fixed in Build 55 (build-cia.sh packs basename.elf).

## Build 55 hardware verdict (Dec 6, 2026 — packaging PASS; then boot NEED-LINKER)

First log (hw-logs/build55-log.txt): CGO missing → NEED-ISO-EXTRACT.
ISO extracted to iso_data/jak1; GAME/KERNEL/TITLE staged on SD.
Second log (hw-logs/build55b-log.txt): KERNEL.CGO YES (8 objs),
GAME.CGO YES (328 objs, 6.6 MB), TITLE.DGO YES (15 objs). gk_init
OK. verdict=NEED-LINKER. EXIT clean.

## Build 56 hardware verdict (Dec 6, 2026 — CGO walk PASS; NEED-ARM-OBJECTS)

Log: hw-logs/build56-log.txt. Banner 56. Walked KERNEL 8/8
(hdr_zero), GAME 328 (main@249, progress@272; 20× ffffffff + 308×
zero), TITLE 15 (title-obs, logo, ndi, tpages). No standalone
`play` object (it lives inside linked `main`). verdict=
NEED-ARM-OBJECTS. EXIT clean. Next: ARMv6 goalc compile of the
boot/title slice into EE-linkable objects.

## Build 57 hardware verdict (Dec 6, 2026 — ARM KERNEL PASS; NEED-PLAY)

Log: hw-logs/build57-log.txt (two clean boots). Banner 57. CGO walk
KERNEL 8 / GAME 328 / TITLE 15 unchanged. GK init syms=501
funcs=432 statics=7012. `BOOTARM have` identity, true/false-func,
kernel-dispatcher, string=, clear, print; miss play/main/title-start.
`identity(42)=42 OK`. verdict=NEED-PLAY. EXIT clean.
Note: `GK method-set BADID id=16..26 (table holds 16)` during
top-level — method table needs growth for full kernel types.
`execute-process-tree` is a symbol with func=0 (not a linked
defun value). Next: GAME/`play` ARM objects (Build 58).

## Build 58 hardware verdict (Dec 6, 2026 — method table + early GAME PASS; NEED-PLAY)

Log: hw-logs/build58-log.txt. Banner 58. No `method-set BADID`.
GK init syms=580 funcs=510 types=39 statics=9272. BOOTARM have
transform-matrix-calc!, trs-matrix-calc!, timer-count,
vector-flatten!, eul->matrix (+ KERNEL set). identity(42)=42 OK.
miss play/main/title-start. verdict=NEED-PLAY. EXIT clean. Next:
more GAME.CGO objects toward level.gc / play (Build 59).

## Build 59 hardware verdict (Dec 6, 2026 — PACKAGING/SLICE STALE FAIL)

Log: hw-logs/build59-log.txt. Banner 59, but GK init reported
syms=580 funcs=510 fixups=216 (B58 counts) while statics=12448
(B59 image). `BOOTARM miss dma-sync-fast` /
`dma-initialize` / `dma-buffer-length`. identity OK, NEED-PLAY,
EXIT clean. Also `?dir:/?mod:…` junk during top-level.

Root cause: `gklite.c` was not rebuilt after hostgate wrote the new
`gkmanifest.h`, so the EE registered only the old symbol/func
tables against a newer statics image. Tree/elf on disk are correct
(632/814/305); the shipped CIA linked a stale `gklite.o`.

Next: Build 60 force-cleans gklite + slice, confirms dma symbols
on device, continues toward play.

## Build 60 (shipped, awaiting the log) — slice relink fix

Tree `spike2-b60`. hostgate `funcs=632`. CIA SHA1
`156613514c99ce462baa52a1c108703b0f301a36`, tmd 60.0.0, size
387008. Expect `BOOTARM have dma-sync-fast` and no stale 510-func
table. Still NEED-PLAY. Owed: log.

## Build 51 (shipped, awaiting the log)

Menu is drawn on a bottom C3D target inside the same frame as the
top. No gfxFlushBuffers, no gfxScreenSwapBuffers(GFX_BOTTOM).
SHA1 8e8ef82d7bbd166649f608c6307660341d77a452, tmd 51.0.0,
TID 0004000004A4D000. Gate ALL-PASS. Drift vs 50 is app symbols
only (bottomUiGpu*, present shrunk, get_arg copies swapped).
