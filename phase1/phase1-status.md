# Jak 1 New 3DS — Phase 1 status at a glance

Updated Dec 4, 2026 (night shift 1). Both Phase 0 spikes are
**closed with hardware verdicts**, and the formal Phase 0 exit
report is written: `phase1/phase0-exit-report.md` — Spike 1 PASS,
Spike 2 STOP-AND-DECIDE on Nate's 60 fps gate, decision asked:
go / redefine / park. This page is the programme state in one
read; the evidence lives in the verdict files and work logs it
points at.

**Build 68 (spike2-b68, SHA1 3a53bd1b…, CIA ver 63.5.0; batch, qemu-gated): 8-arg calls + ladder through all of game.gd.**
goalc stages the function value of an 8-arg call on the stack and reloads it into r12 at the call (A8 gate PASS).
This recovered the 12 regalloc forms, draw-string-xy-scaled and the progress/hud draw methods.
The ladder covers all 327 GAME objects: 5,590 forms (+749), syms=4570 funcs=3999 statics=563004.
Whole top-level runs in qemu, ALL-PASS. 311 gaps remain (255 legacy; next: RETRY=1 sweep, PC progress-h types).
**Build 67 (spike2-b67, SHA1 61aaf65d…, CIA ver 63.4.0; batch, qemu-gated): deferred static/global defines + ladder to gd 291.**
`(define X (new 'static/'global ...))` forms are no longer dropped: they are bisected in one deferred end pass.
`(unless *X-alloced*)` blocks unwrap. 5 globals whose constructors call gap methods are denied (gdb-traced crashes).
Totals: 4,841 forms (+454), syms=4038 funcs=3327. Statics grew to 471 KiB (types moved to 0xA0000).
8-arg spill is not cheap (~1 batch). Next batch starts at gd 292 ocean-mid. Gate ALL-PASS.
**Build 66 (spike2-b66, SHA1 a8a6bfba…, CIA ver 63.3.0; batch, qemu-gated): texture IDs + ladder to gd 286.**
The ladder now compiles goal_src's engine/data imports (def-tex texture ids, art elts, part groups) from the
jak-project checkout. Nothing is committed and no pixels are involved (decision noted in build66-worklog).
16 blocked objects retried, giving +573 forms (4,387). The statics region grew to 464 KiB (u32 fixups). The 8-arg
regalloc failure is now a named error. syms=3734 funcs=3275. Gate ALL-PASS.
**Build 65 (spike2-b65, SHA1 e319c0e5…, CIA ver 63.2.0; batch, qemu-gated): 64-bit register pairs + ladder to gd 281.**
goalc "wide mode" (tainted variables get a high-word frame shadow) covers multi-use 64-bit
constants, shifts >= 32, carry math, imul64, 64-bit compares, 8-byte load/store and the 128 pack.
8-byte stores now always write the high word. 23 W64 bit-exact gate checks pass.
main-cheats is linked. syms=3445 funcs=2988. Next blocker class: defpart texture IDs (disc-derived; BYO-ISO design needed).
**Build 64 (spike2-b64, SHA1 6488a57b…, CIA ver 63.1.0): display-loop LINKED.**
Unwrapped the debug-segment block, so *entity-debug-inspect* lives on the global heap.
goalc fuses a true 64-bit constant into a single 8-byte store (gif tags). Ladder records
are index-based and replay byte-exact. gd 0..275: syms=3306 funcs=2765.
Verdict DISPLAY-LOOP-LINKED (nothing called). The CIA major version caps at 63, so 64 ships as 63.1.0.
**Build 63 (spike2-b63, SHA1 9243440a…): GOOS forms + first defstates.**
seval/desfun are no longer skipped. A retry pass recovered 93 forms, giving
57 defstates and 46 defparts. The ladder now runs to gd 272 (entity...water):
syms=3217 funcs=2673. display-loop still waits on the *debug-segment* block in
pckernel-h. 64-bit is deferred (needs register pairs). Gate ALL-PASS, tmd 63.0.0, CIA only.
**Build 62 (spike2-b62, SHA1 ff52477d…): GAME ladder reaches main.o.**
text-h root cause: the statics image overflowed its 16 KiB region, so
statics_build refused it. EE layout v2 gives statics 256K, types at 0x80000
with 128 methods, common at 1M. New kmalloc/malloc/__pc-get-mips2c bridges.
Gate ALL-PASS with gd 0..262: syms=2896 funcs=2319. play/on linked;
display-loop waits on entity (gd 266). tmd 62.0.0, CIA only.
**Build 61 (spike2-b61, SHA1 38f048fb…): ept fix + GAME ladder.**
execute-process-tree really linked (define-extern no longer blocks the
defun); func=0 counts as a miss; BOOT run=N logged (run 2 = the menu).
The GAME ladder compiled gd 0..236 (play included, 2,576 forms), but runtime
blocks at text-h (gd 50: PROPER statics/format clobbered). Shipped at gd
49: funcs=652 syms=852. Gate ALL-PASS + bootarm 8/8, tmd 61.0.0, CIA only.
**Build 60 (spike2-b60, SHA1 15661351…) — slice relink fix.**
Force-rebuild gklite after slice regen. Expect funcs=632 + dma
BOOTARM have on device. Still NEED-PLAY. Gate ALL-PASS, tmd 60.0.0.
**Build 59 (spike2-b59, SHA1 50fa4417…) — STALE SLICE on device.**
Banner 59 but funcs=510; dma miss. Fixed in B60.
**Build 58 (spike2-b58, SHA1 f38b4104…) — method table 32 + early GAME.**
Hardware PASS (no BADID; timer/transform have). NEED-PLAY → B59.
**Build 57 (spike2-b57, SHA1 39ab8451…) — ARM KERNEL PASS on hardware.**
Log hw-logs/build57-log.txt: `identity(42)=42`, kernel-dispatcher
linked, verdict=NEED-PLAY. method-set BADID noted. Next was B58.
**Build 54 (spike2-b54, SHA1 f544f467…) — real game boot path.**
Copied from Build 45; those menus are frozen. Launch runs DiskBoot
probe (KERNEL/GAME.CGO → gk_init → stop at missing linker). Walk is
debug only. Gate ALL-PASS, tmd 54.0.0. Superseded by 55–57.

**Build 52 (spike2-b52, SHA1 bb07f436…) — far plane 4500 m.**
Includes the Build 51 menu (drawn in the 3D frame, no bottom GSP
swap). The old 900 m far plane clipped the village sky tie, whose
centroid sits about 3.1 km out. Lavatube keeps its 600 m clamp.
Gate ALL-PASS, tmd 52.0.0. Owed: horizon plus Walk colours vs 44.
**Build 51 (spike2-b51, SHA1 8e8ef82d…) — B45 menu inside the 3D frame.**
B50 kept the 45 menu and still rainbowed Walk; a post-load TexFlush
did not repair it. B51 draws that menu on a bottom C3D target in the
same frame as the top. No bottom GSP swap. Gate ALL-PASS, tmd 51.0.0,
TID 0004000004A4D000. Owed: Walk colours vs Build 44.
**Build 47 (spike2-b47, SHA1 6da14e99…) — menu every-frame present.**
B46 blacked the UI (paint-once vs dual-swap). B47 repaints bottom
every frame, still no private GSP swap. Gate ALL-PASS. Owed: menu
visible + Walk + colour eyes + log.
**Build 46 (spike2-b46, SHA1 c58f211d…) — menu kept, rainbow undo.**
B45's bottom-only `gfxScreenSwapBuffers` desynced GSP from C3D and
brought rainbow textures back. B46 writes the bottom back-buffer only
and re-flushes resident uploads after load. Gate ALL-PASS, tmd_ver
46.0.0. Owed: Walk + eyes on colour + log.
**Build 45 (spike2-b45, SHA1 153f35c0…) — bottom UI + game-first menu.**
Replaces the bottom console with the shared UI composition. Walk is
first on the menu; PROPER is last (debug). TEXPROBE parked after B44
canary. Gate ALL-PASS, tmd_ver 45.0.0. Owed: install + menu/walk log.
**Build 44 (spike2-b44, SHA1 42ea186e…) — colour side-by-side discriminator.**
B43c withdrew the ETC1-vs-RGBA8 conviction: top rows were clear for
BOTH formats (row-position artifact). B44 places each ETC1 panel
beside its RGBA8 twin, adds backdrop-gap canaries (expect magenta),
and restores param=/maxlvl= on the vstream TEXUP path. Gate ALL-PASS,
tmd_ver 44.0.0, no library drift. Owed: photo + log.

**Build 43b (same stamp, third rebuild SHA1 390ec4fd…) — probe layout
rebuilt.** The second log repeated the split exactly (ETC1 52.5% clear
vs twins 8.8% at 1x, identical in both texmip arms) and exposed two
layout bugs of mine: grid A was 256 px tall on a 240 px screen (bottom
rows, all twins, off-screen) and grid C's draw offsets were 4 columns
wide against a 16-quad VBO. Grid A is now 32x16 cells inside 152 px
and B/C are two stacked blocks (ETC1 left, twins right) so both sets
show at every scale, in the sampler table too. Gate ALL-PASS.
Awaiting one photo.

**Build 43 verdict landed Dec 6, 2026 — the A/B index fix is
PROVEN (both sets install, `armed count=32`), and the FB leg now
splits the two: at 1:1 the known-answer ETC1 panels read clear colour
over ~52% of samples while their RGBA8 twins of the SAME images read
real panel colours (8.8% clear) — **base-level ETC1 decode convicted
by the FB leg; TEV is shared and reads fine; mip arm identical both
ways (52.5 vs 51.2), mip stays acquitted.** Caveats: 0.5x flips, the
sampler sits ~1 cell off, and no photo came — eyes leg owed. Also
found: `param=`/`maxlvl=` fell out of TEXUP in the same merges as the
flushes; restored in this build's tree for the next run. Log
`hw-logs/build43-log.txt`; section in `hardware-verdict-build5.md`.

**Build 43 (colour lane fix) shipped Dec 6, 2026.**
B42's verdict: the run was clean and ALL-PASS and the framebuffer
mapping FINALLY proved itself (`mapping=BGR8-rotated
off=(sx*240+(239-sy))*3`, repeatable across both visits) — but a
patch bug of mine (`probe_count = 0` inside `probeLoadOne`) made the
RGBA8 twins overwrite the ETC1 panels, so the A/B measured only the
twins. B43 fixes the index (reset moved to `probeLoad`, loop bounded
by `PROBE_MAX_TEX`); one photo of the walk-path grid is the read.
CIA 43.0.0, SHA1 5ac46195…, card `builds/TEST-CARD-BUILD43.md`,
SD unchanged.

