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