**Build 42 (PROPER-3 colour lane) shipped Dec 6, 2026 — verdict in.** Tree `spike2-b42`, stamp 42.0.0, CIA
(`builds/JakP0-Build42.cia`, SHA1 2bf598a6…; card
`builds/TEST-CARD-BUILD42.md`) + the SD changed file only
(`builds/jakp0-build42-sd-changed.zip` = `jak3ds/probe-rgba8.j3dt`,
132,312 B). Two items: **(1) the flush regression repaired** — B34's
six `C3D_TexFlush` calls (the branch's only positive eyes movement)
were dropped by the B35/B37 PROPER merges and absent from every
PROPER build since; restored in B41's tree and shipped here.
**(2) the ETC1/RGBA8 A/B** — the probe overlay now draws the 16
known-answer panels twice: native ETC1/ETC1A4 (rows 0-3) and the same
panels host-decoded to RGBA8 (rows 4-7), generated by the extended
`texprobe_gen_b31.cpp` (ship bundle byte-identity verified). One
photo splits PICA base-level ETC1 decode from TEV/combine from the
world path with no FB read. Host gate ALL-PASS against the b42 tree.
Record: `phase1/build42-worklog.md`; lane notes
`work-b41/g42_classify_note.md`, `work-b41/g42_plan.md`.

**Build 41 hardware verdict landed Dec 6, 2026 — ALL-PASS.** Log
`hw-logs/build41-log.txt` (1,433 lines). All five rung-3 gaps proven
on device: the three new gmath checks bit-exact (matrix-transpose!,
vector-deg-diff, vector-rad<-vector-deg!; rung3 `checks=28
fails=0`), the G2 64-bit paths exercised with zero divergence,
quaternion-validate linked through with-pp, kernel method-set!
registered the defmethods (zero BADTYPE/BADID), and the G5
`(new 'global X)` dispatch through the type-object `new` method out
of the global heap worked on hardware — `PROPER5 g5 seed=0x666edd1e
PASS` + `PROPER5 g5 identity PASS` (EE-memory verified). Census:
types=20, symtab 307, common heap pristine (global heap took the
allocations). LOADTIME village1 16.24/16.22 s, CAST 13/13,
`log_dropped=0`, EXIT clean. Full section in
`hardware-verdict-build5.md`. The PROPER line is feature-caught-up
with the harness; next named rock is the base-level texture/TEV
colour bug (class 42) with the real renderer.

**Build 41 (PROPER-3 gaps G1–G5) shipped Dec 6, 2026.** Tree `spike2-b41`, stamp 41.0.0, CIA-only delivery
(`builds/JakP0-Build41.cia`, SHA1 f451210f…; card
`builds/TEST-CARD-BUILD41.md`; SD files unchanged). All five rung-3
gaps closed: **G1** Int128 ARMv6 lowering (scalarised lanes + stack
unpacks; 7 functions unblocked); **G2** the four 64-bit cases
(high-word domain extended: or hi+lo, mixed ADD, hi-vs-zero compares,
abs() of a hi value, and the imul64 high word via umull + park/pop);
**G3** `with-pp` in the prelude (pp rides the process register);
**G4** kernel `method-set!` + GOAL method tables in the type objects
(method id i at 16+4i); **G5** type objects for every referenced type
+ `(new 'global X)` through X's `new` method out of a dedicated GOAL
global heap (8 MiB EE region). Inventory 238/238; slice 257 funcs /
305 syms / 20 types; host gate ALL-PASS 67 + 2 new PROPER5 evidence
lines (seed 0x666edd1e + identity matrix verified under qemu); patch
regenerated and apply-verified; `nm -S` vs B40 clean (only the G4/G5
kernel pieces grew); CIA parse-back 41.0.0. Record:
`phase1/build41-worklog.md`.

**Build 40 (PROPER-3) hardware verdict landed Dec 5, 2026 —
ALL-PASS.** Log `hw-logs/build40-log.txt` (1,426 lines). Every B39
false-pass fix proven on device: soak wave/rung-2 lines present,
`evidence_missing=0 log_dropped=0 lossless_waits=0`; soak names
`soak-w2-0`…`soak-w2-7` (stale pointer gone); HEAPGRANT
`linear=84332544` (B38.1-class; EE block on the app heap); designed
ninth-spawn FAIL retained; rung3 `checks=25 fails=0`; village1
load pre/post OK (16.24 / 16.17 s), census `lfree=53357696
chunks=17`; EXIT clean, `sync_timeouts=0`. Full section in
`hardware-verdict-build5.md`. **Next: G1–G5** in
`build40-worklog.md` (Int128 lowering, 64-bit leftovers, `pp`,
method tables / type objects) as Build 41.

**Build 40 (PROPER-3 rung 3, step 1 + PROPER-2 fixes) shipped Dec 5, 2026.**
Tree `spike2-b40`, stamp 40.0.0, CIA-only delivery
(`builds/JakP0-Build40.cia`; card `builds/TEST-CARD-BUILD40.md`;
SD files unchanged from B39). Rung 3 step 1: 226 of 238 engine/math
forms compile, 203 engine functions linked, 25 bit-exact checks in
the qemu gate. Gap inventory in `build40-worklog.md`.

**Build 39 (PROPER-2) shipped Dec 5, 2026. Hardware verdict filed
(false ALL-PASS — fixed in B40).**
Developed as Build 37 in the tree `spike2-b37` and renamed to 39
because 38.1 is installed. Stamp 39.0.0, card
`builds/TEST-CARD-BUILD39-PROPER2.md`, zip
`builds/jakp0-build39-sdcard.zip` (SHA1 2eece492…), CIA SHA1
93abf6ec…. The regeneration debt is retired: the corpus now compiles
through the ARMv6 goalc target, and `gkslice1.s` retires. That took 12
root-cause fixes across the corpus, the target and the kernel, plus
one corrected soak prediction (`build37-worklog.md`). The host gate
under qemu-arm 7.2 is ALL-PASS 36/36: PROPER-1 regression bit-exact
plus rec2, format-tilde, catch-form and the 3-wave soak. Toolchain:
B36-matched libctru/citro3d + the heap pin; `nm -S` vs B35 shows no
library drift. The rung-3 plan is in the worklog's last section.

**Build 38.1 hardware verdict (Dec 5, 2026)** — the last harness-line
run (Nate: the harness tests are defunct; push PROPER).
`HEAPGRANT heap=100663296 linear=84443136` proves the heap pin (B36's
split, measured). GXCAL on hardware: presented copy 6/6 + 60/60 PASS
and LIVE. The B36 "presented frame unreachable" retirement is
corrected to "CPU-mapping readback unreachable". GXAB village1:
**MIP-CHAIN ACQUITTED** (n=96, delta 0 for terrain, shrub and cast,
462/1013 mipped textures toggled), so the colour fault is base-level
or TEV. Crashed silently about 2,670 frames into lavatube FLY with no
dump. Cause unknown and harness-only (the lavatube GXAB is void: 0/0
mips toggled). Verdict in `hardware-verdict-build5.md`.

**Build 38.0 CRASHED at launch on hardware; Build 38.1 is the fix
(Dec 5, 2026)** — `phase1/build38_1-worklog.md`, card
`builds/TEST-CARD-BUILD38_1.md`, tree `spike2-b38_1`, stamp 38.1.0.
Luma dump: svcBreak in `__system_allocateHeaps` before `main()`.
Root cause confirmed: toolchain drift — this box's libctru 2.7.0 has no
clamp of the app heap to the kernel's 96 MiB window (upstream 5290d64 added
it after 2.7.0; B36's builder had it), so the 178 MB grant produced a
144.5 MiB heap request (dump r3 = 0x09089000). Fix: build against
libctru/citro3d from upstream master (zero `nm -S` size diffs vs B36's ELF)
plus a link-time `--wrap` pinning B36's heap split (96 MiB heap, linear =
remaining-96 MiB ~ 80.5 MiB; the crt0 "48 MiB" patch never applied to CIAs).
Bug class 80. B38 instrument unchanged; B38.0's zip must not be used.
Awaiting hardware.

**Build 38 shipped Dec 5, 2026 (Grok handover)** —
GXCAP, the B36 verdict's next step 1
(`phase1/build38-worklog.md`; card
`builds/TEST-CARD-BUILD38.md`; tree `spike2-b38`, base
spike2-b36; stamp 38.0.0). A GPU-side copy of the
PRESENTED top frame (GX TextureCopy of the buffer the
LCD reports scanning out + a GX display-transfer copy of
the render target, after the frame's queue drains,
sentinel-checked) self-validates on the known pattern
before any read counts; then the probe visit runs the
world texmip A/B itself with the view held (ship/lvl0 x2
+ shrub-off + cast-off classification, 160 points) and
prints a one-line verdict. **Building it found that the
B34/B36 calibration pattern was never drawn** (CCW quads
culled by citro3d's default + z = +0.5 clipped) and that
all B<=36 overlays drew rotated under an identity
projection, so the FBMAP/FBSIG "CPU readback exhausted"
retirement was scored against a frame with no pattern on
it. Fixed for the instrument's overlays; on Azahar GXCAL
now PASSES exactly (presented m0c0, 6/6 + 60/60, unique).
Azahar also reproduces the blue world + dark shards, and
the probe panels read pure white there (not verdict-grade;
worklog section 5). Host gates: GXCAP host gate ALL-PASS,
statedump identical, grid ALL SETS EQUAL, coalescing PASS,
skinning unchanged. CIA parse-back 38.0.0 / TID
0x0004000004A4D000 from the shipped file. Awaiting
hardware. Not pushed.

**Build 32 shipped Dec 5, 2026** — the B31
verdict's fix build (`phase1/build32-worklog.md`;
card `builds/TEST-CARD-BUILD32.md`). The log tax
is dead (sync targets in ring-byte space;
sync_timeouts is now an always-printed regression
counter), the walk grid is incremental
(host-proven set-equal; GRIDREBUILD gone), citadel
LOD swaps slice with a 10 s dwell + 256-tri floor,
installs order by view direction with the wanted
radius at 110 m (chunk 2's 97.1 m hole closed for
3,568 B), and the TEXPROBE visit is frame-counted,
accepts the walk FB geometry, and runs the world
texmip arm itself. Vertex-colour carriage PROVEN
CLEAN host-side on all paths (zero white verts in
1.48 M; LOD deltas ≤ 0.011) — Nate's brightness is
the midday palette-4 stand-in; the real lighting
step is scoped in the worklog as the named next
item. Host gates: walk byte-identical to B30,
skinning byte-identical, coalescing PASS, grid
test ALL SETS EQUAL, texcache no-regression
(byte-identical output to B31's tree). CIA
parse-back 32.0.0. Awaiting hardware: the
LOADTIME budgets (village ≤ 20 s, lavatube
≤ 30 s, citadel ≤ 45 s) are the headline reads.

**Build 31 hardware verdict landed Dec 5, 2026**
(`phase1/hardware-verdict-build5.md`, Build 31
section) — one launch, all three legs attempted,
EXIT clean. **LOAD TIME CONVICTED, and it is the
log itself:** LOADTIME (the B31 instrument) reads
village1 617.04 s / lavatube 283.89 s / citadel
1,464.36 s = **39.4 min of load screens against
≈ 9.6 min of play**. The texture stages are
546.61 s for 536 installs (village) and 1,406.32 s
for 1,216 (citadel) — **~1.0–1.16 s per texture
across three different loaders**, because every
load-regime log line pays a 1-second
`logSyncBytes` timeout: the B28 writer's sync
target counts direct-written bytes the ring
counter can never reach (source-verified;
`sync_timeouts=2534` in the stop line; B29's
unexplained 2114 was the same bug). Streaming
itself is acquitted — sliced installs avg
56.64 ms, texture service closed its demand gap
byte-exact (195,616 B served = referenced −
entry). Second hog: **WALK GRIDREBUILD** — 49
full-resident-set rescans, 65.2 s of the walk,
≈ +6.0 ms/frame, which spent LOD's entire frame
win (walk total_AVG 36.59 vs B30's 28.99 despite
drawn_tris_avg 117,207 vs 134,243). Fix scope
with second budgets leads the verdict's next
steps: village entry ≤ 20 s, lavatube ≤ 30 s,
citadel ≤ 45 s, sync_timeouts = 0.
**COLOUR: the discriminator never fired** — no
Y toggle in the log (no `arm=lvl0` line; Nate's
session was eaten by the loads), TEXPROBE-FB
produced zero lines (walk capture skipped on
240x400 portrait FB dims; flight visits died at
frames=2), SELF repeated 16/16 over full chains.
Nate's eyes moved it anyway: under the ship arm
the symptom morphed (rainbow gone → pale/dark
shards, textures "starting to be proper") with
the install path as the big delta — sampling-state
configuration at install is the new prime suspect
(registry class 42 updated). Two new named items:
**coverage/pathing** (chunks 15/17 at walk end,
GEOMISS 1,080 tiles/351 frames — sky shows
through non-resident chunks; demand queue itself
byte-exact, texmiss_draws=61) and
**lighting/bake** (arrived textures too BRIGHT;
the harness's only lighting is the baked
per-vertex colour, midday palette-4, on TEV
MODULATE — LOD/streamed vertex-colour carriage
unverified). **Lavatube finally flew** (70 frames,
aborted on ~5 s opening frames): TEXSTREAM
coverage PASS (texmiss 0/0, entry 578,048 B vs
1,358,944 B preload), coalescing merge 7.68×,
draws_avg 373.1 vs B27's 2,622. Walk integrity
holds (66 landings incl. 1 via=swept-xz,
dist=1,000.2 m, CAST 13/13; citadel CAST 14/14,
LOD swaps 17, drawn 483,750).

**Build 30 hardware verdict landed Dec 5, 2026** (same file,
Build 30 section): one launch, village1 WALK only, 9,777
frames, EXIT clean; lavatube not flown (second build
running — its streaming/TEXPROBE-FB/coalescing-flight reads
stay owed). **COLOUR: SELFLOG fired — converter EXONERATED
and upload EXONERATED on-device (expect matches the host
reference 16/16; expect==readback 16/16, both formats);
the garble is produced in the SAMPLING layer (decode
interpretation / texcoord / mip chain / TEV), convicted
by elimination + eyes (B30 video: terrain rainbow,
characters cleaner — a minification gradient). Registry
class 42's Jak branch re-scoped to sampling; the mip-clamp
A/B is the named discriminator.** Swept landing FIRED on
hardware (1 via=swept-xz; 67 landings, B29's trap
signature absent from all 72 jumps; 9 respawns all by
the book — 6 water, 3 map-edge falls with no landable
surface below). Session: 927.6 m, CAST 13/13, C-stick
proven again, full-cast skin ≈5.88 ms (bucket stage out,
≈nothing as promised). **The village load is a named
defect** (Nate: "i almost fell asleep"): full geometry +
all 1,013 textures (2,633,920 B, 62% never referenced by
the spawn view's geometry) + cast, all before spawn; no
wall-clock load total exists in the log (instrumentation
gap named). Next build = Nate's trio (Dec 5): proper
colours (sampling fix) / more textures (village
streaming, entry-demand spawn) / more culling (LOD —
the scope's second step; PVS stays third).

**Build 29 hardware verdict landed Dec 4, 2026** (same file,
Build 29 section): one launch, village1 WALK only, 24,485
frames, EXIT clean. **WALK MODE WORKS on hardware** — 581
trace lines standing at spawn with zero drift/sink, then
670.1 m run, 49 jumps, blocked=113, both respawns by the
book (water dunk west at (−33.3,−1.24,10.7); fall respawn
at (−48.8,−40.12,−9.0) after an airborne descent past the
channel bed — the named v1 jump-in trap, NOT a grounded
fall-through: zero of 725 trace lines breach the grounded
rule). **C-stick PROVEN**: irrstInit=0 live=1 n3ds=1, and
`CSTICK first=(33,-11)` logged in play. CAST 13/13;
full-cast skin ≈6.17 ms/frame; **sub_bucket's second data
set (village1) confirms lavatube's — flat** (assistant
0.817 vs lavatube's 0.813; bucket dominant for 11/13
mercs). Coalescing runs on hardware (walk FINAL merge
4.08×) but **the card's lavatube arithmetic has NO DATA —
lavatube was not flown** (third delivery running): the
total_AVG/draws verdict vs B27, GEOMISS, the TEXPROBE
photo and the SPIKE/ph_stats_prev read all stay owed by
one flight. LOGWRITER on core=2, dropped=0. Eyes items
(foot-slide, steering sign, foliage, probe photo) not
sent this batch. Open walk nuance: airborne descents can
cross the sampler's reported support without landing —
retired properly by the collide extractor.

**Build 23 hardware verdict landed Dec 4, 2026** (same file,
Build 23 section): one launch, card order exact — lavatube,
village2, village1, citadel — EXIT clean. **THE POOL
EXPERIMENT CONVICTED: the .3dsx/Homebrew Launcher grant was
the clamp.** Level-entry lfree is 82,741,248 (lavatube
82,757,632) vs Build 22's 31,660,032 — +51,081,216 B, 2.61×,
from the CIA's own exheader (SystemModeExt 178 MB). **Lavatube
LOADS AND FLIES on hardware for the first time**: drain 28/28
tiles (18,788 KiB) before frame 1, CAST 5/5, 3,031 frames at
29.70 ms, window peak 19,773 KiB inside the 20 MiB arena —
but GEOMISS is real on hardware (9,434 tiles / 1,063 of 3,031
frames, 35.1%; Azahar read 0): prefetch policy tuning is the
open lavatube lane. Village2 9/9 holds (55.56 ms). Sandover
13/13, 53.14 ms (foliage eyes still Nate's). **Citadel CAST
14/14** — the carded 8/14 beaten outright: with the real pool
the full texture preload (1216/1216) and all 14 cast rows fit;
1,426 frames, 63.13 ms, clean exit; the citadel geometry-
streaming lane is demoted to unnecessary. Class-44 teardown
fix proven on hardware (TEARDOWN brackets, EXIT clean after
gfxExit; parked branch untested). Class 59 confirmed
(bench_seconds=90 compiled default in every config line).
Budgets priced at 31.66 MB (trim/reserve/arena) are now
conservative by ~51 MB — re-statement is next-build work.

**Build 22 hardware verdict landed Dec 4, 2026** (same file,
Build 22 section): the card sequence minus Sandover —
village2 first, lavatube, citadel last — ending EXIT clean.
**Village2 CAST 9/9: the texcache trim works** (preload
latched at the reserve, TEX resident=323/737, zero
LOADFAILs; 55.88 ms with the full cast skinning).
**Citadel FLEW for the first time** — 1,129 frames, frame 0
renders, FBCK canary clean, EXIT clean; CAST 8/14
success-counted, the six sage/cage failures pure geometry
arithmetic (geometry leaves ~1 MB; preload latched fully
off, textures streamed, negative cache holds at 150
misses). The remaining citadel problem is geometry
residency, not textures. Lavatube GEOFAIL'd as designed
(19 chunks). The INITSTEP trace localized the pool clamp:
the traced steps spend only ~265 KB — the ~32 MiB
effective region is set at/before gfx init, below the
harness. Class-67 log retention proven on hardware (Build
21's hang log preserved at this launch). Build 23 (B22 +
lavatube residency) is being packaged in parallel; its
card inherits: citadel expectation 8/14 + clean flight,
and a memory budget stated against 31.66 MB effective.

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

## Build 23 (Dec 4) — lavatube residency + first CIA

- **Tree** `phase1/spike2-b23/` = Build 22 + the lavatube
  residency implementation (three-way merge of b22 × lavatube
  over b21; one conflict, frame-top, both sides kept). Lavatube
  streams through the 20 MiB slot-arena window: 78 re-tiled
  chunks, far clamp 600, GEOMISS-never-stall. Budget-checked
  against the B22-hardware effective pool (31,660,032 B):
  ~23.4 MB total lavatube residency, ~8.3 MB headroom — no
  arena resize.
- **Fold-ins:** class 44 (EXIT clean moved after teardown,
  TEARDOWN brackets, parked-exit skip) and class 59
  (bench_seconds compiled default 0 → 90, config/parser header
  drift fixed).
- **First CIA.** Jak switches from .3dsx-only to a CIA with a
  **frozen identity: UniqueId 0x4A4D0, CTR-P-JAK1, title
  0x0004000004A4D000**, version 23.0.0 (build number in the
  major field). Exheader spec = the shared Sam/JK template
  (SystemMode 80MB + SystemModeExt 178MB, 804 MHz, L2, Core2):
  the title declares its own memory grant — a live experiment
  on the 31.66 MB linear-pool clamp (.3dsx loader grant is the
  prime suspect). B23's INITSTEP/STAGE lfree lines vs B22's
  31,660,032 decide it; budgets are NOT changed in this build.
- **Data root moved** `sdmc:/jakp0/` → `sdmc:/jak3ds/` (an
  installed title reads a fixed SD path); log filenames kept
  (`jak3ds/jakp0-s2-log.txt`). A fallback .3dsx on the same
  root ships in the same zip.
- Azahar smokes were attempted twice and produced no harness
  log (emulator starved by parallel instances on this VM);
  the window code carries its own Azahar proof from the
  lavatube tree. Hardware is the verdict, per the card
  (`builds/TEST-CARD-BUILD23.md`): lavatube first, village2
  regression, Sandover foliage eyes, citadel 8/14 + clean
  flight last.

## Build 24 (Dec 4) — the pool-era build

- **Lavatube prefetch v2** (B23's headline defect: GEOMISS
  9,434 / 1,063 of 3,031 frames on hardware, 0 on Azahar).
  Miss-pattern analysis: sustained-motion legs, arena pinned at
  96.6%, ~0.85 s/load in flight vs a fast drain. Fixes: arena
  20 → 40 MiB (whole tiled level is 39.74 MiB at the convicted
  82.7 MB pool), loader thread core 0 → core 1, two staging
  slots (read/install overlap), adaptive lookahead horizon
  (4→8 s) + D_load 200→300, adaptive install cap (256 KiB →
  1/2 MiB under miss pressure). GEOMISS now counts visible &&
  !resident (honest holes; not comparable to B23's !has_block
  numbers). Per-window deltas + reads_win/read_avg on the STAT
  line; a flushed SPIKE line names the window state on any
  frame > 100 ms (B23's 826 ms frame was never attributed).
- **Budget re-statement**: texcache budget = full residency
  (village2 2,059,968 → 3,108,544; citadel 7,750,368 →
  8,798,944; lavatube 310,368 → 1,358,944); CAST_RESERVE latch
  retired to 0 (27× headroom at the real pool); LRU + negative
  cache untouched; TEXBUDGET format unchanged.
- **Skinning round 3 integrated** (bucket bone-sort + run-loop
  asm; walk affine/identity fast paths; flush stays OUT).
  Host gate over the integrated header: bit-exact (see
  build24-worklog.md). Hardware sub_bucket/sub_walk arbitrate.
- **Icon**: the icon pass's original Jak SMDH replaces the
  stock devkitPro default B23 shipped; the CIA's ExeFS icon
  extracted and byte-verified against the drop-in.
- Azahar smoke attempted, no harness log (starved VM, same as
  B23). Push staged (repo-push/jak-build24.paths-nul), not
  pushed.
- **Hardware verdict (Dec 4, 2026 — full text in
  hardware-verdict-build5.md, Build 24 section): CRASHED in
  early lavatube flight.** Load fully clean (drain 40/40,
  textures 268/268, CAST 5/5); died in frames 11–29, before
  the first STAT. Dump 00000031 convicts **libctru GPU
  command-buffer exhaustion**: PC = `svcBreak`,
  LR = `GPUCMD_AddInternal` (USERBREAK_PANIC), reached from
  the frame thread's draw path (C3D_DrawElements →
  C3Di_SetTex) — the buffer, still at
  `C3D_DEFAULT_CMDBUF_SIZE`, filled within ~30 frames of a
  level B23 flew for 3,031. Same panic class as Sam B17.
  Triage: skinning r3 cleared (CPU-side, emits no GPU
  commands; its timers remain unmeasured — no STAT ever
  printed, so GEOMISS/prefetch v2 are UNVERDICTED, not
  failed); arena/budgets cleared by the log's own lfree
  margins (~38.9 MB free post-cast); **the loader core-1
  move never took effect** — `thread_core=-2` in the log is
  the fallback branch, and RSF `AffinityMask: 1` confines
  the process to core 0, so the core-1 create was refused.
  Class 67: this log has no EXIT clean marker; it will be
  renamed `-crash` on the next launch (not yet exercised).
  Next build (fix-forward): raise the cmdbuf size + add a
  per-STAT cmdbuf high-water gauge (Sam carries one; Jak
  never did), RSF AffinityMask 1 → 3.
- **Nate's eyes — texture colour STILL wrong, UNCLOSED**
  (second verdict item): "rainbowy or dark or not right,"
  same as after B23, every level seen. Not the B19 alpha
  mechanism (colour, not alpha); level-independent;
  ETC1-vs-ETC1A4 not separable from existing evidence.
  Class-42 shape (bytes verify against the converter's own
  reference, hardware picture wrong, Azahar-clean).
  Discriminator named in the verdict: a TEXPROBE build
  (known-answer ETC1 + ETC1A4 strips drawn 1:1 on
  hardware + per-texture upload-format census).

## Build 25 (Dec 4, 2026) — fix-forward from B24, hardware verdict IN

Tree `phase1/spike2-b25/`; worklog `phase1/build25-worklog.md`;
card `builds/TEST-CARD-BUILD25.md`. Contents: (1) GPU cmdbuf
65,536 → 1,048,576 words (C3D_Init(0x400000)) + per-STAT
high-water gauge (cmdbuf_hw/run/seg/splits/cap) + Sam B18's
mid-frame split guard at 75% per chunk — B24's dump-00000031
panic made structurally unreachable; (2) RSF AffinityMask
1 → 3, so B24's loader core-1 placement can take for real
(WINDOW thread_core= is the proof, hardware-owed); (3)
TEXPROBE: known-answer ETC1+ETC1A4 test card at boot
(phase1/textures/texprobe_gen.cpp; reference decode
phase1/texprobe-reference.png) + per-texture TEXUP upload
census on both texture paths. B24's prefetch v2 / skinning
r3 / budgets fly unchanged (unverdicted, not failed).
Package: builds/jakp0-build25-sdcard.zip (42 data files
byte-identical to B24; probe.j3dt added). Azahar smoke:
starved VM, no log (third consecutive) — hardware-verdict
only. Push staged (repo-push/jak-build25.paths-nul), not
pushed.

**Build 25 hardware verdict landed Dec 4, 2026**
(`hardware-verdict-build5.md`, Build 25 section): one
launch, lavatube only, EXIT clean. **The B24 crash is
CLOSED** — 2,771 frames flown (≈90 s, the full bench)
where B24 died inside 30. **Cmdbuf margin proven by
the new gauge: the flight's worst frame produced
66,146 words — 610 words OVER the old 65,536 cap** —
at B25's residency the old buffer panics again; the
new cap (1,048,576) ran at 6.3%, splits=0. **GEOMISS:
prefetch v2 verdicted** — 343 tiles / 321 frames
(11.6%) under the STRICT counters vs B23's 9,434 /
1,063 (35.1%) under the looser ones, final window
0/0. **Affinity: FAILED again, and the B24 mechanism
is falsified** — thread_core=-2 (fallback branch,
code-proven), yet the shipped CIA's exheader differs
from B24's at exactly the AffinityMask byte
(0x34→0x3c): the mask change landed and the kernel
still refused core 1. Prefetch v2 has never run on
core 1; its win came from arena/horizon/caps/slots.
Next discriminator: granted-mask readback
(svcGetProcessAffinityMask) + a core-2 attempt.
**TEXPROBE: presentation failure** — the stage ran
perfectly (16/16 census, declared==passed, 1,563
frames) and Nate saw nothing, not even the
untextured magenta backdrop; the fault is
frame-level, textures acquitted, mechanism split
between probe-only state and first-presentation
timing. Fix shape: probe panels inside the first
level's opening frames via the flight renderer.
**Texture colour (class 42): Nate's video separates
the two symptoms in one flight** — black silhouettes
against the clear colour where textures should
sample ("dark"), rainbow static on the energy-hub
structures that do sample ("rainbowy") — while
texcache reads hits=1,694,518 / misses=0. The
colour investigation stays open; the probe-in-level
discriminator is its named next step. SPIKEs: nine,
all on an exact 420-frame grid; the three largest
(769–806 ms) carry zero window activity (window
acquitted), the 1680–82 cluster is install-
attributed; mechanism unconvicted, phase tags named
for B26. Skinning r3's first hardware timers
(lavatube cast 5/5): sub_walk delivered (−16%),
sub_bucket flat-to-worse, skin totals a wash — the
modelled saving does not appear in lavatube's cast.
Class-44 voluntary teardown proven again (parked
branch still untested); class 67 exercised (B24's
log preserved as -crash). No data this run:
village1/citadel/village2 card items — they ride
the next run that visits them.

## Build 26 (Dec 4, 2026) — affinity evidence, probe-in-level, spike tags

Tree `phase1/spike2-b26/`; worklog `phase1/build26-worklog.md`;
card `builds/TEST-CARD-BUILD26.md`. Contents: (1) AFFINITY
round 3 — no mask edits (B25 proved the mask lands: exheader
0x3c in the shipped CIA, kernel still refused core 1); instead
a boot probe reads back the GRANTED mask
(svcGetProcessAffinityMask), the ideal processor, and raw
svcCreateThread Results on cores 1 and 2, then places the
loader on the first grantable core — or, if none is grantable
under the 178 MB exheader, keeps the shared-core fallback and
re-designs around it: payload reads sliced at 64 KiB with a
yield per slice, read-ahead budget re-stated in the log,
WINDOW line gains sliced=%d. The hardware log decides which
branch B26 flies. (2) TEXPROBE-IN-LEVEL — B25's boot-stage
probe presented nothing (not even the untextured backdrop;
frame-level failure of the first-presenter slot, textures
acquitted), so the same 16 panels (census unchanged) now draw
as an overlay inside lavatube's flight via the flight renderer
(first 10 s or until A; bottom screen names the panels).
Nate's photo is the class-42 separator. (3) SPIKE phase tags —
ph_win/ph_render live, ph_stats_prev/ph_spikewrite_prev
banked (post-print flush work is charged to the interval that
contains it), logbuf_pos (bytes mod 32,768), ph_tail residual;
attribution only. B25's proven items untouched (cmdbuf raise,
prefetch v2); NO skinning changes (sub_bucket awaits
village1's cast as its second data set). Package:
builds/jakp0-build26-sdcard.zip — CRC diff vs B25: only
jak3ds/config.txt changed (header line); all bundles +
probe.j3dt byte-identical. CIA verified by parse: title
0x0004000004A4D000, version 26.0.0, icon byte-identical to
jak.icn, exheader affinity byte 0x3c (unchanged from B25).
Azahar smoke: attempted at package time (the VM starved
B23–B25's smokes) — hardware-verdict only. Push staged
(repo-push/jak-build26.paths-nul), not pushed. Card asks:
lavatube (probe photo + full flight), village1 in passing
(skinning timers + foliage eyes), citadel/village2 in
passing (CAST 14/14 / 9/9 regression — no B25 data exists).

## Build 27 (Dec 4, 2026) — VIS integration (visgroup culling)

Tree `phase1/spike2-b27/`; worklog `phase1/build27-worklog.md`;
card `builds/TEST-CARD-BUILD27.md`. The VIS lane's spec
(`phase1/vis-integration-spec.md`) integrated in full: the
retail FR3 visgroup tables ride in J3DV trailers on the four
geometry bundles (v3 bodies byte-identical; citadel on the
split conversion — the lane proved the shipped citadel bundle
is a pre-B16 conversion with a u16-wrapped 143,048-vert draw;
same 666,996-tri soup). Loader parses the trailer on both
paths (plain: after the chunk loop; window: at tile-open,
per-tile segments in regular RAM, never the arena; any
mismatch = VIS off for the level, never a failed load) and
builds per-chunk vruns — maximal (cell, group) runs — in the
partition pass. Render loop evaluates every sphere and cell
ONCE per frame (hoisted verdicts) and submits vruns with the
draw-state hoist; VIS-only arm submits per segment; the
legacy cell/whole-draw paths are untouched for the other
arms. The village1 tour branch arms the CPU frustum for the
first time (shared frustumArm with the orbit branch), so
Sandover can cull at all. A/B is in-build: config vis= on the
cull= pattern; ALL FOUR levels now default vis=1 +
cull=1/cell=100; FINAL gains vis=. Host re-verification of
the shipped bundles reproduces the spec's prototype exactly
(BOTH drawn-%: village1 45.4 / village2 59.2 / citadel 76.2 /
lavatube-tiled 21.8; vruns 5,512 / 4,341 / 8,514 / 16,309).
RAM verified per level from the trailers: worst is lavatube
740,864 B all-in (spec's three tables 719,920 B + the
VIS-only arm's 8 B/draw segment index, priced in the
worklog) — regular heap only, no VRAM/arena. B26's proven set
untouched (cmdbuf raise, prefetch v2, affinity, probe, spike
tags); B27 branched while B26's hardware run is in flight —
VIS depends on none of its verdicts. Package:
builds/jakp0-build27-sdcard.zip (59,711,611 B) — CRC diff vs
B26: only the CIA, .3dsx, the four geometry bundles and
config.txt changed. CIA verified by parse: title
0x0004000004A4D000, version 27.0.0, icon byte-identical.
Azahar smoke attempted (village1, 420 s wall): no harness log
produced — the VM starved it, as B23–B26's smokes; hardware
is the verdict. Push staged (repo-push/jak-build27.paths-nul),
not pushed. Card asks: per level a vis=1 (defaults) vs vis=0
(one config line) pair of ~30 s flights — FINAL total_AVG /
drawn_tris_avg / drawn_draws_avg pairs convict or clear the
submission-explosion risk (predicted submissions 2,147–6,252
/frame vs ~150–290 whole draws); lavatube GEOMISS
non-regression; citadel note (a visual difference in the
wrapped draw's region is the wrap FIX, not a VIS regression).

## Build 26 hardware verdict (Dec 4, 2026)

Filed in `phase1/hardware-verdict-build5.md` (Build 26
section). Log `jakp0-s2-log-6823a1ec.txt` (4,310 lines):
lavatube (full flight) → citadel (short flight), EXIT
clean. **AFFINITY CLOSED**: the readback probe shows
declared mask 0x3 / core2_access 1; raw create on core 1
REFUSED (0xe0a01839), on core 2 GRANTED; verdict
loader_core=2 and the WINDOW line flew
`thread_core=2 sliced=0` — the loader has its own core
for the first time; prefetch v2 finally runs as
designed. Lavatube: 2,797 frames, total_AVG 32.19 ms
(B25: 32.49 — wash), GEOMISS 316 tiles / 292 frames =
10.4% (B25: 11.6%, strict counters), final window 0/0,
cmdbuf worst 66,102 words (6.3% of cap, splits 0),
texcache misses=0. **SPIKE grid CONVICTED**: every
420-frame spike carries stats_fired=1 with banked
ph_stats_prev ≈ the full spike (741←722, 896←833,
771←761, 798←784 ms; ph_tail 0.00) — the periodic
spike is printStats' own SD write+flush landing in the
following frame; a harness bookkeeping artefact, not
window/render/game. **TEXPROBE: executed, unread** —
census 16/16 declared==passed, overlay ran its full
window (198 frames, reason=timeout), but Nate sent no
probe photo and all three videos uploaded with the run
are JK M4-5 footage; the colour separator has no
reading for the second build running, class 42's Jak
branch stays PRESENT-open, and the photo ask folds
into B27's lavatube opening (probe rides B27
unchanged). Citadel CAST 14/14 holds (1,404 frames,
64.15 ms). Village1 and village2 were NOT visited:
sub_bucket's village1 second data set, the foliage
eyes, and village2 CAST 9/9 all stay open and ride
B27's all-level card. Class-44 voluntary exit proven
again; parked branch still unexercised.

## Build 27 hardware verdict (Dec 4, 2026)

Filed in `phase1/hardware-verdict-build5.md` (Build 27
section). Log `jakp0-s2-log-1a189693.txt` (1,346 lines):
**one launch, lavatube only, vis=1**; EXIT clean.
**VIS culling beats its prediction; the submission
risk is convicted on lavatube.** FINAL pair (same
90 s orbit): drawn_tris_avg 168,784 = **15.5%** of
the 1,087,696 soup (predicted 21.8% / ≈237k;
cell-only B25/B26 FINALs 287,895 / 281,504 ≈ 26%) —
a 41% drawn cut vs the cell-only arm. But
drawn_draws_avg rose 536 → **2,622/frame** (opening
windows ~6,650) and total_AVG **rose 32.19 →
39.86 ms (+23.8%)**: per the card's own rule,
submissions ate the win on this level. Cmdbuf peak
**361,904 words** (34.5% of the raised cap, 5.5×
B26's worst frame, splits=0) — survivable only
because of B25's buffer raise. **Next step on this
evidence: frame-time coalescing of adjacent vruns**
(the spec's named fallback), designed against
citadel's predicted ~6,252 submissions/frame when
its pair exists. Non-regressions: GEOMISS 242
tiles / 227 frames = **10.05%** (B26: 10.4%),
final window 0/0; texcache misses=0; CAST 5/5;
VIS window RAM 642,416 B; loader on core 2.
TEXPROBE executed fully again (census 16/16,
overlay 144 frames to timeout) — **no photo sent
for the third run; the colour question stays open
on B23–B25 evidence alone.** SPIKE tags confirm
B26's conviction at both magnitudes (routine
46–57 ms stats spikes; frames 810/2040 at
719/752 ms with ph_stats_prev 703/714). Village1,
village2, citadel **not visited** — their VIS
pairs, CAST counts, the village1 skin set and
the vis=0 launch are all no-data and still owed.

## Build 28 (Dec 4, 2026) — shipped, awaiting hardware

Tree `phase1/spike2-b28/`; worklog
`phase1/build28-worklog.md`; card
`builds/TEST-CARD-BUILD28.md`; package
`builds/jakp0-build28-sdcard.zip` (CIA + .3dsx +
config header only vs B27's zip — every bundle
byte-identical). CIA parse-back: frozen title,
version 28.0.0, programme icon byte-identical.
Two items, both from B27's verdict:

**Vrun coalescing.** The composition arm accumulates
adjacent visible vruns that share (tex_id, flags)
and are index-contiguous into single submissions;
the gates are untouched, so the drawn set is B27's
vis=1 set exactly. Host proof (`host_coal.cpp`,
vis_proto-derived): partition + drawn-set equality
+ maximality verified per chunk-frame on all four
levels — 101,550 chunk-frames, 0 violations, with
the B27 spec numbers reproduced exactly as the
baseline. Coalesced submissions/frame (host):
village1 2,147 → 353 (6.08×), village2 2,260 → 526
(4.30×), citadel 6,252 → 501 (12.48× — the design
case), lavatube 3,804 → 567 (6.71×). drawn_draws_avg
now counts submissions; a new COALESCE line in
STAT/FINAL carries vruns_in → submissions + merge.

**Stats-print fix.** Flight log writes move to a
writer thread on the affinity core (core 2): a
64 KiB ring + drain/flush batches; the render
thread does no stdio/SD for logging in flight.
Load/FINAL per-line durability unchanged (plus a
ring-sync ordering guard); the FRAME/SPIKE/TEXPROBE
evidence points keep their flushed semantics via
logFlush(); the writer drains + joins before the
TEARDOWN block. Class-67 statement is in the
worklog §3 (worst-case flight loss is the sub-second
ring residue, vs B27's 32 KB stdio tail). Fallback
to B27 discipline if no core/thread, logged at boot
(`LOGWRITER on/off` receipt line).

The card: lavatube full flight judged arithmetically
against B27's FINALs (total_AVG target below B26's
32.19 ms with drawn_tris ~169k held and draws in the
hundreds; ph_stats_prev collapse is the stats fix's
read), then village1/village2/citadel first VIS
flights in passing (their B27 pairs never happened)
+ CAST counts + the TEXPROBE photo ask in
lavatube's opening, as usual.

## Build 29 (Dec 4, 2026) — walk mode on the B28 mainline, shipped

The merge the programme reordered itself for: the
walk branch (B27 base) three-way merged onto the
Build 28 tree with **zero conflicts**, arithmetically
exact in both directions (merged = B28 + the walk
change set to the line; merged = walk + the B28
change set). Build 29 is B28 whole — VIS defaults,
vrun coalescing, the core-2 stats writer thread,
affinity, prefetch v2, the cmdbuf raise,
TEXPROBE-in-level — plus walk mode: the selector
gains "Sandover Village — WALK", Jak spawns on foot
at the south path, circle pad moves / C-stick orbits
(IRrst analog read; `WALK CSTICK first=` is the
hardware proof line), A jumps, ground is sampled
from the resident render mesh under the design's
SS4 rules. STAT/FINAL lines carry `runmode=fly|walk`
— walk numbers never read as bench numbers.

Host gate re-run against the merged tree's shipped
bundle: output byte-identical to the branch's v3
proof (fields loop, Keira→Samos layer, sea dunk
respawn — all three routes stay proven). Azahar
smoke attempted once and starved (no harness log,
the B23–B28 pattern); the build ships on the host
gate, hardware is the verdict. CIA parse-back:
frozen title, version 29.0.0, icon byte-identical.
B28 was never hardware-tested (skipped by design);
its COALESCE/ph_stats_prev reads ride this card's
lavatube flight, next to the TEXPROBE photo ask.
Record: phase1/build29-worklog.md; design:
phase1/walk-mode-design.md.

## Build 30 (Dec 4, 2026) — swept landing, bucket out, streaming proof 1, SELFLOG

Three items from the B29 hardware verdict plus
Nate's same-day scope addition. (1) Walk landing is
swept: the airborne rule now lands on any support
the frame's vertical travel crosses (endpoint XZ
and frame-start XZ candidates over the B29 endpoint
test, which still runs) — B29's west-channel
descent crossed the sampler's own −0.32 and fell
40 m; every landing logs `WALK land` with its
crossing delta and catching test. Host gate: the
three proven routes byte-identical to B29, and the
new case 4 discriminates — B29 rule falls out at
(−46.8, −9.6), B30 lands on −0.28 via swept-xz.
(2) The skinning bucket stage is OUT
(SKINOPT_R3_BUCKET=0; round-2 dispatch restored,
walk stage untouched) — flat on both hardware data
sets; host gate bit-exact in both configurations
(the OFF run's only failures are the gate's
stage-presence assertions). Expected cast skin
change: ~nothing; the saving on record is the walk
stage's alone. (3) Streaming proof 1: lavatube
textures go demand-driven behind texstream=
(default on for the window level; 0 = B29 preload
bit-for-bit) — per-tile demand index, entry preload
= entry demand + cast, budget = referenced + cast,
512 KiB/frame queued service in the window's
pre-frame slot, non-blocking bind with TEXMISS
counters on the GEOMISS discipline. (4)
TEXPROBE-SELFLOG: the probe logs per-panel expect
vs destination-readback FNV-1a at upload and a
framebuffer sample of the presented panels, so the
colour question separates converter / upload /
sampling from the log alone; host reference decode
filed (texprobe-selflog-reference.md; shipped
probe.j3dt is byte-identical to a fresh generator
run). Nate's eyes, Dec 4 ~11:34 PM: the panels
themselves "look the same garbled rainbow puke" as
the in-world textures — known-answer content
garbling through the flight renderer points at the
shared texture path, which is what SELFLOG's three
layers separate. CIA parse-back: frozen title,
version 30.0.0, icon byte-identical; package diff
vs B29 is CIA + .3dsx + config.txt only. Record:
phase1/build30-worklog.md.

## Build 30 hardware verdict (Dec 5, 2026)

Landed (verdict file, Build 30 section). One launch,
village1 WALK only, 9,777 frames, EXIT clean. Colour:
SELFLOG exonerates converter + upload 16/16 ×2; the
fault is in the sampling layer (class 42 re-scoped;
mip-clamp A/B named). Swept landing fired
(via=swept-xz ×1; B29 trap absent; 9 by-the-book
respawns). Skin ≈5.88 ms full-cast with the bucket
stage out. Village load = named defect (full preload
before spawn; Nate's "almost fell asleep"); lavatube
half of the card unread again — TEXPROBE-FB,
TEXSTREAM and the flight table stay owed. Next build
lanes, Nate's trio: (1) proper colours — sampling
fix via the texmip= A/B + hardened probe; (2) more
textures — village streaming with entry-demand-first
spawn + per-stage load timers + lavatube coverage
reads; (3) more culling — LOD per-tree swap (far
pairing bound: village1 drawn ~201k → 87,753);
PVS remains third, named not scheduled.

## Build 32 (Dec 5, 2026) — the fix build: log tax out, grid incremental, probe self-running

Shipped, awaiting hardware (record:
phase1/build32-worklog.md). All six B31-verdict
items in one build on the B31 tree; data files
byte-identical to B31's, CIA 32.0.0 parse-back
verified. (1) Log tax killed at the accounting:
sync targets are ring-byte counts (log_ring_in);
the class-67 per-line durability is unchanged;
LOGWRITER stop prints unconditionally with
sync_timeouts as a regression counter (expected
0). (2) Walk grid incremental — per-cell linked
lists, add on install / unlink on free, extent
from all slot AABBs; new host grid test proves
per-cell sets equal to the full-build reference
over 300 randomised steps. (3) Citadel LOD swaps
sliced via lod_pending + a per-frame pump; 10 s
dwell floor + 256-tri floor on all trees; entry
swaps stay synchronous. (4) Vertex-colour
carriage proven clean host-side (all paths; the
brightness is the palette-4 stand-in — real
lighting scoped as the next item, not built).
(5) Probe: FB accepts 240x400, visits are
frame-counted (40 presented frames/arm, FB at 5),
and the visit drives the world texmip arm itself
with session-arm restore. (6) Install ordering by
view-discounted centroid distance; VS_D_LOAD
90 → 110 m (the chunk-2 arithmetic: 97.1 m,
3,568 B). Card's headline is the stopwatch:
LOADTIME vs village ≤ 20 s / lavatube ≤ 30 s /
citadel ≤ 45 s, plus chunks 17/17 and walk
total_AVG ≤ 28.99 ms with grid_ms counters in
WALK FINAL.

## Build 32 hardware verdict (Dec 5, 2026) — loads fixed; colour A/B fired but its FB leg invalidated itself; world still bright blue to the eyes

Filed in phase1/hardware-verdict-build5.md (Build
32 section). Log `jakp0-s2-log-1da0af6b.txt`:
village1 WALK (11,153 frames) + lavatube FLY
(2,370 frames captured); citadel not visited; the
log ends mid-STAT in lavatube — no FINAL, no
TEARDOWN/EXIT, no LOGWRITER stop line (tail
lost).

- **Loads: budgets PASS.** LOADTIME village1
  16.20 s (≤ 20; B31: 617.04) and lavatube
  11.36 s (≤ 30; B31: 283.89); citadel NO DATA.
  Session: 27.56 s of loads vs ≈ 427 s of play
  (6.1%; B31 was 80.4%). sync_timeouts itself is
  NO DATA (stop line in the lost tail) but the
  tax's death is proven by arithmetic: village
  tex stage 9.4 ms/texture vs B31's 1.020 s,
  zero "timeout" strings in the log, lavatube
  SPIKE ph_tail ≈ 0 (B31: ≈ 3,002 ms).
- **Colour: the A/B mechanically ran and did
  not discriminate.** SELF 16/16 over full
  3-level chains (upload exonerated, third
  build). The probe visit completed frame-
  counted with both FB arms captured — but the
  FB values match neither arm's reference
  tables (solids' centres read 203040 for four
  different colours alike; the checker split
  reads 32334C in both arms vs 000000 / 7F7F7F
  expected): the portrait sample mapping does
  not land on the panels and has never been
  validated. Mip vs base-level stays OPEN;
  FB numbers are retired from verdicts until
  the mapping is proven against a known
  full-screen pattern.
- **Eyes (photo + 2 videos):** Jak and cast
  palette-correct; the world is bright icy blue
  (palette-4's measured bake — mean
  (0.147, 0.145, 0.205), dark and blue-leaning —
  explains a cold cast, not the brightness, and
  the cast is surface-selective: a warm roof
  band shares the photo's frame with blue
  terrain); dark navy shards persist on tfrag
  ground (scattered tris) and shrub crowns
  (whole masses). Colour remains lane 1 and
  open — the load win does not close it.
- **Grid/frame: PARTIAL.** Grid amortised
  0.448 ms/frame (budget ≤ 0.5; adds == installs
  == 21; the 1,277.56 ms max is the entry
  build). Walk total_AVG 32.31 ms (B31: 36.59;
  B30 target 28.99 missed by 3.32). Drawn
  148,204 avg vs B31's 117,207 — LOD's
  drawn-tris win NOT proven on this average
  (confound: B32's set is resident from entry;
  late windows settle ≈ 127–130k); swaps=4
  (B31: 18), re-install churn 7.87 MB (B31:
  ≈ 65.7 MB total). Skin ≈ 5.80 ms ≈ B30.
- **Coverage: 16/17 — target missed, holdout
  changed.** Chunk 2 (B31's hole) installed at
  entry, byte-exact (3,568 B, geo=1) — the
  110 m fix worked on its target. Chunk 13
  never installed in 21 installs over 912.6 m;
  reason is a host-census question. GEOMISS
  78/61 (B31: 1,080/351). TEXMISS: village 61
  draws entry-transient only, steady state 0;
  lavatube 0/0 throughout, entry 578,048 B vs
  1,358,944 B full preload held a third time;
  flight total_AVG 28.12 ms on the captured
  span, coalescing 6.31×.
- **Walk integrity:** 59 landings (55 endpoint,
  4 swept-xz), 61 jumps, 912.6 m, respawns 4
  all water / fall=0; CAST 13/13 + 5/5;
  C-stick proven again.
- **Owed:** citadel leg in full; a complete
  lavatube flight + captured stop line (direct
  sync_timeouts read, class-44 exit reading);
  FB mapping validation, then the A/B;
  bright-blue host discriminator + per-draw
  sampler-state census; chunk-13 census;
  dark-shard per-draw witness.

## Build 33 / PROPER-0 (Dec 5, 2026) — the proper programme's first rung, shipped, awaiting hardware

- **What it is:** goalc integration + gk-lite + the
  in-harness proof section, on the B32 tree
  (spike2-b33). Frozen identity, version **33.0.0**
  (TMD parse-back verified). Full record:
  phase1/build33-worklog.md; card:
  builds/TEST-CARD-PROPER0.md; package:
  builds/jakp0-build33-sdcard.zip (data bundles
  byte-identical to B32's).
- **goalc integration (rung 0): DONE.** The ARMv6
  emitter is a third goalc target
  (`InstructionSet::ARMV6`, GNU-asm text,
  assemble-and-static-link per COVERAGE.md) in the
  local OpenGOAL clone — never pushed. The full
  corpus (9 math functions from plain GOAL against
  real jak1 types + 3 process tests) compiles:
  13 functions, 16 symbols.
- **Host gate (qemu-arm): ALL-PASS.** Math 10/10
  bit-exact vs Build 7's expectations, with one
  deliberate divergence: normalize-zero expects +0
  lanes — goalc's `/` saturates x/0 to ±FLT_MAX
  (the game's own semantics), retiring the
  standalone backend's ARM default-NaN policy.
  Process model 3/3 PASS (suspend/resume,
  throw/catch code 77, pool-alloc + exit). Census:
  EE 32 MiB, common heap 784 B used of 1 MiB,
  headroom 28,835,840 B.
- **Convention convicted en route:** scalar float
  args/results travel in GPR registers (bits);
  only 128-bit values use simd registers. The
  first (simd) trampoline read stale s0 one call
  late — the shipped trampolines are pure-GPR.
- **Azahar smoke:** attempted once, no result
  (emulator starved; harness never logged) —
  stated plainly in the worklog.
- **Hardware verdict: pending.** Nate's part:
  boot, pick "PROPER-0: GOAL kernel proof", send
  the log. The level-resident census prints in
  the same run (village1 resident).

## Build 34 (Dec 5, 2026) — the colour lane: state diff, the flush, FBMAP, chunk 13 closed

Shipped, awaiting hardware (record:
phase1/build34-worklog.md). Numbering: PROPER-0
took 33.0.0 on this title first, so the colour
build stamps **34.0.0** (parse-back verified,
parser calibrated on B32's CIA) and stays based on
the B32 tree — a clean single-variable step, not
rebased onto PROPER-0's. Data bundles
byte-identical to B32's; package diff is CIA +
.3dsx + config.txt only.

- **Item 1 — the sampling-state diff.** Host
  statedump (spike2-b34/statedump_host.c, output
  filed) over the real bundle samples: preload,
  vstream and texcache leave **bit-identical**
  sampler state for the same texture
  (param=01002206: REPEAT/REPEAT, LINEAR/LINEAR,
  mip LINEAR, maxLevel = citro3d's), and the cast
  shares the world's installers and objects — no
  separate cast configuration exists, so install
  state cannot explain cast-correct / world-wrong.
  The B31/B32 prime suspect is acquitted as a
  path divergence. Convicted instead: (a) a
  latent texcache divergence — its mipmap filter
  and has_mips keyed on the record, not the copied
  chain (visible only on the statedump's synthetic
  short chain; the census of all 3,180 shipped
  records shows complete chains + size agreement
  everywhere) — unified; (b) maxLevel could
  advertise un-copied levels in every path — the
  clamp-to-copied invariant added; (c) **no
  installer ever flushed the texture upload** —
  geometry in the same file is flushed at every
  write, textures never were, and SELF's readback
  is CPU-side so it could never see the gap.
  `C3D_TexFlush` now completes every upload (all
  paths + the probe + the checker). TEXUP lines
  carry param=/maxlvl= as the on-device witness.
- **Item 2 — FBMAP.** Every probe visit opens
  with a calibration phase: a known full-screen
  pattern (coordinate ramp + pure quadrant blocks
  + corner markers) through the overlay path,
  then all 8 candidate framebuffer mappings
  scored against it (FBMAP lines); the visit's
  TEXPROBE-FB samples use the proven mapping and
  the header states mapping=/proven=. B32's
  unproven-mapping FB numbers stay out of
  verdicts; this build's FB pair is the
  discriminator's first trustworthy read.
- **Item 3 — chunk 13 CLOSED as an artefact.**
  Census + B32's own log: chunk 13 is tree5's
  void slot at geo1/geo2 (counts [2,1,1]; its
  region rides chunk 12's merged payload); it
  installed and drew at geo0 mid-walk
  (VSINSTALL chunk=13 geo=0 in the log) and was
  freed on the swap back. Not starvation (AABB
  route distance 0.0 m), not a hole — the
  resident counter counted geo0 slots. Fix is
  accounting: a VSVOID line at LOD attach names
  the void slots, and VSTREAM reports void=
  alongside chunks=.
- **Item 4 — B32 carried whole** (log fix, grid,
  LOD dwell, streaming); the palette/lighting
  real step stays scoped-not-built. Host gates:
  grid ALL SETS EQUAL; texcache host output
  byte-identical B32 vs B34 (the 10 pre-existing
  reopen failures on both); statedump after = 0
  divergences. Azahar smoke attempted once —
  STARVED, no harness log (the B23–B32 host
  pattern). Card: village walk with eyes on the
  ground/shrubs (warm sand or still ice?) + the
  self-calibrating probe visit; lavatube
  complete-flight and citadel legs still owed
  from B32's card ride along.

## PROPER-0 hardware verdict (Dec 5, 2026) — kernel proof ALL-PASS on hardware; level-resident census skipped (village1 load failed behind the kernel)

Log `jakp0-s2-log-06d47ed0.txt`: one launch, the
PROPER-0 proof selected twice, both cycles identical.
**Math 10/10 PASS** bit-exact vs the qemu gate
(including normalize-zero at +0 — goalc's division
semantics on hardware). **Process model 3/3 PASS**
with the gate's exact values (suspend/resume
RETURNED 222/222/1; throw THREW code 77 cell 333;
pool+exit EXITED cell 0x280000 used 64). Pre-level
census matches the gate field-for-field (EE
33,554,432; symtab 18/144; stacks 524,288; headroom
28,835,840) except common-heap used=0 vs the gate's
784 B — a measurement-point difference, recorded in
the verdict, not a divergence. **The headline is
what did not happen:** after each proof, village1
failed to load (`LOAD FAILED … back to selector`,
no reason logged), so the level-resident census was
SKIPPED twice and kernel+renderer coexistence is
still unproven on hardware. First village1 load
failure in recent builds; it occurs only kernel-
first in this build — suspect by construction, not
convicted. Next: the before/after-kernel load split
+ a logged failure reason, then the census. Boot
TEXPROBE-SELF 16/16; LOGWRITER stop
sync_timeouts=0; EXIT clean. Build 34 was NOT in
this log and remains unrun. Full verdict:
hardware-verdict-build5.md, PROPER-0 section.

## Build 35 / PROPER-1 (Dec 5, 2026) — rung 1: real kmalloc, catch frames, format, new/statics; the census gap convicted; shipped, awaiting hardware

Worklog: phase1/build35-worklog.md. **The census
gap is convicted, and the kernel is acquitted:**
B33's proof called `loadLevelData` without
`applyLevel`, so `cfg_data` kept its compile-time
default "village1-full-geo0.bin" — a file the
shipped package does not contain — and vsLoadScan's
fopen failed silently. Evidence: applyLevel is the
sole writer of cfg_data from a LevelDef; the B33
zip ships only the shrub-named bundle and its
config carries no data= key; the hardware log's
shape (SELECT prints lv->geo, then zero lines
between HEAP and LOAD FAILED) is exactly the silent
fopen path. The loader now names every failure
(LOADFAIL stage lines, 18 sites across the three
arms; LOAD FAILED carries reason=), and the proof
loads village1 through the selector's own path
before gk_init and again after the checks — the
level-resident census is this build's headline
number. **Rung-1 kernel:** free-list kmalloc
(address-ordered, coalescing; replaces both bump
allocators — priced openly: the pool test's block
now sits at pool_base+8, pool_used=72 span
accounting); per-process catch frames as GOAL
objects (throw2 unwinds in-process on a tag match;
no match keeps PROPER-0 semantics; the capture
lives in an asm wrapper at the call boundary —
the in-bridge capture segfaulted at the gate on a
dead frame, mechanism in the worklog); a
GOAL-visible gk-format (%-subset, log-bound);
type objects + gk-new; the statics record-fixing
pass (runtime half). **The goalc clone is gone**
(/tmp cleaned; artefacts survive): the rung-1
slice (source/gkslice1.s) is hand-emitted in the
generator's style with corpus.gc as the
regeneration source of truth — the debt is named
in the worklog. Host gate (qemu-arm): **ALL-PASS**
— alloc ×4, statics ×2, format, new ×2, math
10/10 regression, proc 3/3 regression, catch ×3,
pool-freelist, accounting (throws 5 / hits 3 /
exits 1); pre-level census EE 33,554,432, symtab
39/312, headroom 28,835,840 (unchanged). Device
build clean; CIA **35.0.0**, TMD parse-back
verified (TID 0x0004000004A4D000, parser
calibrated on B33's CIA). Package
builds/jakp0-build35-sdcard.zip (bundles
byte-identical to B33's, CRC-compared). Card:
builds/TEST-CARD-PROPER1.md — one launch, pick
"PROPER-1: GOAL kernel proof (rung 1)", send the
log. Azahar smoke: attempted once, result in the
worklog. Build 34 remains unrun; 35 installs over
it as an upgrade of the same title.

## Build 34 hardware verdict (Dec 5, 2026) — full card run; FBMAP proves no mapping; terrain holes convicted as swap windows; colours improving by Nate's eyes

One launch, all three legs: village1 WALK
(4,876 frames), lavatube FLY (3,020, complete),
citadel FLY (1,651, first full leg); TEARDOWN →
EXIT clean; LOGWRITER stop sync_timeouts=0
(the direct read owed since B32 — closed).
Loads all inside budget: village 16.45 s (≤20),
lavatube 11.36 s (≤30), citadel 34.55 s (≤45,
first citadel LOADTIME). Lavatube TEXSTREAM
texmiss 0/0 across the whole flight, entry
578,048 B (held a fourth run); CAST 13/13, 5/5,
14/14. Walk: 453.7 m, 33 landings all endpoint,
respawns 2 water / fall=0, total_AVG 32.71 ms.
Full record: hardware-verdict-build5.md, Build
34 section.

FBMAP: the self-calibration failed in all three
visits — all 8 candidate mappings tie at
blocks=1/6 ramp=0/2, chosen=0 proven=0, and the
six centre reads are one identical value
(0B0E14) at six different known colours. The
samples do not contain the presented pattern in
any orientation: the open question is which
buffer probeSampleFramebuffer reads, not which
mapping. FB pairs stay unproven and out of
verdicts; mip vs base-level remains OPEN. SELF
16/16 (fourth build). TEXUP receipts confirm
the B32 acquittal on device (state is a
function of the record, never the path), with
one correction: param carries a format bit
(0x20, ETC1-only) the statedump model missed.

The flush has no log witness by design; its
only admissible one arrived — Nate: "jaks
colors are getting better too!" — the
programme's first positive colour movement,
seen entirely under the ship arm (world arm
texmip=1 throughout). Directionally consistent
with the flush, formally unconvicted; class 42
stays PRESENT-open. His second sentence is the
build's other conviction: "still alot of
missing terrain" = swap-window absence, not
missing chunks (FINAL chunks=16/17 void=1 =
full coverage). GEOMISS was 0 until the first
LOD swap and accumulated only around the four
village swaps → 716 tiles/195 frames: B32's
skip-non-resident discipline charges a terrain
hole per swap, worst case tree4's geo0 payload
(7 chunks/258k tris); grid amortised 1.73
ms/frame this route on the same churn. Next
steps, in order: (1) FB source proof before
any further A/B; (2) terrain coverage — old
geo stays drawable until the new geo is
resident (village + citadel), lavatube horizon
rides along; (3) colour remainder — the
discriminator reads if (1) lands; the
palette/lighting step stays scoped-not-built.

## Build 36 (Dec 5, 2026) — stale-LOD + FBSIG: the B34 verdict's items 1–2, shipped, awaiting hardware

Tree spike2-b36 (copy of spike2-b34), CIA 36.0.0
parse-back verified (frozen TID; parser calibrated
on B34 first). Item 1 — STALE-LOD: lodSwapTree no
longer frees the drawn payload; a swap installs the
new geo into a per-slot shadow (vsFinalizeChunkInto)
while the old geo keeps drawing, and vsCommitSwap
replaces it atomically inside one service step
(pre-frame; grid unlink rides the commit, the new
payload links in the same step — one unlink + one
link per swapped chunk, exactly B34's grid work,
re-timed; the old triangles also stay IN the grid
during the window, so walk support never drops
mid-swap). Void-at-target slots drop their stale
payload only at lodSettleTree, once every non-void
sibling has committed. LOD line gains
stale_commits=/stale_frames= beside swaps=;
acceptance: swaps unchanged, GEOMISS ≈ 0 across
swap country, grid_ms + install churn vs B34's
1.73 ms/frame / 46.5 MB. Lavatube ride-along: the
window horizon floor rises 4 → 6 s (no stale copy
exists there; arriving earlier is the same
principle). Item 2 — FBSIG: calibration is now a
whole-store signature dump (gfx top-left/right ×
8 orientations, gfx bottom raw signature, the
render target's own colour buffer captured via
C3D_GetFrameBuf × 16 layouts), every store
cache-invalidated first, scored on the six known
centres + a 60-point pattern-model grid; adoption
only at 6/6 AND ≥ 54/60. probeSampleFramebuffer
reads the identified store; if none wins, the FB
leg retires on the log line with the best score as
evidence and the GPU-side-copy alternative named.
The identification executes on device — class 42's
Jak cell is unchanged until the hardware log
lands. Item 3: the B34 set carried whole
(texcache/skin files md5-identical; statedump
after-output byte-identical to B34's). Gates:
grid ALL SETS EQUAL; skinning gate identical to
B34's run modulo embedded path refs; coalescing
PASS (village1 353/frame, 6.08×, 0 violations);
walk gate's case-4 discrimination intact. Azahar
smoke attempted once — STARVED, no harness log
(the standing host pattern). Package
jakp0-build36-sdcard.zip (79,783,377 B; data
bundles byte-identical to B34's); card
TEST-CARD-BUILD36.md (village walk through swap
country — eyes: holes or stale trees? — the probe
visit, lavatube flight). Push paths staged
(jak-build36.paths-nul, 25) — NOT pushed.

## PROPER-1 (Build 35) hardware verdict — filed Dec 5, 2026

Log jakp0-s2-log-d7ccc187.txt, one proof cycle.
The census PROPER-0 couldn't produce PRINTS:
village1 loads OK both pre-kernel (16.31 s) and
post-checks (16.24 s), zero LOADFAIL lines, and
the level-resident GK CENSUS reads EE
33,554,432 / symtab 39 slots 312 B / headroom
28,835,840 with the harness at lfree=19,905,664
and chunks=17 — kernel + renderer coexistence
is now a measured number, not an assumption.
Rung-1 checks reproduce the qemu gate on
hardware value for value: free-list kmalloc
(first-fit/coalesce/restore/churn all at the
gate's addresses), catch frames (777 / nested
999 / miss THREW 888), format byte-exact len
43, gk-new pairs + exact slot reuse, statics
readback 1234. Regression: math 10/10
bit-exact, proc 3/3 (pool cell 0x280008 /
used=72 is the worklog's pre-priced 8 B
free-list header, not a divergence). Final
summary ALL-PASS; sync_timeouts=0; EXIT clean.
Gate-vs-hardware divergence: none. Next: rung
2's process-mix soak + the goalc regeneration
debt (clone was in /tmp; rebuild in workspace).
Full section in hardware-verdict-build5.md.

## Build 36 hardware verdict — filed Dec 5, 2026

Log jakp0-s2-log-cbd8aecf.txt, all three legs,
EXIT clean, sync_timeouts=0. **Terrain: the
swap-window hole is CLOSED for resident slots**
— the walk's one swap (tree5→geo0) drew stale
for 17 frames and committed atomically,
GEOMISS attributable to it = 0 (B34's
signature was 716 tiles / 195 frames around
resident-tree swaps). The residual 30 tiles /
30 frames is pinned by the STAT series to a
non-resident slot's first-install window
inside the same swap step — the coverage
family, not the swap mechanism; chunks end
17/17 void=0. Citadel: swaps=19,
stale_commits=39, stale_frames=441, void
settles firing as designed. Grid amortised
0.270 ms/frame (B34 1.73; budget ≤0.5). Walk
total_AVG 42.21 ms at drawn 167,776 — full
residency costs frame time; no regression
claimed either direction. **FBSIG: NO store
contains the presented frame** — gfx-left/
right 1/6 centres, 0/60 grid; rt-color best
4/60; the FB leg RETIRED itself with the
named alternative (GPU-side copy of the
presented frame into a CPU-readable buffer).
Mip-vs-base-level STILL OPEN, now with no
instrument until that copy is built. SELF
16/16, fifth build. **Lavatube horizon floor
6 s: no improvement** (geomiss 356/335 vs
B34's 322/303 on a same-length flight; the
adaptation sat at 8 s anyway) — arrival rate,
not the floor, is the binding constraint.
Loads all inside budget (16.37 / 11.80 /
34.77 s). Walk integrity cleanest yet: 17
landings = 17 jumps, respawns=0. **Eyes (3
videos): the dark shards are NOT the terrain
item** — the log excludes both B36 mechanisms
(17 local stale frames; stale geo is textured
previous-detail, not black shards); the
shards are the resident dark-triangle
population from B31/B34, unchanged, class 42.
The ice-blue cast is unchanged under the ship
arm. Full section in
hardware-verdict-build5.md.

## Build 38 (Dec 5, 2026) — GXCAP + the world texmip A/B through it, shipped, awaiting hardware

- Tree `phase1/spike2-b38` (copy of spike2-b36), stamp
  **38.0.0**, worklog `phase1/build38-worklog.md`, card
  `builds/TEST-CARD-BUILD38.md`, package
  `builds/jakp0-build38-sdcard.zip` (data byte-identical to
  B36's; CIA SHA1 a5973b9a17ca1e1f4c94ed2cbdd644f606150710).
- Instrument: GXCAP (presented + RT-XFER GPU copies,
  sentinel-checked; GXCAL self-validation under tilt, then
  identity, overlay projection; liveness check; BMP
  witnesses). A/B: GXAB phase 2 (held view, 6 captures,
  per-class stats, verdict line) + GXEYE phase 3 (4 visible
  flips, orange/cyan marker).
- Found while building: the B34/B36 calibration pattern was
  never drawn (culled + clipped); B<=36 overlays (pattern,
  panels, loading UI) drew rotated under identity. Instrument
  overlays fixed; the loading UI is not (card asks Nate).
  **The B36 FB-leg retirement reason needs correcting when the
  B38 verdict is filed.**
- Azahar: 3 runs (rule is 1; run 1 found the pattern defect,
  run 2 validated the fix, run 3 validated the shrub mask +
  BMPs on the exact shipped .3dsx). GXCAL PASS on the
  emulator. Emulator-only observations: blue world + dark
  shards reproduced; probe panels read FFFFFF; A/B delta 0.
- Push paths staged `repo-push/jak-build38.paths` — NOT
  pushed.

## Build 38.1 (Dec 5, 2026) — heap-pin fix for B38.0's launch crash, shipped, awaiting hardware

- Tree `phase1/spike2-b38_1` (copy of spike2-b38; instrument untouched),
  stamp **38.1.0**, worklog `phase1/build38_1-worklog.md`, package
  `builds/jakp0-build38_1-sdcard.zip` (SHA1 1bc25b44efe2c864e91d2a9d992a7345d587ab47),
  CIA SHA1 0af82e42cdcf1c77496b04490eb31ac5d9ee8777.
- B38.0 crash: `__system_allocateHeaps` app-heap commit refused (144.5 MiB
  requested vs 96 MiB window) under libctru 2.7.0's unclamped auto split.
  Fix: libctru master 0347d0d + citro3d 9f21cf7 (private prefix
  `tools/ctru-b36-prefix`) + `--wrap` heap pin; log line HEAPGRANT.
- Class 80 (toolchain drift across machines) filed in the bug-class
  registry; Sam PRESENT-unaudited, JK UNKNOWN.
- The B38 card's legs/questions are unchanged and are a FIRST execution
  (B38.0 never ran).
- Push paths staged `repo-push/jak-build38_1.paths` — NOT pushed.
