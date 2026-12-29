//-----------------------------------------------------------------------------
// Jak 1 Phase 0 -- Spike 2 (citro3d reality check)
//
// Build 14: Build 13's content, ONE fix. Build 13 crashed on Nate's
// hardware before the first frame (crash_dump_00000025): a data abort
// (alignment fault) inside loadAnimFor, on sage's joint 3, because the
// J3DA joint records are packed without alignment padding and the
// invbind transpose dereferenced the packed file bytes as float* --
// GCC lowered the copy to vldr, which faults on the unaligned address
// (FAR = file offset 297, 'chest'). The matrix now stages through an
// aligned stack copy via memcpy (see the joint loop in loadAnimFor and
// phase1/crash-analysis-build13.md). Nothing else changes: same cast,
// same placements, same clips, same 5-shot tour -- this build exists
// so the census flight Build 13 was supposed to be can finally run.
//
// Build 13: POPULATE THE VILLAGE -- a census flight. Every character
// actor in the retail village1 entity dump now stands at its REAL
// position (Lane A, phase1/population/lane-a-placements.md: the
// game->harness transform is IDENTITY, verified to <=0.024 m on 10
// ground anchors) playing its REAL janim clip (Lane B,
// phase1/population/lane-b-clips.md): Keira on the hut's lower floor,
// the evilplant on its planter ledge, the explorer in his house, the
// farmer (sitting cycle) and five yakows in the fields, sharkey at
// its sea-surface swim origin offshore. The oracle is a named
// non-placement (its statue is baked tfrag, already in the scene).
// SAMOS MOVES to sage-23's real trans on the hut floor (Build 12's
// spot was a hand-probed patch 285 m away); Jak + Daxter move with
// him -- they have no actor trans (player characters), so Jak keeps
// his Build 12 relative offset from Samos on the same floor plane,
// with his +1.033 placement-Y invariant preserved. Two per-character
// switches join apply_mtx: fold_invmain (Keira/explorer/yakow mains
// are flipped/pitched root frames -- folding inv(main frame-0) would
// stand them on their heads / pitch the animal; Lane B SS2) and the
// feet-centre correction (Keira/explorer carry authored horizontal
// offsets + facings in uncompensated space; the harness subtracts
// the rotated feet centre so they stand ON their actor spots).
// Evilplant is the cast's Samos-pattern trap (M1 = diag(6), measured
// 6.00x under FULL) -- apply_mtx=false. The camera becomes a 5-shot
// tour (route / fields / explorer / Keira / hut) so the whole cast
// is on screen at some point in the 90 s; frame stats stay
// camera-independent (no culling), so FINAL totals remain
// comparable to Build 12's 39.63 ms. This is a census flight, not a
// shippable frame rate: per-character skin/anim lines price the
// full cast honestly.
// Build 12: the hero lane -- Build 11's flight and Samos (still playing
// his real breathe clip) PLUS Jak and Daxter, converted from GAME.fr3's
// merc data (phase1/merc/game-merc.j3dm, Lane A) and playing their REAL
// stance clips (eichar-stance-loop / sidekick-stance-loop from the
// art-group extraction, phase1/artgroup/). The character system is
// generalised from Build 11's single-character globals into per-char
// state (Char): each character loads its own J3DM model + J3DA clip,
// composes its own bone palette, and is timed separately in the log
// (one merc= STAT/FINAL line per character; Samos's line is byte-for-
// byte the Build 11 format, so skin_total_avg stays A/B-comparable).
// Textures: the harness now loads sdmc:/jak3ds/combined.j3dt (village1's
// 667 records followed by GAME's 346; GAME merc tex_ids were offset by
// +667 at conversion) and falls back to village1.j3dt if it is absent.
// Jak stands on a measured ground spot near Samos (Lane B ground
// probe); Daxter's placement (Jak's shoulder vs beside him) follows
// Lane B's clip analysis -- see the placement constants at the Char
// setup in main() and phase1/artgroup/hero-anim-validation.md.
// BUILD_NUM discipline: Build 11's log banner read "Build 10" because
// the define was not bumped; this build's is 12 and the artefact is
// disassembly-checked for it before packaging.
// Build 11: Build 10's flight, scene and skinning path, but the
// PROCEDURAL idle is gone: Samos now plays a REAL animation clip --
// sage-idle-ecorocks-breathe, extracted from the disc's sage-ag art
// group (phase1/artgroup/, sage-lod0.j3da on the SD card) and played
// through the playback semantics proven on host
// (validate_sage_anim.py): transformq k -> bone 3+k verbatim, bones
// 1/2 identity (the clip's 1.5x frame matrices stay out of the walk),
// placement compensated by inv(main frame-0) folded into W so he
// stands exactly on the Build 9/10 spot. 7 frames at 3.75 fps =
// a 1.87 s breathing loop (chest/head rise, arms, planted staff,
// the bird's wings). The anim evaluation is timed separately
// (anim_avg in the log) against the design price of ~0.15 ms; the
// skinning A/B number (skin_total_avg) stays directly comparable
// to Build 10's 0.927 ms. If sage-lod0.j3da is missing he renders
// in bind pose and the log says anim=NONE.
// Build 10: Build 9, byte-for-byte the same flight, scene, character
// and choreography -- the ONLY change is the skinning implementation,
// as a pure A/B against Build 9's measured 2.237 ms/frame. Build 9
// streamed the 52 B AoS source record per vertex per frame, skipped
// zero weights by branch, applied the model->world matrix per vertex,
// and re-derived uv/colour (three float divides per vertex) every
// frame into a 32 B interleaved buffer it then flushed whole
// (133 KB). Build 10 converts the source ONCE at load into a
// bucket-ordered SoA layout (skin_opt.h, shared verbatim with the
// host correctness bench): vertices sorted by influence count
// (1/2/3), bone palette precomposed to 3x4 with the world matrix
// folded in, uv/colour written once into a static buffer, positions
// in their own 12 B/vertex buffer (49.9 KB flush). The two hot
// buckets (1- and 2-influence, 98.3% of verts) run hand-written VFP
// assembly (skin_asm.s -- the ARM11 has no NEON; batch vldmia loads
// + interleaved row chains), verified bit-identical to the C loops
// under qemu-arm. composeBones is
// also restructured -- the sway*rise and sway*rise*rock products are
// hoisted out of the per-bone loop; same operations on the same
// values, so the bone matrices are bit-identical to Build 9 (the
// host bench memcmps them over the whole idle cycle). Skinned
// positions differ from Build 9 only by the palette fold's float
// rounding: max deviation 7.6e-06 m over 67.3M compared floats
// (phase1/merc/skin-optimisation.md). The log format is unchanged;
// skin_total_avg is the A/B number.
// Build 9: Build 8's flight PLUS the first character: Samos (sage-lod0)
// from the converted merc layer (phase1/merc/, bundle village1-merc.j3dm),
// CPU-skinned every frame from procedurally composed bone matrices -- a
// breathing/swaying idle (the pipeline is the real merc skinning path:
// per-vertex mats[3] + weights[3] against a per-bone matrix palette;
// the choreography is a labelled stand-in until art-group joint-anim
// extraction lands -- see phase1/merc/animation-design.md). He stands
// at (32.6, -0.52, -19.2) in the village. Camera: the standard route
// for the first 45 s (scene numbers comparable to Build 8), then a
// close-up orbit on Samos for the remaining 45 s. The skinning pass is
// timed on-device and logged (skin_ms), pricing the animation lane's
// cost model in the same run. Merc is drawn once per frame, OUTSIDE
// the repeat= loop, so its cost stays separable from the scene probe.
// Build 8: Build 5's flight harness, unchanged, pointed at the combined
// bundle village1-full-shrub-geo0.bin (phase1/shrub/): tfrag + tie PLUS
// the shrub layer -- 264 draws / 508,695 tris / 650,215 verts / 16
// chunks, the Build 5 bundle's bytes byte-identical in the first 13
// chunks with 3 shrub chunks appended (fr3_to_j3d_v4). Shrub is the
// alpha-tested cutout vegetation (all 21 draws: blend on, alpha test
// GEQUAL aref=38, texture ids 106-129 into the same 667-texture J3DT).
// NO loader change: same J3DL v3 format, MAX_CHUNKS 40 >= 16; the only
// differences from Build 5 are BUILD_NUM, the config data= line, and
// the bundle file itself. The questions this build answers: the frame
// cost of +101,419 tris of alpha-tested vegetation drawn UNCULLLED
// (worst case -- the harness draws everything, as always), and whether
// the log/hitch behaviour stays as clean as Build 5's.
// Build 5: Build 4's full static scene (tfrag + tie, 243 draws) with
// REAL TEXTURES wired in. The J3DT texture bundle (667 village1
// textures, phase1/textures/TEXTURE-SPEC.md) is loaded from the SD
// card at boot (sdmc:/jak3ds/village1.j3dt, NOT embedded in the .3dsx);
// payloads are pre-tiled for the PICA, so they are uploaded verbatim.
// bindDrawTexture() binds the draw's real bundle texture, falling back
// to the procedural checker for a bad id or a missing bundle -- the
// build is never a black screen. Mip levels are uploaded for every
// level citro3d's own size math agrees with the bundle on (in
// practice all levels up to citro3d's maxLevel; the bundle's extra
// sub-8px tail levels are skipped).
// Build 4: the flight build grows from terrain-only to the real scene's
// two static layers. It loads a J3DL v3 bundle (tools/fr3_to_j3d_v3.cpp)
// carrying village1 tfrag geo0 PLUS the tie layer: the converter
// deinstances tie's 3,774 instance matrices into world-baked
// per-prototype buffers at convert time (upstream TieTree::unpack(),
// spec rule B2), chunked to <=60k verts per buffer for 16-bit indices.
// Draws carry their upstream texture id and DrawMode flags (alpha blend,
// depth write, alpha test); the renderer applies blend/depth-write state
// per draw.
// Merc/wind-tie/sky-tree are NOT in this build (see test card);
// shrub joined in Build 8 (above).
// Build 2 notes (still true): real per-vertex time-of-day colours
// (midday palette-4 bake), one indexed draw per upstream StripDraw,
// scripted ~75 s circular route around the village centre.
// If the data file is missing, it falls back to Build 1's synthetic
// ribbons, so the build is never a black screen.
// Config key "repeat=N" redraws the whole scene N times per frame: an
// honest submission-cost probe for the 1,000+ visible-group frames the
// extractor census predicts, labelled as such in the log.
//
// Build 1 proved, on the skeleton side, the exact submission shape tfrag
// will use:
//
//   * geometry is PRE-BATCHED at load time into ONE static VBO in linear
//     memory (the FR3-preserved batching model: zero per-frame CPU vertex
//     work, the CPU's per-frame job is draw submission only);
//   * each batch is ONE textured triangle-strip draw call
//     (C3D_DrawArrays with GPU_TRIANGLE_STRIP) -- a tfragment stand-in;
//   * one small texture, bound once, modulated by baked per-vertex colour
//     on TEV stage 0 (texture x vertex colour = tfrag's whole fragment
//     feature set at midday bake, scope 2.4 knob 6);
//   * ONE camera uniform update per frame (projection x modelView pair);
//   * the draw-call load is CONFIG-DRIVEN (sdmc:/jak3ds/config.txt,
//     "draws=N") so one build serves every hardware test tier:
//     200 / 600 / 2000 draws. D-Pad Up/Down also adjusts it live (+/-50).
//
// House style (scope 2.5): bottom screen + SD log report FPS / AVG ms /
// MAX ms counting DISTINCT presented frames only -- every loop iteration
// presents exactly one new frame under C3D_FRAME_SYNCDRAW, and re-shown
// frames are never counted. Log line 1 is the build number. The log is
// flushed periodically, not only at exit, so a crashed run is still a
// measurement.
//
// Build number: JakP0-Build 2 (Phase 0 numbering is shared across spikes,
// scope 2.5). Bump BUILD_NUM when this skeleton changes.
//-----------------------------------------------------------------------------
#include <3ds.h>
#include <citro3d.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "vshader_shbin.h"
#if JAK_TERRAIN_SPARSE
#include "terrain_sparse_shbin.h"
#endif
#if JAK_TERRAIN_PACKED_VERTS && JAK_TERRAIN_SPARSE
#include "terrain_sparse_packed_shbin.h"
#endif
#include "skin_opt.h" // Build 10: optimised merc skinning (phase1/merc/skin/)
#include "texcache.h" // Build 15: streaming texture cache (phase1/streaming/)
#include <malloc.h>
#include "gk-level-code.h"
#include "gklite.h" // Build 33 (PROPER-0): gk-lite GOAL kernel + proof section
#include "gmath.h"  // Build 40 (PROPER-3): rung-3 game-math checks
#include "bottomui.h"  // Build 45: shared bottom-screen UI
#include "gk-native-options.h"
#include "gklite_dgo.h" // Build 69: DGO load+link (kernel-defs load externs)
#if defined(JAK_ARENA_HEAP) && JAK_ARENA_HEAP
#include "gk-heap-spans.h"
static gk_heap_spans c_heap_spans; /* what malloc may use, set before it starts */
#endif
#include "witness_jak.h" // Build 69: THE WITNESS client (C side)

// Build 16: THE RE-ISSUE + ROCK VILLAGE GETS ITS PEOPLE. Two payloads.
// (1) The geometry bundles for BOTH shipped levels are re-issued
// with the converter's --split-big-draws fix (Nate approved the
// re-issue Dec 4, 2026; phase1/reissue/): the shipped bundles
// silently wrapped u16 indices in every chunk over 65,536 verts --
// village1 chunk 8 (25,862 of its 79,672 tris corrupt on disk) and
// village2 chunks 4/6/13 (210,252 tris in wrapped chunks). The
// re-issued bundles are census-proven tri-for-tri the intended
// geometry (village1 508,695 tris, village2 590,437, triangle-soup
// equality against the unwrapped originals) with every chunk
// <= 60,000 verts and distinct_indices == vcount throughout. The
// converter now splits by DEFAULT (--no-split-big-draws restores
// the old behaviour; five byte-exact regression gates recorded in
// phase1/reissue/README.md). Bundle file names are unchanged, so
// each run is a clean A/B against its previous build.
// (2) The village2 cast lands (phase1/village2/cast-integration.md):
// setupCharsVillage2(), selected by config cast=village2 -- sage of
// the blue hut, Keira x2 (blue hut + levitator), flutflut, warrior,
// gambler, geologist, the oracle at bind pose, sharkey offshore --
// playing their real janim clips at their retail placements with
// per-character trap treatments measured in the spec. The texcache
// force-off no longer applies to this cast: its merc tex_ids index
// village2's own J3DT, the bundle in the texcache slot (the village1
// cast's ids live in combined.j3dt space and it stays forced off).
// Run 1 of the package is village1 exactly as Build 14 (re-issued
// geometry is the only change); run 2 is village2 with cast.
// Build 15: SECOND LEVEL (village2 / Rock Village) + first texcache
// integration (phase1/streaming/). The level is selected entirely by
// config.txt: data=<geometry bundle>, texbundle=<J3DT bundle>,
// chars=0/1, and a generic orbit camera (camcx/camcz/camr/camey/camly/
// camperiod) that replaces the village1 tour when camr is set.
// texcache=1 routes static-scene texture binds through the streaming
// cache (per-level bundle, on-demand load, LRU under a 16 MiB budget;
// stats in the FINAL log line) instead of the whole-bundle loader;
// chars are forced off in texcache mode (their tex_ids live in
// combined.j3dt space, not the level bundle's -- named in the log).
// Build 17: NATE'S UX RULES (Dec 4, 2026) -- no config swapping, and
// no black-screen loads. (1) SELF-SELECTING LEVELS: the harness scans
// sdmc:/jak3ds/ for the level geometry bundles actually present and
// offers them in a boot-time selector (bottom-screen list, D-Pad +
// A); after a flight, START returns to the selector instead of
// exiting, so both villages (and lavatube / citadel when their
// bundles are on the card) are visitable in ONE launch with zero
// file swapping. config.txt now carries only defaults (repeat,
// bench_seconds, draws); its data=/texbundle=/cast=/cam* keys are
// parsed for compatibility but the selector's choice overrides them.
// (2) LOADING BAR: every load stage reports real work units through
// loadProgress() -- geometry chunks read, textures converted /
// texcache entries installed, characters loaded -- and the top
// screen presents a bar filled by exactly that fraction (presents
// throttled to ~120 ms; the fraction is never animated or faked).
// Design + level table: phase1/build17/selector-and-loading-bar.md.
//
// Lane C skin round 2 (Build 19 convergence): per-character sub-timers in
// the FINAL log (sub_tq/sub_walk/sub_fold/sub_bucket/sub_flush),
// unchanged-pose skin skip (bit-exact), half-rate evaluation for
// background cast (rate_div=2, tradeoff named in skin-round2.md),
// bucket-1 unit-weight asm path (b1_unit, bit-exact), 1-frame clips
// evaluated at frac=0, and a config autofirst=1 test hook for
// unattended emulator smoke runs. Full record:
// phase1/merc/skin-round2.md.
// Build 19 convergence also carries Lane B's Build 18 work:
// LAVATUBE CAST + FRAME-COST ROAD. (1) setupCharsLavatube(): the
// tube's cast lands via a CastEntry table
// (phase1/lavatube/cast-integration.md) -- Keira at the tube
// entrance (assistant-lavatube-start: flip main -> fold OFF +
// feet-centre correction, measured) and the energy-hub set-piece
// (hub at bind pose, base playing its idle with fold OFF, both
// doors at bind pose -- their janim is a one-shot open/close seek
// cycle, not a loop). Mass-instance animated props are measured in
// the spec and named non-placements (future instanced-prop lane).
// (2) SPATIAL-CELL FRUSTUM CULLING for cull-enabled levels (the
// level table's cull flag; lavatube only): indices re-partitioned
// per draw into 100 m XZ grid cells at load; config cull=0/1
// overrides the level default for the A/B; the FINAL log line
// carries cull= + drawn_tris_avg / drawn_draws_avg. Host bench:
// 100 m cells draw 54.1% (phase1/lavatube/culling.md).
// Build 20: VILLAGE2 CAST FIX (phase1/village2/fallback-investigation.md).
// Builds 17+19 dropped warrior/gambler/geologist/sharkey on the
// village2 cast load: loadMercFor() hit an allocation failure partway
// through the cast because village2's residency (27.84 MB geometry +
// 3.11 MB texcache textures, both in linear memory) leaves the
// 32 MiB .3dsx linear heap with less room than the cast's remaining
// ~367 KB of linear buffers (the 4-vert oracle still fitted in the
// scraps; sharkey's 54 KB did not). Three changes, nothing else:
// (1) the .3dsx linear heap is raised 32 -> 48 MiB by the post-build
// patch step (patch_linear_heap.py, wired into the Makefile's all
// target -- the sizes are strong crt0 symbols, so the two header
// words in the built .3dsx are patched and verified instead);
// (2) loadMercFor() logs a merc LOADFAIL line naming the exact
// failing stage, so a recurrence convicts itself in the log;
// (3) loadMercFor()'s failure branches no longer leak the partial
// allocations (idx/draws/layout/pos/sbuf), which previously made
// every character after the first failure even less likely to fit.
// Build 26 (from the Build 25 hardware verdict): three items,
// nothing else moves -- B25's cmdbuf fix (1M words, 6.3% worst
// frame, splits 0) and prefetch v2 (GEOMISS 11.6% strict) are
// PROVEN and untouched, and skinning gets no code change (r3's
// bucket stage awaits village1's cast as its second data set).
// (1) Affinity round 3: B25 proved the RSF mask change LANDED
// in the shipped CIA (exheader byte 0x20E, 0x34 -> 0x3c) yet
// threadCreate(core 1) still returned NULL -- the "mask 1
// confines the process" mechanism is falsified as the whole
// story. B26 logs the kernel's GRANTED mask
// (svcGetProcessAffinityMask) + ideal processor at boot and
// attempts raw svcCreateThread on cores 1 and 2 with Result
// codes, then places the loader on the first core the evidence
// says is grantable; if none is, the loader runs an explicit
// shared-core time-sliced design (sliced reads, re-stated
// budget) instead of B24/B25's silent fallback.
// (2) TEXPROBE moves into the flight renderer: the B25
// boot-stage screen executed perfectly (16/16 census, 1,563
// present frames) and displayed NOTHING -- not even the
// untextured magenta backdrop -- a frame-level presentation
// failure of the first-presenter slot, textures acquitted.
// The same 16 panels now draw as an overlay inside lavatube's
// opening flight frames, whose presentation is hardware-proven
// every build.
// (3) SPIKE phase tags: B25's nine spikes sit on an exact
// 420-frame grid and the three largest carry zero window
// activity. The SPIKE line now carries per-phase timings
// (window service, render+present, the PREVIOUS frame's
// printStats cost and spike-write cost -- both are charged to
// the next frame's interval by the sampling point) plus the
// log stdio buffer's fill position, so the next run attributes
// the periodic spike instead of pattern-matching it.
// Build 27: VIS -- visgroup frustum culling integrated per
// phase1/vis-integration-spec.md. The retail FR3 visgroup
// tables the converter used to discard now ride in a J3DV
// trailer on each geometry bundle (v3 body byte-identical;
// old loaders ignore the trailer). The loader parses the
// trailer on both paths (plain: after the chunk loop; window:
// at tile-open, per-tile segment lists in regular RAM, never
// the arena) and builds per-chunk vruns -- maximal runs of the
// partitioned tri sequence constant in (cell, group) -- in the
// same pass as the cell partition. The render loop evaluates
// every sphere and cell ONCE per frame (hoisted verdict
// arrays) and submits vruns with the draw-state hoist (vruns
// are draw-major; applyDrawState fires only on draw change).
// The village1 tour branch now arms the CPU frustum (only the
// orbit branch did before B27), which is the precondition for
// village1 culling at all. A/B is in-build on the cull=
// pattern: config vis= (-1 level default / 0 / 1); all four
// levels default vis=1 AND cull=1/cell=100, so the four arms
// (0,0) B25 / (1,0) cell-only / (0,1) VIS-only / (1,1) B27
// composition are all reachable by config knobs alone, and
// the FINAL line gains vis=. The citadel bundle changes for a
// second reason: the VIS lane proved the shipped B25 citadel
// bundle is a pre-Build-16 conversion whose 143,048-vert draw
// wraps u16 indices; B27 ships the split conversion (same
// 666,996-tri soup) + trailer. B26's proven set is untouched:
// cmdbuf raise, prefetch v2, affinity probe + placement,
// TEXPROBE-in-level, spike phase tags.
//
// Build 30: three evidence-named items from the B29 hardware
// verdict plus the SELFLOG discriminator. (1) Walk landing is
// SWEPT: an airborne descent that crosses the support height
// under the player mid-frame now lands on it (B29's west-
// channel descent crossed the sampler's own -0.32 support and
// fell 40 m to the respawn; the grounded rule itself was never
// breached). Every landing logs WALK land with its crossing
// delta and which test caught it. (2) Skinning round 3's
// BUCKET stage is out (two hardware data sets flat; the walk
// stage stays) -- SKINOPT_R3_BUCKET=0 in skin_opt.h, the
// round-2 bucket dispatch is the whole story again. (3)
// Streaming proof 1 (phase1/streaming-scope.md SS4): lavatube
// textures go demand-driven behind texstream= (default on for
// the window level, 0 = today's preload bit-for-bit) --
// per-tile demand index, entry preload = entry demand + cast
// set, budget = referenced + cast, queued service in the
// window's pre-frame slot under a 512 KiB/frame cap, and a
// non-blocking bind with TEXMISS counters (the GEOMISS
// discipline: checker + count, never a stall). (4)
// TEXPROBE-SELFLOG: the probe records its own evidence --
// per-panel expected vs destination-readback FNV-1a at upload,
// and a framebuffer sample of the presented panels -- so the
// colour question (class 42, Jak cell) separates converter /
// upload / sampling from the log alone; the photo is a bonus
// now, not a dependency (four runs produced none).
#ifndef JAK_PACKAGE_BUILD
#define JAK_PACKAGE_BUILD 64941
#endif
#define BUILD_NUM JAK_PACKAGE_BUILD
#define TEXPROBE_ENABLE 0 /* B44 canary: backdrop-gap stayed clear; park overlay */

#if defined(JAK_PS2_MENU) && JAK_PS2_MENU
static int screen_vx, screen_vy; /* the menu's "Center screen": see screen_draw_on */
#define CLEAR_COLOR (screen_vx || screen_vy ? 0x000000FFu : 0x203040FFu)
#else
#define CLEAR_COLOR 0x203040FF
#endif

// Build 25 (bug-class: GPU command-buffer exhaustion -- B24's
// killer, hardware-verdict-build5.md Build 24 section; the same
// panic class as Sam Build 17's dump 00000030): the harness ran
// citro3d at C3D_DEFAULT_CMDBUF_SIZE (0x40000 B = 65,536 words of
// GPU commands). B24's enlarged lavatube resident set (40 tiles
// at frame 0, D_load 300 m, horizon 4-8 s) produced more than
// 65,536 words inside a single frame and GPUCMD_AddInternal
// svcBreak-panicked on the draw path (dump 00000031) within ~30
// frames of flight. Sizing: B23 hardware flew lavatube at
// 637->826+ drawn draws/frame and climbing with residency; B24's
// frame-0 set is wider still (~900-1,200 draws). At citro3d's
// per-draw emission (~75-150 words with Jak's texture/TEV/depth
// churn), a worst frame prices at ~90k-180k words. The buffer is
// raised 16x to 4 MiB = 1,048,576 words (~6-12x that worst frame;
// the cmdbuf is one linearAlloc -- 4 MiB against the CIA grant's
// ~83 MB level-entry lfree is 5%). Sam's port runs 262,144 words
// (C3D_Init(0x100000)) with a high-water gauge; Jak takes the
// bigger buffer AND the gauge AND Sam B18's mid-frame split: the
// guard in sceneRender checks the live fill (libctru's public
// gpuCmdBufOffset) per chunk and calls C3D_FrameSplit at 75%
// (786,432 words). One chunk's draws (~<=200 draws, <=~30k words)
// cannot jump the 25% headroom (262,144 words) in a single step,
// so the panic is structurally unreachable; cmdbuf_splits in the
// STAT line proves whether the split ever has to fire.
#define CMDBUF_BYTES       0x400000 // 4 MiB -> 1,048,576 words
#define CMDBUF_WORDS       (CMDBUF_BYTES / 4)
#define CMDBUF_SPLIT_WORDS (CMDBUF_WORDS - CMDBUF_WORDS / 4) // 75%

// Gauge state (defined here, used by printStats/sceneRender/
// flightLoop below): banked segment words for the frame being
// built, window + run high-waters of total per-frame production,
// the largest single segment, and the guard's split count.
static u32 cmdbuf_frame_words = 0;
static u32 cmdbuf_hw_window = 0;
static u32 cmdbuf_hw_run = 0;
static u32 cmdbuf_seg_max = 0;
static u32 cmdbuf_splits = 0;

#define DISPLAY_TRANSFER_FLAGS \
	(GX_TRANSFER_FLIP_VERT(0) | GX_TRANSFER_OUT_TILED(0) | GX_TRANSFER_RAW_COPY(0) | \
	GX_TRANSFER_IN_FORMAT(GX_TRANSFER_FMT_RGBA8) | GX_TRANSFER_OUT_FORMAT(GX_TRANSFER_FMT_RGB8) | \
	GX_TRANSFER_SCALING(GX_TRANSFER_SCALE_NO))

// ---- Batch geometry -------------------------------------------------------
// One batch = one ribbon strip: STRIP_SEGS segments, 2 verts per segment,
// STRIP_SEGS*2 vertices, STRIP_SEGS*2-2 triangles. A tfragment is "a few
// KB of vertex data" (scope 0.3); at 32 bytes/vertex this batch is 448 B,
// the small end of that range -- deliberately draw-call-bound, not
// vertex-bound, because scope unknown R6 (citro3d submission overhead) is
// the one this skeleton exists to measure first.
#define STRIP_SEGS     6
#define VERTS_PER_BATCH (2 * (STRIP_SEGS + 1))
#define TRIS_PER_BATCH  (2 * STRIP_SEGS)
#define MAX_BATCHES     2000
#define DEFAULT_DRAWS   600

typedef struct { float position[3]; float texcoord[2]; float color[3]; } vertex;

static vertex* vbo_data = NULL; // one static buffer, built once at load

// ---- Texture --------------------------------------------------------------
// 64x64 RGBA8 checker, generated procedurally at boot (no assets, nothing
// from any game -- this skeleton ships zero extracted material by design).
// Written directly in the PICA's 8x8-tiled (Morton) layout.
#define TEX_W 64
#define TEX_H 64
static C3D_Tex checker_tex;
static C3D_Tex source_white_tex;
static bool source_white_ready,source_white_draw;

static u32 tileOffset(u32 x, u32 y, u32 w)
{
	u32 i = 0;
	for (u32 j = 0; j < 3; j++)
	{
		i |= ((x >> j) & 1) << (2 * j + 0);
		i |= ((y >> j) & 1) << (2 * j + 1);
	}
	return i + ((x >> 3) + (y >> 3) * (w >> 3)) * 64;
}

static void makeCheckerTexture(void)
{
	if (!C3D_TexInit(&checker_tex, TEX_W, TEX_H, GPU_RGBA8))
		svcBreak(USERBREAK_PANIC);
	u32* data = (u32*)checker_tex.data;
	for (u32 y = 0; y < TEX_H; y++)
		for (u32 x = 0; x < TEX_W; x++)
		{
			bool on = ((x >> 3) + (y >> 3)) & 1;
			// RGBA8 in PICA memory order (A,B,G,R byte order as u32)
			data[tileOffset(x, y, TEX_W)] = on ? 0xFFFFFFFFu : 0xFF2040C0u;
		}
	C3D_TexSetFilter(&checker_tex, GPU_LINEAR, GPU_LINEAR);
	C3D_TexSetWrap(&checker_tex, GPU_REPEAT, GPU_REPEAT);
	C3D_TexFlush(&checker_tex); // Build 34/42: CPU-written, like every upload
}

// ---- Batch construction ---------------------------------------------------
// Ribbons laid out on a ground-plane grid in front of the camera path,
// gentle sine height variation, per-batch colour from a small palette
// (the baked time-of-day vertex colour stand-in). World transforms are
// BAKED into the vertices -- exactly the scope 2.2 static-batching rule
// for tie, and the reason the per-frame CPU cost is submission only.
static const float palette[][3] = {
	{0.95f, 0.80f, 0.45f}, // sand
	{0.45f, 0.75f, 0.40f}, // grass
	{0.55f, 0.60f, 0.85f}, // water-side blue
	{0.85f, 0.55f, 0.40f}, // clay
	{0.70f, 0.70f, 0.65f}, // stone
};

static void buildBatches(void)
{
	vbo_data = (vertex*)linearAlloc(sizeof(vertex) * VERTS_PER_BATCH * MAX_BATCHES);
	if (!vbo_data)
		svcBreak(USERBREAK_PANIC);

	const int cols = 45; // 45 x 45 grid = 2025 slots >= MAX_BATCHES
	for (int b = 0; b < MAX_BATCHES; b++)
	{
		float ox = ((b % cols) - cols / 2) * 1.6f;
		float oz = -4.0f - (b / cols) * 1.6f;
		const float* c = palette[b % 5];
		float shade = 0.75f + 0.25f * ((b * 37) % 10) / 9.0f;
		vertex* v = &vbo_data[b * VERTS_PER_BATCH];
		for (int s = 0; s <= STRIP_SEGS; s++)
		{
			float t = (float)s / STRIP_SEGS;
			float y = 0.35f * sinf(b * 0.7f + t * 4.0f);
			v[2 * s + 0] = (vertex){ { ox,        y,        oz - t * 1.4f }, { t * 3.0f, 0.0f }, { c[0] * shade, c[1] * shade, c[2] * shade } };
			v[2 * s + 1] = (vertex){ { ox + 1.4f, y + 0.1f, oz - t * 1.4f }, { t * 3.0f, 1.0f }, { c[0] * shade, c[1] * shade, c[2] * shade } };
		}
	}
}

// ---- Boot UI (Build 17): loading bar + selector splash ----------------------
// The shader program / render target live here (not in the scene
// section) because the loaders below present progress on the top
// screen WHILE they work: bootGfxInit() runs before any load, and
// loadProgress() presents one frame per throttled update. The flight
// code re-uses the same program and target; sceneInitFlight() only
// (re)applies the flight state (projection lives in `projection`,
// set once in bootGfxInit; the UI passes identity matrices instead
// and never touches it).
static DVLB_s* vshader_dvlb;
static shaderProgram_s program;
static int uLoc_projection, uLoc_modelView;
static C3D_Mtx projection;
static C3D_RenderTarget* boot_target = NULL;
#if defined(JAK_PS2_MENU) && JAK_PS2_MENU
/* "Center screen" moves the whole picture, as it moved the PS2's on the
 * television, with black where it moved away from. The top screen's buffer
 * stands on its side: its x goes up the screen and its y to the left. */
static bool screen_draw_on(C3D_RenderTarget *t)
{
	const bool ok = C3D_FrameDrawOn(t);
	if (t != boot_target) return ok;
	int right, down;
	gk_screen_shift(&right, &down);
	screen_vx = -down;
	screen_vy = -right;
	if (!screen_vx && !screen_vy) return ok;
	const int w = t->frameBuf.width, h = t->frameBuf.height;
	C3D_SetViewport((u32)(screen_vx & 0x3FF), (u32)(screen_vy & 0x3FF), (u32)w, (u32)h);
	C3D_SetScissor(GPU_SCISSOR_NORMAL, (u32)(screen_vx > 0 ? screen_vx : 0), (u32)(screen_vy > 0 ? screen_vy : 0),
	               (u32)(screen_vx < 0 ? w + screen_vx : w), (u32)(screen_vy < 0 ? h + screen_vy : h));
	return ok;
}
#define C3D_FrameDrawOn screen_draw_on
#endif
#if JAK_TERRAIN_SPARSE
static DVLB_s *terrain_sparse_dvlb;
static shaderProgram_s terrain_sparse_program;
static int terrain_sparse_projection=-1, terrain_sparse_view=-1, terrain_sparse_scale=-1;
static bool terrain_sparse_ready;
#if JAK_TERRAIN_PACKED_VERTS
/* 64965: same transform for 20-byte packed Training terrain vertices. */
static DVLB_s *terrain_packed_dvlb;
static shaderProgram_s terrain_packed_program;
static int terrain_packed_projection=-1, terrain_packed_view=-1, terrain_packed_scale=-1,
           terrain_packed_tex=-1, terrain_packed_clr=-1;
static bool terrain_packed_ready;
#endif
static bool terrain_sparse_matrices(const C3D_Mtx *p,const C3D_Mtx *m)
{
    for(unsigned i=0;i<4;i++)
        for(unsigned j=0;j<4;j++)
            if(!isfinite(p->r[i].c[j])||!isfinite(m->r[i].c[j]))return false;
    return m->r[3].x==0.f&&m->r[3].y==0.f&&m->r[3].z==0.f&&m->r[3].w==1.f&&
        p->r[0].x==0.f&&p->r[0].z==0.f&&p->r[0].w==0.f&&p->r[0].y!=0.f&&
        p->r[1].y==0.f&&p->r[1].z==0.f&&p->r[1].w==0.f&&p->r[1].x!=0.f&&
        p->r[2].x==0.f&&p->r[2].y==0.f&&
        p->r[3].x==0.f&&p->r[3].y==0.f&&p->r[3].z==-1.f&&p->r[3].w==0.f;
}
#endif

static FILE* logFile = NULL;

// Build 22 (flush spec, phase1/build22-flush-spec.md SS4): true only
// inside loadLevelData()'s dynamic extent and during
// printStats(final=true) -- see the toggles in main() and
// printStats(). While true, logLine flushes per line so a hard hang
// during a load cannot take the evidence with it (Builds 20/21 both
// froze at exactly 14 x 32768 B, losing the whole citadel cast +
// death window).
static bool log_flush_load = false;

// Build 26: total bytes handed to the log this launch. The
// SPIKE phase tags read (log_bytes_total % 32768) -- the stdio
// buffer is 32 KB (setvbuf at fopen) -- as the buffer's fill
// position. The comment in logLine below ("no SD write happens
// inside the timed loop") was written when a whole bench log
// was ~28 KB; B25's lavatube flight alone wrote ~190 KB of
// STAT blocks, so the buffer DOES roll over in flight, at the
// STAT blocks' byte rate -- and B25's spikes sit on a
// 420-frame grid suspiciously close to that rollover cadence.
// This counter lets a spike name a stdio flush (or acquit it).
static u64 log_bytes_total = 0;

// ---- Build 28: log writer thread (the stats-print fix) --------------
// Convicted in B26, confirmed in B27 at both magnitudes: printStats'
// own SD write lands in the FOLLOWING frame's interval -- every
// routine grid spike carries stats_fired=1 with ph_stats_prev ~= the
// spike's excess (46-57 ms), and the two outsized events (frames
// 810/2040, ~750 ms) are the same mechanism at flush weight. The
// write itself is stdio's 32 KB buffer rolling over inside
// printStats' fputs sequence: a physical FatFs write, on the render
// thread, at whatever frame the buffer happens to fill.
//
// Build 28 moves EVERY flight-regime SD write off the frame path:
// logLine() copies the line into a 64 KiB ring and returns; a
// writer thread on the loader's core (core 2, B26's grant) drains
// the ring to the card continuously. The render thread performs no
// stdio and no SD write for log output in flight at all -- its
// whole cost is strlen + a memcpy under a lock held for the copy.
//
// Flush policy vs class 67 (a crash must not lose the record):
//   * Flight: the writer drains on a 2 ms poll and fflushes after
//     every batch, so the worst-case loss on a hard crash is the
//     ring residue -- under a second of lines at flight logging
//     rates, strictly less than B27's up-to-32 KB stdio tail. The
//     explicit evidence points (FRAME brackets, SPIKE, TEXPROBE)
//     keep their B22 "on the card NOW" semantics via logFlush(),
//     which waits (bounded, 1 s) for the writer to drain past the
//     caller's byte count before flushing.
//   * Load / FINAL (log_flush_load): unchanged B22 discipline --
//     the line is on the card before logLine returns. One ordering
//     guard is new: a direct line first waits for everything the
//     ring took before it, so a FINAL can never overtake its own
//     flight's STAT lines in the file.
//   * Exit: logWriterStop() drains the ring empty and joins the
//     writer BEFORE the TEARDOWN/EXIT sequence, which then runs
//     exactly as B27's (direct, flushed per line; EXIT clean is
//     still the last bytes before fclose).
//   * Overflow: a full ring drops WHOLE lines (never torn), counts
//     the bytes, and the writer reports the loss in-band on its
//     next batch and again at stop. At flight rates (~2.5 KB per
//     STAT window) the ring holds ~25 STAT blocks; a drop means
//     the writer was wedged for seconds, which the report names.
//   * Fallback: no grantable core or a failed threadCreate leaves
//     the writer off and every path degrades to B27's buffered
//     stdio exactly (now under the file lock -- B27's render and
//     loader threads fputs'ed concurrently, unlocked; the ring
//     design needs the lock anyway, so the race goes too).
// Two locks, never held together: log_ring_lock guards the ring
// and its counters (held for a memcpy); log_file_lock guards
// logFile (held for one write batch). Producers never wait on an
// SD write except at the deliberate logFlush/direct points above.
static LightLock log_ring_lock;
static LightLock log_file_lock;
#define LOG_RING_SIZE 65536 // power of two
static char log_ring[LOG_RING_SIZE];
static u64 log_ring_in = 0;      // bytes pushed to the ring
static u64 log_ring_out = 0;     // bytes written AND flushed by the writer
static u64 log_ring_dropped = 0; // whole-line drops on a full ring
static u64 log_sync_timeouts = 0;
static Thread log_writer_thread = NULL;
static volatile bool log_writer_active = false;
static volatile bool log_writer_stop = false;

// Wait until the writer has written+flushed at least `target`
// ring bytes. Bounded at ~1 s of system ticks (268123480 Hz; the
// TICKS_PER_MS define lives further down the file): a wedged
// writer must never hang a load or an evidence point with it.
//
// Build 32 (the B31 load-time conviction): `target` is ALWAYS a
// ring-byte count (a snapshot of log_ring_in). The B28 code
// passed log_bytes_total-derived targets -- but log_bytes_total
// counts direct-written load-regime bytes too, while
// log_ring_out advances only over ring bytes, so after the first
// direct load line the target was permanently unreachable and
// EVERY load line (and every logFlush) burned the full 1.000 s
// bounded wait: 2,534 timeouts in B31's session, ~39.4 min of
// load screens that were pure log tax. The invariant from here:
// sync targets live in ring space only; direct-written bytes are
// never part of a target (a direct line syncs on the ring bytes
// pushed BEFORE it, which is all its ordering guard ever needed),
// so every target is reachable by construction and
// sync_timeouts = 0 is a regression counter, not weather.
static bool logSyncBytes(u64 target)
{
	if (!log_writer_active)
		return true;
	u64 t0 = svcGetSystemTick();
	while (log_ring_out < target)
	{
		if (svcGetSystemTick() - t0 > 268123480ULL)
		{
			log_sync_timeouts++;
			return false;
		}
		svcSleepThread(1000000); // 1 ms
	}
	return true;
}

// Build 40: PROPER evidence accounting. Every check the proof
// expects must REPORT (a line with its prefix and a verdict); a
// check whose line never appears counts as a failure -- B39's
// summary said ALL-PASS while the soak's lines were missing.
static bool log_lossless = false;
static u32 log_lossless_waits = 0;
static bool proper_track = false;
typedef struct { const char* prefix; int want; int got; } ProperExpect;
static ProperExpect proper_expect[] = {
	{ "PROPER alloc ", 4, 0 },
	{ "PROPER statics ", 2, 0 },
	{ "PROPER format ", 1, 0 },
	{ "PROPER new ", 2, 0 },
	{ "PROPER rung1 summary", 1, 0 },
	{ "PROPER math ", 11, 0 },
	{ "PROPER proc ", 9, 0 },
	{ "PROPER2 statics rec2", 1, 0 },
	{ "PROPER2 format-tilde ", 2, 0 },
	{ "PROPER2 catch-form", 2, 0 },
	{ "PROPER2 soak wave=", 3, 0 },
	{ "PROPER2 soak common-heap", 1, 0 },
	{ "PROPER2 soak timing", 1, 0 },
	{ "PROPER2 rung2 summary", 1, 0 },
	{ "PROPER3 gmath ", PROPER3_GMATH_CHECKS, 0 },
	{ "PROPER3 rung3 summary", 1, 0 },
	{ "PROPER5 g5 ", 2, 0 },
};
#define PROPER_EXPECT_N (int)(sizeof(proper_expect) / sizeof(proper_expect[0]))
static int proper_fail_lines = 0;
static void properTrackLine(const char* s)
{
	for (int i = 0; i < PROPER_EXPECT_N; i++)
		if (strncmp(s, proper_expect[i].prefix, strlen(proper_expect[i].prefix)) == 0)
		{
			if (strstr(s, "verdict="))
				proper_expect[i].got++;
			break;
		}
	if (strncmp(s, "PROPER", 6) == 0 && strstr(s, "verdict=FAIL"))
		proper_fail_lines++;
}

static void logLine(const char* s)
{
	if (!logFile)
		return;
	size_t len = strlen(s);
	log_bytes_total += len; // Build 26: SPIKE logbuf tag
	if (proper_track)
		properTrackLine(s);
	if (log_flush_load)
	{
		// Load / FINAL regime: Build 22 flush-per-line, unchanged
		// semantics, plus the Build 28 ordering guard above.
		// Build 32: the guard's target is the ring-byte total
		// (log_ring_in) -- everything the ring took before this
		// line -- NOT log_bytes_total (see logSyncBytes: the
		// total-space target was unreachable and cost 1 s/line).
		if (log_writer_active)
			logSyncBytes(log_ring_in);
		LightLock_Lock(&log_file_lock);
		fputs(s, logFile);
		fflush(logFile);
		LightLock_Unlock(&log_file_lock);
		return;
	}
	if (log_writer_active)
	{
		// Flight regime, Build 28: ring push and return. No stdio,
		// no SD, no flush on this thread, ever.
		LightLock_Lock(&log_ring_lock);
		// Build 40: lossless regime (the PROPER proof): wait for the
		// core-2 writer to make room instead of dropping. B39's soak
		// lost 170 KB here, including every soak verdict line.
		while (log_lossless && len <= LOG_RING_SIZE &&
		       (log_ring_in - log_ring_out) + (u64)len > LOG_RING_SIZE)
		{
			LightLock_Unlock(&log_ring_lock);
			log_lossless_waits++;
			svcSleepThread(1000000LL);
			LightLock_Lock(&log_ring_lock);
		}
		if ((log_ring_in - log_ring_out) + (u64)len <= LOG_RING_SIZE)
		{
			u32 off = (u32)(log_ring_in & (LOG_RING_SIZE - 1));
			u32 first = LOG_RING_SIZE - off;
			if ((u64)first > (u64)len)
				first = (u32)len;
			memcpy(log_ring + off, s, first);
			if ((u64)len > (u64)first)
				memcpy(log_ring, s + first, len - first);
			log_ring_in += len;
		}
		else
			log_ring_dropped += len;
		LightLock_Unlock(&log_ring_lock);
		return;
	}
	// Writer inactive: Build 27 buffered stdio, under the lock.
	LightLock_Lock(&log_file_lock);
	fputs(s, logFile);
	LightLock_Unlock(&log_file_lock);
}

// Build 28: replaces the flight loop's raw fflush(logFile) calls
// (FRAME brackets, SPIKE, TEXPROBE, window drain). Waits for the
// writer to put every byte handed in so far onto the card, then
// flushes stdio -- the B22 evidence semantics, through the writer.
// With the writer inactive it is exactly B27's fflush.
static void logFlush(void)
{
	if (!logFile)
		return;
	if (log_writer_active)
		logSyncBytes(log_ring_in); // Build 32: ring-space target
		                           // (was log_bytes_total -- the
		                           // same unreachable-target bug)
	LightLock_Lock(&log_file_lock);
	fflush(logFile);
	LightLock_Unlock(&log_file_lock);
}

// Build 22 (F-2): the Characters progress stage counts SUCCESSES,
// not attempts. All four setupChars*() load strictly in index
// order, so successes among the first `attempts` chars is exact.
// Defined after chars[] (Char section); declared here for
// loadProgress().
static int castLoadedSoFar(int attempts);

// Build 22 (I-2): largest allocatable linear block, by halving
// probe -- try linearAlloc at lfree, lfree/2, lfree/4, ... and
// free each success; the first success is lmax (within 2x of the
// true largest block). Called only on failure paths (once per
// LOADFAIL), never per frame.
static u32 linearLargestBlock(void)
{
	u32 lfree = linearSpaceFree();
	for (u32 size = lfree; size >= 4096; size >>= 1)
	{
		void* p = linearAlloc(size);
		if (p)
		{
			linearFree(p);
			return size;
		}
	}
	return 0;
}

// Build 22 (I-3): bottom-framebuffer canary. The bottom FB lives
// in the SAME linear pool as geometry/textures/cast
// (gfxInitDefault passes vrambuffers=false), so pool exhaustion
// is the prime suspect for the citadel rainbow static. Checksum
// of console rows 0-5 (memory rows; the console owns them and
// nothing in a load should rewrite them) at each stage boundary:
// the first stage whose sum moves names the stomping stage.
static u32 fbChecksumBottom(void)
{
	u16 w = 0, h = 0;
	u8* fb = gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, &w, &h);
	if (!fb || w == 0)
		return 0;
	u32 sum = 0;
	const u32 row_bytes = (u32)w * 3; // GSP_BGR8_OES
	for (u32 r = 0; r < 6; r++)
		for (u32 i = 0; i < row_bytes; i++)
			sum += fb[r * row_bytes + i];
	return sum;
}

// Build 22 (I-2 + I-3): stage-boundary probe pair, logged at each
// load stage boundary in loadLevelData().
static void stageProbe(const char* stage)
{
	char buf[160];
	snprintf(buf, sizeof(buf), "STAGE %s done lfree=%lu vfree=%lu\n",
		stage, (unsigned long)linearSpaceFree(),
		(unsigned long)vramSpaceFree());
	logLine(buf);
	snprintf(buf, sizeof(buf), "FBCK %s sum=%lu\n",
		stage, (unsigned long)fbChecksumBottom());
	logLine(buf);
}

// UI quads: vertex-colour only (TEV stage 0 = REPLACE primary colour
// while the UI owns the screen; sceneInitFlight restores MODULATE).
// Coordinates are built directly in NDC: x = px/200-1, y = 1-py/120
// for a 400x240 top screen.
#define UI_MAX_VERTS 96
static vertex* ui_vbo = NULL;
static int ui_vcount = 0;

static void uiQuad(float px0, float py0, float px1, float py1,
	float r, float g, float b)
{
	if (ui_vcount + 6 > UI_MAX_VERTS)
		return;
	float x0 = px0 / 200.0f - 1.0f, x1 = px1 / 200.0f - 1.0f;
	float y0 = 1.0f - py0 / 120.0f, y1 = 1.0f - py1 / 120.0f;
	const float tri[6][2] = {
		{ x0, y0 }, { x1, y0 }, { x0, y1 },
		{ x1, y0 }, { x1, y1 }, { x0, y1 },
	};
	for (int i = 0; i < 6; i++)
	{
		vertex* v = &ui_vbo[ui_vcount++];
		v->position[0] = tri[i][0]; v->position[1] = tri[i][1]; v->position[2] = 0.0f;
		v->texcoord[0] = 0.0f; v->texcoord[1] = 0.0f;
		v->color[0] = r; v->color[1] = g; v->color[2] = b;
	}
}

// Present one UI frame. frac in [0,1] fills the bar by exactly that
// fraction; frac < 0 draws the selector's indeterminate pulse (a
// block sweeping the track -- a menu idle, never presented as load
// progress). The bar geometry: panel centred, track 280x26 px.
static void uiPresent(float frac, float pulse_t)
{
	if (!boot_target || !ui_vbo)
		return;
	ui_vcount = 0;
	// Panel.
	uiQuad(40, 62, 360, 178, 0.10f, 0.13f, 0.18f);
	uiQuad(40, 62, 360, 66, 0.85f, 0.75f, 0.45f); // top rule, Jak gold
	// Bar track + border.
	uiQuad(60, 108, 340, 134, 0.55f, 0.58f, 0.62f);
	uiQuad(62, 110, 338, 132, 0.05f, 0.06f, 0.08f);
	if (frac >= 0.0f)
	{
		if (frac > 1.0f) frac = 1.0f;
		if (frac > 0.0f)
			uiQuad(62, 110, 62 + 276.0f * frac, 132, 0.30f, 0.75f, 0.35f);
		// Coarse blocks under the bar: 20 cells, filled by fraction.
		for (int i = 0; i < 20; i++)
		{
			float c = (frac >= (i + 1) / 20.0f) ? 0.85f : 0.22f;
			uiQuad(62 + i * 13.8f, 142, 62 + (i + 1) * 13.8f - 3.0f, 152,
				c, c * 0.88f, c * 0.55f);
		}
	}
	else
	{
		float p = pulse_t - floorf(pulse_t); // 0..1 sweep
		float bx = 62 + p * (276 - 46);
		uiQuad(bx, 110, bx + 46, 132, 0.30f, 0.75f, 0.35f);
	}

	C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
	C3D_RenderTargetClear(boot_target, C3D_CLEAR_ALL, 0x0B0E14FF, 0);
	C3D_FrameDrawOn(boot_target);
	{
		C3D_Mtx identity;
		Mtx_Identity(&identity);
		C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uLoc_projection, &identity);
		C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uLoc_modelView, &identity);
		C3D_TexEnv* env = C3D_GetTexEnv(0);
		C3D_TexEnvInit(env);
		C3D_TexEnvSrc(env, C3D_Both, GPU_PRIMARY_COLOR, 0, 0);
		C3D_TexEnvFunc(env, C3D_Both, GPU_REPLACE);
		C3D_DepthTest(false, GPU_ALWAYS, GPU_WRITE_COLOR);
		C3D_AlphaTest(false, GPU_ALWAYS, 0);
		C3D_BufInfo* bufInfo = C3D_GetBufInfo();
		BufInfo_Init(bufInfo);
		BufInfo_Add(bufInfo, ui_vbo, sizeof(vertex), 3, 0x210);
		if (ui_vcount > 0)
			C3D_DrawArrays(GPU_TRIANGLES, 0, ui_vcount);
	}
	C3D_FrameEnd(0);
}

// The one progress entry point every load stage reports through.
// done/total are REAL work units (chunks read, textures converted,
// texcache entries processed, characters loaded). Presents are
// throttled to ~120 ms (plus the first and final update of a stage)
// so the bar never becomes the load's bottleneck; the fraction shown
// is always done/total of work actually completed. Stage changes
// reset the throttle so each stage's 0% and 100% are both shown.
static bool source_hot_scene_load;
static u64 prog_last_tick = 0;
static char prog_last_stage[32] = "";
static void loadProgress(const char* stage, u32 done, u32 total)
{
	if (total == 0)
		return;
	JakWitnessLoadProgress(stage, done, total); // Build 69 (Witness 5.2): every load stage rides the witness
	if(source_hot_scene_load)return; /* Keep the already-presented game frame at seamless borders. */
#if defined(JAK_NO_LOADING_BAR) && JAK_NO_LOADING_BAR
	/* Stand-in #2: the PS2 game has no such screen. The bar and its
	 * bottom-screen panel are never drawn; the load is still logged. */
	{
		char lb[96];
		snprintf(lb, sizeof(lb), "LOADPROGRESS %s %lu/%lu (no bar)\n", stage, (unsigned long)done,
		         (unsigned long)total);
		logLine(lb);
		return;
	}
#endif
	// Build 22 (F-2): callers pass ATTEMPTS for the Characters
	// stage; the bar and the log count SUCCESSES (Build 21's photo
	// read "Characters 14/14" over a cast the pool arithmetic says
	// mostly failed). raw_done==total still forces the stage's
	// final emit even when the last attempt failed.
	u32 raw_done = done;
	if (strcmp(stage, "Characters") == 0)
		done = (u32)castLoadedSoFar((int)raw_done);
	bool new_stage = strcmp(stage, prog_last_stage) != 0;
	u64 now = svcGetSystemTick();
	double since_ms = (now - prog_last_tick) / 268123.480;
	if (!new_stage && done != 0 && done != total && raw_done != total && since_ms < 120.0)
		return;
	prog_last_tick = now;
	strncpy(prog_last_stage, stage, sizeof(prog_last_stage) - 1);
	prog_last_stage[sizeof(prog_last_stage) - 1] = 0;

	float frac = (float)done / (float)total;
	{
		char v0[20], v1[20], v2[20];
		snprintf(v0, sizeof(v0), "%lu/%lu", (unsigned long)done, (unsigned long)total);
		v1[0] = v2[0] = 0;
		bottomUiSetHeadline("LOADING", "Loading level", stage);
		bottomUiSetLoad(frac, "STAGE", v0, "", "", "", "");
		bottomUiSetStatus(stage);
		bottomUiPresent();
	}
	uiPresent(frac, 0.0f);
	char buf[96];
	snprintf(buf, sizeof(buf), "LOADPROGRESS %s %lu/%lu\n", stage,
		(unsigned long)done, (unsigned long)total);
	logLine(buf);
}

// texcache preload adapter (Lane B API, texcache.h): ctx is unused,
// the cache reports (entries processed, bundle count).
static void tcProgressCb(void* ctx, u32 done, u32 total)
{
	(void)ctx;
	loadProgress("Textures", done, total);
}

// Early graphics setup: shader program, attribute layout, projection
// and the render target must exist BEFORE the first load so the
// loading bar can present. far900 picks the real-scene far plane
// (900 m) when any real level is on the card, else the synthetic
// scene's 200 m. Called once; sceneInitFlight() re-applies the
// per-flight state on top of this.
#if JAK_BG3
static void bg3_gfx_init(void);
#endif
#if JAK_MERC
static void merc_gfx_init(void);
#endif
#if JAK_GENERIC
static void generic_gfx_init(void);
#endif
#if JAK_SPRITE
static void sprite_gfx_init(void);
#endif
#if JAK_SKY
static void sky_gfx_init(void);
#endif
#if JAK_SHADOW
static void shadow_gfx_init(void);
#endif
#if JAK_OCEAN
static void ocean_gfx_init(void);
#endif
static void bootGfxInit(bool far900)
{
#if JAK_BG3
    bg3_gfx_init();
#endif
#if JAK_MERC
    merc_gfx_init();
#endif
#if JAK_GENERIC
    generic_gfx_init();
#endif
#if JAK_SPRITE
    sprite_gfx_init();
#endif
#if JAK_SKY
    sky_gfx_init();
#endif
#if JAK_SHADOW
    shadow_gfx_init();
#endif
#if JAK_OCEAN
    ocean_gfx_init();
#endif
#if JAK_TERRAIN_SPARSE
    terrain_sparse_dvlb=DVLB_ParseFile((u32*)terrain_sparse_shbin,terrain_sparse_shbin_size);
    if(terrain_sparse_dvlb){
        shaderProgramInit(&terrain_sparse_program);
        shaderProgramSetVsh(&terrain_sparse_program,&terrain_sparse_dvlb->DVLE[0]);
        shaderInstance_s *vs=terrain_sparse_program.vertexShader;
        if(vs){
            terrain_sparse_projection=shaderInstanceGetUniformLocation(vs,"projection");
            terrain_sparse_view=shaderInstanceGetUniformLocation(vs,"modelView");
            terrain_sparse_scale=shaderInstanceGetUniformLocation(vs,"sparseScale");
            terrain_sparse_ready=terrain_sparse_projection>=0&&terrain_sparse_view>=0&&terrain_sparse_scale>=0;
        }
    }
#if JAK_TERRAIN_PACKED_VERTS
    terrain_packed_dvlb=DVLB_ParseFile((u32*)terrain_sparse_packed_shbin,terrain_sparse_packed_shbin_size);
    if(terrain_packed_dvlb){
        shaderProgramInit(&terrain_packed_program);
        shaderProgramSetVsh(&terrain_packed_program,&terrain_packed_dvlb->DVLE[0]);
        shaderInstance_s *pv=terrain_packed_program.vertexShader;
        if(pv){
            terrain_packed_projection=shaderInstanceGetUniformLocation(pv,"projection");
            terrain_packed_view=shaderInstanceGetUniformLocation(pv,"modelView");
            terrain_packed_scale=shaderInstanceGetUniformLocation(pv,"sparseScale");
            terrain_packed_tex=shaderInstanceGetUniformLocation(pv,"texScale");
            terrain_packed_clr=shaderInstanceGetUniformLocation(pv,"clrScale");
            terrain_packed_ready=terrain_sparse_ready&&terrain_packed_projection>=0&&
                terrain_packed_view>=0&&terrain_packed_scale>=0&&
                terrain_packed_tex>=0&&terrain_packed_clr>=0;
        }
    }
#endif
#endif
	vshader_dvlb = DVLB_ParseFile((u32*)vshader_shbin, vshader_shbin_size);
	shaderProgramInit(&program);
	shaderProgramSetVsh(&program, &vshader_dvlb->DVLE[0]);
	C3D_BindProgram(&program);

	uLoc_projection = shaderInstanceGetUniformLocation(program.vertexShader, "projection");
	uLoc_modelView  = shaderInstanceGetUniformLocation(program.vertexShader, "modelView");

	C3D_AttrInfo* attrInfo = C3D_GetAttrInfo();
	AttrInfo_Init(attrInfo);
	AttrInfo_AddLoader(attrInfo, 0, GPU_FLOAT, 3); // v0=position
	AttrInfo_AddLoader(attrInfo, 1, GPU_FLOAT, 2); // v1=texcoord
	AttrInfo_AddLoader(attrInfo, 2, GPU_FLOAT, 3); // v2=colour

	// Mono 400x240, scope 2: the pass bar is 60 fps MONO.
	// Real mode needs the far plane past the village diagonal (~475 m).
	Mtx_PerspTilt(&projection, C3D_AngleFromDegrees(60.0f), C3D_AspectRatioTop, 0.5f,
		far900 ? 900.0f : 200.0f, false);

#if JAK_NATIVE_D24
	/* Same 24 depth bits and same RGBA target; Jak does not enable stencil. */
	boot_target=C3D_RenderTargetCreate(240,400,GPU_RB_RGBA8,GPU_RB_DEPTH24);
	if(!boot_target)
#endif
		boot_target = C3D_RenderTargetCreate(240, 400, GPU_RB_RGBA8, GPU_RB_DEPTH24_STENCIL8);
	C3D_RenderTargetSetOutput(boot_target, GFX_TOP, GFX_LEFT, DISPLAY_TRANSFER_FLAGS);

	ui_vbo = (vertex*)linearAlloc(sizeof(vertex) * UI_MAX_VERTS);
}

// ---- Real data (J3DL v3 bundles from the Phase 1 converter) ----------------
// One chunk = one vertex buffer (<=60k verts, 16-bit indices) plus the
// StripDraw ranges that live in it. Vertices use the same layout as the
// synthetic `vertex` struct: position[3], texcoord[2], color[3] (32 B).
// v3 draws add a flags word decoded from the upstream DrawMode:
//   bit0 alpha blend on, bit1 depth write off, bit2 alpha-test GEQUAL,
//   bits 8-15 alpha-test reference value.
// The v3 header also carries a texture section (count, then per-texture
// records + tiled mip data). Build 4 bundles ship with zero textures:
// the texture bundle is the sibling lane's format (phase1/textures/
// TEXTURE-SPEC.md) and will be consumed through bindDrawTexture() when
// it lands; the loader skips any texture section present so a combined
// bundle still loads.
typedef struct { u32 index_start; u32 index_count; s32 tex_id; u32 flags; } j3d_draw;
// Build 18: one spatial cell of a chunk -- a contiguous run of one
// draw's indices (in the chunk's re-partitioned index buffer) whose
// triangles' centroids share one XZ grid cell, with the tight AABB
// of those triangles. tex/state come from draws[draw].
typedef struct {
	u32 draw;           // parent draw index (texture + flags)
	u32 index_start;    // into the chunk's (re-partitioned) indices
	u32 index_count;
	float bmin[3], bmax[3];
} j3d_cell;
// Build 27 (VIS): J3DV trailer records (spec SS1) -- a visgroup's
// bounding sphere (bench-exact: a visible verdict is conservative,
// nothing inside is ever culled) and one segment: a maximal run of
// one draw's indices, in FILE order, whose triangles belong to one
// visgroup. Draws with no segments are shrub (no visgroups in the
// retail data) and are VIS-ungated by definition.
typedef struct { float c[3]; float r; } j3d_sphere;              // 16 B
typedef struct { u32 draw, index_start, index_count, sphere; } j3d_seg; // 16 B
// One vrun: a maximal run of a chunk's PARTITIONED tri sequence
// constant in (cell, group) -- the composition's submission unit.
// draw is cells[cell].draw (looked up, not stored; spec SS2).
typedef struct {
	u32 cell;
	s32 sphere;         // -1 = ungated (shrub): passes the group gate
	u32 index_start;    // into the chunk's (re-partitioned) indices
	u32 index_count;
} j3d_vrun;                                                       // 16 B
typedef struct {
	vertex* verts;      // linear memory
	u16* indices;       // linear memory
	j3d_draw* draws;    // regular memory
	u32 vcount, icount, dcount;
	j3d_cell* cells;    // regular memory, NULL unless partitioned
	u32 cell_count;
	// Build 27 (VIS), all regular memory, NULL/0 without a trailer:
	j3d_seg* segs;      // this chunk's segments (file order). On the
	                    // window path this ALIASES win_tile.segs
	                    // (tile-owned; freed by geoWindowClose).
	u32 seg_count;
	u32* seg_first;     // per draw: first segment index (0xFFFFFFFF
	u32* seg_nseg;      //   = none) / segment count (VIS-only arm)
	j3d_vrun* vruns;    // built with the partition when VIS is on
	u32 vrun_count;
	u8* cell_vis;       // per-frame hoisted cell verdicts (composition)
	bool resident;      // residency lane: false = window tile not
	                    // currently installed (verts/indices NULL);
	                    // always true on the non-window load path
} j3d_chunk;

// Lavatube residency lane (phase1/lavatube-residency-design.md):
// MAX_CHUNKS 40 -> 128 -- a loader constant, not a format field;
// the re-tiled lavatube bundle carries 71+ tile-chunks.
#define MAX_CHUNKS 128
static j3d_chunk chunks[MAX_CHUNKS];
static int num_chunks = 0;
#if JAK_TERRAIN_PACKED_VERTS && JAK_TERRAIN_SPARSE
/* 64965: optional GPU-only copy of a native Training terrain chunk, 20 bytes
 * a vertex instead of 32: float position, s16 texture coordinate scaled by
 * packed_uv_scale, u8 colour (byte/255). Built only when every vertex of the
 * chunk round-trips exactly; the float array stays for every CPU reader. */
typedef struct { float position[3]; s16 texcoord[2]; u8 color[3]; u8 pad; } packed_vertex;
_Static_assert(sizeof(packed_vertex)==20,"packed terrain vertex is 20 bytes");
static packed_vertex *packed_verts[MAX_CHUNKS];
static float packed_uv_scale[MAX_CHUNKS];
static void packed_verts_release(void)
{
    for(int c=0;c<MAX_CHUNKS;++c){
        if(packed_verts[c])linearFree(packed_verts[c]);
        packed_verts[c]=NULL;
        packed_uv_scale[c]=0.f;
    }
}
#endif

// Build 27 (VIS): per-level trailer state. vis_spheres is the
// level's sphere table (one global array, spec SS2); vis_sphere_vis
// is the per-frame verdict array the render loop fills once per
// frame. vis_has is per-LEVEL: set by whichever load path parsed a
// valid trailer, cleared by unloadLevel. RAM accounting (spec
// SS2): spheres 16 B x N + segments 16 B x total + vruns 16 B x
// total + 8 B x draws of segment index -- worst level (lavatube)
// ~0.72 MB of regular heap, no VRAM, no arena.
static j3d_sphere* vis_spheres = NULL;
static u32 vis_nspheres = 0;
static u8* vis_sphere_vis = NULL;
static bool vis_has = false;
static u32 vis_total_segs = 0, vis_total_vruns = 0;
// Build 28: frame-time vrun coalescing counters (composition arm
// only): vruns that passed both gates vs the submissions they
// merged into. Reset per level visit in unloadLevel; reported by
// printStats' COALESCE line.
static u64 coal_vruns_in = 0, coal_subs_out = 0;
static u32 real_total_draws = 0, real_total_tris = 0, real_total_verts = 0;
static u32 bundle_textures = 0;
static bool real_mode = false;
static char cfg_data[64] = "village1-full-geo0.bin";
static int cfg_repeat = 1;

// Build 18: spatial-cell culling knobs. cfg_cull is the config.txt
// override (-1 = use the level table's default); applyLevel()
// resolves cfg_cull_active and cfg_cell_size before loadRealData().
static int cfg_cull = -1;
static bool cfg_cull_active = false;
static float cfg_cell_size = 0.0f;

// Build 27: VIS knob on the same pattern. cfg_vis is the
// config.txt override (-1 = level table default); applyLevel()
// resolves cfg_vis_active. VIS additionally requires the level's
// bundle to have carried a valid J3DV trailer (vis_has).
static int cfg_vis = -1;
static bool cfg_vis_active = false;

// Build 30 (streaming proof 1, phase1/streaming-scope.md SS3-SS4):
// texstream is the texture-policy knob on the cull=/vis= pattern
// (-1 = level default, 0 = preload, 1 = stream). The level
// default is stream ON for the window level (lavatube -- the
// only tile-keyed level, hence the only one a demand index can
// key off) and preload everywhere else; texstream=0 forces
// today's preload behaviour bit-for-bit on any level, which is
// the in-build A/B arm. texstream_on is the resolved per-visit
// state (set in loadLevelData, cleared in unloadLevel); the
// TEXMISS counters are the GEOMISS discipline applied to
// textures (checker + count, never a stall), and the byte
// totals are the card's streaming reads.
static int cfg_texstream = -1;
static bool texstream_on = false;
static u64 texmiss_draws = 0, texmiss_frames = 0;
static bool texmiss_this_frame = false;
static u64 tex_service_bytes = 0; // installs by the frame service
static u32 texstream_entry_bytes = 0;    // entry-demand preload
static u32 texstream_referenced_bytes = 0; // whole-level demand union
static u32 texstream_cast_bytes = 0;     // cast-set preload

// ============================================================================
// Build 31 -- Nate's trio (B30 verdict's closing section):
//   Lane 1 PROPER COLOURS: the texmip= level-0 clamp A/B (the B30
//     discriminator: converter 16/16 clean, upload readback 16/16
//     clean, so the fault lives between the uploaded bytes and the
//     presented frame -- mip chain vs base-level ETC1/TEV). The
//     clamp writes C3D_Tex.maxLevel = 0 (the lodParam field
//     citro3d re-writes at every bind, so it is live on resident
//     textures) and restores the recorded original on the other
//     arm. Y toggles it in-session in both loops; the probe runs
//     BOTH arms inside one overlay visit (see the TEXPROBE
//     section), so one card answers the discriminator.
//   Lane 2 MORE TEXTURES: village streaming ("vstream") -- the
//     lavatube window discipline (scan, entry-demand-first
//     install, capped sliced installs, miss counters, never a
//     stall) applied to village1's legacy path, geometry AND
//     textures, plus per-stage wall-clock load timers for every
//     level (B30's instrumentation gap: the village load had no
//     total). vstream=0 = B30's preload bit-for-bit (the A/B arm).
//   Lane 3 MORE CULLING: LOD per-tree swap with hysteresis,
//     riding the vstream slot discipline on village1 and the
//     preload path on citadel (data permitting). PVS stays
//     parked (named in the vis-lod scope, not scheduled).
// All three knobs follow the cull=/vis=/texstream= pattern:
// -1 = level default, 0 = off (B30 behaviour), 1 = on.
// ============================================================================
static int cfg_texmip = -1;   // 0 = force level-0 sampling
static int cfg_vstream = -1;  // village1 default on
static int cfg_lod = -1;      // default on where data validates
static bool texmip_clamp = false; // resolved arm, live state
static void texmipApply(bool clamp); // defined at the texture section
static void texmipNoteTex(C3D_Tex* tex, bool has_mips, unsigned char* orig_slot);

// vstream + LOD state (defined in the Build 31 section below;
// the load/bind/loops reach it through these declarations).
static bool vstream_on = false;
static bool lod_on = false;
static bool vsLoadScan(void);            // loadRealData's vstream arm
static bool vsLoadTextures(void);        // loadTextureBundle's arm
static void vsServiceFrame(float focus_x, float focus_z);
static void vsUnload(void);
static bool lodAttachPreload(void);      // citadel arm (post-geometry)
static void lodServiceFrame(float focus_x, float focus_z);

// Camera eye of the most recent rendered frame (sceneRender
// records it); the pre-frame services aim with last frame's eye,
// the window path's own discipline.
static float cam_eye_x = 0.0f, cam_eye_y = 0.0f, cam_eye_z = 0.0f;
static bool cam_eye_valid = false;
// The visit's shape, known before loadLevelData runs (main's
// selector flow sets it): walk visits enter at the walk spawn,
// flight visits at the village centre (see vsLoadScan).
static bool visit_walk = false;
static char cur_level_id[32] = "";

// Residency lane knobs (design SS5): cfg_window is the config.txt
// override (-1 = level table); cfg_window_active is resolved by
// applyLevel(); cfg_far_clamp is the orbit-mode far-plane clamp in
// metres (0 = unclamped 900). fr_far is the live far plane the
// cell test and the window visibility test both use.
static int cfg_window = -1;
static bool cfg_window_active = false;
static float cfg_far_clamp = 0.0f;
static float fr_far = 900.0f;

// Build 18: re-partition one chunk's index buffer per draw into XZ
// grid cells (see the j3d_cell comment). The re-partitioned buffer
// is a permutation of the original indices grouped by (draw, cell),
// so each draw's indices stay contiguous (in cell order) and the
// cull-OFF path renders identical geometry through the updated
// draws[].index_start values. Returns false on allocation failure
// (the chunk then renders unpartitioned, unculled).
typedef struct { u64 key; u32 src; } cell_tri_sort;
static int cellTriCmp(const void* a, const void* b)
{
	const cell_tri_sort* x = (const cell_tri_sort*)a;
	const cell_tri_sort* y = (const cell_tri_sort*)b;
	if (x->key != y->key)
		return x->key < y->key ? -1 : 1;
	return x->src < y->src ? -1 : (x->src > y->src ? 1 : 0);
}

// ---- Build 27 (VIS): trailer parse + per-chunk runtime tables -----
// All of this follows phase1/vis-integration-spec.md SS2. The
// trailer is bookkeeping alongside the v3 body: segments partition
// each covered draw's index range exactly (independently audited),
// spheres bound every vertex their segment's triangles reference.

// Emit ch->vruns (+ the hoisted-verdict array ch->cell_vis) from
// the chunk's cells and sphere_of_pos[]: the group of each tri in
// SUBMISSION (partitioned) order, -1 = ungated. One linear pass;
// runs are maximal in (cell, group) and never cross a cell.
static bool visBuildVruns(j3d_chunk* ch, const s32* sphere_of_pos)
{
	if (!ch->cells || ch->cell_count == 0)
		return false;
	u32 nruns = 0, pos = 0;
	for (u32 ci = 0; ci < ch->cell_count; ci++)
	{
		u32 n = ch->cells[ci].index_count / 3;
		for (u32 k = 0; k < n; k++, pos++)
			if (k == 0 || sphere_of_pos[pos] != sphere_of_pos[pos - 1])
				nruns++;
	}
	j3d_vrun* vr = (j3d_vrun*)malloc(sizeof(j3d_vrun) * (nruns ? nruns : 1));
	u8* cv = (u8*)malloc(ch->cell_count);
	if (!vr || !cv)
	{
		free(vr);
		free(cv);
		return false;
	}
	u32 ri = 0;
	pos = 0;
	for (u32 ci = 0; ci < ch->cell_count; ci++)
	{
		u32 n = ch->cells[ci].index_count / 3;
		for (u32 k = 0; k < n; k++, pos++)
		{
			if (k == 0 || sphere_of_pos[pos] != sphere_of_pos[pos - 1])
			{
				vr[ri].cell = ci;
				vr[ri].sphere = sphere_of_pos[pos];
				vr[ri].index_start = pos * 3;
				vr[ri].index_count = 0;
				ri++;
			}
			vr[ri - 1].index_count += 3;
		}
	}
	ch->vruns = vr;
	ch->vrun_count = nruns;
	ch->cell_vis = cv;
	return true;
}

// Per-tri group array for a chunk in FILE order, from its
// segments (one linear pass; shrub tris stay -1). The partition
// functions consume it: the plain path maps it through the sort's
// src[] permutation, the in-place path uses it as-is (identity).
static s32* visTriSphere(const j3d_chunk* ch)
{
	u32 ntri = ch->icount / 3;
	s32* ts = (s32*)malloc(sizeof(s32) * (ntri ? ntri : 1));
	if (!ts)
		return NULL;
	for (u32 i = 0; i < ntri; i++)
		ts[i] = -1;
	for (u32 s = 0; s < ch->seg_count; s++)
	{
		const j3d_seg* sg = &ch->segs[s];
		u32 t0 = sg->index_start / 3, n = sg->index_count / 3;
		for (u32 k = 0; k < n && t0 + k < ntri; k++)
			ts[t0 + k] = (s32)sg->sphere;
	}
	return ts;
}

// Per-draw segment ranges for the VIS-only arm. The converter
// emits segments in emission order (per draw, contiguous) and
// the lane's auditor verified the exact partition, so a draw's
// segments are the contiguous range [seg_first, +seg_nseg).
static void visIndexChunkSegs(j3d_chunk* ch)
{
	free(ch->seg_first);
	free(ch->seg_nseg);
	ch->seg_first = NULL;
	ch->seg_nseg = NULL;
	if (!ch->segs || ch->dcount == 0)
		return;
	u32* first = (u32*)malloc(sizeof(u32) * ch->dcount);
	u32* nseg = (u32*)calloc(ch->dcount, sizeof(u32));
	if (!first || !nseg)
	{
		free(first);
		free(nseg);
		return;
	}
	for (u32 d = 0; d < ch->dcount; d++)
		first[d] = 0xFFFFFFFFu;
	for (u32 s = 0; s < ch->seg_count; s++)
	{
		u32 d = ch->segs[s].draw;
		if (d >= ch->dcount)
			continue;
		if (first[d] == 0xFFFFFFFFu)
			first[d] = s;
		nseg[d]++;
	}
	ch->seg_first = first;
	ch->seg_nseg = nseg;
}

// Parse a J3DV trailer at the file's current position (immediately
// after the last v3 chunk / tile payload). On success the sphere
// table is adopted into vis_spheres/vis_nspheres (+ verdict
// array) and per-chunk segment arrays are returned via out_segs /
// out_counts (caller adopts; nch entries, NULL/0 where a chunk
// has none). Any mismatch -> false with everything freed; the
// caller logs and proceeds unculled-by-group (never a failed
// load, spec SS2).
static bool visParseTrailer(FILE* f, u32 nch, j3d_seg*** out_segs, u32** out_counts)
{
	*out_segs = NULL;
	*out_counts = NULL;
	char magic[4];
	u32 version = 0, ns = 0, ncv = 0;
	if (fread(magic, 1, 4, f) != 4 || memcmp(magic, "J3DV", 4) != 0 ||
	    fread(&version, 4, 1, f) != 1 || version != 1 ||
	    fread(&ns, 4, 1, f) != 1 || ns == 0 || ns > 100000)
		return false;
	j3d_sphere* sph = (j3d_sphere*)malloc(sizeof(j3d_sphere) * ns);
	j3d_seg** segs = (j3d_seg**)calloc(nch, sizeof(j3d_seg*));
	u32* counts = (u32*)calloc(nch, sizeof(u32));
	if (!sph || !segs || !counts)
	{
		free(sph);
		free(segs);
		free(counts);
		return false;
	}
	if (fread(sph, sizeof(j3d_sphere), ns, f) != ns)
		goto bad;
	if (fread(&ncv, 4, 1, f) != 1 || ncv != nch)
		goto bad;
	for (u32 c = 0; c < nch; c++)
	{
		u32 nsg = 0;
		if (fread(&nsg, 4, 1, f) != 1 || nsg > 1000000)
			goto bad;
		counts[c] = nsg;
		if (nsg)
		{
			segs[c] = (j3d_seg*)malloc(sizeof(j3d_seg) * nsg);
			if (!segs[c])
				goto bad;
			if (fread(segs[c], sizeof(j3d_seg), nsg, f) != nsg)
				goto bad;
		}
	}
	u8* verdicts = (u8*)malloc(ns);
	if (!verdicts)
		goto bad; // sph/segs/counts still owned locally here
	free(vis_spheres);
	free(vis_sphere_vis);
	vis_spheres = sph;
	vis_nspheres = ns;
	vis_sphere_vis = verdicts;
	*out_segs = segs;
	*out_counts = counts;
	return true;
bad:
	free(sph);
	if (segs)
		for (u32 c = 0; c < nch; c++)
			free(segs[c]);
	free(segs);
	free(counts);
	return false;
}

static bool buildCellPartition(j3d_chunk* ch, float cell_size, const s32* tri_sphere)
{
	u32 ntri = ch->icount / 3;
	if (ntri == 0)
		return false;
	cell_tri_sort* ts = (cell_tri_sort*)malloc(sizeof(cell_tri_sort) * ntri);
	u16* newidx = (u16*)linearAlloc(sizeof(u16) * ch->icount);
	if (!ts || !newidx)
	{
		free(ts);
		if (newidx) linearFree(newidx);
		return false;
	}
	u32 t = 0;
	for (u32 d = 0; d < ch->dcount; d++)
	{
		u32 start = ch->draws[d].index_start, cnt = ch->draws[d].index_count;
		for (u32 i = start; i + 2 < start + cnt; i += 3, t++)
		{
			float cx = 0.0f, cz = 0.0f;
			for (int k = 0; k < 3; k++)
			{
				const vertex* v = &ch->verts[ch->indices[i + k]];
				cx += v->position[0];
				cz += v->position[2];
			}
			s32 gx = (s32)floorf(cx / 3.0f / cell_size);
			s32 gz = (s32)floorf(cz / 3.0f / cell_size);
			ts[t].key = ((u64)d << 48) |
				((u64)(u32)(gx + 65536) << 24) |
				(u64)(u32)(gz + 65536);
			ts[t].src = i;
		}
	}
	ntri = t; // exact tri count walked (draw counts are %3==0 in
	          // validated bundles; never sort an uninitialised tail)
	qsort(ts, ntri, sizeof(cell_tri_sort), cellTriCmp);
	u32 ncells = 0;
	for (u32 i = 0; i < ntri; i++)
		if (i == 0 || ts[i].key != ts[i - 1].key)
			ncells++;
	j3d_cell* cells = (j3d_cell*)malloc(sizeof(j3d_cell) * ncells);
	if (!cells)
	{
		free(ts);
		linearFree(newidx);
		return false;
	}
	u32 out_tri = 0, ci = 0;
	for (u32 i = 0; i < ntri; )
	{
		u32 j = i;
		while (j < ntri && ts[j].key == ts[i].key)
			j++;
		j3d_cell* cell = &cells[ci++];
		cell->draw = (u32)(ts[i].key >> 48);
		cell->index_start = out_tri * 3;
		cell->index_count = (j - i) * 3;
		for (int a = 0; a < 3; a++)
		{
			cell->bmin[a] = 1e30f;
			cell->bmax[a] = -1e30f;
		}
		for (u32 k = i; k < j; k++, out_tri++)
		{
			for (int e = 0; e < 3; e++)
			{
				u16 vi = ch->indices[ts[k].src + e];
				newidx[out_tri * 3 + e] = vi;
				const float* p = ch->verts[vi].position;
				for (int a = 0; a < 3; a++)
				{
					if (p[a] < cell->bmin[a]) cell->bmin[a] = p[a];
					if (p[a] > cell->bmax[a]) cell->bmax[a] = p[a];
				}
			}
		}
		i = j;
	}
	// Draw ranges in the new buffer: each draw's first cell starts
	// its (unchanged-length) range.
	for (u32 c = 0; c < ncells; c++)
	{
		j3d_cell* cell = &cells[c];
		if (c == 0 || cells[c - 1].draw != cell->draw)
			ch->draws[cell->draw].index_start = cell->index_start;
	}
	linearFree(ch->indices);
	ch->indices = newidx;
	ch->cells = cells;
	ch->cell_count = ncells;
	// Build 27 (VIS): the vrun build rides the same pass -- the
	// sort's src[] permutation is the only place where submission
	// order can still be mapped back to file-order groups.
	if (tri_sphere)
	{
		s32* sop = (s32*)malloc(sizeof(s32) * (ntri ? ntri : 1));
		if (sop)
		{
			for (u32 p = 0; p < ntri; p++)
				sop[p] = tri_sphere[ts[p].src / 3];
			visBuildVruns(ch, sop);
			free(sop);
		}
	}
	free(ts);
	return true;
}

// ---- Build 26: affinity probe (discriminator first) -----------------
// Two builds of evidence frame the question. B24: the RSF
// confined the process to core 0 (AffinityMask 1), so the
// loader's threadCreate(core 1) returned NULL and prefetch v2
// silently flew its fallback. B25: the RSF mask went 1 -> 3 and
// the byte diff proved the change LANDED in the shipped CIA
// (exheader caps byte 0x20E, 0x34 -> 0x3c) -- and the create
// STILL returned NULL. The declared mask is therefore not the
// whole story: what the kernel actually GRANTS a title in
// SystemModeExt 178 MB mode (this title's mode) is the open
// variable -- the mode's extra FCRAM is carved out of the
// system region, and core reservations ride with the mode, not
// with the mask byte. Guessing masks is over; this probe
// measures, at boot, in every log:
//   * the granted process affinity mask + ideal processor
//     (svcGetProcessAffinityMask / svcGetProcessIdealProcessor
//     -- what the kernel gave, vs what the CIA declares);
//   * a raw svcCreateThread attempt on cores 1 and 2, Result
//     codes logged (libctru's threadCreate hides the Result
//     behind its NULL; the code itself separates "core not in
//     the granted mask" from "granted but create refused").
// Placement policy, decided by the probe: the loader thread
// goes on the first grantable non-zero core (1, then 2). If
// none is grantable, geoWindowOpen runs the explicit
// shared-core design (sliced reads + re-stated budget) instead
// of B24/B25's silent fallback. The declared values below
// mirror jak-178.rsf and must move with it.
#define AFF_DECLARED_MASK 3 // RSF AffinityMask (cores 0+1)
#define AFF_CORE2_ACCESS 1  // RSF CanAccessCore2: true
static u8 aff_granted[4] = { 0, 0, 0, 0 };
static s32 aff_ideal = -1;
static int aff_loader_core = -1; // probe verdict; -1 = none grantable
static bool aff_probed = false;

static void affinityProbeThreadFn(void* arg)
{
	(void)arg;
	svcExitThread(); // exits as soon as it is scheduled once
}

// This runs once at boot. Each core gets its own process-lifetime stack:
// a timed-out thread might still start later, even after closing its handle.
static u32 aff_probe_stacks[2][8192 / sizeof(u32)] __attribute__((aligned(8)));

typedef struct {
	Result create_res;
	Result wait_res;
} AffinityProbeResult;

static AffinityProbeResult affinityTryCreate(int core)
{
	AffinityProbeResult result = { 0, 0 };
	Handle h = 0;
	result.create_res = svcCreateThread(&h, affinityProbeThreadFn, 0,
		aff_probe_stacks[core - 1] + 8192 / sizeof(u32), 0x30, core);
	if (R_SUCCEEDED(result.create_res))
	{
		result.wait_res = svcWaitSynchronization(h, 200000000LL);
		svcCloseHandle(h);
	}
	return result;
}

static void affinityProbe(void)
{
	if (aff_probed)
		return;
	aff_probed = true;
	char buf[256];
	Result rmask = svcGetProcessAffinityMask(aff_granted,
		CUR_PROCESS_HANDLE, 4);
	Result rideal = svcGetProcessIdealProcessor(&aff_ideal,
		CUR_PROCESS_HANDLE);
	snprintf(buf, sizeof(buf),
		"AFFINITY declared mask=0x%x core2_access=%d (jak-178.rsf)\n",
		AFF_DECLARED_MASK, AFF_CORE2_ACCESS);
	logLine(buf);
	snprintf(buf, sizeof(buf),
		"AFFINITY granted res=0x%08lx mask=[%d,%d,%d,%d] ideal_res=0x%08lx ideal=%ld\n",
		(unsigned long)rmask,
		(int)aff_granted[0], (int)aff_granted[1],
		(int)aff_granted[2], (int)aff_granted[3],
		(unsigned long)rideal, (long)aff_ideal);
	logLine(buf);
	unsigned ran_mask = 0;
	for (int core = 1; core <= 2; core++)
	{
		AffinityProbeResult result = affinityTryCreate(core);
		const bool created = R_SUCCEEDED(result.create_res);
		// A signaled thread handle proves that the entry ran and exited.
		// Use exact success; do not treat a nonzero wait status as completion.
		const bool ran = created && result.wait_res == 0;
		if (created)
			snprintf(buf, sizeof(buf),
				"AFFINITY create core=%d res=0x%08lx wait=0x%08lx %s\n", core,
				(unsigned long)result.create_res, (unsigned long)result.wait_res,
				ran ? "RAN" : "UNCONFIRMED");
		else
			snprintf(buf, sizeof(buf),
				"AFFINITY create core=%d res=0x%08lx REFUSED\n",
				core, (unsigned long)result.create_res);
		logLine(buf);
		if (ran)
		{
			ran_mask |= 1u << core;
			if (aff_loader_core < 0)
				aff_loader_core = core;
		}
	}
	snprintf(buf, sizeof(buf),
		"AFFINITY verdict loader_core=%d ran_mask=0x%x (%s)\n", aff_loader_core,
		ran_mask, aff_loader_core >= 0 ?
			"loader core confirmed" : "no non-zero core confirmed");
	logLine(buf);
	if (logFile)
		fflush(logFile);
}

// ---- Build 28: log writer thread (see the logLine section) ----------
// Runs on the affinity probe's grantable core (core 2 on hardware)
// at the loader's own priority: its duty cycle is ~4 KB of writes
// per STAT window, and sharing the proven priority on the proven
// core buys the placement without a new kernel question. It polls
// the ring on a 2 ms sleep -- no event plumbing, drain latency
// ~one frame tick worst case, core cost ~zero while idle.
static void logWriterThreadFn(void* arg)
{
	(void)arg;
	char chunk[4096];
	u64 drop_reported = 0;
	while (true)
	{
		u32 n = 0;
		u64 dropped_now = 0;
		LightLock_Lock(&log_ring_lock);
		u64 avail = log_ring_in - log_ring_out;
		if (avail)
		{
			n = avail > sizeof(chunk) ? sizeof(chunk) : (u32)avail;
			u32 off = (u32)(log_ring_out & (LOG_RING_SIZE - 1));
			u32 first = LOG_RING_SIZE - off;
			if (first > n)
				first = n;
			memcpy(chunk, log_ring + off, first);
			if (n > first)
				memcpy(chunk + first, log_ring, n - first);
		}
		dropped_now = log_ring_dropped;
		LightLock_Unlock(&log_ring_lock);
		if (n == 0)
		{
			if (log_writer_stop)
				break; // ring empty AND stop asked: fully drained
			svcSleepThread(2000000); // 2 ms
			continue;
		}
		LightLock_Lock(&log_file_lock);
		if (logFile)
		{
			fwrite(chunk, 1, n, logFile);
			if (dropped_now != drop_reported)
			{
				// The loss is reported in-band on the first
				// batch after it happened, at recovery order.
				char dbuf[96];
				int dl = snprintf(dbuf, sizeof(dbuf),
					"LOGWRITER dropped %llu bytes (ring full)\n",
					(unsigned long long)(dropped_now - drop_reported));
				if (dl > 0)
					fwrite(dbuf, 1, (size_t)dl, logFile);
			}
			fflush(logFile);
		}
		LightLock_Unlock(&log_file_lock);
		drop_reported = dropped_now;
		LightLock_Lock(&log_ring_lock);
		log_ring_out += n; // "out" advances only past flushed bytes
		LightLock_Unlock(&log_ring_lock);
	}
}

static void logWriterStart(void)
{
	if (!logFile)
		return;
	if (aff_loader_core < 0)
	{
		logLine("LOGWRITER off (no grantable core) -- Build 27 discipline\n");
		return;
	}
	log_writer_thread = threadCreate(logWriterThreadFn, NULL,
		64 * 1024, 0x30, aff_loader_core, false);
	if (!log_writer_thread)
	{
		logLine("LOGWRITER off (threadCreate failed) -- Build 27 discipline\n");
		return;
	}
	log_writer_active = true;
	{
		char buf[192];
		snprintf(buf, sizeof(buf),
			"LOGWRITER on core=%d ring=64 KiB -- flight log writes run here; the render thread never touches the SD card for logging\n",
			aff_loader_core);
		logLine(buf);
	}
}

// Called once, after the selector loop and before the TEARDOWN
// sequence: the writer drains the ring empty and is joined, so
// the teardown's direct lines (and EXIT clean) are the file's
// last bytes, exactly as B27's ordering promised.
static void logWriterStop(void)
{
	if (!log_writer_active)
		return;
	log_writer_stop = true;
	if (log_writer_thread)
	{
		Result jr = threadJoin(log_writer_thread, 2000000000ULL); // 2 s
		if (R_SUCCEEDED(jr))
		{
			threadFree(log_writer_thread);
			log_writer_thread = NULL;
		}
		// On a join timeout the writer is wedged inside an SD
		// write: leave the handle, mark inactive, and let the
		// teardown proceed best-effort (its lines take the file
		// lock; a truly wedged SD is beyond any ordering fix).
	}
	log_writer_active = false;
	{
		// Build 32: printed unconditionally -- sync_timeouts is a
		// regression counter (expected 0 since the ring-space fix)
		// and a counter that only speaks when it fails is how B29's
		// 2114 timeouts got filed as weather.
		char dbuf[128];
		snprintf(dbuf, sizeof(dbuf),
			"LOGWRITER stop: dropped=%llu bytes sync_timeouts=%llu\n",
			(unsigned long long)log_ring_dropped,
			(unsigned long long)log_sync_timeouts);
		logLine(dbuf);
	}
}

// ---- Residency window (lavatube lane, design SS4/SS5/SS7) ------------------
// The bundle's chunks ARE 100 m spatial tiles (converter re-tile,
// tools/retile_j3dl.py; J3DL v3 format unchanged). The loader:
//   * builds a per-tile offset table (+ AABBs/centroids) by ONE
//     sequential scan at level open -- no payload is installed by
//     the scan;
//   * installs tiles into a FIXED SLOT ARENA: one 20 MiB linear
//     allocation carved into blocks by a first-fit free list with
//     coalescing. Tiles never touch linearAlloc/linearFree again --
//     the design (SS7) convicted allocator churn as a fragmentation
//     generator, and the arena is the fix;
//   * reads tile payloads OFF the frame thread (a loader thread
//     filling a malloc staging buffer); the frame thread installs
//     (memcpy staging -> arena) capped at 256 KiB/frame;
//   * policy: in-level D_load 300 m / D_evict 300 m (the streaming
//     far plane IS D_evict in that regime); harness-orbit regime =
//     visibility-driven window with the far plane clamped to
//     cfg_far_clamp (600 m for lavatube), plus an orbit-phase
//     lookahead prefetch whose horizon adapts to miss pressure
//     (Build 24 prefetch v2: 4 s base, up to 8 s under misses);
//   * a drawable-but-not-resident tile is simply not drawn and a
//     GEOMISS counter records it -- clamp, never stall: no
//     synchronous load ever happens on a draw path.
//
// Build 24 prefetch v2 (the B23 hardware verdict, Build 23 section
// of phase1/hardware-verdict-build5.md): B23 read GEOMISS 9,434
// tiles / 1,063 of 3,031 frames (35.1%) on hardware while Azahar
// read 0 -- the policy was tuned to emulator timing. The miss
// pattern in the B23 log (per-window deltas): zero through ~frame
// 90, then ~30 miss-frames per 30-frame window for ~23 windows
// (~9 tiles/frame), a ~330-frame clean plateau, sporadic singles,
// then a second sustained leg from ~frame 2100 to the end. Misses
// cluster in SUSTAINED-MOTION legs into unstreamed territory, and
// through both legs the resident set sat pinned at 17-19.7 MB of
// the 20 MiB arena while the loader completed only ~26 loads in
// ~690 frames (~0.85 s/tile). Three structural causes, all fixed
// here:
//   (1) CAPACITY: the wanted set in dense stretches exceeds the
//       20 MiB arena (peak resident 19,773 KiB = 96.6% of it), so
//       wanted tiles could not even reserve a block. The pool
//       verdict repriced everything: level-entry lfree is
//       82,741,248 under the CIA grant, the whole tiled level is
//       39.74 MiB -- the arena is now 40 MiB (priced in the
//       WINDOW open line's aftermath: ~37 MB still free at
//       flight), so capacity misses are impossible once a tile
//       has streamed in once.
//   (2) SERIAL PIPELINE: one staging slot meant read and install
//       never overlapped, and the queue held exactly one tile.
//       Two staging slots now: the loader reads tile B while the
//       frame thread installs tile A.
//   (3) READ STARVATION: the loader thread shared core 0 with the
//       frame thread, which never yields in flight (the drain
//       yields 1 ms per iteration -- which is why the drain moved
//       18.8 MiB quickly and flight reads crawled). The loader
//       now runs on core 1 (fallback: the old placement, logged).
// Plus: the install cap adapts (256 KiB base, 1 MiB under miss
// pressure, 2 MiB sustained), the lookahead horizon adapts with
// it, GEOMISS now counts visible && !resident (B23 counted
// !has_block, which excused reserved-but-still-loading tiles --
// holes the counters never saw; B24's numbers are the honest
// ones and are NOT directly comparable to B23's), per-window
// miss/load/read deltas ride the STAT line, and a SPIKE line
// names the window state on any frame over 100 ms.
#define WIN_ARENA_BYTES   (40u * 1024u * 1024u)
#define WIN_INSTALL_CAP   (256u * 1024u) // base per frame, design SS5.4
#define WIN_INSTALL_CAP_MAX (2048u * 1024u) // adaptive ceiling (B24)
#define WIN_STAGE_BYTES   (1536u * 1024u + 64u * 1024u)
#define WIN_SLOTS         2 // staging slots (B24: read/install overlap)
// Forward declarations: the cfg_cam_* globals live in the texture
// section below (tentative definitions here, initialised there),
// and winMarkWanted is defined after geoWindowLoad.
static float cfg_cam_cx, cfg_cam_cz, cfg_cam_r;
static float cfg_cam_ey, cfg_cam_ly, cfg_cam_period;
static bool win_loading;
static void winMarkWanted(float t);
// Build 30 (streaming proof 1): defined in the streaming
// section after geoWindowClose; declared here for the window
// path's use (install hook + the pre-frame service call).
static void winTileBuildTexset(int t);
static void texServiceFrame(void);
static void texExtraDemand(s32 id);

#define WIN_D_LOAD        300.0f // B24: 200 -> 300 (= D_evict; the
                                 // pool-era arena holds the margin)
#define WIN_D_EVICT       300.0f
#define WIN_MAX_BLOCKS    512

typedef struct {
	u32 vc, ic, dc;
	long payload_off;   // file offset of the vc*32 verts block
	u32 payload_bytes;  // verts + indices + draws + 12 B header
	u32 geom_bytes;     // verts + indices (the residency measure)
	float bmin[3], bmax[3], cen[3];
	u32 arena_off;      // resident tile's range inside the arena
	u32 arena_size;     // (rounded allocation size)
	bool has_block;     // arena_off/arena_size are live
	u32 lru;            // frame counter of last want
	bool wanted;
	// Build 30 (streaming proof 1): per-tile texture demand
	// index -- the deduplicated union of tex_ids over the
	// tile's draws, in first-seen order. Built at install
	// (winFinishInstall) or by the draws-only completion scan
	// for tiles not yet installed; survives eviction (it is
	// demand knowledge, not residency) and is freed at window
	// close. texset_bytes is filled once the J3DT is open
	// (sum of the records' data_bytes over the set).
	s32* texset;
	int texset_n;
	u32 texset_bytes;
	bool texset_built;
	// Build 27 (VIS): this tile's J3DV segments, parsed at window
	// open into regular RAM alongside the tile table (spec SS2:
	// NOT the arena). chunks[t].segs aliases this array while the
	// tile is installed; freed here at window close.
	j3d_seg* segs;
	u32 seg_count;
} win_tile;

static win_tile* win_tiles = NULL;
static int win_ntiles = 0;
static u8* win_arena = NULL;
static struct { u32 off, size; int tile; } win_blocks[WIN_MAX_BLOCKS];
static int win_nblocks = 0;
// Build 24: WIN_SLOTS staging slots. Slot states: 0 idle,
// 4 queued (frame thread reserved a block, read wanted),
// 1 reading (loader thread owns the buffer), 2 ready (install
// pending/in slices), 3 read failed. The frame thread writes
// win_slot_tile BEFORE setting state 4; the loader publishes
// 2/3 last -- the same handshake discipline as B23's single
// request word, per slot.
static u8* win_stage[WIN_SLOTS] = { NULL, NULL };
static volatile int win_slot_tile[WIN_SLOTS] = { -1, -1 };
static volatile int win_slot_state[WIN_SLOTS] = { 0, 0 };
static u32 win_slot_off[WIN_SLOTS] = { 0, 0 }; // install offset per slot
static Thread win_thread = NULL;
static volatile bool win_thread_run = false;
static int win_thread_core = -2; // core the loader actually got (logged)
// Build 26: true when the affinity probe granted no non-zero
// core and the loader shares the frame thread's core by
// DESIGN (not B24/B25's silent fallback): its payload reads
// are then sliced (see winReadPayload) and the WINDOW open
// line's sliced= field + the re-stated budget line say so.
// Set once in geoWindowOpen, before the thread is created.
static bool win_sliced_reads = false;
static char win_path[128] = "";
static u32 win_frame_no = 0;
static u32 win_resident_bytes = 0, win_peak_bytes = 0;
static u64 win_streamed_bytes = 0, win_install_bytes = 0;
static u64 win_loads = 0, win_evicts = 0;
static u64 win_geomiss_tiles = 0, win_geomiss_frames = 0;
static double win_install_ms_sum = 0.0, win_install_ms_max = 0.0;
static u64 win_install_frames = 0;
static float win_cam_eye[3] = { 0, 0, 0 };
static float win_cam_eye2[3] = { 0, 0, 0 }; // lookahead eye (B24)
static bool win_cam_valid = false;
// Build 24 prefetch-v2 adaptation state + per-frame evidence.
// win_horizon: orbit-phase lookahead in seconds (4 base, +2 per
// missed 30-frame window to 8, -1 per clean window to 4).
// win_cap_now: the install cap geoWindowUpdate last used.
// win_frame_*: what the window did during the most recent
// geoWindowUpdate (the SPIKE discriminator reads these).
// win_read_*: loader-thread read completions (its own counters).
static float win_horizon = 4.0f;
static bool win_miss_in_window = false;
static bool win_miss_this_frame = false;
static u32 win_cap_now = WIN_INSTALL_CAP;
static u64 win_frame_loads = 0, win_frame_evicts = 0;
static u64 win_frame_install_bytes = 0;
static double win_frame_cell_ms = 0.0;
static u64 win_read_count = 0;
static double win_read_ms_sum = 0.0;

static bool winTileInFlight(int t)
{
	for (int s = 0; s < WIN_SLOTS; s++)
		if (win_slot_state[s] != 0 && win_slot_tile[s] == t)
			return true;
	return false;
}

// The free list contains only FREE ranges and nothing outside this
// section references its indices, so splits/coalesces may reorder
// it freely. A resident tile owns its (off, size) in its win_tile.
static int winArenaAlloc(u32 size, u32* out_off)
{
	size = (size + 127u) & ~127u;
	for (int i = 0; i < win_nblocks; i++)
	{
		if (win_blocks[i].size < size)
			continue;
		*out_off = win_blocks[i].off;
		if (win_blocks[i].size - size >= 4096)
		{
			win_blocks[i].off += size;
			win_blocks[i].size -= size;
		}
		else
		{
			size = win_blocks[i].size; // hand out the whole range
			memmove(&win_blocks[i], &win_blocks[i + 1],
				sizeof(win_blocks[0]) * (size_t)(win_nblocks - i - 1));
			win_nblocks--;
		}
		return (int)size;
	}
	return -1;
}

static void winArenaFree(u32 off, u32 size)
{
	if (win_nblocks >= WIN_MAX_BLOCKS)
		return; // list full: range leaks until level close (bounded,
		        // logged via arena_free_blocks; cannot corrupt)
	win_blocks[win_nblocks].off = off;
	win_blocks[win_nblocks].size = size;
	win_blocks[win_nblocks].tile = -1;
	win_nblocks++;
	// coalesce any adjacent pair (free list is unordered)
	for (int i = 0; i < win_nblocks; i++)
		for (int j = 0; j < win_nblocks; j++)
		{
			if (i == j)
				continue;
			if (win_blocks[i].off + win_blocks[i].size == win_blocks[j].off)
			{
				win_blocks[i].size += win_blocks[j].size;
				memmove(&win_blocks[j], &win_blocks[j + 1],
					sizeof(win_blocks[0]) * (size_t)(win_nblocks - j - 1));
				win_nblocks--;
				i = -1; // restart the scan after a merge
				break;
			}
		}
}

// In-place cell partition for window tiles: the re-tiler emits each
// draw's triangles already grouped by sub-cell, so cells are built
// by scanning consecutive same-cell runs -- NO index permutation
// and NO second index buffer (the Build 18 partition's linearAlloc
// would be exactly the churn the arena exists to avoid). Runs of
// the same cell key that recur non-consecutively simply become
// separate cell records; culling stays conservative and correct.
static bool buildCellPartitionInPlace(j3d_chunk* ch, float cell_size, const s32* tri_sphere)
{
	u32 cap = 64, n = 0;
	j3d_cell* cells = (j3d_cell*)malloc(sizeof(j3d_cell) * cap);
	if (!cells)
		return false;
	for (u32 d = 0; d < ch->dcount; d++)
	{
		u32 start = ch->draws[d].index_start, cnt = ch->draws[d].index_count;
		u32 i = start;
		while (i < start + cnt)
		{
			// centroid cell key of the run's first triangle
			float cx = 0.0f, cz = 0.0f;
			for (int k = 0; k < 3; k++)
			{
				const vertex* v = &ch->verts[ch->indices[i + k]];
				cx += v->position[0];
				cz += v->position[2];
			}
			s32 gx = (s32)floorf(cx / 3.0f / cell_size);
			s32 gz = (s32)floorf(cz / 3.0f / cell_size);
			u32 j = i;
			float bmin[3] = { 1e30f, 1e30f, 1e30f };
			float bmax[3] = { -1e30f, -1e30f, -1e30f };
			while (j < start + cnt)
			{
				float tx = 0.0f, tz = 0.0f;
				for (int k = 0; k < 3; k++)
				{
					const vertex* v = &ch->verts[ch->indices[j + k]];
					tx += v->position[0];
					tz += v->position[2];
				}
				if ((s32)floorf(tx / 3.0f / cell_size) != gx ||
				    (s32)floorf(tz / 3.0f / cell_size) != gz)
					break;
				for (int k = 0; k < 3; k++)
				{
					const float* p = ch->verts[ch->indices[j + k]].position;
					for (int a = 0; a < 3; a++)
					{
						if (p[a] < bmin[a]) bmin[a] = p[a];
						if (p[a] > bmax[a]) bmax[a] = p[a];
					}
				}
				j += 3;
			}
			if (n == cap)
			{
				cap *= 2;
				j3d_cell* nc = (j3d_cell*)realloc(cells, sizeof(j3d_cell) * cap);
				if (!nc) { free(cells); return false; }
				cells = nc;
			}
			j3d_cell* cell = &cells[n++];
			cell->draw = d;
			cell->index_start = i;
			cell->index_count = j - i;
			memcpy(cell->bmin, bmin, sizeof(bmin));
			memcpy(cell->bmax, bmax, sizeof(bmax));
			i = j;
		}
	}
	ch->cells = cells;
	ch->cell_count = n;
	// Build 27 (VIS): identity order -- tri_sphere IS the
	// submission-order group array, no permutation to undo.
	if (tri_sphere)
		visBuildVruns(ch, tri_sphere);
	return true;
}

// Build 26: one payload read for the loader thread. On a
// granted core of its own the read is a single fread -- the
// frame thread runs elsewhere and a blocking read costs it
// nothing. On the shared-core design (win_sliced_reads, the
// affinity probe's no-grant outcome) the same read is sliced
// at 64 KiB with a yield per slice, so the frame thread
// re-wins the core within one small read instead of waiting
// out a whole tile payload (up to WIN_STAGE_BYTES): the
// time-sliced placement, with the read-ahead budget
// re-stated on the WINDOW lines (horizon/cap tiers unchanged
// -- they were never the starvation term; the unsliced read
// was the only unyielding span the loader owned).
static bool winReadPayload(FILE* f, u8* dst, u32 bytes)
{
	if (!win_sliced_reads)
		return fread(dst, 1, bytes, f) == bytes;
	u32 done = 0;
	while (done < bytes)
	{
		u32 want = bytes - done;
		if (want > 64u * 1024u)
			want = 64u * 1024u;
		if (fread(dst + done, 1, want, f) != want)
			return false;
		done += want;
		if (done < bytes)
			svcSleepThread(0); // yield the shared core
	}
	return true;
}

static void winLoaderThreadFn(void* arg)
{
	(void)arg;
	FILE* f = fopen(win_path, "rb");
	while (win_thread_run)
	{
		// Build 24: serve any queued slot (state 4). One read at
		// a time (single FILE*), but the frame thread installs
		// from the other slot meanwhile -- the overlap is the
		// point of the second slot.
		int slot = -1;
		for (int s = 0; s < WIN_SLOTS; s++)
			if (win_slot_state[s] == 4)
			{
				slot = s;
				break;
			}
		if (slot < 0)
		{
			svcSleepThread(1000000); // 1 ms
			continue;
		}
		int t = win_slot_tile[slot];
		win_slot_state[slot] = 1;
		u64 r0 = svcGetSystemTick();
		bool ok = false;
		if (f && t >= 0 &&
		    win_tiles[t].payload_bytes <= WIN_STAGE_BYTES &&
		    fseek(f, win_tiles[t].payload_off - 12, SEEK_SET) == 0 &&
		    winReadPayload(f, win_stage[slot],
			win_tiles[t].payload_bytes))
			ok = true;
		win_read_ms_sum += (svcGetSystemTick() - r0) / 268123.480;
		win_read_count++;
		win_slot_state[slot] = ok ? 2 : 3;
		static bool diag_done = false;
		if (!diag_done)
		{
			diag_done = true;
			char dbuf[128];
			snprintf(dbuf, sizeof(dbuf),
				"WINDOW thread first read tile=%d ok=%d bytes=%lu f=%p\n",
				t, (int)ok, (unsigned long)win_tiles[t].payload_bytes,
				(void*)f);
			logLine(dbuf);
		}
	}
	if (f)
		fclose(f);
}

static void winEvictTile(int t)
{
	win_tile* ti = &win_tiles[t];
	j3d_chunk* ch = &chunks[t];
	if (!ti->has_block)
		return;
	winArenaFree(ti->arena_off, ti->arena_size);
	ti->has_block = false;
	free(ch->draws);
	free(ch->cells);
	free(ch->vruns); // Build 27: install-time tables go with the tile
	free(ch->cell_vis);
	free(ch->seg_first);
	free(ch->seg_nseg);
	ch->draws = NULL; ch->cells = NULL; ch->cell_count = 0;
	ch->vruns = NULL; ch->vrun_count = 0; ch->cell_vis = NULL;
	ch->seg_first = NULL; ch->seg_nseg = NULL;
	ch->segs = NULL; ch->seg_count = 0; // alias only: ti->segs is tile-owned
	ch->verts = NULL; ch->indices = NULL;
	ch->resident = false;
	win_resident_bytes -= ti->geom_bytes;
	win_evicts++;
}

// Complete one staged tile's install (its final slice has just
// been copied into its arena block): wire the chunk to the arena,
// flush, mark resident, build the cell partition if culling is
// on. Build 24: extracted from B23's inline block so both staging
// slots share it; the cell build is timed separately into
// win_frame_cell_ms (a named suspect for the B23 826 ms spike --
// install_max was 59 ms and set during the drain, so the spike's
// owner was never identified; B24's SPIKE line reads this).
static void winFinishInstall(int slot)
{
	int t = win_slot_tile[slot];
	win_tile* ti = &win_tiles[t];
	u8* stage = win_stage[slot];
	u8* dst = win_arena + ti->arena_off;
	j3d_chunk* ch = &chunks[t];
	u32 vc, ic, dc;
	memcpy(&vc, stage, 4);
	memcpy(&ic, stage + 4, 4);
	memcpy(&dc, stage + 8, 4);
	ch->vcount = vc; ch->icount = ic; ch->dcount = dc;
	ch->verts = (vertex*)dst;
	ch->indices = (u16*)(dst + (size_t)vc * 32);
	ch->draws = (j3d_draw*)malloc(sizeof(j3d_draw) * (dc ? dc : 1));
	if (ch->draws)
		memcpy(ch->draws, stage + 12 + (size_t)vc * 32 +
			(size_t)ic * 2, sizeof(j3d_draw) * dc);
	// Build 30 (streaming proof 1): the tile's texture demand
	// index is built once, here at install -- the draws are in
	// hand and the union over them is the tile's texture set.
	winTileBuildTexset(t);
	// Build 27 (VIS): the tile's segments ride with its draws
	// (alias; the tile table owns the array). The per-draw index
	// is built now so the VIS-only arm works even when the
	// partition below does not run (cull=0).
	ch->segs = ti->segs;
	ch->seg_count = ti->seg_count;
	visIndexChunkSegs(ch);
	GSPGPU_FlushDataCache(ch->verts, (size_t)vc * 32);
	GSPGPU_FlushDataCache(ch->indices, (size_t)ic * 2);
	ch->resident = true;
	win_resident_bytes += ti->geom_bytes;
	if (win_resident_bytes > win_peak_bytes)
		win_peak_bytes = win_resident_bytes;
	win_streamed_bytes += ti->payload_bytes;
	win_loads++;
	if (cfg_cull_active && cfg_cell_size > 0.0f)
	{
		u64 c0 = svcGetSystemTick();
		// Build 27: the vrun build (tri_sphere + runs) is timed
		// into the same win_frame_cell_ms account as the cell
		// build -- it is part of the install cost the SPIKE
		// line's ph accounting already names.
		s32* tsp = NULL;
		if (cfg_vis_active && vis_has && ch->segs)
			tsp = visTriSphere(ch);
		buildCellPartitionInPlace(ch, cfg_cell_size, tsp);
		free(tsp);
		win_frame_cell_ms += (svcGetSystemTick() - c0) / 268123.480;
	}
	win_slot_state[slot] = 0;
	win_slot_tile[slot] = -1;
	win_slot_off[slot] = 0;
	if (win_loading)
		loadProgress("Geometry", (u32)win_loads, (u32)win_ntiles);
}

// One frame-thread service step: finish staged installs (in
// budget-sized slices across frames when called per-frame; the
// level-load caller passes budget = 0xFFFFFFFF to drain), drop
// failed reads, then queue reads for the best wanted non-resident
// tiles into any idle staging slots. Never stalls: a tile that
// cannot get a block stays a GEOMISS candidate.
static void geoWindowService(u32 budget, const float* eye)
{
	u64 t0 = svcGetSystemTick();
	u64 loads0 = win_loads, evicts0 = win_evicts, ibytes0 = win_install_bytes;
	win_frame_cell_ms = 0.0;
	// installs from ready slots, budget shared across slots
	u32 budget_left = budget;
	for (int s = 0; s < WIN_SLOTS; s++)
	{
		if (win_slot_state[s] == 3) // read failed: drop, free block
		{
			int t = win_slot_tile[s];
			if (t >= 0 && win_tiles[t].has_block)
			{
				winArenaFree(win_tiles[t].arena_off,
					win_tiles[t].arena_size);
				win_tiles[t].has_block = false;
			}
			win_slot_state[s] = 0;
			win_slot_tile[s] = -1;
			win_slot_off[s] = 0;
		}
		if (win_slot_state[s] != 2)
			continue;
		int t = win_slot_tile[s];
		win_tile* ti = &win_tiles[t];
		if (!ti->has_block)
		{
			win_slot_state[s] = 0;
			win_slot_tile[s] = -1;
			win_slot_off[s] = 0;
			continue;
		}
		if (budget_left == 0)
			continue;
		u32 total = ti->payload_bytes - 12;
		u32 slice = total - win_slot_off[s];
		if (slice > budget_left)
			slice = budget_left;
		u8* dst = win_arena + ti->arena_off;
		memcpy(dst + win_slot_off[s],
			win_stage[s] + 12 + win_slot_off[s], slice);
		win_slot_off[s] += slice;
		win_install_bytes += slice;
		budget_left -= slice;
		if (win_slot_off[s] >= total)
			winFinishInstall(s);
	}
	// queue reads into idle slots: the tile needed soonest first
	// (nearest to the nearer of the current and lookahead eyes)
	for (int s = 0; s < WIN_SLOTS; s++)
	{
		if (win_slot_state[s] != 0)
			continue;
		int best = -1;
		float bestd = 1e30f;
		for (int t = 0; t < win_ntiles; t++)
		{
			win_tile* ti = &win_tiles[t];
			if (!ti->wanted || ti->has_block)
				continue;
			float dx = ti->cen[0] - eye[0], dz = ti->cen[2] - eye[2];
			float d = dx * dx + dz * dz;
			float ex = ti->cen[0] - win_cam_eye2[0],
			      ez = ti->cen[2] - win_cam_eye2[2];
			float d2 = ex * ex + ez * ez;
			if (d2 < d) d = d2;
			if (d < bestd) { bestd = d; best = t; }
		}
		if (best < 0)
			break;
		u32 boff = 0;
		int b = winArenaAlloc(win_tiles[best].geom_bytes, &boff);
		if (b < 0)
		{
			// LRU pressure: evict the least-recently-wanted
			// resident tile that is not wanted now, then retry.
			int victim = -1;
			u32 oldest = 0xFFFFFFFFu;
			for (int t = 0; t < win_ntiles; t++)
				if (win_tiles[t].has_block && !win_tiles[t].wanted &&
				    !winTileInFlight(t) &&
				    win_tiles[t].lru < oldest)
				{
					oldest = win_tiles[t].lru;
					victim = t;
				}
			if (victim >= 0)
			{
				winEvictTile(victim);
				b = winArenaAlloc(win_tiles[best].geom_bytes, &boff);
			}
		}
		if (b >= 0)
		{
			win_tiles[best].arena_off = boff;
			win_tiles[best].arena_size = (u32)b;
			win_tiles[best].has_block = true;
			win_slot_tile[s] = best;
			win_slot_off[s] = 0;
			win_slot_state[s] = 4; // queued: loader picks it up
		}
		// else: no room even after eviction -- the tile stays a
		// GEOMISS candidate this frame; never a stall.
	}
	win_frame_loads = win_loads - loads0;
	win_frame_evicts = win_evicts - evicts0;
	win_frame_install_bytes = win_install_bytes - ibytes0;
	double ms = (svcGetSystemTick() - t0) / 268123.480;
	win_install_ms_sum += ms;
	if (ms > win_install_ms_max)
		win_install_ms_max = ms;
	win_install_frames++;
}

// Window load: scan (offsets + bounds), arena, loader thread, then
// install the t=0 wanted set before the flight starts (level-load
// servicing is allowed to drain; the no-stall rule binds frames).
// Build 35 (PROPER-1): every geometry-load failure return now
// names its stage. PROPER-0's census gap (phase1/
// hardware-verdict-build5.md) was a village1 load that failed
// deterministically with NO reason in the log; the loader had
// ~20 silent `return false` sites across its three arms. The
// helper logs one LOADFAIL line and returns false; the reason
// string is kept for loadLevelData's LOAD FAILED line.
static char load_fail_reason[192] = "";
static bool loadFail(const char* stage, const char* detail)
{
	char buf[320];
	snprintf(load_fail_reason, sizeof(load_fail_reason), "%s %s",
		stage, detail ? detail : "");
	snprintf(buf, sizeof(buf), "LOADFAIL stage=%s detail=%s lfree=%lu\n",
		stage, detail ? detail : "", (unsigned long)linearSpaceFree());
	logLine(buf);
	return false;
}

static bool geoWindowLoad(void)
{
	char path[128];
	snprintf(path, sizeof(path), "sdmc:/jak3ds/%s", cfg_data);
	snprintf(win_path, sizeof(win_path), "%s", path);
	FILE* f = fopen(path, "rb");
	if (!f)
		return loadFail("window-open", path);
	char magic[4];
	u32 version = 0, ntex = 0, nch = 0;
	if (fread(magic, 1, 4, f) != 4 || memcmp(magic, "J3DL", 4) != 0 ||
	    fread(&version, 4, 1, f) != 1 || version != 3 ||
	    fread(&ntex, 4, 1, f) != 1)
	{
		fclose(f);
		return loadFail("window-header", path);
	}
	bundle_textures = ntex;
	for (u32 t = 0; t < ntex; t++)
	{
		u16 w, h;
		u8 fmt, max_level;
		u32 tb;
		if (fread(&w, 2, 1, f) != 1 || fread(&h, 2, 1, f) != 1 ||
		    fread(&fmt, 1, 1, f) != 1 || fread(&max_level, 1, 1, f) != 1 ||
		    fread(&tb, 4, 1, f) != 1 || fseek(f, tb, SEEK_CUR) != 0)
		{
			fclose(f);
			return loadFail("window-texrec", path);
		}
	}
	if (fread(&nch, 4, 1, f) != 1 || nch == 0 || nch > MAX_CHUNKS)
	{
		fclose(f);
		return loadFail("window-nch", path);
	}
	win_tiles = (win_tile*)calloc(nch, sizeof(win_tile));
	vertex* scratch = (vertex*)malloc(sizeof(vertex) * 60000);
	if (!win_tiles || !scratch)
	{
		free(win_tiles); win_tiles = NULL;
		free(scratch);
		fclose(f);
		return loadFail("window-alloc", path);
	}
	win_ntiles = (int)nch;
	num_chunks = (int)nch;
	for (u32 c = 0; c < nch; c++)
	{
		win_tile* ti = &win_tiles[c];
		ti->has_block = false;
		if (fread(&ti->vc, 4, 1, f) != 1 || fread(&ti->ic, 4, 1, f) != 1 ||
		    fread(&ti->dc, 4, 1, f) != 1 ||
		    ti->vc > 60000)
			goto scanfail;
		ti->payload_off = ftell(f);
		ti->payload_bytes = 12 + ti->vc * 32 + ti->ic * 2 + ti->dc * 16;
		ti->geom_bytes = ti->vc * 32 + ti->ic * 2;
		if (fread(scratch, sizeof(vertex), ti->vc, f) != ti->vc)
			goto scanfail;
		for (int a = 0; a < 3; a++)
		{
			ti->bmin[a] = 1e30f;
			ti->bmax[a] = -1e30f;
			ti->cen[a] = 0.0f;
		}
		for (u32 v = 0; v < ti->vc; v++)
			for (int a = 0; a < 3; a++)
			{
				float p = scratch[v].position[a];
				if (p < ti->bmin[a]) ti->bmin[a] = p;
				if (p > ti->bmax[a]) ti->bmax[a] = p;
				ti->cen[a] += p;
			}
		if (ti->vc)
			for (int a = 0; a < 3; a++)
				ti->cen[a] /= (float)ti->vc;
		if (fseek(f, (long)ti->ic * 2 + (long)ti->dc * 16, SEEK_CUR) != 0)
			goto scanfail;
		j3d_chunk* ch = &chunks[c];
		ch->vcount = ti->vc; ch->icount = ti->ic; ch->dcount = ti->dc;
		ch->resident = false;
		real_total_verts += ti->vc;
		real_total_draws += ti->dc;
		real_total_tris += ti->ic / 3;
	}
	// Build 27 (VIS): the J3DV trailer sits after all tile
	// payloads, so its offset is known now that the v3 body is
	// scanned -- read it at window OPEN (spec SS2), one extra
	// sequential pass over the trailer region only. Per-tile
	// segment lists stay in regular RAM with the tile table.
	vis_has = false;
	{
		j3d_seg** vsegs = NULL;
		u32* vcounts = NULL;
		if (visParseTrailer(f, nch, &vsegs, &vcounts))
		{
			vis_has = true;
			vis_total_segs = 0;
			for (u32 c = 0; c < nch; c++)
			{
				win_tiles[c].segs = vsegs[c];
				win_tiles[c].seg_count = vcounts[c];
				vis_total_segs += vcounts[c];
			}
			free(vsegs);
			free(vcounts);
			char vbuf[160];
			snprintf(vbuf, sizeof(vbuf),
				"VIS window spheres=%lu segments=%lu (per-tile, regular RAM)\n",
				(unsigned long)vis_nspheres,
				(unsigned long)vis_total_segs);
			logLine(vbuf);
		}
		else
			logLine("VIS absent/bad, continuing unculled-by-group\n");
	}
	free(scratch);
	fclose(f);
	win_arena = (u8*)linearAlloc(WIN_ARENA_BYTES);
	for (int s = 0; s < WIN_SLOTS; s++)
		win_stage[s] = (u8*)malloc(WIN_STAGE_BYTES);
	if (!win_arena || !win_stage[0] || !win_stage[1])
	{
		char fbuf[160];
		snprintf(fbuf, sizeof(fbuf),
			"GEOFAIL window arena/stage alloc failed lfree=%lu\n",
			(unsigned long)linearSpaceFree());
		logLine(fbuf);
		if (win_arena) linearFree(win_arena);
		win_arena = NULL;
		for (int s = 0; s < WIN_SLOTS; s++)
		{
			free(win_stage[s]);
			win_stage[s] = NULL;
		}
		for (int i = 0; i < win_ntiles; i++)
			free(win_tiles[i].segs); // Build 27: trailer arrays
		free(win_tiles); win_tiles = NULL; win_ntiles = 0; num_chunks = 0;
		vis_has = false;
		return loadFail("window-arena", path);
	}
	win_nblocks = 1;
	win_blocks[0].off = 0;
	win_blocks[0].size = WIN_ARENA_BYTES;
	win_blocks[0].tile = -1;
	win_resident_bytes = 0; win_peak_bytes = 0;
	win_streamed_bytes = 0; win_install_bytes = 0;
	win_loads = 0; win_evicts = 0;
	win_geomiss_tiles = 0; win_geomiss_frames = 0;
	win_install_ms_sum = 0.0; win_install_ms_max = 0.0; win_install_frames = 0;
	win_frame_no = 0;
	win_horizon = 4.0f;
	win_miss_in_window = false; win_miss_this_frame = false;
	win_cap_now = WIN_INSTALL_CAP;
	win_read_count = 0; win_read_ms_sum = 0.0;
	win_frame_loads = 0; win_frame_evicts = 0;
	win_frame_install_bytes = 0; win_frame_cell_ms = 0.0;
	fr_far = cfg_far_clamp > 0.0f ? cfg_far_clamp : 900.0f;
	win_thread_run = true;
	for (int s = 0; s < WIN_SLOTS; s++)
	{
		win_slot_tile[s] = -1;
		win_slot_state[s] = 0;
		win_slot_off[s] = 0;
	}
	// Build 26: the loader's core is the affinity probe's
	// verdict (affinityProbe, run at boot), not a hardcoded 1:
	// B24 asked for core 1 under a mask that confined the
	// process to core 0; B25 fixed the mask and the create
	// still refused. The probe has already established which
	// non-zero core (if any) this title can actually create
	// threads on under its exheader, with Result codes. Place
	// on that core; if the probe granted none, run the
	// explicit shared-core design (win_sliced_reads: sliced
	// payload reads, budget re-stated on the line below) --
	// a designed placement, not the old silent fallback.
	// threadCreate can still refuse here (e.g. the .3dsx runs
	// under the launcher's own grant, where the probe read
	// the launcher's mask): the -2 chain remains as the last
	// resort and sliced reads follow it too.
	win_sliced_reads = false;
	win_thread = NULL;
	if (aff_loader_core >= 0)
	{
		win_thread = threadCreate(winLoaderThreadFn, NULL,
			64 * 1024, 0x30, aff_loader_core, false);
		win_thread_core = aff_loader_core;
	}
	if (!win_thread)
	{
		win_thread = threadCreate(winLoaderThreadFn, NULL, 64 * 1024,
			0x30, -2, false);
		win_thread_core = -2;
		win_sliced_reads = true;
	}
	{
		char wbuf[256];
		snprintf(wbuf, sizeof(wbuf),
			"WINDOW open tiles=%d arena=%u KiB far=%.0f D_load=%.0f D_evict=%.0f install_cap=%u..%u KiB/frame slots=%d thread_core=%d sliced=%d horizon=%.0f..8s\n",
			win_ntiles, WIN_ARENA_BYTES / 1024, fr_far,
			WIN_D_LOAD, WIN_D_EVICT, WIN_INSTALL_CAP / 1024,
			WIN_INSTALL_CAP_MAX / 1024, WIN_SLOTS, win_thread_core,
			(int)win_sliced_reads, win_horizon);
		logLine(wbuf);
		if (win_sliced_reads)
			logLine("WINDOW shared-core placement: loader reads sliced at 64 KiB with a yield per slice; read-ahead budget re-stated -- horizon 4..8 s and install-cap tiers 256 KiB..2 MiB unchanged (the unsliced read was the only unyielding span; the drain at load stays uncapped)\n");
	}
	// Initial drain: install the t=0 wanted set before the flight
	// (level-load servicing may drain uncapped; the no-stall rule
	// binds frames, not the loading screen). Tiles that cannot be
	// arena-resident even here stay GEOMISS candidates in flight.
	win_loading = true;
	winMarkWanted(0.0f);
	for (int iter = 0; iter < 20000; iter++)
	{
		// a wanted tile without a completed install is pending
		// (queued, reading, or still waiting for a block)
		bool pending = false;
		for (int i = 0; i < win_ntiles; i++)
			if (win_tiles[i].wanted && !chunks[i].resident)
				pending = true;
		if (!pending)
			break;
		u64 before = win_loads;
		geoWindowService(0xFFFFFFFFu, win_cam_eye);
		// Yield EVERY iteration: on the fallback core placement
		// the loader thread shares this core, and a busy drain
		// loop starves the very thread it waits for (run-3
		// Azahar log: wanted=28, loads=0, the thread never
		// completed one read in 20000 iterations). Harmless on
		// core 1, so the drain keeps it unconditionally.
		svcSleepThread(1000000);
		// no install completed and nothing in flight: the remaining
		// wanted tiles do not fit the arena -- stop draining (they
		// stream in / GEOMISS in flight, per the design)
		bool busy = false;
		for (int s = 0; s < WIN_SLOTS; s++)
			if (win_slot_state[s] != 0)
				busy = true;
		if (win_loads == before && !busy)
			break;
	}
	win_loading = false;
	{
		int nwanted = 0;
		for (int i = 0; i < win_ntiles; i++)
			if (win_tiles[i].wanted)
				nwanted++;
		char wbuf[192];
		snprintf(wbuf, sizeof(wbuf),
			"WINDOW drain wanted=%d resident_tiles=%llu resident=%lu KiB lfree=%lu\n",
			nwanted, (unsigned long long)win_loads,
			(unsigned long)(win_resident_bytes / 1024),
			(unsigned long)linearSpaceFree());
		logLine(wbuf);
	}
	{
		char wbuf[160];
		snprintf(wbuf, sizeof(wbuf),
			"WINDOW initial resident=%lu KiB loads=%llu lfree=%lu\n",
			(unsigned long)(win_resident_bytes / 1024),
			(unsigned long long)win_loads,
			(unsigned long)linearSpaceFree());
		logLine(wbuf);
	}
	if (vis_has)
	{
		u32 vr = 0;
		for (int i = 0; i < win_ntiles; i++)
			vr += chunks[i].vrun_count;
		vis_total_vruns = vr;
		char vbuf[192];
		snprintf(vbuf, sizeof(vbuf),
			"VIS window vruns_at_drain=%lu segments=%lu spheres=%lu ram=%lu B\n",
			(unsigned long)vr, (unsigned long)vis_total_segs,
			(unsigned long)vis_nspheres,
			(unsigned long)(vis_nspheres * 16 + vis_total_segs * 16 +
				vr * 16 + real_total_draws * 8));
		logLine(vbuf);
	}
	logFlush(); // drain evidence survives an emulator kill
	real_mode = true;
	return true;
scanfail:
	free(scratch);
	free(win_tiles); win_tiles = NULL; win_ntiles = 0; num_chunks = 0;
	real_total_verts = 0; real_total_draws = 0; real_total_tris = 0;
	fclose(f);
	return loadFail("window-scan", "chunk");
}

// AABB-vs-frustum test with an explicit camera (the window policy
// cannot use cellVisible(): it is defined later in this file and
// reads the shared fr_* basis). Same conservative extent-test math
// as cellVisible / the host bench, parameterised by eye + far.
static bool winVisibleFrom(const float* bmin, const float* bmax,
	const float* eye, float ly, float far)
{
	float fwd[3] = { cfg_cam_cx - eye[0], ly - eye[1], cfg_cam_cz - eye[2] };
	float fl = sqrtf(fwd[0] * fwd[0] + fwd[1] * fwd[1] + fwd[2] * fwd[2]);
	fwd[0] /= fl; fwd[1] /= fl; fwd[2] /= fl;
	float rgt[3] = { -fwd[2], 0.0f, fwd[0] };
	float rl = sqrtf(rgt[0] * rgt[0] + rgt[2] * rgt[2]);
	rgt[0] /= rl; rgt[2] /= rl;
	float up[3] = {
		rgt[1] * fwd[2] - rgt[2] * fwd[1],
		rgt[2] * fwd[0] - rgt[0] * fwd[2],
		rgt[0] * fwd[1] - rgt[1] * fwd[0] };
	static bool consts_done = false;
	static float cosH, sinH, cosV, sinV;
	if (!consts_done)
	{
		float tanV = tanf(30.0f * (float)M_PI / 180.0f);
		float tanH = tanV * (400.0f / 240.0f);
		cosV = cosf(30.0f * (float)M_PI / 180.0f);
		sinV = sinf(30.0f * (float)M_PI / 180.0f);
		cosH = 1.0f / sqrtf(1.0f + tanH * tanH);
		sinH = tanH * cosH;
		consts_done = true;
	}
	float c[3], e[3], d[3];
	for (int a = 0; a < 3; a++)
	{
		c[a] = (bmin[a] + bmax[a]) * 0.5f;
		e[a] = (bmax[a] - bmin[a]) * 0.5f;
		d[a] = c[a] - eye[a];
	}
	float vx = d[0] * rgt[0] + d[1] * rgt[1] + d[2] * rgt[2];
	float vy = d[0] * up[0] + d[1] * up[1] + d[2] * up[2];
	float vz = -(d[0] * fwd[0] + d[1] * fwd[1] + d[2] * fwd[2]);
	float ex = fabsf(rgt[0]) * e[0] + fabsf(rgt[1]) * e[1] + fabsf(rgt[2]) * e[2];
	float ey = fabsf(up[0]) * e[0] + fabsf(up[1]) * e[1] + fabsf(up[2]) * e[2];
	float ez = fabsf(fwd[0]) * e[0] + fabsf(fwd[1]) * e[1] + fabsf(fwd[2]) * e[2];
	if (vz - ez > -0.5f) return false;
	if (vz + ez < -far) return false;
	if (-vx * cosH - vz * sinH + (ex * cosH + ez * sinH) < 0.0f) return false;
	if ( vx * cosH - vz * sinH + (ex * cosH + ez * sinH) < 0.0f) return false;
	if (-vy * cosV - vz * sinV + (ey * cosV + ez * sinV) < 0.0f) return false;
	if ( vy * cosV - vz * sinV + (ey * cosV + ez * sinV) < 0.0f) return false;
	return true;
}

static bool win_loading = false; // suppresses GEOMISS during the drain

// Mark the wanted set for orbit time t (frustum-visible at fr_far,
// OR visible from the camera win_horizon seconds of orbit phase
// ahead -- the deterministic-orbit lookahead prefetch, adaptive
// in Build 24 -- OR centroid within D_load of either eye), refresh
// LRU stamps, count GEOMISS for visible tiles that are not
// resident, and (unless win_loading) evict residents that are
// neither wanted nor within D_evict. Build 24: GEOMISS counts
// visible && !resident -- the tile is a hole on screen whether or
// not a block is already reserved for it (B23's !has_block test
// excused exactly the still-loading tiles).
static void winMarkWanted(float t)
{
	float th = t * (2.0f * (float)M_PI / cfg_cam_period);
	float eye[3] = {
		cfg_cam_cx + cfg_cam_r * sinf(th),
		cfg_cam_ey + 2.0f * sinf(t * 0.23f),
		cfg_cam_cz + cfg_cam_r * cosf(th) };
	float th2 = (t + win_horizon) * (2.0f * (float)M_PI / cfg_cam_period);
	float eye2[3] = {
		cfg_cam_cx + cfg_cam_r * sinf(th2),
		cfg_cam_ey + 2.0f * sinf((t + win_horizon) * 0.23f),
		cfg_cam_cz + cfg_cam_r * cosf(th2) };
	win_cam_eye[0] = eye[0]; win_cam_eye[1] = eye[1]; win_cam_eye[2] = eye[2];
	win_cam_eye2[0] = eye2[0]; win_cam_eye2[1] = eye2[1];
	win_cam_eye2[2] = eye2[2];
	win_cam_valid = true;
	bool any_miss = false;
	for (int i = 0; i < win_ntiles; i++)
	{
		win_tile* ti = &win_tiles[i];
		bool vis = winVisibleFrom(ti->bmin, ti->bmax, eye, cfg_cam_ly, fr_far);
		float dx = ti->cen[0] - eye[0], dz = ti->cen[2] - eye[2];
		float dist = sqrtf(dx * dx + dz * dz);
		float ex = ti->cen[0] - eye2[0], ez = ti->cen[2] - eye2[2];
		float dist2 = sqrtf(ex * ex + ez * ez);
		bool want = vis || dist <= WIN_D_LOAD || dist2 <= WIN_D_LOAD ||
			winVisibleFrom(ti->bmin, ti->bmax, eye2, cfg_cam_ly, fr_far);
		ti->wanted = want;
		if (want)
			ti->lru = win_frame_no;
		if (!win_loading && vis && !chunks[i].resident)
		{
			win_geomiss_tiles++;
			any_miss = true;
		}
		if (!win_loading && ti->has_block && !want && dist > WIN_D_EVICT &&
		    !winTileInFlight(i))
			winEvictTile(i);
	}
	win_miss_this_frame = any_miss;
	if (!win_loading && any_miss)
		win_geomiss_frames++;
}

// Per-frame window service (called from flightLoop BEFORE the frame
// renders, with the flight's orbit time): mark + evict, then
// service installs under the adaptive per-frame cap. Build 24
// adaptation, evaluated on 30-frame window boundaries (the STAT
// cadence): a window with any miss widens the lookahead horizon
// (+2 s, to 8) and raises the install cap a tier; a clean window
// relaxes both a step toward base. The cap tiers: 256 KiB base,
// 1 MiB once the horizon has widened, 2 MiB at the 8 s ceiling.
static void geoWindowUpdate(float t)
{
	if (!cfg_window_active || !win_tiles)
		return;
	win_frame_no++;
	// Build 30: close out the PREVIOUS frame's TEXMISS flag
	// (binds happen in the render between the two service
	// calls); printStats(final) flushes the last frame's.
	if (texmiss_this_frame)
	{
		texmiss_frames++;
		texmiss_this_frame = false;
	}
	winMarkWanted(t);
	if (win_miss_this_frame)
		win_miss_in_window = true;
	if (win_frame_no % 30 == 0)
	{
		if (win_miss_in_window)
		{
			win_horizon += 2.0f;
			if (win_horizon > 8.0f)
				win_horizon = 8.0f;
		}
		else
		{
			win_horizon -= 1.0f;
			if (win_horizon < 4.0f)
				win_horizon = 4.0f;
		}
		win_miss_in_window = false;
	}
	win_cap_now = WIN_INSTALL_CAP;
	if (win_horizon >= 8.0f)
		win_cap_now = WIN_INSTALL_CAP_MAX;
	else if (win_horizon > 4.0f)
		win_cap_now = 1024u * 1024u;
	geoWindowService(win_cap_now, win_cam_eye);
	// Build 30 (streaming proof 1): texture service rides the
	// same pre-frame slot, after the geometry service --
	// geometry keeps queue priority (a missing tile is a hole
	// in the world; a missing texture is a checker for a frame
	// or two). No-op unless the streaming policy is live.
	texServiceFrame();
}

static void geoWindowClose(void)
{
	if (win_thread)
	{
		win_thread_run = false;
		threadJoin(win_thread, 2000000000ULL);
		threadFree(win_thread);
		win_thread = NULL;
	}
	if (win_arena)
		linearFree(win_arena);
	win_arena = NULL;
	for (int s = 0; s < WIN_SLOTS; s++)
	{
		free(win_stage[s]);
		win_stage[s] = NULL;
		win_slot_tile[s] = -1;
		win_slot_state[s] = 0;
		win_slot_off[s] = 0;
	}
	for (int i = 0; i < win_ntiles; i++)
	{
		free(chunks[i].draws);
		free(chunks[i].cells);
		// Build 27 (VIS): install-time tables + the tile-owned
		// segment arrays (chunks[i].segs only aliases them).
		free(chunks[i].vruns);
		free(chunks[i].cell_vis);
		free(chunks[i].seg_first);
		free(chunks[i].seg_nseg);
		free(win_tiles[i].segs);
		win_tiles[i].segs = NULL; win_tiles[i].seg_count = 0;
		// Build 30 (streaming proof 1): the tile's texture
		// demand index dies with the window.
		free(win_tiles[i].texset);
		win_tiles[i].texset = NULL; win_tiles[i].texset_n = 0;
		win_tiles[i].texset_bytes = 0;
		win_tiles[i].texset_built = false;
		chunks[i].draws = NULL; chunks[i].cells = NULL;
		chunks[i].vruns = NULL; chunks[i].vrun_count = 0;
		chunks[i].cell_vis = NULL;
		chunks[i].seg_first = NULL; chunks[i].seg_nseg = NULL;
		chunks[i].segs = NULL; chunks[i].seg_count = 0;
		chunks[i].verts = NULL; chunks[i].indices = NULL;
		chunks[i].resident = false;
	}
	free(win_tiles);
	win_tiles = NULL;
	win_ntiles = 0;
	win_cam_valid = false;
	fr_far = 900.0f;
}

// ============================================================================
// Build 31 section A -- village streaming (lane 2) + LOD (lane 3).
//
// vsLoadScan replaces loadRealData's whole-file read on the
// vstream arm: it scans the bundle like geoWindowLoad (headers +
// streamed verts for AABBs + the draws, which the texture demand
// index keys off), records per-chunk payload offsets, parses the
// VIS trailer, installs the ENTRY set synchronously (chunks
// within VS_D_LOAD of the visit focus, at their assigned LOD
// geo), and leaves the bundle file open. The per-frame service
// then installs wanted chunks in 128 KiB slices -- no frame ever
// eats a whole chunk read -- and never evicts (village1's full
// geometry is 22.75 MiB of linear; streaming here buys load
// TIME, not residency -- the B30 load complaint was the wait).
// Non-resident chunks neither render (sceneRender skips them)
// nor support walking ("no support = wall" is the walk design's
// own rule); the walk grid rebuilds over the grown resident set.
//
// LOD rides the same slot discipline: every chunk slot belongs
// to a converter tree (sidecar <level>-trees.bin, J3TL); a tree's
// slots hold the payload of the tree's current geo (0/1/2 =
// geo0 / tfrag1+tie2 / tfrag2+tie3 bundles). Swaps free the
// slot payloads and re-install at the new geo -- through the
// sliced service on village1, synchronously on citadel's
// preload path. Sphere tables of the LOD bundles append to the
// level's global table at parse; segment arrays live in the LOD
// tables (masters) and are copied into chunks at install, so
// chunk ownership matches unloadLevel's frees exactly.
// ============================================================================
#define VS_D_LOAD 110.0f         // entry + wanted radius, metres
                                 // (Build 32: 90 -> 110 -- the host
                                 // AABB census: 16 of village1's 17
                                 // chunks sit <= 35 m from spawn;
                                 // the one hole Nate saw, chunk 2,
                                 // sits at 97.1 m and costs 3,568 B
                                 // to include. The raise is ~free.)
#define VS_SLICE_BYTES (128u * 1024u)
#define LOD_BAND1 55.0f          // geo0 inside this (centre dist - radius)
#define LOD_BAND2 130.0f         // geo1 inside this, geo2 beyond
#define LOD_HYST 12.0f
#define LOD_DWELL_TICKS 2681234800ULL // Build 32: >= 10 s between
                                 // swaps of one tree (band-edge
                                 // hovering can't re-install)
#define LOD_MIN_TRIS 256         // Build 32: trees under this tri
                                 // count at BOTH geos never swap
                                 // (B31's 20-140 tri trees fluttered
                                 // geo1<->geo2 for nothing)

typedef struct { u32 vc, ic, dc; u32 off; } chunk_src;

typedef struct {
	chunk_src src[3];      // payload source per geo (geo0 always)
	float bmin[3], bmax[3], cen[3];
	int tree;              // LOD tree index, -1 = none
	int geo;               // assigned geo (the tree's, or 0)
	u8* stage;             // in-flight install staging (regular heap)
	u32 stage_have, stage_need;
	bool installing;
	bool lod_pending;      // Build 32: citadel LOD swap owes this
	                       // slot a sliced re-install (preload path)
	s32* texset;           // sorted unique draw tex_ids (geo0 draws)
	int texset_n;
} vs_slot;

static vs_slot* vs_slots = NULL;
static FILE* vs_files[3] = { NULL, NULL, NULL };
static bool vs_grid_dirty = false; // Build 31 legacy; Build 32's
                                   // grid is incremental (below)
// Build 32 (item 6): the loops publish their current view
// direction (unit XZ) here each frame; the install service
// orders candidates by view-discounted centroid distance so the
// VISIBLE set completes first (B31 ordered by AABB distance,
// which saturates -- 15 of 17 village chunks sit at 0.0 m).
static float vs_view_dx = 0.0f, vs_view_dz = 1.0f;
// Build 32 (item 3): true only inside lodAttachPreload's entry
// swap loop -- entry swaps keep the preload contract
// (synchronous); in-flight citadel swaps slice.
static bool lod_entry_sync = false;
// Build 32 (item 2): the walk ground grid lives in the walk
// section; its liveness flag + chunk hooks are declared here so
// the install/free paths above the walk section can call them.
static bool wg_live = false;
static bool walkGridAddChunk(int c);
static void walkGridRemoveChunk(int c);
static u64 vs_installs = 0, vs_install_bytes = 0;
static u64 vs_geomiss_tiles = 0, vs_geomiss_frames = 0;
static double vs_install_ms_sum = 0.0, vs_install_ms_max = 0.0;
static void vsTexDemandSlot(int c); // section B
static void vsTexService(void);     // section B
static void vsTexUnload(void);      // section B
static u32 vsRd32(const u8* p) { u32 v; memcpy(&v, p, 4); return v; }

typedef struct {
	u8 cat;                // 0 tfrag, 1 tie, 2 shrub
	u32 first[3], count[3], tris[3];
	float cen[3];
	float rad;
	int geo;
	u64 last_swap_tick;    // Build 32: dwell floor (LOD_DWELL_TICKS)
} lod_tree;
static lod_tree* lod_trees = NULL;
static int lod_ntrees = 0;
static j3d_seg** lod_segs[3] = { NULL, NULL, NULL };
static u32* lod_seg_counts[3] = { NULL, NULL, NULL };
static u32 lod_tab_n[3] = { 0, 0, 0 };
static u64 lod_swaps = 0;
static int lod_eval_cd = 0;

static float vsAabbDistXZ(const vs_slot* sl, float x, float z)
{
	float dx = 0.0f, dz = 0.0f;
	if (x < sl->bmin[0]) dx = sl->bmin[0] - x;
	else if (x > sl->bmax[0]) dx = x - sl->bmax[0];
	if (z < sl->bmin[2]) dz = sl->bmin[2] - z;
	else if (z > sl->bmax[2]) dz = z - sl->bmax[2];
	return sqrtf(dx * dx + dz * dz);
}

// A slot is void at its assigned geo when its tree carries
// fewer chunks there than at geo0 (see vsPumpInstall).
static bool vsSlotVoid(int c)
{
	const vs_slot* sl = &vs_slots[c];
	return lod_on && sl->tree >= 0 &&
		(u32)(c - (int)lod_trees[sl->tree].first[0]) >=
			lod_trees[sl->tree].count[sl->geo];
}

static int vsTabIndex(int c)
{
	const vs_slot* sl = &vs_slots[c];
	if (lod_on && sl->tree >= 0)
	{
		const lod_tree* t = &lod_trees[sl->tree];
		return (int)(t->first[sl->geo] + (u32)(c - (int)t->first[0]));
	}
	return c;
}

// Free a chunk's installed payload (NOT its draws -- installs
// replace those, unloadLevel frees the final set). Mirrors
// unloadLevel's per-chunk frees so ownership stays uniform.
static void chunkFreePayload(j3d_chunk* ch)
{
	// Build 32: the walk grid unlinks this chunk's triangles
	// BEFORE its verts go (the unlink walks the same index
	// buffer the grid was built from). No-op unless the grid
	// is live (walk mode) and the chunk is resident.
	if (wg_live && ch->resident && ch->verts && ch->indices)
		walkGridRemoveChunk((int)(ch - chunks));
	if (ch->verts) linearFree(ch->verts);
	if (ch->indices) linearFree(ch->indices);
	free(ch->cells);
	free(ch->vruns);
	free(ch->cell_vis);
	free(ch->segs);
	free(ch->seg_first);
	free(ch->seg_nseg);
	ch->verts = NULL; ch->indices = NULL;
	ch->cells = NULL; ch->cell_count = 0;
	ch->segs = NULL; ch->seg_count = 0;
	ch->seg_first = NULL; ch->seg_nseg = NULL;
	ch->vruns = NULL; ch->vrun_count = 0;
	ch->cell_vis = NULL;
	ch->resident = false;
}

// Turn a fully staged payload into a resident chunk: linear
// copies, per-geo draws + segment copies under LOD, the VIS
// index, and the cell partition -- loadRealData's per-chunk
// work, at install time.
static bool vsFinalizeChunk(int c)
{
	j3d_chunk* ch = &chunks[c];
	vs_slot* sl = &vs_slots[c];
	const chunk_src* s = &sl->src[sl->geo];
	const u8* st = sl->stage;
	ch->verts = (vertex*)linearAlloc(sizeof(vertex) * s->vc);
	ch->indices = (u16*)linearAlloc(sizeof(u16) * s->ic);
	if (!ch->verts || !ch->indices)
	{
		if (ch->verts) linearFree(ch->verts);
		if (ch->indices) linearFree(ch->indices);
		ch->verts = NULL; ch->indices = NULL;
		return false;
	}
	memcpy(ch->verts, st, sizeof(vertex) * s->vc);
	memcpy(ch->indices, st + sizeof(vertex) * s->vc, sizeof(u16) * s->ic);
	if (lod_on)
	{
		j3d_draw* nd = (j3d_draw*)malloc(sizeof(j3d_draw) * (s->dc ? s->dc : 1));
		if (!nd)
		{
			linearFree(ch->verts); linearFree(ch->indices);
			ch->verts = NULL; ch->indices = NULL;
			return false;
		}
		memcpy(nd, st + sizeof(vertex) * s->vc + sizeof(u16) * s->ic,
			sizeof(j3d_draw) * s->dc);
		free(ch->draws);
		ch->draws = nd;
		int ti = vsTabIndex(c);
		u32 nsg = lod_seg_counts[sl->geo] ?
			lod_seg_counts[sl->geo][ti] : 0;
		free(ch->segs);
		ch->segs = NULL; ch->seg_count = 0;
		if (nsg)
		{
			ch->segs = (j3d_seg*)malloc(sizeof(j3d_seg) * nsg);
			if (ch->segs)
			{
				memcpy(ch->segs, lod_segs[sl->geo][ti],
					sizeof(j3d_seg) * nsg);
				ch->seg_count = nsg;
			}
		}
		if (ch->segs)
			visIndexChunkSegs(ch);
	}
	ch->vcount = s->vc; ch->icount = s->ic; ch->dcount = s->dc;
	s32* tsp = NULL;
	if (cfg_vis_active && vis_has && ch->segs)
		tsp = visTriSphere(ch);
	if (cfg_cull_active && cfg_cell_size > 0.0f)
		buildCellPartition(ch, cfg_cell_size, tsp);
	free(tsp);
	ch->resident = true;
	vsTexDemandSlot(c);
	return true;
}

// Begin (or resume) the sliced install of slot c at its
// assigned geo. budget == 0 = pump until done (entry + citadel
// swaps). Returns 1 resident, 0 in progress, -1 failed (the
// slot stays non-resident; the service retries on later frames
// -- a hole for a while beats a stall, and a persistent failure
// shows in the geomiss counters, not a hang).
static int vsPumpInstall(int c, u32 budget)
{
	vs_slot* sl = &vs_slots[c];
	j3d_chunk* ch = &chunks[c];
	if (ch->resident)
		return 1;
	// Void slot: at this geo the tree has fewer chunks than at
	// geo0; the slot's payload does not exist at this geo and
	// never installs (nothing to draw -- the tree's other slots
	// carry the region at this detail).
	if (vsSlotVoid(c))
		return 1;
	const chunk_src* s = &sl->src[sl->geo];
	if (!sl->installing)
	{
		sl->stage_need = (u32)(sizeof(vertex) * s->vc +
			sizeof(u16) * s->ic + sizeof(j3d_draw) * s->dc);
		sl->stage = (u8*)malloc(sl->stage_need ? sl->stage_need : 1);
		if (!sl->stage)
			return -1;
		sl->stage_have = 0;
		sl->installing = true;
	}
	FILE* f = vs_files[sl->geo];
	if (!f)
		return -1;
	u64 t0 = svcGetSystemTick();
	while (sl->stage_have < sl->stage_need)
	{
		u32 want = sl->stage_need - sl->stage_have;
		if (budget && want > budget)
			want = budget;
		if (fseek(f, (long)s->off + 12 + (long)sl->stage_have, SEEK_SET) != 0 ||
		    fread(sl->stage + sl->stage_have, 1, want, f) != want)
		{
			free(sl->stage);
			sl->stage = NULL;
			sl->installing = false;
			return -1;
		}
		sl->stage_have += want;
		if (budget)
			break; // one slice per frame
	}
	if (sl->stage_have < sl->stage_need)
		return 0;
	u64 t1 = svcGetSystemTick();
	bool ok = vsFinalizeChunk(c);
	double ms = (t1 - t0) / 268123.480 /* TICKS_PER_MS (defined later) */;
	free(sl->stage);
	sl->stage = NULL;
	sl->installing = false;
	if (!ok)
		return -1;
	vs_installs++;
	vs_install_bytes += sl->stage_need;
	vs_install_ms_sum += ms;
	if (ms > vs_install_ms_max)
		vs_install_ms_max = ms;
	{
		char buf[192];
		snprintf(buf, sizeof(buf),
			"VSINSTALL chunk=%d geo=%d bytes=%lu ms=%.1f\n",
			c, sl->geo, (unsigned long)sl->stage_need, ms);
		logLine(buf);
	}
	return 1;
}

static void vsSyncInstall(int c)
{
	int guard = 0;
	while (vsPumpInstall(c, 0) == 0 && guard++ < 100000)
		;
}

// VIS trailer parse that APPENDS the bundle's spheres to the
// level's global table (the LOD bundles' spheres join geo0's)
// and offsets the segment sphere ids by the append base.
// visParseTrailer's format logic, additive variant.
static bool visParseTrailerAppend(FILE* f, u32 nch,
	j3d_seg*** out_segs, u32** out_counts)
{
	*out_segs = NULL;
	*out_counts = NULL;
	char magic[4];
	u32 version = 0, ns = 0, ncv = 0;
	if (fread(magic, 1, 4, f) != 4 || memcmp(magic, "J3DV", 4) != 0 ||
	    fread(&version, 4, 1, f) != 1 || version != 1 ||
	    fread(&ns, 4, 1, f) != 1 || ns == 0 || ns > 100000)
		return false;
	u32 base = vis_nspheres;
	j3d_sphere* sph = (j3d_sphere*)realloc(vis_spheres,
		sizeof(j3d_sphere) * (base + ns));
	u8* verd = (u8*)realloc(vis_sphere_vis, base + ns);
	j3d_seg** segs = (j3d_seg**)calloc(nch, sizeof(j3d_seg*));
	u32* counts = (u32*)calloc(nch, sizeof(u32));
	if (!sph || !verd || !segs || !counts)
	{
		free(segs);
		free(counts);
		return false; // vis_spheres may have moved; counts unchanged
	}
	vis_spheres = sph;
	vis_sphere_vis = verd;
	memset(vis_sphere_vis + base, 0, ns);
	if (fread(vis_spheres + base, sizeof(j3d_sphere), ns, f) != ns)
		goto bad;
	if (fread(&ncv, 4, 1, f) != 1 || ncv != nch)
		goto bad;
	for (u32 c = 0; c < nch; c++)
	{
		u32 nsg = 0;
		if (fread(&nsg, 4, 1, f) != 1 || nsg > 1000000)
			goto bad;
		counts[c] = nsg;
		if (nsg)
		{
			segs[c] = (j3d_seg*)malloc(sizeof(j3d_seg) * nsg);
			if (!segs[c])
				goto bad;
			if (fread(segs[c], sizeof(j3d_seg), nsg, f) != nsg)
				goto bad;
			for (u32 sgi = 0; sgi < nsg; sgi++)
				segs[c][sgi].sphere += base;
		}
	}
	vis_nspheres = base + ns;
	*out_segs = segs;
	*out_counts = counts;
	return true;
bad:
	if (segs)
		for (u32 c = 0; c < nch; c++)
			free(segs[c]);
	free(segs);
	free(counts);
	return false;
}

// Scan one bundle file's chunk table (headers + payload skips)
// into tab[]. The stream position ends at the trailer.
static bool lodScanTable(FILE* f, chunk_src** out_tab, u32* out_n)
{
	*out_tab = NULL;
	*out_n = 0;
	char magic[4];
	u32 version = 0, ntex = 0, nch = 0;
	if (fread(magic, 1, 4, f) != 4 || memcmp(magic, "J3DL", 4) != 0 ||
	    fread(&version, 4, 1, f) != 1 || version != 3 ||
	    fread(&ntex, 4, 1, f) != 1)
		return false;
	for (u32 t = 0; t < ntex; t++)
	{
		u16 w, h;
		u8 fmt, max_level;
		u32 tb;
		if (fread(&w, 2, 1, f) != 1 || fread(&h, 2, 1, f) != 1 ||
		    fread(&fmt, 1, 1, f) != 1 || fread(&max_level, 1, 1, f) != 1 ||
		    fread(&tb, 4, 1, f) != 1 || fseek(f, tb, SEEK_CUR) != 0)
			return false;
	}
	if (fread(&nch, 4, 1, f) != 1 || nch == 0 || nch > MAX_CHUNKS)
		return false;
	chunk_src* tab = (chunk_src*)calloc(nch, sizeof(chunk_src));
	if (!tab)
		return false;
	for (u32 c = 0; c < nch; c++)
	{
		tab[c].off = (u32)ftell(f);
		if (fread(&tab[c].vc, 4, 1, f) != 1 ||
		    fread(&tab[c].ic, 4, 1, f) != 1 ||
		    fread(&tab[c].dc, 4, 1, f) != 1 ||
		    fseek(f, (long)(sizeof(vertex) * tab[c].vc +
			sizeof(u16) * tab[c].ic +
			sizeof(j3d_draw) * tab[c].dc), SEEK_CUR) != 0)
		{
			free(tab);
			return false;
		}
	}
	*out_tab = tab;
	*out_n = nch;
	return true;
}

// LOD attach, common to both arms. geo0_segs/geo0_counts are the
// geo0 trailer's arrays (ownership moves into the LOD tables).
// Slots + their geo0 sources + AABBs must already exist (the
// vstream scan, or lodAttachPreload's own pass). On success the
// trees are assigned their entry geos; on any failure the
// reason is logged and geo0's arrays are handed back untouched
// (the caller assigns them to chunks the B30 way).
static bool lodTryAttach(j3d_seg** geo0_segs, u32* geo0_counts,
	float focus_x, float focus_z)
{
	char buf[256];
	char path[160];
	// Sidecar: <level>-trees.bin (J3TL).
	snprintf(path, sizeof(path), "sdmc:/jak3ds/%s-trees.bin", cur_level_id);
	FILE* sf = fopen(path, "rb");
	if (!sf)
	{
		snprintf(buf, sizeof(buf),
			"LOD off: no sidecar %s (level default arm stays geo0)\n", path);
		logLine(buf);
		return false;
	}
	u8* sbuf = NULL;
	long ssize = 0;
	fseek(sf, 0, SEEK_END);
	ssize = ftell(sf);
	fseek(sf, 0, SEEK_SET);
	sbuf = (u8*)malloc((size_t)ssize);
	if (!sbuf || ssize < 12 || fread(sbuf, 1, (size_t)ssize, sf) != (size_t)ssize)
	{
		free(sbuf);
		fclose(sf);
		logLine("LOD off: sidecar unreadable\n");
		return false;
	}
	fclose(sf);
	if (memcmp(sbuf, "J3TL", 4) != 0 || vsRd32(sbuf + 4) != 1 ||
	    vsRd32(sbuf + 8) != 3)
	{
		free(sbuf);
		logLine("LOD off: sidecar bad magic/version/ngeo\n");
		return false;
	}
	// Records: per geo { u32 tree_count, tree_count x
	// { u8 cat, u8 rsv[3], u32 first, u32 count, u32 tris } }.
	const u8* p = sbuf + 12;
	const u8* end = sbuf + ssize;
	int ntrees = -1;
	lod_tree* trees = NULL;
	bool ok = true;
	for (int g = 0; g < 3 && ok; g++)
	{
		if (p + 4 > end)
			ok = false;
		else
		{
			u32 tc = vsRd32(p);
			p += 4;
			if (tc == 0 || tc > 64 || p + (size_t)tc * 16 > end)
				ok = false;
			else if (g == 0)
			{
				ntrees = (int)tc;
				trees = (lod_tree*)calloc(tc, sizeof(lod_tree));
				if (!trees)
					ok = false;
			}
			else if ((int)tc != ntrees)
				ok = false;
			if (ok)
				for (u32 t = 0; t < tc; t++, p += 16)
				{
					u8 cat = p[0];
					u32 first = vsRd32(p + 4), count = vsRd32(p + 8);
					u32 tris = vsRd32(p + 12);
					if (g == 0)
					{
						trees[t].cat = cat;
						trees[t].first[0] = first;
						trees[t].count[0] = count;
						trees[t].tris[0] = tris;
					}
					else
					{
						if (trees[t].cat != cat ||
						    (cat == 2 &&
						     trees[t].count[0] != count))
							ok = false; // order/shrub drift
						trees[t].first[g] = first;
						trees[t].count[g] = count;
						trees[t].tris[g] = tris;
					}
				}
		}
	}
	free(sbuf);
	if (!ok || !trees)
	{
		free(trees);
		logLine("LOD off: sidecar tables inconsistent across geos\n");
		return false;
	}
	// Tree ranges must partition each geo's chunk space; geo0's
	// must partition THIS level's loaded chunk count.
	for (int g = 0; g < 3 && ok; g++)
	{
		u32 expect = 0;
		for (int t = 0; t < ntrees; t++)
		{
			if (trees[t].first[g] != expect)
				ok = false;
			expect += trees[t].count[g];
		}
		if (g == 0 && (int)expect != num_chunks)
			ok = false;
		if (g > 0)
			lod_tab_n[g] = expect; // checked against the bundle below
	}
	if (!ok)
	{
		free(trees);
		logLine("LOD off: tree ranges do not partition the chunk space\n");
		return false;
	}
	// Open + scan the two LOD bundles; append their trailers.
	chunk_src* tab1 = NULL, * tab2 = NULL;
	u32 n1 = 0, n2 = 0;
	FILE* f1 = NULL, * f2 = NULL;
	j3d_seg** segs1 = NULL, ** segs2 = NULL;
	u32* cnt1 = NULL, * cnt2 = NULL;
	snprintf(path, sizeof(path), "sdmc:/jak3ds/%s-lod1.bin", cur_level_id);
	f1 = fopen(path, "rb");
	snprintf(buf, sizeof(buf), "sdmc:/jak3ds/%s-lod2.bin", cur_level_id);
	f2 = fopen(buf, "rb");
	if (!f1 || !f2 || !lodScanTable(f1, &tab1, &n1) ||
	    !lodScanTable(f2, &tab2, &n2) ||
	    n1 != lod_tab_n[1] || n2 != lod_tab_n[2])
	{
		ok = false;
	}
	if (ok && !visParseTrailerAppend(f1, n1, &segs1, &cnt1))
		ok = false;
	if (ok && !visParseTrailerAppend(f2, n2, &segs2, &cnt2))
		ok = false;
	if (!ok)
	{
		if (segs1) { for (u32 c = 0; c < n1; c++) free(segs1[c]); free(segs1); }
		if (segs2) { for (u32 c = 0; c < n2; c++) free(segs2[c]); free(segs2); }
		free(cnt1); free(cnt2);
		free(tab1); free(tab2);
		if (f1) fclose(f1);
		if (f2) fclose(f2);
		free(trees);
		logLine("LOD off: LOD bundle scan/trailer failed validation\n");
		return false;
	}
	// Commit. Slot sources for geos 1/2 come from the tables via
	// vsTabIndex at install time; the tables themselves are
	// reachable through the trees, so only the files, segment
	// masters and counts need keeping.
	vs_files[1] = f1;
	vs_files[2] = f2;
	lod_segs[0] = geo0_segs;
	lod_seg_counts[0] = geo0_counts;
	lod_segs[1] = segs1; lod_seg_counts[1] = cnt1;
	lod_segs[2] = segs2; lod_seg_counts[2] = cnt2;
	lod_tab_n[0] = (u32)num_chunks;
	// Per-slot sources for geos 1/2 (flat arrays indexed by the
	// bundle's own chunk index).
	{
		// stash the tables where vsPumpInstall can reach them:
		// slot src[g] is filled per slot below from the tables.
		for (int t = 0; t < ntrees; t++)
			for (u32 k = 0; k < trees[t].count[0]; k++)
			{
				int c = (int)(trees[t].first[0] + k);
				vs_slots[c].tree = t;
				if (k < trees[t].count[1])
					vs_slots[c].src[1] =
						tab1[trees[t].first[1] + k];
				if (k < trees[t].count[2])
					vs_slots[c].src[2] =
						tab2[trees[t].first[2] + k];
			}
	}
	free(tab1);
	free(tab2);
	lod_trees = trees;
	lod_ntrees = ntrees;
	lod_on = true;
	// Tree centres/radii from the geo0 slots' AABBs; entry
	// assignment by the band rule (no hysteresis at entry).
	for (int t = 0; t < ntrees; t++)
	{
		lod_tree* tr = &lod_trees[t];
		float mn[3] = { 1e30f, 1e30f, 1e30f };
		float mx[3] = { -1e30f, -1e30f, -1e30f };
		for (u32 k = 0; k < tr->count[0]; k++)
		{
			const vs_slot* sl = &vs_slots[tr->first[0] + k];
			for (int a = 0; a < 3; a++)
			{
				if (sl->bmin[a] < mn[a]) mn[a] = sl->bmin[a];
				if (sl->bmax[a] > mx[a]) mx[a] = sl->bmax[a];
			}
		}
		if (tr->count[0] == 0)
		{
			tr->cen[0] = focus_x; tr->cen[1] = 0.0f; tr->cen[2] = focus_z;
			tr->rad = 0.0f;
		}
		else
		{
			for (int a = 0; a < 3; a++)
				tr->cen[a] = (mn[a] + mx[a]) * 0.5f;
			float r = 0.0f;
			for (u32 k = 0; k < tr->count[0]; k++)
			{
				const vs_slot* sl = &vs_slots[tr->first[0] + k];
				float dx = sl->cen[0] - tr->cen[0];
				float dz = sl->cen[2] - tr->cen[2];
				float d = sqrtf(dx * dx + dz * dz);
				if (d > r) r = d;
			}
			tr->rad = r;
		}
		float dx = tr->cen[0] - focus_x, dz = tr->cen[2] - focus_z;
		float d = sqrtf(dx * dx + dz * dz) - tr->rad;
		if (d < 0.0f) d = 0.0f;
		tr->geo = d < LOD_BAND1 ? 0 : d < LOD_BAND2 ? 1 : 2;
		if (tr->cat == 2)
			tr->geo = 0; // shrub: identical content at every geo
		for (u32 k = 0; k < tr->count[0]; k++)
			vs_slots[tr->first[0] + k].geo = tr->geo;
	}
	{
		int h[3] = { 0, 0, 0 };
		for (int t = 0; t < ntrees; t++)
			h[lod_trees[t].geo]++;
		snprintf(buf, sizeof(buf),
			"LOD on level=%s trees=%d entry_geo=[%d %d %d] bands=%.0f/%.0f hyst=%.0f spheres_total=%lu\n",
			cur_level_id, ntrees, h[0], h[1], h[2],
			LOD_BAND1, LOD_BAND2, LOD_HYST,
			(unsigned long)vis_nspheres);
		logLine(buf);
	}
	return true;
}

// Swap one tree to a new geo. Village1 (vstream): free the
// payloads; the frame service re-installs wanted slots at the
// new geo. Citadel (preload): B31 re-installed synchronously,
// every slot (24 installs summing 2,867 ms inside a 90 s
// flight); Build 32 marks the slots pending and
// lodPreloadServiceFrame slices them in at VS_SLICE_BYTES per
// frame, the village discipline -- EXCEPT during
// lodAttachPreload's entry assignment (lod_entry_sync), where
// the preload contract still rules.
static void lodSwapTree(lod_tree* tr, int geo)
{
	tr->geo = geo;
	tr->last_swap_tick = svcGetSystemTick();
	lod_swaps++;
	char buf[192];
	snprintf(buf, sizeof(buf),
		"LOD swap tree=%d cat=%d geo=%d chunks=%lu tris=%lu\n",
		(int)(tr - lod_trees), (int)tr->cat, geo,
		(unsigned long)tr->count[geo],
		(unsigned long)tr->tris[geo]);
	logLine(buf);
	for (u32 k = 0; k < tr->count[0]; k++)
	{
		int c = (int)(tr->first[0] + k);
		vs_slot* sl = &vs_slots[c];
		sl->geo = geo;
		if (sl->installing)
		{
			free(sl->stage);
			sl->stage = NULL;
			sl->installing = false;
		}
		if (chunks[c].resident)
			chunkFreePayload(&chunks[c]);
		if (!vstream_on)
		{
			if (lod_entry_sync)
				vsSyncInstall(c);
			else
				sl->lod_pending = true; // Build 32: sliced by
				                        // lodPreloadServiceFrame
		}
		// Build 32: no vs_grid_dirty -- the grid is incremental;
		// chunkFreePayload unlinked the old geo above and the
		// install service links the new one on completion.
	}
}

// Build 32 (item 3): citadel's sliced swap service. One slot at
// a time, VS_SLICE_BYTES per frame, first-pending-first-served;
// a swapped tree's chunks are holes for a few frames (the
// renderer skips non-resident chunks on this path too) instead
// of one synchronous multi-second stall per swap.
static void lodPreloadServiceFrame(void)
{
	if (!lod_on || vstream_on || !vs_slots)
		return;
	int active = -1;
	for (int c = 0; c < num_chunks; c++)
		if (vs_slots[c].installing)
		{
			active = c;
			break;
		}
	if (active < 0)
		for (int c = 0; c < num_chunks; c++)
			if (vs_slots[c].lod_pending)
			{
				active = c;
				break;
			}
	if (active < 0)
		return;
	int r = vsPumpInstall(active, VS_SLICE_BYTES);
	if (r == 1)
		vs_slots[active].lod_pending = false;
	// r < 0 (read/alloc failure): stays pending and retries --
	// the village service's discipline; a persistent failure
	// shows as a hole + the swap line, never a hang.
}

static void lodServiceFrame(float focus_x, float focus_z)
{
	if (!lod_on)
		return;
	if (++lod_eval_cd < 15)
		return;
	lod_eval_cd = 0;
	u64 dwell_now = svcGetSystemTick();
	for (int t = 0; t < lod_ntrees; t++)
	{
		lod_tree* tr = &lod_trees[t];
		if (tr->cat == 2 || tr->count[0] == 0)
			continue;
		float dx = tr->cen[0] - focus_x, dz = tr->cen[2] - focus_z;
		float d = sqrtf(dx * dx + dz * dz) - tr->rad;
		if (d < 0.0f) d = 0.0f;
		int want = d < LOD_BAND1 ? 0 : d < LOD_BAND2 ? 1 : 2;
		if (want == tr->geo)
			continue;
		// Build 32 dwell floor + minimum-tri floor: a tree that
		// swapped < 10 s ago holds its geo whatever the bands
		// say, and a tree tiny at both geos never swaps at all
		// (B31: trees 1/3, 20-140 tris, fluttered geo1<->geo2
		// four times each; tree-4's 11 MB re-installs x3 are
		// what the dwell is really for).
		if (tr->last_swap_tick &&
		    dwell_now - tr->last_swap_tick < LOD_DWELL_TICKS)
			continue;
		if (tr->tris[tr->geo] < LOD_MIN_TRIS &&
		    tr->tris[want] < LOD_MIN_TRIS)
			continue;
		if (want < tr->geo)
		{
			float hi_t = want == 0 ? LOD_BAND1 : LOD_BAND2;
			if (d > hi_t - LOD_HYST)
				continue;
		}
		else
		{
			float hi = tr->geo == 0 ? LOD_BAND1 : LOD_BAND2;
			if (d < hi + LOD_HYST)
				continue;
		}
		lodSwapTree(tr, want);
	}
}

// The vstream geometry load: scan, trailer, LOD attach, entry
// installs. Mirrors loadRealData's contract (real_mode set on
// success; a failed scan is a failed load).
static bool vsLoadScan(void)
{
	char path[128];
	snprintf(path, sizeof(path), "sdmc:/jak3ds/%s", cfg_data);
	FILE* f = fopen(path, "rb");
	if (!f)
		return loadFail("vs-open", path);
	char magic[4];
	u32 version = 0, ntex = 0, nch = 0;
	if (fread(magic, 1, 4, f) != 4 || memcmp(magic, "J3DL", 4) != 0 ||
	    fread(&version, 4, 1, f) != 1 || version != 3 ||
	    fread(&ntex, 4, 1, f) != 1)
	{
		fclose(f);
		return loadFail("vs-header", path);
	}
	bundle_textures = ntex;
	for (u32 t = 0; t < ntex; t++)
	{
		u16 w, h;
		u8 fmt, max_level;
		u32 tb;
		if (fread(&w, 2, 1, f) != 1 || fread(&h, 2, 1, f) != 1 ||
		    fread(&fmt, 1, 1, f) != 1 || fread(&max_level, 1, 1, f) != 1 ||
		    fread(&tb, 4, 1, f) != 1 || fseek(f, tb, SEEK_CUR) != 0)
		{
			fclose(f);
			return loadFail("vs-texrec", path);
		}
	}
	if (fread(&nch, 4, 1, f) != 1 || nch == 0 || nch > MAX_CHUNKS)
	{
		fclose(f);
		return loadFail("vs-nch", path);
	}
	vs_slots = (vs_slot*)calloc(nch, sizeof(vs_slot));
	vertex* scratch = (vertex*)malloc(sizeof(vertex) * 60000);
	if (!vs_slots || !scratch)
	{
		free(vs_slots); vs_slots = NULL;
		free(scratch);
		fclose(f);
		return loadFail("vs-alloc", path);
	}
	num_chunks = (int)nch;
	loadProgress("Geometry", 0, nch);
	for (u32 c = 0; c < nch; c++)
	{
		vs_slot* sl = &vs_slots[c];
		sl->tree = -1;
		sl->geo = 0;
		sl->src[0].off = (u32)ftell(f);
		if (fread(&sl->src[0].vc, 4, 1, f) != 1 ||
		    fread(&sl->src[0].ic, 4, 1, f) != 1 ||
		    fread(&sl->src[0].dc, 4, 1, f) != 1 ||
		    sl->src[0].vc > 60000)
			goto scanfail;
		j3d_chunk* ch = &chunks[c];
		ch->vcount = sl->src[0].vc;
		ch->icount = sl->src[0].ic;
		ch->dcount = sl->src[0].dc;
		ch->resident = false;
		if (fread(scratch, sizeof(vertex), sl->src[0].vc, f) != sl->src[0].vc)
			goto scanfail;
		for (int a = 0; a < 3; a++)
		{
			sl->bmin[a] = 1e30f;
			sl->bmax[a] = -1e30f;
			sl->cen[a] = 0.0f;
		}
		for (u32 v = 0; v < sl->src[0].vc; v++)
			for (int a = 0; a < 3; a++)
			{
				float p = scratch[v].position[a];
				if (p < sl->bmin[a]) sl->bmin[a] = p;
				if (p > sl->bmax[a]) sl->bmax[a] = p;
				sl->cen[a] += p;
			}
		if (sl->src[0].vc)
			for (int a = 0; a < 3; a++)
				sl->cen[a] /= (float)sl->src[0].vc;
		if (fseek(f, (long)sl->src[0].ic * 2, SEEK_CUR) != 0)
			goto scanfail;
		ch->draws = (j3d_draw*)malloc(sizeof(j3d_draw) *
			(sl->src[0].dc ? sl->src[0].dc : 1));
		if (!ch->draws ||
		    fread(ch->draws, sizeof(j3d_draw), sl->src[0].dc, f) !=
			sl->src[0].dc)
			goto scanfail;
		// The chunk's texture demand set (sorted unique ids).
		{
			s32* ids = (s32*)malloc(sizeof(s32) *
				(sl->src[0].dc ? sl->src[0].dc : 1));
			int n = 0;
			if (ids)
			{
				for (u32 d = 0; d < sl->src[0].dc; d++)
				{
					s32 id = ch->draws[d].tex_id;
					bool seen = false;
					for (int q = 0; q < n; q++)
						if (ids[q] == id) { seen = true; break; }
					if (!seen)
						ids[n++] = id;
				}
				for (int a = 0; a < n; a++)
					for (int b = a + 1; b < n; b++)
						if (ids[b] < ids[a])
						{
							s32 tmp = ids[a]; ids[a] = ids[b];
							ids[b] = tmp;
						}
				sl->texset = ids;
				sl->texset_n = n;
			}
		}
		real_total_verts += sl->src[0].vc;
		real_total_draws += sl->src[0].dc;
		real_total_tris += sl->src[0].ic / 3;
		loadProgress("Geometry", c + 1, nch);
	}
	free(scratch);
	scratch = NULL;
	vs_files[0] = f;
	// VIS trailer (B30's rule: absent/bad is never a failed load).
	vis_has = false;
	{
		j3d_seg** vsegs = NULL;
		u32* vcounts = NULL;
		if (visParseTrailer(f, nch, &vsegs, &vcounts))
		{
			vis_has = true;
			vis_total_segs = 0;
			for (u32 c = 0; c < nch; c++)
				vis_total_segs += vcounts[c];
			// LOD gets first claim on the trailer arrays (its
			// tables own the masters); without LOD the chunks
			// take them directly, exactly as B30.
			float fx = visit_walk ? 0.0f : 11.0f;
			float fz = visit_walk ? -30.0f : 21.0f;
			bool attached = cfg_lod != 0 &&
				lodTryAttach(vsegs, vcounts, fx, fz);
			if (!attached)
			{
				for (u32 c = 0; c < nch; c++)
				{
					chunks[c].segs = vsegs[c];
					chunks[c].seg_count = vcounts[c];
					visIndexChunkSegs(&chunks[c]);
				}
				free(vsegs);
				free(vcounts);
			}
		}
		else
			logLine("VIS absent/bad, continuing unculled-by-group\n");
	}
	// Entry installs: wanted at the visit focus, at the
	// assigned geo, synchronously (the spawn view must be whole
	// when the player exists -- the load complaint was the WAIT,
	// and the wait is now only the entry set's share).
	{
		float fx = visit_walk ? 0.0f : 11.0f;
		float fz = visit_walk ? -30.0f : 21.0f;
		int entry = 0;
		u64 bytes = 0;
		for (int c = 0; c < num_chunks; c++)
		{
			if (vsAabbDistXZ(&vs_slots[c], fx, fz) <= VS_D_LOAD)
			{
				vsSyncInstall(c);
				if (chunks[c].resident)
				{
					entry++;
					bytes += vs_slots[c].stage_need;
				}
			}
		}
		char buf[256];
		snprintf(buf, sizeof(buf),
			"VSTREAM level=%s chunks=%d entry=%d entry_bytes=%llu D_load=%.0f mode=%s lod=%d\n",
			cur_level_id, num_chunks, entry,
			(unsigned long long)bytes, VS_D_LOAD,
			visit_walk ? "walk" : "flight", lod_on ? 1 : 0);
		logLine(buf);
	}
	if (vis_has)
	{
		char vbuf[224];
		snprintf(vbuf, sizeof(vbuf),
			"VIS spheres=%lu segments=%lu (vstream: vruns build per install)\n",
			(unsigned long)vis_nspheres,
			(unsigned long)vis_total_segs);
		logLine(vbuf);
	}
	real_mode = true;
	return true;
scanfail:
	free(scratch);
	for (int c = 0; c < num_chunks; c++)
	{
		free(chunks[c].draws);
		chunks[c].draws = NULL;
		free(vs_slots[c].texset);
		vs_slots[c].texset = NULL;
	}
	free(vs_slots);
	vs_slots = NULL;
	num_chunks = 0;
	fclose(f);
	return loadFail("vs-scan", "chunk");
}

// Citadel's LOD arm: the geometry already loaded the B30 way;
// this builds the slot tables (geo0 sources from a header scan
// of the same file, AABBs from the resident verts), attaches
// LOD, and performs the entry assignment's swaps synchronously.
static bool lodAttachPreload(void)
{
	if (cfg_lod == 0 || num_chunks == 0)
		return false;
	{
		// Cheap gate: no sidecar, no LOD work at all (keeps
		// levels without LOD data on the exact B30 path).
		char spath[160];
		snprintf(spath, sizeof(spath), "sdmc:/jak3ds/%s-trees.bin",
			cur_level_id);
		FILE* sf = fopen(spath, "rb");
		if (!sf)
			return false;
		fclose(sf);
	}
	vs_slots = (vs_slot*)calloc(num_chunks, sizeof(vs_slot));
	if (!vs_slots)
		return false;
	for (int c = 0; c < num_chunks; c++)
	{
		vs_slot* sl = &vs_slots[c];
		sl->tree = -1;
		sl->geo = 0;
		sl->src[0].vc = chunks[c].vcount;
		sl->src[0].ic = chunks[c].icount;
		sl->src[0].dc = chunks[c].dcount;
		for (int a = 0; a < 3; a++)
		{
			sl->bmin[a] = 1e30f;
			sl->bmax[a] = -1e30f;
			sl->cen[a] = 0.0f;
		}
		for (u32 v = 0; v < chunks[c].vcount; v++)
			for (int a = 0; a < 3; a++)
			{
				float p = chunks[c].verts[v].position[a];
				if (p < sl->bmin[a]) sl->bmin[a] = p;
				if (p > sl->bmax[a]) sl->bmax[a] = p;
				sl->cen[a] += p;
			}
		if (chunks[c].vcount)
			for (int a = 0; a < 3; a++)
				sl->cen[a] /= (float)chunks[c].vcount;
	}
	// geo0 payload offsets from a header scan of the same file
	// (kept open: swap-backs read from it).
	char path[128];
	snprintf(path, sizeof(path), "sdmc:/jak3ds/%s", cfg_data);
	FILE* f = fopen(path, "rb");
	chunk_src* tab0 = NULL;
	u32 n0 = 0;
	if (!f || !lodScanTable(f, &tab0, &n0) || (int)n0 != num_chunks)
	{
		if (f) fclose(f);
		free(tab0);
		free(vs_slots);
		vs_slots = NULL;
		return false;
	}
	for (int c = 0; c < num_chunks; c++)
		vs_slots[c].src[0] = tab0[c];
	free(tab0);
	vs_files[0] = f;
	// Move the chunks' geo0 segment arrays into the LOD masters
	// and hand each chunk a copy, so swap-outs free uniformly.
	j3d_seg** segs0 = (j3d_seg**)calloc(num_chunks, sizeof(j3d_seg*));
	u32* cnt0 = (u32*)calloc(num_chunks, sizeof(u32));
	if (!segs0 || !cnt0)
	{
		free(segs0); free(cnt0);
		return false; // slots stay; lod_on false; harmless
	}
	for (int c = 0; c < num_chunks; c++)
	{
		segs0[c] = chunks[c].segs;
		cnt0[c] = chunks[c].seg_count;
		chunks[c].segs = NULL;
		chunks[c].seg_count = 0;
		if (segs0[c])
		{
			chunks[c].segs = (j3d_seg*)malloc(
				sizeof(j3d_seg) * cnt0[c]);
			if (chunks[c].segs)
			{
				memcpy(chunks[c].segs, segs0[c],
					sizeof(j3d_seg) * cnt0[c]);
				chunks[c].seg_count = cnt0[c];
				visIndexChunkSegs(&chunks[c]);
			}
		}
	}
	float fx = cfg_cam_cx, fz = cfg_cam_cz;
	if (!lodTryAttach(segs0, cnt0, fx, fz))
	{
		// Attach failed: the masters ARE the chunks' originals;
		// put them back (the copies are freed) and bail.
		for (int c = 0; c < num_chunks; c++)
		{
			free(chunks[c].segs);
			free(chunks[c].seg_first);
			free(chunks[c].seg_nseg);
			chunks[c].segs = segs0[c];
			chunks[c].seg_count = cnt0[c];
			chunks[c].seg_first = NULL;
			chunks[c].seg_nseg = NULL;
			if (chunks[c].segs)
				visIndexChunkSegs(&chunks[c]);
		}
		free(segs0);
		free(cnt0);
		fclose(vs_files[0]);
		vs_files[0] = NULL;
		free(vs_slots);
		vs_slots = NULL;
		return false;
	}
	// Entry swaps (synchronous; the preload contract).
	lod_entry_sync = true;
	for (int t = 0; t < lod_ntrees; t++)
		if (lod_trees[t].geo != 0 && lod_trees[t].count[0] > 0)
		{
			lod_tree* tr = &lod_trees[t];
			int g = tr->geo;
			tr->geo = 0; // swap helper logs against the old geo
			lodSwapTree(tr, g);
		}
	lod_entry_sync = false;
	return true;
}

// The per-frame vstream service: geomiss accounting, one
// sliced install at a time (nearest wanted first), then the
// texture service. Called pre-frame from both loops.
static void vsServiceFrame(float focus_x, float focus_z)
{
	if (!vstream_on)
		return;
	if (texmiss_this_frame)
	{
		texmiss_frames++;
		texmiss_this_frame = false;
	}
	int miss = 0;
	for (int c = 0; c < num_chunks; c++)
		if (!chunks[c].resident && !vsSlotVoid(c) &&
		    vsAabbDistXZ(&vs_slots[c], focus_x, focus_z) <= VS_D_LOAD)
			miss++;
	if (miss)
	{
		vs_geomiss_frames++;
		vs_geomiss_tiles += (u64)miss;
	}
	// Continue the in-flight install, else start the best
	// wanted one. One slice per frame, always.
	// Build 32 (item 6): the pick key is the chunk CENTROID's
	// distance, discounted by up to 45% for lying in the view
	// direction the loop published (vs_view_*) -- the visible
	// set completes first. B31 keyed on AABB distance, which
	// saturates on village1 (15 of 17 chunks at 0.0 m: their
	// AABBs all contain the spawn), so the pick was effectively
	// chunk-index order and the world arrived behind the
	// player's eyes. Membership (what counts as wanted, and
	// what GEOMISS counts) stays AABB distance <= VS_D_LOAD.
	int active = -1;
	for (int c = 0; c < num_chunks; c++)
		if (vs_slots[c].installing)
		{
			active = c;
			break;
		}
	if (active < 0)
	{
		float best = 1e30f;
		for (int c = 0; c < num_chunks; c++)
		{
			if (chunks[c].resident || vsSlotVoid(c))
				continue;
			if (vsAabbDistXZ(&vs_slots[c], focus_x, focus_z) > VS_D_LOAD)
				continue;
			const vs_slot* sl = &vs_slots[c];
			float cdx = sl->cen[0] - focus_x;
			float cdz = sl->cen[2] - focus_z;
			float cd = sqrtf(cdx * cdx + cdz * cdz);
			float eff = cd;
			if (cd > 1.0f)
			{
				float cosv = (cdx * vs_view_dx + cdz * vs_view_dz) / cd;
				if (cosv > 0.0f)
					eff = cd * (1.0f - 0.45f * cosv);
			}
			if (eff < best)
			{
				best = eff;
				active = c;
			}
		}
	}
	if (active >= 0)
	{
		int r = vsPumpInstall(active, VS_SLICE_BYTES);
		if (r == 1 && wg_live)
			walkGridAddChunk(active); // Build 32: incremental
			                          // grid (was: full rebuild)
	}
	vsTexService();
}

// Build 31 cleanup, called at the head of unloadLevel (before
// its own per-chunk frees): files, slot/LOD tables, staging.
// Chunk payloads and draws stay unloadLevel's to free.
static void vsUnload(void)
{
	if (vs_slots)
	{
		for (int c = 0; c < num_chunks; c++)
		{
			free(vs_slots[c].stage);
			free(vs_slots[c].texset);
		}
		free(vs_slots);
		vs_slots = NULL;
	}
	for (int g = 0; g < 3; g++)
	{
		if (vs_files[g])
			fclose(vs_files[g]);
		vs_files[g] = NULL;
		if (lod_segs[g])
		{
			u32 n = g == 0 ? (u32)num_chunks : lod_tab_n[g];
			for (u32 c = 0; c < n; c++)
				free(lod_segs[g][c]);
			free(lod_segs[g]);
			lod_segs[g] = NULL;
		}
		free(lod_seg_counts[g]);
		lod_seg_counts[g] = NULL;
		lod_tab_n[g] = 0;
	}
	vsTexUnload();
	free(lod_trees);
	lod_trees = NULL;
	lod_ntrees = 0;
	lod_on = false;
	lod_swaps = 0;
	lod_eval_cd = 0;
	vs_installs = 0;
	vs_install_bytes = 0;
	vs_geomiss_tiles = 0;
	vs_geomiss_frames = 0;
	vs_install_ms_sum = 0.0;
	vs_install_ms_max = 0.0;
	vs_grid_dirty = false;
}

static FILE *source_startup_coast_fopen(const char *path);
static bool loadRealData(void)
{
	if (cfg_window_active)
		return geoWindowLoad();
	if (vstream_on)
		return vsLoadScan();
	char path[128];
	snprintf(path, sizeof(path), "sdmc:/jak3ds/%s", cfg_data);
	FILE* f = source_startup_coast_fopen(path);
	if (!f)
		return loadFail("legacy-open", path);
	char magic[4];
	u32 version = 0, ntex = 0, nch = 0;
	if (fread(magic, 1, 4, f) != 4 || memcmp(magic, "J3DL", 4) != 0 ||
	    fread(&version, 4, 1, f) != 1 || version != 3 ||
	    fread(&ntex, 4, 1, f) != 1)
	{
		fclose(f);
		return loadFail("legacy-header", path);
	}
	bundle_textures = ntex;
	for (u32 t = 0; t < ntex; t++)
	{
		u16 w, h;
		u8 fmt, max_level;
		u32 tb;
		if (fread(&w, 2, 1, f) != 1 || fread(&h, 2, 1, f) != 1 ||
		    fread(&fmt, 1, 1, f) != 1 || fread(&max_level, 1, 1, f) != 1 ||
		    fread(&tb, 4, 1, f) != 1 || fseek(f, tb, SEEK_CUR) != 0)
		{
			fclose(f);
			return loadFail("legacy-texrec", path);
		}
	}
	if (fread(&nch, 4, 1, f) != 1 || nch == 0 || nch > MAX_CHUNKS)
	{
		fclose(f);
		return loadFail("legacy-nch", path);
	}
	loadProgress("Geometry", 0, nch); // Build 17: unit = geometry chunks
	for (u32 c = 0; c < nch; c++)
	{
		j3d_chunk* ch = &chunks[num_chunks];
		if (fread(&ch->vcount, 4, 1, f) != 1 || fread(&ch->icount, 4, 1, f) != 1 ||
		    fread(&ch->dcount, 4, 1, f) != 1)
			goto fail;
		ch->verts = (vertex*)linearAlloc(sizeof(vertex) * ch->vcount);
		ch->indices = (u16*)linearAlloc(sizeof(u16) * ch->icount);
		ch->draws = (j3d_draw*)malloc(sizeof(j3d_draw) * ch->dcount);
		if (!ch->verts || !ch->indices || !ch->draws)
			goto fail;
		if (fread(ch->verts, sizeof(vertex), ch->vcount, f) != ch->vcount ||
		    fread(ch->indices, sizeof(u16), ch->icount, f) != ch->icount ||
		    fread(ch->draws, sizeof(j3d_draw), ch->dcount, f) != ch->dcount)
			goto fail;
		ch->resident = true;
		real_total_verts += ch->vcount;
		real_total_draws += ch->dcount;
		for (u32 d = 0; d < ch->dcount; d++)
			real_total_tris += ch->draws[d].index_count / 3;
		num_chunks++;
		loadProgress("Geometry", (u32)num_chunks, nch);
	}
	// Build 27 (VIS): the J3DV trailer, if present, rides after
	// the last chunk. Absent/bad -> VIS off for this level; the
	// load proceeds either way (never a failed load, spec SS2).
	vis_has = false;
	{
		j3d_seg** vsegs = NULL;
		u32* vcounts = NULL;
		if (visParseTrailer(f, nch, &vsegs, &vcounts))
		{
			vis_has = true;
			vis_total_segs = 0;
			for (u32 c = 0; c < nch; c++)
			{
				chunks[c].segs = vsegs[c];
				chunks[c].seg_count = vcounts[c];
				visIndexChunkSegs(&chunks[c]);
				vis_total_segs += vcounts[c];
			}
			free(vsegs);
			free(vcounts);
		}
		else
			logLine("VIS absent/bad, continuing unculled-by-group\n");
	}
	fclose(f);
	// Build 18: spatial-cell partition for cull-enabled levels.
	// A failed partition leaves the chunk unculled (never a failed
	// load); the log names how many chunks partitioned.
	if (cfg_cull_active && cfg_cell_size > 0.0f)
	{
		int part = 0;
		u32 total_cells = 0;
		u64 pt0 = svcGetSystemTick();
		for (int c = 0; c < num_chunks; c++)
		{
			// Build 27: the per-chunk tri_sphere is built only
			// when VIS will consume it (vruns ride the partition
			// pass); freed right after -- it is transient by
			// design (spec SS2's RAM accounting counts the
			// resident tables, not this pass).
			s32* tsp = NULL;
			if (cfg_vis_active && vis_has && chunks[c].segs)
				tsp = visTriSphere(&chunks[c]);
			bool ok = buildCellPartition(&chunks[c], cfg_cell_size, tsp);
			free(tsp);
			if (ok)
			{
				part++;
				total_cells += chunks[c].cell_count;
			}
		}
		double part_ms = (svcGetSystemTick() - pt0) / 268123.480;
		char pbuf[192];
		snprintf(pbuf, sizeof(pbuf),
			"CULL partition cell=%.0fm chunks=%d/%d cells=%lu partition_ms=%.1f (config cull override=%d)\n",
			cfg_cell_size, part, num_chunks,
			(unsigned long)total_cells, part_ms, cfg_cull);
		logLine(pbuf);
	}
	if (vis_has)
	{
		u32 vr = 0;
		for (int c = 0; c < num_chunks; c++)
			vr += chunks[c].vrun_count;
		vis_total_vruns = vr;
		char vbuf[224];
		snprintf(vbuf, sizeof(vbuf),
			"VIS spheres=%lu segments=%lu vruns=%lu ram=%lu B vis=%d (config vis override=%d)\n",
			(unsigned long)vis_nspheres, (unsigned long)vis_total_segs,
			(unsigned long)vr,
			(unsigned long)(vis_nspheres * 16 + vis_total_segs * 16 +
				vr * 16 + real_total_draws * 8),
			cfg_vis_active ? 1 : 0, cfg_vis);
		logLine(vbuf);
	}
	real_mode = true;
	return true;
fail:
	// Build 21: release the in-flight chunk before returning.
	// num_chunks only advances after a chunk fully loads, so
	// unloadLevel's loop never sees this slot -- pre-21 every
	// failed geometry load leaked up to a full chunk (~2 MiB)
	// of linear memory into the next level's pool. Also log
	// the heap state: the Build 20 lavatube failure (chunk
	// 21/34 at 29.91 MiB cumulative) needs the lfree reading
	// to separate pool size from fragmentation.
	{
		j3d_chunk* ch = &chunks[num_chunks];
		if (ch->verts) linearFree(ch->verts);
		if (ch->indices) linearFree(ch->indices);
		free(ch->draws);
		ch->verts = NULL; ch->indices = NULL; ch->draws = NULL;
		char fbuf[160];
		snprintf(fbuf, sizeof(fbuf),
			"GEOFAIL after %d chunks lfree=%lu\n",
			num_chunks, (unsigned long)linearSpaceFree());
		logLine(fbuf);
	}
	fclose(f);
	return loadFail("legacy-chunk", "see-GEOFAIL-line");
}

// ---- Texture bundle (J3DT v1, phase1/textures/TEXTURE-SPEC.md) -------------
// Loaded from sdmc:/jak3ds/village1.j3dt at boot -- a separate SD file,
// never embedded in the .3dsx. Header 24 B ("J3DT", version 1), then
// tex_count records of 76 B in FR3 texture order (record index == the
// tex_id geometry draws carry), then the payloads. Payloads are
// pre-tiled for the PICA: uploaded verbatim, no on-device transcode.
// If the file is missing or malformed, textures_loaded stays false and
// every draw falls back to the checker stand-in (logged as
// bundle_textures=0) -- never a black screen.
#define MAX_TEXTURES 1024
static C3D_Tex bundle_tex[MAX_TEXTURES]; // static: ~667 textures, not stack
static u32 tex_count_loaded = 0;
static bool textures_loaded = false;

// Build 31 (lane 1): per-texture clamp bookkeeping for the
// legacy bundle array -- the citro3d maxLevel each texture was
// born with, and whether it carries a mip chain at all. The
// probe keeps its own pair of arrays (TEXPROBE section).
static u8 tex_maxlvl_orig[MAX_TEXTURES];
static bool tex_has_mips[MAX_TEXTURES];

// Record a freshly uploaded texture's birth state, then apply
// the live texmip arm to it (installs under the clamp are born
// clamped, exactly like the texcache path).
static void texmipNoteTex(C3D_Tex* tex, bool has_mips, unsigned char* orig_slot)
{
	*orig_slot = (u8)tex->maxLevel;
	if (texmip_clamp && has_mips)
		tex->maxLevel = 0;
}

// The texmip= A/B switch, live: clamp (or restore) every
// resident texture on both texture paths. The world arm rides
// this plus the config value; Y in either loop calls it.
static void texmipApply(bool clamp)
{
	texmip_clamp = clamp;
	for (u32 i = 0; i < tex_count_loaded; i++)
		if (tex_has_mips[i])
			bundle_tex[i].maxLevel = clamp ? 0 : tex_maxlvl_orig[i];
	texcache_set_mip_clamp(clamp);
	char buf[128];
	snprintf(buf, sizeof(buf), "TEXMIP arm=%s (level-0 clamp %s)\n",
		clamp ? "lvl0" : "ship", clamp ? "ON" : "OFF");
	logLine(buf);
}

static u32 rd32(const u8* p) { u32 v; memcpy(&v, p, 4); return v; }

// Per-level byte size from STORED dims (spec: level dims padded to a
// multiple of 8, minimum 8), for one J3DT format value.
static u32 j3dtLevelSize(u32 fmt, u32 sw, u32 sh)
{
	switch (fmt)
	{
		case 0: return (sw / 4) * (sh / 4) * 8;   // ETC1
		case 1: return (sw / 4) * (sh / 4) * 16;  // ETC1A4
		case 2: case 3: return sw * sh * 2;       // RGB565 / RGBA5551
		case 4: return sw * sh * 4;               // RGBA8
	}
	return 0;
}

static const GPU_TEXCOLOR j3dt_gpu_fmt[5] = {
	GPU_ETC1, GPU_ETC1A4, GPU_RGB565, GPU_RGBA5551, GPU_RGBA8
};

// Build 25 (TEXUP census): names for both sides of the upload --
// the format the converter declared in the J3DT record and the
// GPU_TEXCOLOR actually handed to C3D_TexInit. The B24 verdict's
// texture-colour discriminator needs the two on record per
// texture: the bundles verify perfectly against the converter,
// so if the picture is wrong the remaining suspects are the
// decoder, the format flag, or colour space -- and the flag is
// only exonerated by logging what was really passed.
static const char* j3dt_fmt_name(u32 fmt)
{
	static const char* names[5] = {
		"ETC1", "ETC1A4", "RGB565", "RGBA5551", "RGBA8"
	};
	return fmt < 5 ? names[fmt] : "?";
}

static const char* gpu_fmt_name(GPU_TEXCOLOR f)
{
	switch (f)
	{
		case GPU_ETC1:     return "GPU_ETC1";
		case GPU_ETC1A4:   return "GPU_ETC1A4";
		case GPU_RGB565:   return "GPU_RGB565";
		case GPU_RGBA5551: return "GPU_RGBA5551";
		case GPU_RGBA8:    return "GPU_RGBA8";
		default:           return "GPU_?";
	}
}

// Build 25: TEXUP census sink for the texcache path, registered
// next to the progress callback in loadLevelData (the legacy
// bundle loader logs its own TEXUP lines inline).
static void tcCensusCb(void* ctx, int slot, int32_t local_id,
	const char* bundle, const TexCacheRecord* rec, uint32_t gpu_format,
	uint32_t tex_param, uint32_t tex_max_level)
{
	(void)ctx;
	char buf[288];
	snprintf(buf, sizeof(buf),
		"TEXUP bundle=%s slot=%d i=%ld name=%s declared=%s passed=%s pad=%lux%lu mips=%lu param=%08x maxlvl=%lu\n",
		bundle, slot, (long)local_id, rec->name,
		j3dt_fmt_name(rec->format), gpu_fmt_name((GPU_TEXCOLOR)gpu_format),
		(unsigned long)rec->pad_w, (unsigned long)rec->pad_h,
		(unsigned long)rec->mip_levels,
		(unsigned)tex_param, (unsigned long)tex_max_level);
	logLine(buf);
}

static char tex_bundle_name[32] = "village1.j3dt";

// Build 15 config: level/texture selection + streaming mode.
static char cfg_texbundle[64] = ""; // empty = legacy combined/village1 chain
static int cfg_chars = 1;           // 0 = static scene only (no merc cast)
static char cfg_cast[16] = "";      // Build 16: "" = village1 cast (setupChars);
                                    // "village2" = Rock Village cast (setupCharsVillage2)
static int cfg_texcache = 0;        // 1 = bind via phase1/streaming texcache
// Generic orbit camera (any level): active when cfg_cam_r > 0.
static float cfg_cam_cx = 0.0f, cfg_cam_cz = 0.0f, cfg_cam_r = 0.0f;
static float cfg_cam_ey = 9.0f, cfg_cam_ly = 3.0f, cfg_cam_period = 75.0f;

static bool loadTextureBundle(void)
{
	// Build 31 (lane 2): the vstream arm keeps the file resident
	// and installs on demand; everything below is B30's preload,
	// bit-for-bit, for the vstream=0 A/B arm.
	if (vstream_on)
		return vsLoadTextures();
	// Build 12: combined.j3dt (village1 667 + GAME 346 = 1013 records)
	// first; village1.j3dt as the fallback so Build 11 SD packages
	// still run (GAME characters then get the checker stand-in).
	// Build 15: an explicit texbundle= config names the level's own
	// J3DT first (per-level residency: the streaming design's unit).
	FILE* f = NULL;
	if (cfg_texbundle[0])
	{
		char path[128];
		snprintf(path, sizeof(path), "sdmc:/jak3ds/%s", cfg_texbundle);
		f = fopen(path, "rb");
		if (f)
			strncpy(tex_bundle_name, cfg_texbundle, sizeof(tex_bundle_name) - 1);
	}
	if (!f)
	{
		f = fopen("sdmc:/jak3ds/combined.j3dt", "rb");
		if (f)
			strncpy(tex_bundle_name, "combined.j3dt", sizeof(tex_bundle_name) - 1);
	}
	if (!f)
	{
		f = fopen("sdmc:/jak3ds/village1.j3dt", "rb");
		if (f)
			strncpy(tex_bundle_name, "village1.j3dt", sizeof(tex_bundle_name) - 1);
	}
	if (!f)
		return false;
	fseek(f, 0, SEEK_END);
	long fsize = ftell(f);
	fseek(f, 0, SEEK_SET);
	if (fsize < 24)
	{
		fclose(f);
		return false;
	}
	u8* filebuf = (u8*)malloc((size_t)fsize);
	if (!filebuf || fread(filebuf, 1, (size_t)fsize, f) != (size_t)fsize)
	{
		free(filebuf);
		fclose(f);
		return false;
	}
	fclose(f);

	if (memcmp(filebuf, "J3DT", 4) != 0 || rd32(filebuf + 4) != 1)
	{
		free(filebuf);
		return false;
	}
	u32 count = rd32(filebuf + 8);
	if (count == 0 || count > MAX_TEXTURES ||
	    24 + (size_t)count * 76 > (size_t)fsize)
	{
		free(filebuf);
		return false;
	}

	loadProgress("Textures", 0, count); // Build 17: unit = textures converted
	for (u32 i = 0; i < count; i++)
	{
		const u8* rec = filebuf + 24 + (size_t)i * 76;
		u32 pad_w = rd32(rec + 8), pad_h = rd32(rec + 12);
		u32 fmt = rd32(rec + 16);
		u32 mip_levels = rd32(rec + 24);
		u32 data_offset = rd32(rec + 28);
		u32 data_bytes = rd32(rec + 32);
		if (fmt > 4 || pad_w == 0 || pad_h == 0 || mip_levels == 0 ||
		    data_offset + data_bytes > (size_t)fsize)
			goto fail;

		C3D_Tex* tex = &bundle_tex[i];
		bool ok;
		if (mip_levels > 1)
			ok = C3D_TexInitMipmap(tex, (u16)pad_w, (u16)pad_h, j3dt_gpu_fmt[fmt]);
		else
			ok = C3D_TexInit(tex, (u16)pad_w, (u16)pad_h, j3dt_gpu_fmt[fmt]);
		if (!ok)
			goto fail;

		// Copy levels while the bundle's stored-dims size math and
		// citro3d's own level-size math agree (they do for every level
		// up to citro3d's maxLevel; the bundle's extra sub-8px tail
		// levels past that are skipped). Level 0 always copies.
		const u8* src = filebuf + data_offset;
		u32 bundle_off = 0;
		bool any_mip = false;
		for (u32 lvl = 0; lvl < mip_levels; lvl++)
		{
			u32 w = pad_w >> lvl; if (w == 0) w = 1;
			u32 h = pad_h >> lvl; if (h == 0) h = 1;
			u32 sw = w < 8 ? 8 : ((w + 7) & ~7u);
			u32 sh = h < 8 ? 8 : ((h + 7) & ~7u);
			u32 bsz = j3dtLevelSize(fmt, sw, sh);
			if (bundle_off + bsz > data_bytes)
				break;
			if (lvl == 0)
			{
				memcpy(tex->data, src, bsz);
			}
			else
			{
				if ((int)lvl > tex->maxLevel)
					break;
				if (C3D_TexCalcLevelSize(tex->size, lvl) != bsz)
					break;
				memcpy(C3D_TexGetImagePtr(tex, tex->data, lvl, NULL),
					src + bundle_off, bsz);
				any_mip = true;
			}
			bundle_off += bsz;
		}
		C3D_TexSetWrap(tex, GPU_REPEAT, GPU_REPEAT);
		if (any_mip)
		{
			C3D_TexSetFilter(tex, GPU_LINEAR, GPU_LINEAR);
			C3D_TexSetFilterMipmap(tex, GPU_LINEAR);
		}
		else
		{
			C3D_TexSetFilter(tex, GPU_LINEAR, GPU_LINEAR);
		}
		C3D_TexFlush(tex); // Build 34/42: flush the upload for the GPU sampler
		tex_has_mips[i] = any_mip; // Build 31: texmip bookkeeping
		texmipNoteTex(tex, any_mip, &tex_maxlvl_orig[i]);
		{
			// Build 25: per-texture upload census (see j3dt_fmt_name).
			char tname[33];
			memcpy(tname, rec + 44, 32);
			tname[32] = 0;
			char cbuf[256];
			// Build 43: the installed sampler state is the on-device
			// witness (B34's field, lost in the same merges as the
			// flushes) -- param is the FIFO tex-param word and maxlvl
			// the level cap actually left in the texture object.
			unsigned param = 0;
			memcpy(&param, &tex->param, sizeof(param));
			snprintf(cbuf, sizeof(cbuf),
				"TEXUP bundle=%s i=%lu name=%s declared=%s passed=%s pad=%lux%lu mips=%lu param=%08x maxlvl=%d\n",
				tex_bundle_name, (unsigned long)i, tname,
				j3dt_fmt_name(fmt), gpu_fmt_name(j3dt_gpu_fmt[fmt]),
				(unsigned long)pad_w, (unsigned long)pad_h,
				(unsigned long)mip_levels, param, (int)tex->maxLevel);
			logLine(cbuf);
		}
		tex_count_loaded++;
		loadProgress("Textures", tex_count_loaded, count);
	}
	free(filebuf);
	textures_loaded = true;
	bundle_textures = tex_count_loaded;
	return true;
fail:
	for (u32 i = 0; i < tex_count_loaded; i++)
		C3D_TexDelete(&bundle_tex[i]);
	tex_count_loaded = 0;
	free(filebuf);
	return false;
}

// ============================================================================
// Build 31 section B -- village texture streaming (lane 2).
//
// The legacy bundle loader's demand-driven twin: the J3DT file
// is read ONCE into a resident buffer (2.6 MB of regular heap --
// the file itself is the residency bargain: installs become
// memcpy + TexInit, no SD traffic in the frame service), the
// ENTRY demand (entry chunks' draw sets + the cast set) installs
// synchronously at load, and everything else arrives through a
// per-frame service under a 512 KiB cap, keyed by chunk installs
// and by binds. The bind is non-blocking (the GEOMISS
// discipline): absent = checker + TEXMISS + demand recorded.
// No eviction: residency only grows, so the bound-id cache in
// bindDrawTexture stays valid for installed ids.
// vstream=0 keeps B30's preload bit-for-bit (loadTextureBundle).
// ============================================================================
#define VS_TEX_SERVICE_CAP (512u * 1024u)
static u8* vs_tex_filebuf = NULL;
static long vs_tex_fsize = 0;
static u32 vs_tex_count = 0;
static bool* vs_tex_installed = NULL;
static bool vs_tex_failed[MAX_TEXTURES];
static u32 vs_tex_resident = 0;
static u32 vs_tex_entry_bytes = 0, vs_tex_referenced_bytes = 0;
static u64 vs_tex_service_bytes = 0;
static s32* vs_tex_queue = NULL;
static int vs_tex_qn = 0, vs_tex_qcap = 0;
static s32* vs_cast_set = NULL;
static int vs_cast_set_n = 0;

static const u8* vsTexRec(u32 i)
{
	return vs_tex_filebuf + 24 + (size_t)i * 76;
}

// One texture's install from the resident buffer: the preload
// loop's body, per-texture failure instead of whole-load fail.
static bool vsTexInstallOne(u32 i)
{
	const u8* rec = vsTexRec(i);
	u32 pad_w = rd32(rec + 8), pad_h = rd32(rec + 12);
	u32 fmt = rd32(rec + 16);
	u32 mip_levels = rd32(rec + 24);
	u32 data_offset = rd32(rec + 28);
	u32 data_bytes = rd32(rec + 32);
	if (fmt > 4 || pad_w == 0 || pad_h == 0 || mip_levels == 0 ||
	    data_offset + data_bytes > (size_t)vs_tex_fsize)
	{
		vs_tex_failed[i] = true;
		return false;
	}
	C3D_Tex* tex = &bundle_tex[i];
	bool ok;
	if (mip_levels > 1)
		ok = C3D_TexInitMipmap(tex, (u16)pad_w, (u16)pad_h, j3dt_gpu_fmt[fmt]);
	else
		ok = C3D_TexInit(tex, (u16)pad_w, (u16)pad_h, j3dt_gpu_fmt[fmt]);
	if (!ok)
	{
		vs_tex_failed[i] = true;
		return false;
	}
	const u8* src = vs_tex_filebuf + data_offset;
	u32 bundle_off = 0;
	bool any_mip = false;
	for (u32 lvl = 0; lvl < mip_levels; lvl++)
	{
		u32 w = pad_w >> lvl; if (w == 0) w = 1;
		u32 h = pad_h >> lvl; if (h == 0) h = 1;
		u32 sw = w < 8 ? 8 : ((w + 7) & ~7u);
		u32 sh = h < 8 ? 8 : ((h + 7) & ~7u);
		u32 bsz = j3dtLevelSize(fmt, sw, sh);
		if (bundle_off + bsz > data_bytes)
			break;
		if (lvl == 0)
		{
			memcpy(tex->data, src, bsz);
		}
		else
		{
			if ((int)lvl > tex->maxLevel)
				break;
			if (C3D_TexCalcLevelSize(tex->size, lvl) != bsz)
				break;
			memcpy(C3D_TexGetImagePtr(tex, tex->data, lvl, NULL),
				src + bundle_off, bsz);
			any_mip = true;
		}
		bundle_off += bsz;
	}
	C3D_TexSetWrap(tex, GPU_REPEAT, GPU_REPEAT);
	if (any_mip)
	{
		C3D_TexSetFilter(tex, GPU_LINEAR, GPU_LINEAR);
		C3D_TexSetFilterMipmap(tex, GPU_LINEAR);
	}
	else
	{
		C3D_TexSetFilter(tex, GPU_LINEAR, GPU_LINEAR);
	}
	C3D_TexFlush(tex); // Build 34/42: flush the upload for the GPU sampler
	tex_has_mips[i] = any_mip;
	texmipNoteTex(tex, any_mip, &tex_maxlvl_orig[i]);
	{
		char tname[33];
		memcpy(tname, rec + 44, 32);
		tname[32] = 0;
		char cbuf[224];
		snprintf(cbuf, sizeof(cbuf),
			"TEXUP bundle=%s i=%lu name=%s declared=%s passed=%s pad=%lux%lu mips=%lu param=%08x maxlvl=%d (vstream)\n",
			tex_bundle_name, (unsigned long)i, tname,
			j3dt_fmt_name(fmt), gpu_fmt_name(j3dt_gpu_fmt[fmt]),
			(unsigned long)pad_w, (unsigned long)pad_h,
			(unsigned long)mip_levels,
			(unsigned)tex->param, (int)tex->maxLevel);
		logLine(cbuf);
	}
	vs_tex_installed[i] = true;
	vs_tex_resident++;
	return true;
}

static void vsTexDemandId(s32 id)
{
	if (id < 0 || (u32)id >= vs_tex_count)
		return;
	if (vs_tex_installed[id] || vs_tex_failed[id])
		return;
	for (int q = 0; q < vs_tex_qn; q++)
		if (vs_tex_queue[q] == id)
			return;
	if (vs_tex_qn == vs_tex_qcap)
	{
		int ncap = vs_tex_qcap ? vs_tex_qcap * 2 : 64;
		s32* nq = (s32*)realloc(vs_tex_queue, sizeof(s32) * ncap);
		if (!nq)
			return;
		vs_tex_queue = nq;
		vs_tex_qcap = ncap;
	}
	vs_tex_queue[vs_tex_qn++] = id;
}

static void vsTexDemandSlot(int c)
{
	if (!vstream_on || !vs_slots)
		return;
	const vs_slot* sl = &vs_slots[c];
	for (int q = 0; q < sl->texset_n; q++)
		vsTexDemandId(sl->texset[q]);
}

// The cast set: every draw tex_id in the level's two merc
// bundles, collected with loadMercFor's own walk arithmetic
// (J3DM model record = name + 16 B counts + verts (52 B) +
// indices (2 B) + draws (20 B, tex_id at +8)). The cast loads
// after textures in loadLevelData, so its textures must be in
// the entry set or the opening frames checker the cast.
static void vsScanCastFile(const char* path)
{
	FILE* f = fopen(path, "rb");
	if (!f)
		return;
	fseek(f, 0, SEEK_END);
	long fsize = ftell(f);
	fseek(f, 0, SEEK_SET);
	u8* buf = (u8*)malloc((size_t)fsize);
	if (!buf || fsize < 12 || fread(buf, 1, (size_t)fsize, f) != (size_t)fsize)
	{
		free(buf);
		fclose(f);
		return;
	}
	fclose(f);
	if (memcmp(buf, "J3DM", 4) != 0 || rd32(buf + 4) != 1)
	{
		free(buf);
		return;
	}
	u32 nmodels = rd32(buf + 8);
	size_t off = 12;
	for (u32 mi = 0; mi < nmodels; mi++)
	{
		if (off + 2 > (size_t)fsize)
			break;
		u16 name_len;
		memcpy(&name_len, buf + off, 2);
		off += 2 + name_len;
		if (off + 16 > (size_t)fsize)
			break;
		u32 vc = rd32(buf + off + 4), ic = rd32(buf + off + 8);
		u32 dc = rd32(buf + off + 12);
		off += 16;
		size_t draws_off = off + (size_t)vc * 52 + (size_t)ic * 2;
		if (draws_off + (size_t)dc * 20 > (size_t)fsize)
			break;
		for (u32 d = 0; d < dc; d++)
		{
			s32 id;
			memcpy(&id, buf + draws_off + (size_t)d * 20 + 8, 4);
			if (id < 0 || id >= MAX_TEXTURES)
				continue;
			bool seen = false;
			for (int q = 0; q < vs_cast_set_n; q++)
				if (vs_cast_set[q] == id) { seen = true; break; }
			if (!seen)
			{
				s32* ns = (s32*)realloc(vs_cast_set,
					sizeof(s32) * (vs_cast_set_n + 1));
				if (!ns)
					break;
				vs_cast_set = ns;
				vs_cast_set[vs_cast_set_n++] = id;
			}
		}
		off = draws_off + (size_t)dc * 20;
	}
	free(buf);
}

static bool vsLoadTextures(void)
{
	FILE* f = NULL;
	if (cfg_texbundle[0])
	{
		char path[128];
		snprintf(path, sizeof(path), "sdmc:/jak3ds/%s", cfg_texbundle);
		f = fopen(path, "rb");
		if (f)
			strncpy(tex_bundle_name, cfg_texbundle, sizeof(tex_bundle_name) - 1);
	}
	if (!f)
	{
		f = fopen("sdmc:/jak3ds/combined.j3dt", "rb");
		if (f)
			strncpy(tex_bundle_name, "combined.j3dt", sizeof(tex_bundle_name) - 1);
	}
	if (!f)
	{
		f = fopen("sdmc:/jak3ds/village1.j3dt", "rb");
		if (f)
			strncpy(tex_bundle_name, "village1.j3dt", sizeof(tex_bundle_name) - 1);
	}
	if (!f)
		return false;
	fseek(f, 0, SEEK_END);
	vs_tex_fsize = ftell(f);
	fseek(f, 0, SEEK_SET);
	if (vs_tex_fsize < 24)
	{
		fclose(f);
		return false;
	}
	vs_tex_filebuf = (u8*)malloc((size_t)vs_tex_fsize);
	if (!vs_tex_filebuf ||
	    fread(vs_tex_filebuf, 1, (size_t)vs_tex_fsize, f) != (size_t)vs_tex_fsize)
	{
		free(vs_tex_filebuf);
		vs_tex_filebuf = NULL;
		fclose(f);
		return false;
	}
	fclose(f);
	if (memcmp(vs_tex_filebuf, "J3DT", 4) != 0 ||
	    rd32(vs_tex_filebuf + 4) != 1)
	{
		free(vs_tex_filebuf);
		vs_tex_filebuf = NULL;
		return false;
	}
	u32 count = rd32(vs_tex_filebuf + 8);
	if (count == 0 || count > MAX_TEXTURES ||
	    24 + (size_t)count * 76 > (size_t)vs_tex_fsize)
	{
		free(vs_tex_filebuf);
		vs_tex_filebuf = NULL;
		return false;
	}
	vs_tex_count = count;
	vs_tex_installed = (bool*)calloc(count, sizeof(bool));
	if (!vs_tex_installed)
	{
		free(vs_tex_filebuf);
		vs_tex_filebuf = NULL;
		return false;
	}
	memset(vs_tex_failed, 0, sizeof(vs_tex_failed));
	tex_count_loaded = count;
	bundle_textures = count;

	// The cast set (village1's cast is the only legacy-path
	// cast; cfg_cast "" selects it in loadLevelData).
	if (cfg_chars && cfg_cast[0] == 0)
	{
		vsScanCastFile("sdmc:/jak3ds/village1-merc.j3dm");
		vsScanCastFile("sdmc:/jak3ds/game-merc.j3dm");
	}

	// Referenced = every chunk's draw set + cast (the whole
	// level's demand union, priced in bytes).
	static bool ref_seen[MAX_TEXTURES];
	memset(ref_seen, 0, sizeof(ref_seen));
	vs_tex_referenced_bytes = 0;
	for (int c = 0; c < num_chunks; c++)
	{
		const vs_slot* sl = &vs_slots[c];
		for (int q = 0; q < sl->texset_n; q++)
		{
			s32 id = sl->texset[q];
			if (id >= 0 && (u32)id < count && !ref_seen[id])
			{
				ref_seen[id] = true;
				vs_tex_referenced_bytes += rd32(vsTexRec(id) + 32);
			}
		}
	}
	for (int q = 0; q < vs_cast_set_n; q++)
	{
		s32 id = vs_cast_set[q];
		if (id >= 0 && (u32)id < count && !ref_seen[id])
		{
			ref_seen[id] = true;
			vs_tex_referenced_bytes += rd32(vsTexRec(id) + 32);
		}
	}

	// Entry demand = resident (entry-installed) chunks' sets +
	// cast, installed synchronously with byte progress.
	loadProgress("Textures", 0, count);
	u32 entry_ids = 0;
	for (int c = 0; c < num_chunks; c++)
	{
		if (!chunks[c].resident)
			continue;
		const vs_slot* sl = &vs_slots[c];
		for (int q = 0; q < sl->texset_n; q++)
		{
			s32 id = sl->texset[q];
			if (id >= 0 && (u32)id < count && !vs_tex_installed[id] &&
			    !vs_tex_failed[id])
			{
				u32 bytes = rd32(vsTexRec(id) + 32);
				if (vsTexInstallOne((u32)id))
				{
					vs_tex_entry_bytes += bytes;
					entry_ids++;
				}
			}
		}
	}
	for (int q = 0; q < vs_cast_set_n; q++)
	{
		s32 id = vs_cast_set[q];
		if (id >= 0 && (u32)id < count && !vs_tex_installed[id] &&
		    !vs_tex_failed[id])
		{
			u32 bytes = rd32(vsTexRec(id) + 32);
			if (vsTexInstallOne((u32)id))
			{
				vs_tex_entry_bytes += bytes;
				entry_ids++;
			}
		}
	}
	loadProgress("Textures", vs_tex_resident, count);
	textures_loaded = true;
	{
		char buf[256];
		snprintf(buf, sizeof(buf),
			"VSTREAM TEX bundle=%s count=%lu entry_ids=%lu entry_bytes=%lu referenced_bytes=%lu cast_ids=%d filebuf=%ld\n",
			tex_bundle_name, (unsigned long)count,
			(unsigned long)entry_ids,
			(unsigned long)vs_tex_entry_bytes,
			(unsigned long)vs_tex_referenced_bytes,
			vs_cast_set_n, vs_tex_fsize);
		logLine(buf);
	}
	return true;
}

// Per-frame texture service (the geometry service calls it
// last): drain the demand queue under the byte cap; the first
// queued texture always installs, so a single oversized chain
// cannot starve the queue.
static void vsTexService(void)
{
	if (!vstream_on || !vs_tex_filebuf)
		return;
	u32 served = 0;
	int w = 0;
	for (int r = 0; r < vs_tex_qn; r++)
	{
		s32 id = vs_tex_queue[r];
		if (vs_tex_installed[id] || vs_tex_failed[id])
			continue;
		u32 bytes = rd32(vsTexRec((u32)id) + 32);
		if (served == 0 || served + bytes <= VS_TEX_SERVICE_CAP)
		{
			if (vsTexInstallOne((u32)id))
				served += bytes;
		}
		else
			vs_tex_queue[w++] = id; // stays queued
	}
	vs_tex_qn = w;
	vs_tex_service_bytes += served;
}

static void vsTexUnload(void)
{
	if (vs_tex_installed)
	{
		for (u32 i = 0; i < vs_tex_count; i++)
			if (vs_tex_installed[i])
				C3D_TexDelete(&bundle_tex[i]);
		free(vs_tex_installed);
		vs_tex_installed = NULL;
		// unloadLevel's own loop must not re-delete these.
		// (Only on this path: the preload arm's textures are
		// unloadLevel's to delete, exactly as B30.)
		tex_count_loaded = 0;
	}
	free(vs_tex_filebuf);
	vs_tex_filebuf = NULL;
	vs_tex_fsize = 0;
	vs_tex_count = 0;
	vs_tex_resident = 0;
	vs_tex_entry_bytes = 0;
	vs_tex_referenced_bytes = 0;
	vs_tex_service_bytes = 0;
	free(vs_tex_queue);
	vs_tex_queue = NULL;
	vs_tex_qn = 0;
	vs_tex_qcap = 0;
	free(vs_cast_set);
	vs_cast_set = NULL;
	vs_cast_set_n = 0;
}

// ---- Texture wiring point ---------------------------------------------------
// Build 5: bind the draw's real bundle texture when the J3DT bundle
// loaded and the id is in range; otherwise bind the checker stand-in
// (Builds 1-4 behaviour). Per-draw geometry state (blend / depth-write
// / alpha test) is applied by the caller from the draw's flags and is
// unchanged from Build 4.
static s32 bound_tex_id = -2; // -2 = nothing bound yet
static int tc_slot = -1; // Build 15: texcache slot holding the level bundle
#include "astra64953.inc"
static void bindDrawTexture(s32 tex_id)
{
	if (texstream_on && tc_slot >= 0)
	{
		// Build 30 (streaming proof 1): NON-BLOCKING bind.
		// Resident (full or mip-0 partial) binds as-is --
		// a partial's upgrade is the frame service's job,
		// queued, never forced here. Absent draws the
		// checker, counts TEXMISS and (when the id is a
		// real, not-yet-failed record) joins the service's
		// extra demand; a negatively-cached id just counts
		// (it failed once; re-requesting it every frame
		// would be the stall this policy exists to remove).
		// The GEOMISS discipline, applied to textures.
		int st = texcache_resident_state(tc_slot, tex_id);
		if (st >= 1)
			texcache_bind_resident(tc_slot, tex_id);
		else
		{
			C3D_TexBind(0, &checker_tex);
			texmiss_draws++;
			texmiss_this_frame = true;
			if (st == 0)
				texExtraDemand(tex_id);
		}
		bound_tex_id = -2;
		return;
	}
	if (cfg_texcache && tc_slot >= 0)
	{
		// Streaming path: no bound-id cache -- a purge+reload may move
		// the payload, so every draw re-resolves through the cache.
		if (!texcache_bind(tc_slot, tex_id))
			C3D_TexBind(0, &checker_tex);
		bound_tex_id = -2;
		return;
	}
	if (vstream_on)
	{
		// Build 31 (lane 2): NON-BLOCKING legacy bind. Resident
		// installs bind through the bound-id cache (installs
		// never move -- no eviction on this path); absent draws
		// the checker, counts TEXMISS and records the demand.
		if (tex_id >= 0 && (u32)tex_id < vs_tex_count &&
		    vs_tex_installed[tex_id])
		{
			if (tex_id == bound_tex_id)
				return;
			bound_tex_id = tex_id;
			C3D_TexBind(0, &bundle_tex[tex_id]);
		}
		else
		{
			C3D_TexBind(0, &checker_tex);
			bound_tex_id = -2;
			texmiss_draws++;
			texmiss_this_frame = true;
			vsTexDemandId(tex_id);
		}
		return;
	}
	if (tex_id == bound_tex_id)
		return;
	bound_tex_id = tex_id;
	if (textures_loaded && tex_id >= 0 && (u32)tex_id < tex_count_loaded){
        C3D_Tex *v=ex_scope?ex_view(tex_id,0):NULL;
        C3D_TexBind(0,v?v:&bundle_tex[tex_id]);
    }
    else if(tex_id==-1&&source_white_draw&&source_white_ready)
        C3D_TexBind(0,&source_white_tex);
	else
		C3D_TexBind(0, &checker_tex);
}

// ---- Config ---------------------------------------------------------------
// sdmc:/jak3ds/config.txt, one key=value per line. Unknown keys are
// ignored; bad values fall back to defaults. Same one-build-many-
// configs rule as scope 2.1.5.
// Keys read (19): draws, bench_seconds, autofirst, repeat, data,
// texbundle, chars, cast, texcache, cull, vis, window, farclamp,
// camcx, camcz, camr, camey, camly, camperiod. Of these,
// data/texbundle/chars/cast/texcache/cam* are parsed for
// back-compat only -- the level selector's applyLevel() overrides
// them from LEVELS[].
// Config genuinely owns: draws, bench_seconds, repeat, autofirst,
// cull, vis, window, farclamp.
// Build 23 (bug-class 59, programme-support/audit-class59.md):
// bench_seconds compiled default is 90 -- every test card since
// phase0 promises a 90 s auto-exit, and until now only the shipped
// config's explicit bench_seconds=90 made that true (a fresh or
// trimmed config silently ran until START). bench_seconds=0 in
// config remains the explicit run-until-START opt-out.
static int cfg_draws = DEFAULT_DRAWS;
static int cfg_bench_seconds = 90;
static int cfg_autofirst = 0; // Lane C test hook: skip the selector,
                              // fly the first available level once,
                              // then exit (Azahar smoke runs).
static int cfg_autowalk = 0;  // Walk branch: with autofirst, enter
                              // WALK mode (village1) instead of the
                              // flight -- the emulator smoke path
                              // for walk (no pad input to inject).
static int cfg_autoproper = 0; // Build 33 (PROPER-0): with autofirst,
                              // run the gk-lite proof section once,
                              // then exit (emulator smoke path).

static void loadConfig(void)
{
	const char* paths[] = { "sdmc:/jak3ds/config.txt", "sdmc:/config.txt", "config.txt" };
	FILE* f = NULL;
	for (int i = 0; i < 3 && !f; i++)
		f = fopen(paths[i], "r");
	if (!f)
		return;
	char line[160];
	while (fgets(line, sizeof(line), f))
	{
		int v;
		char s[64];
		if (sscanf(line, "draws=%d", &v) == 1)
			cfg_draws = v;
		else if (sscanf(line, "bench_seconds=%d", &v) == 1)
			cfg_bench_seconds = v;
		else if (sscanf(line, "autofirst=%d", &v) == 1)
			cfg_autofirst = v;
		else if (sscanf(line, "autowalk=%d", &v) == 1)
			cfg_autowalk = v;
		else if (sscanf(line, "autoproper=%d", &v) == 1)
			cfg_autoproper = v;
		else if (sscanf(line, "repeat=%d", &v) == 1)
			cfg_repeat = v;
		else if (sscanf(line, "data=%63s", s) == 1)
			strncpy(cfg_data, s, sizeof(cfg_data) - 1);
		else if (sscanf(line, "texbundle=%63s", s) == 1)
			strncpy(cfg_texbundle, s, sizeof(cfg_texbundle) - 1);
		else if (sscanf(line, "chars=%d", &v) == 1)
			cfg_chars = v;
		else if (sscanf(line, "cast=%15s", s) == 1)
			strncpy(cfg_cast, s, sizeof(cfg_cast) - 1);
		else if (sscanf(line, "texcache=%d", &v) == 1)
			cfg_texcache = v;
		else if (sscanf(line, "cull=%d", &v) == 1)
			cfg_cull = v; // Build 18: -1/0/1 (level default / off / on)
		else if (sscanf(line, "vis=%d", &v) == 1)
			cfg_vis = v; // Build 27: -1/0/1 (level default / off / on)
		else if (sscanf(line, "texstream=%d", &v) == 1)
			cfg_texstream = v; // Build 30: -1/0/1 (level default / preload / stream)
		else if (sscanf(line, "texmip=%d", &v) == 1)
			cfg_texmip = v; // Build 31: -1/1 = shipped chain, 0 = level-0 clamp
		else if (sscanf(line, "vstream=%d", &v) == 1)
			cfg_vstream = v; // Build 31: -1/0/1 (level default / B30 preload / stream)
		else if (sscanf(line, "lod=%d", &v) == 1)
			cfg_lod = v; // Build 31: -1/0/1 (level default / off / on)
		else if (sscanf(line, "window=%d", &v) == 1)
			cfg_window = v; // residency lane: -1/0/1 (level default / off / on)
		else if (sscanf(line, "farclamp=%f", &cfg_far_clamp) == 1) { }
		else if (sscanf(line, "camcx=%f", &cfg_cam_cx) == 1) { }
		else if (sscanf(line, "camcz=%f", &cfg_cam_cz) == 1) { }
		else if (sscanf(line, "camr=%f", &cfg_cam_r) == 1) { }
		else if (sscanf(line, "camey=%f", &cfg_cam_ey) == 1) { }
		else if (sscanf(line, "camly=%f", &cfg_cam_ly) == 1) { }
		else if (sscanf(line, "camperiod=%f", &cfg_cam_period) == 1) { }
	}
	fclose(f);
	if (cfg_repeat < 1) cfg_repeat = 1;
	if (cfg_repeat > 40) cfg_repeat = 40;
	if (cfg_draws < 1) cfg_draws = 1;
	if (cfg_draws > MAX_BATCHES) cfg_draws = MAX_BATCHES;
	if (cfg_bench_seconds < 0) cfg_bench_seconds = 0;
}

// ---- Merc layer (J3DM v1, phase1/merc/) -----------------------------------
// Models are loaded from J3DM bundles, CPU-skinned per frame, and
// drawn with the same texture/state machinery as the static layers.
// Source vertex record (52 B) matches the converter's OutVert:
// pos[3] metres, normal[3], uv[2], rgba[4], mats[3], pad, weights[3].
// Build 10: the source is converted once at load into the optimised
// layout of skin_opt.h (bucket-ordered SoA). Per frame only positions
// are produced, into the char's pos buffer (12 B/vertex, linear
// memory, flushed per frame); uv/colour are written once into the
// static buffer (20 B/vertex, flushed once at load). The index buffer
// is remapped to the bucket order with the same permutation, so the
// draws are untouched.
// Build 12: THREE characters share this one code path (the Char
// struct below): Samos from village1-merc.j3dm, Jak + Daxter from
// game-merc.j3dm (GAME.fr3; their draw tex_ids were offset +667 into
// combined.j3dt at conversion time -- phase1/merc/game-merc-conversion.md).
typedef struct {
	float pos[3], normal[3], uv[2];
	u8 rgba[4], mats[3], pad;
	float weights[3];
} merc_vert;
typedef struct { u32 index_start, index_count; s32 tex_id; u32 flags; s32 eye_id; } merc_draw;
typedef struct { float uv[2]; float color[3]; } merc_static_vert;

#define MERC_MAX_BONES 128
#define ANIM_MAX_JOINTS 96 // eichar: 83 joints, K=81 -> palette 84

// One skinned character: a J3DM model plus (optionally) a J3DA clip.
// Timing is per char: skin_* = compose+skin ms (windowed + total,
// the A/B-comparable number), anim_*_tk = the clip-eval subset in
// svc ticks (converted to ms where printed).
typedef struct {
	const char* name;        // J3DM model name; also the log label
	// merc model
	skinopt_layout layout;
	float* pos;              // skinned positions, bucket order (linear)
	merc_static_vert* sbuf;  // uv + colour, bucket order (linear)
	u16* idx;                // indices, bucket order (linear)
	merc_draw* draws;
	u32 vcount, icount, dcount, tris;
	int bones;               // palette size: max(J3DM max_bones+1, joints+1)
	bool loaded;
	// animation (J3DA)
	int joints;              // joint-group length (jg positions)
	int parent[ANIM_MAX_JOINTS]; // parent BONE index per jg pos, 0 = none
	float invbind[ANIM_MAX_JOINTS][16];
	float* tq;               // frames * K * 10 decompressed transformqs
	int K, frames;
	float fps;
	char clip[64];
	float invmain[16];       // inv(main frame-0 local); identity if no clip
	// frame matrices M0/M1 (drive bones 1/2), resolved from the clip's
	// data64 stream heads per matrix_bits (see extractFrameMats)
	float fm_fixed[2][16];
	bool fm_have_fixed[2];
	float* fm_frame[2];      // per-frame (frames x 16) when the bit is set
	bool apply_mtx;          // treatment (b): bones 1/2 = M0/M1 (Jak);
	                         // false = Build 11 treatment (a) identity
	bool fold_invmain;       // Build 13: true = invmain folds
	                         // inv(main frame-0 local) (the Build 11/12
	                         // behaviour); false = invmain stays identity.
	                         // Keira/explorer mains are ~176.5 deg flips
	                         // and the yakow's is a 104.6 deg X-pitch root
	                         // frame -- folding those stands the character
	                         // on its head (Lane B, lane-b-clips.md SS2).
	// Build 24 (skinning round 3, WALK stage): per-palette-bone
	// compose class for the palette loop in composeBonesFor --
	// 0 generic mMul, 1 invbind row 3 exactly (0,0,0,1) (affine
	// fast path when the walk is affine), 2 invbind exactly the
	// identity (memcpy), 3 no vertex references the bone (compose
	// skipped, identity written). pal_flags is finalised by
	// loadAnimFor from the invbind classes + pal_referenced, which
	// loadMercFor builds from the layout's bucket bone arrays.
	// walk_inv_affine / walk_fm_affine are the two load-time
	// proofs the affine hierarchy multiply needs; composeBonesFor
	// combines them with apply_mtx per call (apply_mtx is set by
	// the setup functions, not the loaders, so the combination
	// must not be baked at load time).
	unsigned char pal_flags[MERC_MAX_BONES];
	unsigned char pal_referenced[MERC_MAX_BONES];
	int walk_inv_affine;     // every invbind is class 1 or 2
	int walk_fm_affine;      // every fm_fixed/fm_frame row 3 is (0,0,0,1)
	bool feet_corr;          // Build 13: uncompensated space carries an
	                         // authored horizontal offset: feet centre
	                         // (feet_cx, feet_cz) and authored facing
	                         // auth_face (atan2(x,z) convention). setup
	                         // rotates the actor yaw by -auth_face and
	                         // subtracts Ry(yaw)*(feet_c) from the actor
	                         // spot so the character stands ON the spot
	                         // facing the actor's yaw (Keira, explorer).
	float feet_cx, feet_cz, auth_face;
	bool anim_loaded;
	float world[MERC_MAX_BONES][16]; // bone worlds, model space (this frame)
	float pal[MERC_MAX_BONES][16];   // skin matrices = world x invbind
	// placement
	float pos3[3];
	float yaw;
	bool t_override_on;      // walk mode: the compose phase comes from
	float t_override;        // t_override, not the flight t (distance-
	                         // locked run/walk phase; walk section)
	int attach;              // char index this one rides, or -1 (ground)
	int attach_bone;         // palette bone index in the parent char
	float attach_off[16];    // constant offset in the parent's model space
	// timing
	double skin_win_sum, skin_win_max; u64 skin_win_n;
	double skin_tot_sum, skin_tot_max; u64 skin_tot_n;
	double anim_win_tk, anim_win_maxtk; u64 anim_win_n;
	double anim_tot_tk, anim_tot_maxtk; u64 anim_tot_n;
	// Lane C skin round 2 (phase1/merc/skin-round2.md): sub-timers in
	// svc ticks. sub_tq = transformq blend, sub_walk = hierarchy walk +
	// pal compose (composeBonesFor minus tq), sub_fold = skinopt_palette,
	// sub_bucket = bucket loops, sub_flush = position-buffer cache flush.
	// Denominators: tq/walk per anim eval (anim_tot_n), fold/bucket/flush
	// per skinChar call (sub_n).
	double sub_tq_tk, sub_walk_tk, sub_fold_tk, sub_bucket_tk, sub_flush_tk;
	u64 sub_n;
	u64 skip_pose_n;   // frames skipped by the unchanged-pose check
	u64 skip_rate_n;   // frames skipped by half-rate evaluation
	int rate_div;      // 1 = evaluate every frame, 2 = every other frame
	bool skinned_once; // pos buffer holds a valid skinned pose
	float prev_pal[MERC_MAX_BONES][16]; // last skinned palette (pose check)
	float prev_Wf[16];                  // last skinned world matrix
} Char;

#define MAX_CHARS 24 // Build 18: citadel cast is 14 (village1's 13 still fits)
// 64965: native Training now loads 20 actors (2 heroes, iris, Orb, 2 crates,
// Cell + held-Cell prop, pontoon, warp switch, 2 lift rigs, 7 Scout Flies,
// tutorial speaker). At 16 the last three Scout Flies and the speaker got
// no slot and were silently never drawn.
static bool skin_rate_init = false; // Lane C: reset per cast setup
static Char chars[MAX_CHARS];
static int num_chars = 0;

// Build 22 (F-2): successes among the first `attempts` cast slots
// (setup functions load strictly in index order). Used by
// loadProgress() so the Characters stage counts successes.
static int castLoadedSoFar(int attempts)
{
	int n = 0;
	if (attempts > num_chars)
		attempts = num_chars;
	for (int i = 0; i < attempts; i++)
		if (chars[i].loaded)
			n++;
	return n;
}

// Camera shot for the current frame (Build 13 tour, see sceneRender):
// 1 = village route, 2 = fields, 3 = explorer, 4 = Keira, 5 = hut.
static int cam_phase = 1;
static const char* SHOT_NAMES[5] = {
	"A village route", "B fields (farmer + yakow herd)",
	"C explorer house", "D Keira (hut lower floor)", "E hut trio",
};

// ---- Build 13 placements -------------------------------------------------
// Lane A (phase1/population/lane-a-placements.md): the game->harness
// transform is IDENTITY (verified <=0.024 m on 10 ground anchors), so
// actor trans values are used verbatim; pos Y = the probed support
// surface (groundY) + Lane B's per-clip offset (lane-b-clips.md SS5).
// Harness yaw = atan2(f.x, f.z), f = R(quat)*(0,0,1).

// Samos: sage-23's REAL actor position -- the hut floor at y=46.203
// (support surface; trans.y 46.198). Build 12's (32.6,-0.52,-19.2)
// was a hand-probed patch 285 m away and is retired. Identity quat
// -> yaw 0 (faces +z, toward the warp gate, as authored).
static const float SAGE_POS[3] = { -132.659f, 46.203f, 213.468f };
static const float SAGE_YAW = 0.0f;

// Jak + Daxter: no actor trans exists (player characters). Jak keeps
// his Build 12 composition relative to Samos -- the same (+1.49,
// -0.15) xz offset, now on the hut floor (the 46.203 plane is present
// at that (x,z); probed, phase1/population/probe_jak_hut.py). His
// placement-Y invariant is preserved: with the invmain fold his feet
// sit at -1.033 vs the origin, so origin Y = 46.203 + 1.033 = 47.236.
// Yaw 2.4249 = atan2(36.6-(-131.17), 20.8-213.32): faces the village
// centre, as in Build 12. Daxter rides Jak's left shoulder exactly
// as in Build 12 (attach bone 14, offset (-0.108,+0.003,+0.026));
// DAX_POS is only the fallback if Jak himself fails to load.
static const float JAK_POS[3] = { -131.169f, 47.236f, 213.318f };
static const float JAK_YAW = 2.4249f;
static const float DAX_POS[3] = { -131.169f, 47.236f, 213.318f };
static const float DAX_YAW = 2.4249f;

// The cast (Lane A table SS4 + Lane B SS5). ACTOR xz are the raw
// actor trans; groundY is Lane A's probed support surface.
static const float KEIRA_ACTOR[2]  = { -134.468f, 202.410f }; // assistant-11
static const float KEIRA_GROUND    = 34.141f;  // hut lower floor (+0.032 clip offset)
static const float EXPL_ACTOR[2]   = { -58.901f, 33.158f };   // explorer-4
static const float EXPL_GROUND     = 11.000f;  // house floor (+0.016 clip offset)
static const float FARMER_POS[3]   = { -4.160f, 2.676f, -66.099f }; // ground 1.629 + 1.047 sitting offset
static const float EVIL_POS[3]     = { -137.789f, 47.030f, 215.282f }; // planter ledge
static const float EVIL_YAW        = 1.5800f;
static const float SHARK_POS[3]    = { -221.194f, 0.0f, 58.491f }; // sea-surface swim origin, verbatim
// yakow-8..12: (x, groundY, z, yaw) -- fields herd, all ground-probed.
static const float YAKOW_SPOTS[5][4] = {
	{ -21.531f, 1.499f, -47.486f, -2.1948f },
	{  25.400f, 1.846f, -59.908f,  1.4114f },
	{  81.050f, 0.752f, -68.507f,  3.0014f },
	{  74.780f, 1.781f, -99.331f, -0.5103f },
	{  38.212f, 0.686f, -119.033f, -0.6423f },
};

// Build 20: every loadMercFor failure path logs its stage (the
// Builds 17/19 village2 FALLBACK lines named the character but not
// the reason; the reason is what convicted the linear-heap ceiling,
// see the BUILD_NUM banner). vc/ic/dc are the model's J3DM header
// counts (0 when the failure precedes the model walk).
static bool mercLoadFail(const char* modelname, const char* stage,
	u32 vc, u32 ic, u32 dc)
{
	char buf[224];
	// Build 21: every LOADFAIL carries the linear heap's free-space
	// reading at the moment of failure (linearSpaceFree) -- the
	// Build 20 run proved stage names alone cannot separate total
	// exhaustion from a fragmented / smaller-than-granted pool.
	// Build 22 (I-2): lmax= is the largest allocatable linear block
	// at the moment of failure (halving probe, once per failure) --
	// lfree alone cannot separate total exhaustion from
	// fragmentation; lmax can.
	snprintf(buf, sizeof(buf),
		"merc LOADFAIL: %s stage=%s vc=%lu ic=%lu dc=%lu lfree=%lu lmax=%lu\n",
		modelname, stage, vc, ic, dc, (unsigned long)linearSpaceFree(),
		(unsigned long)linearLargestBlock());
	logLine(buf);
	return false;
}

static bool loadMercForBytes(Char* ch,const u8* buf,size_t fsize,const char* modelname)
{
	if (fsize < 12 || memcmp(buf, "J3DM", 4) != 0 || rd32(buf + 4) != 1)
	{
		return mercLoadFail(modelname, "header", 0, 0, 0);
	}
	u32 nmodels = rd32(buf + 8);
	size_t off = 12;
	bool found = false;
	for (u32 mi = 0; mi < nmodels && !found; mi++)
	{
		u16 name_len;
		memcpy(&name_len, buf + off, 2);
		off += 2;
		const char* name = (const char*)(buf + off);
		off += name_len;
		u32 max_bones = rd32(buf + off), vc = rd32(buf + off + 4);
		u32 ic = rd32(buf + off + 8), dc = rd32(buf + off + 12);
		off += 16;
		char namebuf[64];
		size_t nn = name_len < sizeof(namebuf) - 1 ? name_len : sizeof(namebuf) - 1;
		memcpy(namebuf, name, nn);
		namebuf[nn] = 0;
		if (strcmp(namebuf, modelname) == 0)
		{
			merc_vert* src = (merc_vert*)malloc(sizeof(merc_vert) * vc);
			ch->idx = (u16*)linearAlloc(sizeof(u16) * ic);
			ch->draws = (merc_draw*)malloc(sizeof(merc_draw) * dc);
			if (!src || !ch->idx || !ch->draws)
			{
				// Build 20: release the partial allocations (the
				// pre-Build 20 branch leaked idx/draws, shrinking
				// the room left for every later character).
				free(src);
				if (ch->idx) linearFree(ch->idx);
				ch->idx = NULL;
				free(ch->draws);
				ch->draws = NULL;
				return mercLoadFail(modelname, "alloc-src-idx-draws",
					vc, ic, dc);
			}
			memcpy(src, buf + off, sizeof(merc_vert) * vc);
			memcpy(ch->idx, buf + off + sizeof(merc_vert) * vc, sizeof(u16) * ic);
			memcpy(ch->draws, buf + off + sizeof(merc_vert) * vc + sizeof(u16) * ic,
				sizeof(merc_draw) * dc);
			ch->vcount = vc;
			ch->icount = ic;
			ch->dcount = dc;
			ch->tris = ic / 3;
			ch->bones = (int)max_bones + 1; // FR3 field is the max index (Merc2 rule)
			if (ch->bones > MERC_MAX_BONES)
				ch->bones = MERC_MAX_BONES;
			// Build 10 one-time conversion to the optimised layout
			// (see the section header): static attributes in bucket
			// order, index buffer remapped by the same permutation,
			// source array released -- the layout owns what the
			// per-frame path reads.
			if (skinopt_layout_build(&ch->layout, (const skinopt_srcvert*)src,
					(int)vc) != 0)
			{
				// Build 20: release idx/draws too (leaked pre-20).
				free(src);
				if (ch->idx) linearFree(ch->idx);
				ch->idx = NULL;
				free(ch->draws);
				ch->draws = NULL;
				return mercLoadFail(modelname, "layout", vc, ic, dc);
			}
			// Build 24 (skinning round 3, BUCKET stage): bone-sort
			// the layout's segments and build the run tables the
			// run loops consume. MUST precede the perm consumers
			// below (sbuf placement + index remap), which read the
			// final permutation. Also derive the referenced-bone
			// set for the WALK stage's pal_flags (a palette bone no
			// vertex references never needs its compose).
			skinopt_layout_sort_runs(&ch->layout);
			memset(ch->pal_referenced, 0, sizeof(ch->pal_referenced));
			for (int s = 0; s < ch->layout.n1; s++)
				if (ch->layout.b1[s] < MERC_MAX_BONES)
					ch->pal_referenced[ch->layout.b1[s]] = 1;
			for (int s = 0; s < 2 * ch->layout.n2; s++)
				if (ch->layout.b2[s] < MERC_MAX_BONES)
					ch->pal_referenced[ch->layout.b2[s]] = 1;
			for (int s = 0; s < 3 * ch->layout.n3; s++)
				if (ch->layout.b3[s] < MERC_MAX_BONES)
					ch->pal_referenced[ch->layout.b3[s]] = 1;
			// Build 21: the Build 20 combined "alloc-pos-sbuf"
			// stage is split -- pos (linear), sbuf (linear) and
			// newslot (malloc heap) are three different pools,
			// and the combined check could not say which one
			// failed. Each stage now fails under its own name
			// (with the lfree telemetry in mercLoadFail) and
			// releases everything acquired so far, exactly as
			// the Build 20 combined branch did.
			ch->pos = (float*)linearAlloc(sizeof(float) * 3 * vc);
			if (!ch->pos)
			{
				free(src);
				if (ch->idx) linearFree(ch->idx);
				ch->idx = NULL;
				free(ch->draws);
				ch->draws = NULL;
				skinopt_layout_free(&ch->layout);
				return mercLoadFail(modelname, "alloc-pos",
					vc, ic, dc);
			}
			ch->sbuf = (merc_static_vert*)linearAlloc(sizeof(merc_static_vert) * vc);
			if (!ch->sbuf)
			{
				free(src);
				linearFree(ch->pos);
				ch->pos = NULL;
				if (ch->idx) linearFree(ch->idx);
				ch->idx = NULL;
				free(ch->draws);
				ch->draws = NULL;
				skinopt_layout_free(&ch->layout);
				return mercLoadFail(modelname, "alloc-sbuf",
					vc, ic, dc);
			}
			u32* newslot = (u32*)malloc(sizeof(u32) * vc);
			if (!newslot)
			{
				free(src);
				linearFree(ch->pos);
				ch->pos = NULL;
				linearFree(ch->sbuf);
				ch->sbuf = NULL;
				if (ch->idx) linearFree(ch->idx);
				ch->idx = NULL;
				free(ch->draws);
				ch->draws = NULL;
				skinopt_layout_free(&ch->layout);
				return mercLoadFail(modelname, "alloc-newslot",
					vc, ic, dc);
			}
			for (u32 s = 0; s < vc; s++)
			{
				const merc_vert* v = &src[ch->layout.perm[s]];
				ch->sbuf[s].uv[0] = v->uv[0];
				ch->sbuf[s].uv[1] = v->uv[1];
				ch->sbuf[s].color[0] = v->rgba[0] / 255.0f;
				ch->sbuf[s].color[1] = v->rgba[1] / 255.0f;
				ch->sbuf[s].color[2] = v->rgba[2] / 255.0f;
				newslot[ch->layout.perm[s]] = s;
			}
			for (u32 ii = 0; ii < ic; ii++)
				ch->idx[ii] = (u16)newslot[ch->idx[ii]];
			free(newslot);
			GSPGPU_FlushDataCache(ch->sbuf, sizeof(merc_static_vert) * vc);
			GSPGPU_FlushDataCache(ch->idx, sizeof(u16) * ic);
			free(src);
			found = true;
		}
		off += sizeof(merc_vert) * vc + sizeof(u16) * ic + sizeof(merc_draw) * dc;
	}
	ch->loaded = found;
	if (!found)
		return mercLoadFail(modelname, "notfound", 0, 0, 0);
	return found;
}
static bool loadMercFor(Char* ch, const char* path, const char* modelname)
{
	FILE* f = fopen(path, "rb");
	if (!f)
		return mercLoadFail(modelname, "open", 0, 0, 0);
	fseek(f, 0, SEEK_END);
	long fsize = ftell(f);
	fseek(f, 0, SEEK_SET);
	u8* buf = fsize>0 ? (u8*)malloc((size_t)fsize) : NULL;
	if (!buf || fread(buf, 1, (size_t)fsize, f) != (size_t)fsize)
	{
		free(buf);
		fclose(f);
		return mercLoadFail(modelname, "filebuf", 0, 0, 0);
	}
	fclose(f);
    const bool ok=loadMercForBytes(ch,buf,(size_t)fsize,modelname);
    free(buf);
    return ok;
}
// ---- Small mat4 helpers (row-major, v' = M v, column vectors) --------------
static void mIdent(float* m)
{
	memset(m, 0, 16 * sizeof(float));
	m[0] = m[5] = m[10] = m[15] = 1.0f;
}
static void mMul(float* o, const float* a, const float* b) // o = a * b (b applied first)
{
	float r[16];
	for (int i = 0; i < 4; i++)
		for (int j = 0; j < 4; j++)
		{
			float s = 0.0f;
			for (int k = 0; k < 4; k++)
				s += a[i * 4 + k] * b[k * 4 + j];
			r[i * 4 + j] = s;
		}
	memcpy(o, r, sizeof(r));
}
// Build 24 (skinning round 3, WALK stage): affine fast paths,
// verbatim from skinning-r3/walk_r3.h. Rows 0..2 use the SAME
// 4-term accumulation order as mMul; row 3 is written as the
// constant (0,0,0,1). Valid only under the caller's load-time
// proof that both operands' row 3 is exactly (0,0,0,1) -- then
// rows 0..2 of the product are what mMul computes and row 3 of
// the product is (0,0,0,1) * b = row 3 of b = (0,0,0,1). The
// lane's host gate (gate-walk) memcmp-verifies these against
// mMul over the cast's real matrices.
static void mMul_affine_aL(float* o, const float* a, const float* b)
{
	float r[16];
	for (int i = 0; i < 3; i++)
		for (int j = 0; j < 4; j++)
		{
			float s = 0.0f;
			for (int k = 0; k < 4; k++)
				s += a[i * 4 + k] * b[k * 4 + j];
			r[i * 4 + j] = s;
		}
	r[12] = 0.0f; r[13] = 0.0f; r[14] = 0.0f; r[15] = 1.0f;
	memcpy(o, r, sizeof(r));
}
static void mMul_affine_full(float* o, const float* a, const float* b)
{
	// Same body: valid when BOTH operands have row 3 == (0,0,0,1).
	mMul_affine_aL(o, a, b);
}
static void mTrans(float* m, float x, float y, float z)
{
	mIdent(m);
	m[3] = x; m[7] = y; m[11] = z;
}
static void mRotX(float* m, float a)
{
	mIdent(m);
	float c = cosf(a), s = sinf(a);
	m[5] = c; m[6] = -s; m[9] = s; m[10] = c;
}
static void mRotY(float* m, float a)
{
	mIdent(m);
	float c = cosf(a), s = sinf(a);
	m[0] = c; m[2] = s; m[8] = -s; m[10] = c;
}
static void mRotZ(float* m, float a)
{
	mIdent(m);
	float c = cosf(a), s = sinf(a);
	m[0] = c; m[1] = -s; m[4] = s; m[5] = c;
}
// Rotation about an arbitrary pivot: T(p) * R * T(-p), axis 0=X,1=Y,2=Z.
static void mRotPivot(float* m, const float* pivot, int axis, float a)
{
	float T[16], R[16], Ti[16], tmp[16];
	mTrans(T, pivot[0], pivot[1], pivot[2]);
	mTrans(Ti, -pivot[0], -pivot[1], -pivot[2]);
	if (axis == 0) mRotX(R, a); else if (axis == 1) mRotY(R, a); else mRotZ(R, a);
	mMul(tmp, T, R);
	mMul(m, tmp, Ti);
}

// ---- Real animation (J3DA art-group playback) -------------------------------
// Each character's skeleton + clips come from its own .j3da on the SD
// card (phase1/artgroup/: artdump extraction of the art groups).
// Playback semantics were proven on host against the extracted data
// for Samos (validate_sage_anim.py, all phases of the clip) and are
// re-measured per character by Lane B (hero-anim-validation.md):
//   * transformq k drives bone 3+k; bone 0 = actor root (the harness's
//     W fold), bones 1/2 = identity -- the clip's frame matrices M0/M1
//     do NOT enter the skinned walk (for sage's breathe clip they are
//     a constant 1.5 scale: with them the pose is exactly 1.5x too
//     large and the hand leaves the staff; without them every
//     coherence check passes). Lane B measured eichar's and
//     sidekick's stance-loop matrices before this build flew.
//   * local matrix from a transformq: basis row i scaled by scale[i]
//     (transformq.gc matrix<-transformq!), translation in metres.
//   * main and the prejoint-parented prop joints keep their clip
//     values verbatim -- they carry authored placement relative to
//     the actor root. The placement compensation in the W fold
//     (W * inv(main frame-0)) keeps each ground-placed character on
//     its surveyed spot with its surveyed facing.
//   * single channel: blend the two bracketing decompressed frames
//     (hemisphere-corrected normalised lerp), phase advances at
//     speed * 60 frames/sec.
// If a char's .j3da is absent it renders in bind pose and the log
// says anim=NONE for it -- no silent procedural fallback.

// Local matrix (harness row-major, column-vector) from one transformq
// row: trans[3], quat[4] (x,y,z,w), scale[3]; basis row i scaled by
// scale[i] (matrix<-transformq! scales rows, transformq.gc:171).
static void tqLocal(float* L, const float* tq)
{
	float x = tq[3], y = tq[4], z = tq[5], w = tq[6];
	float R[9];
	R[0] = 1 - 2 * (y * y + z * z); R[1] = 2 * (x * y - z * w);     R[2] = 2 * (x * z + y * w);
	R[3] = 2 * (x * y + z * w);     R[4] = 1 - 2 * (x * x + z * z); R[5] = 2 * (y * z - x * w);
	R[6] = 2 * (x * z - y * w);     R[7] = 2 * (y * z + x * w);     R[8] = 1 - 2 * (x * x + y * y);
	memset(L, 0, 16 * sizeof(float));
	for (int i = 0; i < 3; i++)
		for (int j = 0; j < 3; j++)
			L[i * 4 + j] = R[i * 3 + j] * tq[7 + i];
	L[3] = tq[0]; L[7] = tq[1]; L[11] = tq[2];
	L[15] = 1.0f;
}

// Inverse of an affine matrix [A t; 0 1] (general 3x3 inverse).
static void mAffineInverse(float* o, const float* m)
{
	float a = m[0], b = m[1], c = m[2];
	float d = m[4], e = m[5], f = m[6];
	float g = m[8], h = m[9], i = m[10];
	float det = a * (e * i - f * h) - b * (d * i - f * g) + c * (d * h - e * g);
	float s = det != 0.0f ? 1.0f / det : 0.0f;
	float A[9];
	A[0] = (e * i - f * h) * s; A[1] = (c * h - b * i) * s; A[2] = (b * f - c * e) * s;
	A[3] = (f * g - d * i) * s; A[4] = (a * i - c * g) * s; A[5] = (c * d - a * f) * s;
	A[6] = (d * h - e * g) * s; A[7] = (b * g - a * h) * s; A[8] = (a * e - b * d) * s;
	memset(o, 0, 16 * sizeof(float));
	for (int r = 0; r < 3; r++)
		for (int cc = 0; cc < 3; cc++)
			o[r * 4 + cc] = A[r * 3 + cc];
	o[3]  = -(A[0] * m[3] + A[1] * m[7] + A[2] * m[11]);
	o[7]  = -(A[3] * m[3] + A[4] * m[7] + A[5] * m[11]);
	o[11] = -(A[6] * m[3] + A[7] * m[7] + A[8] * m[11]);
	o[15] = 1.0f;
}

static const u8* jpStr(const u8* p, char* out, int outsz)
{
	u32 len = rd32(p);
	p += 4;
	int n = (int)len < outsz - 1 ? (int)len : outsz - 1;
	memcpy(out, p, (size_t)n);
	out[n] = 0;
	return p + len;
}
static const u8* jpSkipStream(const u8* p)
{
	u64 n;
	memcpy(&n, p, 8);
	return p + 8 + (size_t)n;
}

// Walk one anim record; on entry p is at the record start. Fills the
// meta fields and points *tq at the decompressed transformq data.
// Returns the pointer just past the record.
// Storage -> row-major matrix, same conversion as the invbind parse
// (Matrix4f storage: element (r,c) at raw[r + 4c]; translation x4096).
static void mtxFromStorage(float* dst, const u8* rawp)
{
	// Build 14: rawp points into the packed J3DA file buffer (a fixed
	// or per-frame stream head) and is NOT guaranteed 4-aligned --
	// stream heads land at arbitrary file offsets (sage's own clips
	// sit at mod-4 offsets 0,1,2,3 across the file). Stage the 64
	// bytes through an aligned local before transposing: the same
	// alignment class as the invbind fix in loadAnimFor
	// (crash_dump_00000025). Build 13's compile of this loop used
	// scalar ldr (which does not fault but returns rotated data on
	// unaligned addresses) -- luck, not a contract.
	float raw[16];
	memcpy(raw, rawp, 64);
	for (int r = 0; r < 4; r++)
		for (int c = 0; c < 4; c++)
			dst[r * 4 + c] = raw[r + 4 * c];
	dst[3] /= 4096.0f; dst[7] /= 4096.0f; dst[11] /= 4096.0f;
}

// Frame matrices M0/M1 for one clip record, resolved from matrix_bits
// exactly as the host validator does (validate_hero_anim.py,
// frame_matrices): bit i clear -> matrix i sits at the FIXED block's
// data64 head (index order among clear bits); bit i set -> matrix i
// sits at the head of EVERY frame's data64 stream (index order among
// set bits). `p` points at the record start (the clip name string).
static void extractFrameMats(const u8* p, u32 nf, Char* ch)
{
	char tmp[128];
	p = jpStr(p, tmp, sizeof(tmp)); // clip name
	p += 4 + 4 + 8;                 // speed, num_frames, fixed/frame qwc
	p += 4;                         // K
	u32 mbits = rd32(p); p += 4;    // matrix_bits
	p += 14 * 4;                    // control_bits[14]
	u64 n0;
	memcpy(&n0, p, 8);
	const u8* fixed64 = p + 8;
	p += 8 + (size_t)n0;
	for (int s = 1; s < 3; s++) p = jpSkipStream(p); // fixed 32/16
	const u8** fr64 = (const u8**)malloc(sizeof(const u8*) * (nf ? nf : 1));
	if (!fr64)
		return;
	for (u32 f = 0; f < nf; f++)
	{
		u64 n;
		memcpy(&n, p, 8);
		fr64[f] = p + 8;
		p += 8 + (size_t)n;
		for (int s = 1; s < 3; s++) p = jpSkipStream(p); // frame 32/16
	}
	int fidx = 0;
	for (int i = 0; i < 2; i++)
	{
		if (!(mbits & (1u << i)))
		{
			mtxFromStorage(ch->fm_fixed[i],
				fixed64 + (size_t)fidx * 64);
			ch->fm_have_fixed[i] = true;
			fidx++;
		}
	}
	int ridx = 0;
	for (int i = 0; i < 2; i++)
	{
		if (mbits & (1u << i))
		{
			float* dst = (float*)malloc((size_t)nf * 16 * sizeof(float));
			if (dst)
			{
				for (u32 f = 0; f < nf; f++)
					mtxFromStorage(dst + (size_t)f * 16,
						fr64[f] + (size_t)ridx * 64);
				ch->fm_frame[i] = dst;
			}
			ridx++;
		}
	}
	free(fr64);
}

static const u8* animRecord(const u8* p, char* name, int namesz,
	float* speed, u32* nf, u32* K, const float** tq)
{
	p = jpStr(p, name, namesz);
	memcpy(speed, p, 4); p += 4;
	*nf = rd32(p); p += 4;
	p += 8;                    // fixed_qwc, frame_qwc
	*K = rd32(p); p += 4;
	p += 4 + 14 * 4;           // matrix_bits, control_bits[14]
	for (int s = 0; s < 3; s++) p = jpSkipStream(p);            // fixed
	for (u32 fr = 0; fr < *nf; fr++)
		for (int s = 0; s < 3; s++) p = jpSkipStream(p);        // frames
	u32 blerc = rd32(p); p += 4 + blerc;
	p += 8;                    // decompressed K, num_frames (== header)
	*tq = (const float*)p;
	return p + (size_t)(*nf) * (*K) * 10 * sizeof(float);
}

static u8 *readAnimBytes(const char *path, size_t* size)
{
	FILE* f = fopen(path, "rb");
	if (!f)
		return NULL;
	fseek(f, 0, SEEK_END);
	long fsize = ftell(f);
	if (fsize < 20 || fsize > 32L * 1024L * 1024L) { fclose(f); return NULL; }
	fseek(f, 0, SEEK_SET);
	u8* buf = (u8*)malloc((size_t)fsize);
	if (!buf || fread(buf, 1, (size_t)fsize, f) != (size_t)fsize)
	{
		free(buf);
		fclose(f);
		return NULL;
	}
	fclose(f);
	*size=(size_t)fsize;
	return buf;
}

static bool loadAnimForBytes(Char* ch,const u8* buf,size_t fsize,const char* clipname)
{
	if (fsize < 20 || memcmp(buf, "J3DA", 4) != 0 || rd32(buf + 4) != 1)
	{
		return false;
	}
	const u8* p = buf + 8;
	u32 jc = rd32(p), ac = rd32(p + 4);
	p += 8;
	char tmp[128];
	p = jpStr(p, tmp, sizeof(tmp)); // joint-group name
	p = jpStr(p, tmp, sizeof(tmp)); // art-group file
	p = jpStr(p, tmp, sizeof(tmp)); // dgo name
	if (jc == 0 || jc > ANIM_MAX_JOINTS)
	{
		return false;
	}
	for (u32 j = 0; j < jc; j++)
	{
		p = jpStr(p, tmp, sizeof(tmp));
		s32 par;
		memcpy(&par, p, 4);
		p += 4;
		ch->parent[j] = (int)par; // parent BONE index (parent jg pos + 1)
		// Build 14 fix (crash_dump_00000025): J3DA joint records are
		// packed with NO alignment padding -- the name string is an
		// arbitrary length, so this 64-byte matrix routinely sits at
		// a non-4-aligned file offset (sage joint 3 'chest': offset
		// 297; most of the cast's matrices are misaligned). Casting
		// p to float* and copying through it let GCC emit vldr,
		// which takes an alignment fault on ARM11 (DFSR=1, FAR =
		// buf+297 exactly) -- Build 13 died in the FIRST loadAnimFor
		// call, on sage's joint 3, before any character loaded.
		// Build 12 survived only because its compile happened to
		// lower this same loop through memcpy into stack. Stage the
		// matrix through an aligned stack copy (memcpy, exactly like
		// the parent read above) so the transpose never dereferences
		// the packed file bytes as floats.
		float rawbuf[16];
		memcpy(rawbuf, p, 64);
		const float* raw = rawbuf;
		p += 64;
		float* inv = ch->invbind[j];
		for (int r = 0; r < 4; r++)
			for (int c = 0; c < 4; c++)
				inv[r * 4 + c] = raw[r + 4 * c]; // Matrix4f: (r,c) at r + 4c
		inv[3] /= 4096.0f; inv[7] /= 4096.0f; inv[11] /= 4096.0f;
	}
	ch->joints = (int)jc;
	// The palette must cover the whole walk (bones 0..joints), even
	// where the J3DM's own max_bones field is smaller (eichar: the
	// merc field is 81 but the walk spans 84 bones; the top bones
	// carry no vertices, they just must not be read out of range).
	if (ch->bones < (int)jc + 1)
		ch->bones = (int)jc + 1;
	if (ch->bones > MERC_MAX_BONES)
		ch->bones = MERC_MAX_BONES;
	// Find the requested clip by exact name. Fall back to the first
	// usable anim (logged under its real name, never silently).
	const float* sel_tq = NULL;
	const u8* sel_rec = NULL;
	float sel_speed = 0.0f;
	u32 sel_nf = 0, sel_K = 0;
	char sel_name[128] = "";
	for (u32 a = 0; a < ac; a++)
	{
		char name[128];
		float speed;
		u32 nf, K;
		const float* tq;
		const u8* rec = p;
		p = animRecord(p, name, sizeof(name), &speed, &nf, &K, &tq);
		if (strcmp(name, clipname) == 0 ||
			(sel_tq == NULL && nf > 0 && K > 0 && K <= ANIM_MAX_JOINTS))
		{
			sel_tq = tq;
			sel_rec = rec;
			sel_speed = speed;
			sel_nf = nf;
			sel_K = K;
			strncpy(sel_name, name, sizeof(sel_name) - 1);
			if (strcmp(name, clipname) == 0)
				break;
		}
	}
	if (!sel_tq || sel_K > ANIM_MAX_JOINTS)
	{
		return false;
	}
	ch->tq = (float*)malloc((size_t)sel_nf * sel_K * 10 * sizeof(float));
	if (!ch->tq)
	{
		return false;
	}
	memcpy(ch->tq, sel_tq, (size_t)sel_nf * sel_K * 10 * sizeof(float));
	ch->K = (int)sel_K;
	ch->frames = (int)sel_nf;
	ch->fps = sel_speed > 0.0f ? sel_speed * 60.0f : 30.0f;
	strncpy(ch->clip, sel_name, sizeof(ch->clip) - 1);
	// Placement compensation: main's frame-0 local (its world -- the
	// parents are identity in the walk) inverted once, here -- but
	// only for characters whose main is a placement transform.
	// fold_invmain=false (Keira/explorer/yakow, Lane B SS2): invmain
	// stays the identity setupChars initialised; their mains are
	// flipped/pitched root frames, not placements.
	if (ch->fold_invmain)
	{
		float L0[16];
		tqLocal(L0, ch->tq);
		mAffineInverse(ch->invmain, L0);
	}
	if (sel_rec)
		extractFrameMats(sel_rec, sel_nf, ch);
	// Build 24 (skinning round 3, WALK stage): classify every
	// invbind once, here where the data is in hand. Class 2 =
	// exactly the identity, 1 = row 3 exactly (0,0,0,1), 0 =
	// general. Exact float equality is the point: these are
	// load-time proofs about the authored data, not tolerances.
	// pal_flags combines the class with loadMercFor's referenced
	// set (unreferenced bones become class 3 = compose skipped).
	// The frame matrices get the same row-3 audit for the affine
	// hierarchy proof. apply_mtx is NOT consulted here (the setup
	// functions own it); composeBonesFor combines per call.
	{
		unsigned char invclass[ANIM_MAX_JOINTS];
		int all_affine = 1;
		for (int j = 0; j < ch->joints; j++)
		{
			const float* m = ch->invbind[j];
			int ident = (m[0] == 1.0f && m[5] == 1.0f && m[10] == 1.0f &&
				m[15] == 1.0f && m[1] == 0.0f && m[2] == 0.0f &&
				m[3] == 0.0f && m[4] == 0.0f && m[6] == 0.0f &&
				m[7] == 0.0f && m[8] == 0.0f && m[9] == 0.0f &&
				m[11] == 0.0f && m[12] == 0.0f && m[13] == 0.0f &&
				m[14] == 0.0f);
			int affine = (m[12] == 0.0f && m[13] == 0.0f &&
				m[14] == 0.0f && m[15] == 1.0f);
			invclass[j] = ident ? 2 : (affine ? 1 : 0);
			if (!affine)
				all_affine = 0;
		}
		ch->walk_inv_affine = all_affine;
		int fm_affine = 1;
		for (int i = 0; i < 2; i++)
		{
			if (ch->fm_frame[i])
			{
				for (int fr = 0; fr < ch->frames; fr++)
				{
					const float* m = ch->fm_frame[i] + (size_t)fr * 16;
					if (!(m[12] == 0.0f && m[13] == 0.0f &&
					      m[14] == 0.0f && m[15] == 1.0f))
						fm_affine = 0;
				}
			}
			else if (ch->fm_have_fixed[i])
			{
				const float* m = ch->fm_fixed[i];
				if (!(m[12] == 0.0f && m[13] == 0.0f &&
				      m[14] == 0.0f && m[15] == 1.0f))
					fm_affine = 0;
			}
		}
		ch->walk_fm_affine = fm_affine;
		ch->pal_flags[0] = 0;
		for (int b = 1; b < MERC_MAX_BONES; b++)
		{
			if (b - 1 < ch->joints)
				ch->pal_flags[b] = ch->pal_referenced[b] ?
					invclass[b - 1] : 3;
			else
				ch->pal_flags[b] = 3;
		}
	}
	ch->anim_loaded = true;
	return true;
}

static bool loadAnimFor(Char* ch,const char* path,const char* clipname)
{
    size_t n=0;
    u8 *data=readAnimBytes(path,&n);
    if(!data)return false;
    const bool good=loadAnimForBytes(ch,data,n,clipname);
    free(data);
    return good;
}

// ---- Walk-mode clip banks ------------------------------------------------
// One character, several clips: walk mode swaps the player's whole
// per-clip state (tq/K/frames/fps, invmain, the frame matrices and
// the fm affine proof) at frame boundaries. loadAnimFor already
// computes exactly that state into a Char; a bank is that state
// snapshotted out (pointers MOVED, never copied), and loading a bank
// is loadAnimFor + snapshot + restore -- the J3DA parse is reused
// verbatim, not forked. pal_flags/walk_inv_affine are NOT banked:
// they are functions of the invbind set, identical for every clip
// of the same joint group (loadAnimFor recomputes them identically
// on each bank load).
typedef struct {
	float* tq; int K, frames; float fps; char clip[64];
	float invmain[16];
	float fm_fixed[2][16]; bool fm_have_fixed[2]; float* fm_frame[2];
	int walk_fm_affine;
	bool loaded;
} AnimClip;

static void clipSnapshot(Char* ch, AnimClip* out)
{
	out->tq = ch->tq; ch->tq = NULL;
	out->K = ch->K; out->frames = ch->frames; out->fps = ch->fps;
	strncpy(out->clip, ch->clip, sizeof(out->clip) - 1);
	out->clip[sizeof(out->clip) - 1] = 0;
	memcpy(out->invmain, ch->invmain, sizeof(out->invmain));
	for (int i = 0; i < 2; i++)
	{
		memcpy(out->fm_fixed[i], ch->fm_fixed[i], sizeof(out->fm_fixed[i]));
		out->fm_have_fixed[i] = ch->fm_have_fixed[i];
		out->fm_frame[i] = ch->fm_frame[i]; ch->fm_frame[i] = NULL;
	}
	out->walk_fm_affine = ch->walk_fm_affine;
	out->loaded = true;
}

static void clipCommit(Char* ch, AnimClip* in)
{
	ch->tq = in->tq; in->tq = NULL;
	ch->K = in->K; ch->frames = in->frames; ch->fps = in->fps;
	strncpy(ch->clip, in->clip, sizeof(ch->clip) - 1);
	ch->clip[sizeof(ch->clip) - 1] = 0;
	memcpy(ch->invmain, in->invmain, sizeof(ch->invmain));
	for (int i = 0; i < 2; i++)
	{
		memcpy(ch->fm_fixed[i], in->fm_fixed[i], sizeof(ch->fm_fixed[i]));
		ch->fm_have_fixed[i] = in->fm_have_fixed[i];
		ch->fm_frame[i] = in->fm_frame[i]; in->fm_frame[i] = NULL;
	}
	ch->walk_fm_affine = in->walk_fm_affine;
	ch->anim_loaded = true;
}

static void clipFree(AnimClip* c)
{
	free(c->tq); c->tq = NULL;
	for (int i = 0; i < 2; i++) { free(c->fm_frame[i]); c->fm_frame[i] = NULL; }
	c->loaded = false;
}

// Compose the char's bone worlds + skin palette from its clip (see
// the section header for the proven semantics). With no clip loaded
// this yields identity skin matrices = the bind pose.
static void composeBonesFor(Char* ch, float t)
{
	if (!ch->anim_loaded)
	{
		for (int i = 0; i < ch->bones; i++)
		{
			mIdent(ch->world[i]);
			mIdent(ch->pal[i]);
		}
		return;
	}
	u64 a0 = svcGetSystemTick();
	float phase = fmodf(t * ch->fps, (float)ch->frames);
	if (phase < 0.0f)
		phase += (float)ch->frames;
	int n0 = (int)floorf(phase);
	int n1 = (n0 + 1) % ch->frames;
	float frac = phase - floorf(phase);
	if (ch->frames == 1)
		frac = 0.0f; // Lane C: a 1-frame clip blends its only frame with
		             // itself; frac=0 reproduces the stored frame exactly
		             // and makes the pose bit-stable across frames, which
		             // is what lets the unchanged-pose skip engage for
		             // statue characters (oracle). Deviation vs the old
		             // varying-frac blend: <=1 ULP in tq space (host-
		             // measured, skin-round2.md).
	const float* A = ch->tq + (size_t)n0 * ch->K * 10;
	const float* B = ch->tq + (size_t)n1 * ch->K * 10;
	static float btq[MERC_MAX_BONES * 10];
	for (int k = 0; k < ch->K; k++)
	{
		const float* qa = A + k * 10;
		const float* qb = B + k * 10;
		float* o = btq + k * 10;
		float dot = qa[3] * qb[3] + qa[4] * qb[4] + qa[5] * qb[5] + qa[6] * qb[6];
		float s = dot < 0.0f ? -1.0f : 1.0f;
		for (int c = 0; c < 10; c++)
			o[c] = qa[c] * (1.0f - frac) + (c >= 3 && c < 7 ? qb[c] * s : qb[c]) * frac;
		float qn = sqrtf(o[3] * o[3] + o[4] * o[4] + o[5] * o[5] + o[6] * o[6]);
		if (qn > 1e-12f)
			for (int c = 3; c < 7; c++)
				o[c] /= qn;
	}
	u64 a1 = svcGetSystemTick();
	ch->sub_tq_tk += (double)(a1 - a0);
	mIdent(ch->world[0]);
	if (ch->apply_mtx)
	{
		// Treatment (b), full walk: bones 1/2 = the clip's frame
		// matrices M0/M1. REQUIRED for Jak (Lane B,
		// hero-anim-validation.md): his bind skeleton itself
		// carries the 1.4 scale the matrices cancel; identity
		// here shrinks him to 0.714x. Fixed matrices are
		// constant; per-frame ones blend like the transformqs
		// (validator's blend_mats: no wrap-blend off the last
		// frame).
		for (int i = 0; i < 2; i++)
		{
			float* w = ch->world[1 + i];
			if (ch->fm_frame[i])
			{
				const float* A = ch->fm_frame[i] + (size_t)n0 * 16;
				if (frac == 0.0f || n0 >= ch->frames - 1)
					memcpy(w, A, 16 * sizeof(float));
				else
				{
					const float* B = ch->fm_frame[i] + (size_t)n1 * 16;
					for (int e = 0; e < 16; e++)
						w[e] = A[e] * (1.0f - frac) + B[e] * frac;
				}
			}
			else if (ch->fm_have_fixed[i])
				memcpy(w, ch->fm_fixed[i], 16 * sizeof(float));
			else
				mIdent(w);
		}
	}
	else
	{
		// Build 11 treatment (a): bones 1/2 identity. Samos's
		// 1.5x frame matrices are a trap in HIS data (unit-scale
		// bind); Daxter's are a measured no-op (M1 = identity,
		// M0 sways only the childless align bone). Lane B.
		mIdent(ch->world[1]);
		mIdent(ch->world[2]);
	}
	// Build 24 (skinning round 3, WALK stage): the affine proof,
	// combined per call (apply_mtx is setup-owned). When it
	// holds, every world[b] has row 3 exactly (0,0,0,1) by
	// induction -- world[0] is the identity, world[1..2] are fm
	// matrices (audited affine) or the identity, and every
	// tqLocal output is affine by construction -- so the
	// hierarchy multiply and the class-1 palette compose can
	// skip row 3. Classes 2/3 are exact by definition (memcpy /
	// unobserved). Anything unproven takes the generic mMul:
	// the fast paths are pure functions of load-time proofs,
	// never of tolerances. Host-gated bit-exact (gate-walk).
	const int walk_affine = ch->walk_inv_affine &&
		(!ch->apply_mtx || ch->walk_fm_affine);
	for (int b = 3; b <= ch->joints && b < MERC_MAX_BONES; b++)
	{
		float L[16];
		tqLocal(L, btq + (b - 3) * 10);
		int par = ch->parent[b - 1];
		if (par <= 0 || par >= MERC_MAX_BONES)
			memcpy(ch->world[b], L, sizeof(L));
		else if (walk_affine)
			mMul_affine_aL(ch->world[b], ch->world[par], L);
		else
			mMul(ch->world[b], ch->world[par], L);
	}
	mIdent(ch->pal[0]);
	for (int b = 1; b < ch->bones; b++)
	{
		if (b <= ch->joints)
		{
			unsigned char f = ch->pal_flags[b];
			if (f == 3)
				mIdent(ch->pal[b]);
			else if (f == 2)
				memcpy(ch->pal[b], ch->world[b], sizeof(float) * 16);
			else if (f == 1 && walk_affine)
				mMul_affine_full(ch->pal[b], ch->world[b],
					ch->invbind[b - 1]);
			else
				mMul(ch->pal[b], ch->world[b], ch->invbind[b - 1]);
		}
		else
			mIdent(ch->pal[b]);
	}
	u64 a2 = svcGetSystemTick();
	ch->sub_walk_tk += (double)(a2 - a1);
	double tk = (double)(a2 - a0);
	ch->anim_win_tk += tk; if (tk > ch->anim_win_maxtk) ch->anim_win_maxtk = tk; ch->anim_win_n++;
	ch->anim_tot_tk += tk; if (tk > ch->anim_tot_maxtk) ch->anim_tot_maxtk = tk; ch->anim_tot_n++;
}

// Skin one character with the Build 10 optimised path (skin_opt.h):
// fold the (already placement-compensated) world matrix Wf into a
// 3x4 bone palette, run the bucket loops into the char's position
// buffer, and flush it (12 B/vertex).
static void skinChar(Char* ch, const float* Wf)
{
	u64 s0 = svcGetSystemTick();
	skinopt_palette(&ch->pal[0][0], ch->bones, Wf);
	u64 s1 = svcGetSystemTick();
	// Build 30: the round-3 BUCKET stage (bone-sorted run
	// loops) is OUT -- SKINOPT_R3_BUCKET=0 in skin_opt.h keeps
	// has_runs at 0, so this dispatch is the round-2 one,
	// exactly as Build 23 shipped it. Two hardware data sets
	// convicted the stage (B25 lavatube flat-to-worse, B29
	// village1 flat; hardware-verdict-build5.md). The walk
	// stage in composeBonesFor is untouched: its gains are
	// the proven ones, on both levels.
	if (ch->layout.b1_unit)
	{
		// Every bucket-1 weight in this model is exactly 1.0f (checked
		// at load): the unit path drops the weight load + 3 multiplies.
		// Multiplication by 1.0f is exact, so output is bit-identical
		// (qemu-verified, skin-round2.md).
		skinopt_bucket1_unit_asm(&ch->layout, skinopt_pal, ch->pos);
		skinopt_bucket2_asm(&ch->layout, skinopt_pal, ch->pos);
	}
	else
		skinopt_buckets12_asm(&ch->layout, skinopt_pal, ch->pos);
	skinopt_bucket3_c(&ch->layout, ch->pos);
	u64 s2 = svcGetSystemTick();
	GSPGPU_FlushDataCache(ch->pos, sizeof(float) * 3 * ch->vcount);
	u64 s3 = svcGetSystemTick();
	ch->sub_fold_tk += (double)(s1 - s0);
	ch->sub_bucket_tk += (double)(s2 - s1);
	ch->sub_flush_tk += (double)(s3 - s2);
	ch->sub_n++;
}

// Apply Lane B's feet-centre correction (SS2/SS5) to a fold-OFF
// character: in uncompensated space the body stands at model-space
// feet centre (feet_cx, feet_cz) facing auth_face; the actor wants
// it standing ON (actor_x, actor_z) facing actor_yaw. So the harness
// yaw becomes actor_yaw - auth_face and the origin shifts back by
// the rotated feet centre: origin = actor - Ry(yaw) * feet_c.
static void applyFeetCorr(Char* ch, float actor_x, float actor_z, float actor_yaw)
{
	ch->yaw = actor_yaw - ch->auth_face;
	float c = cosf(ch->yaw), s = sinf(ch->yaw);
	float rx = c * ch->feet_cx + s * ch->feet_cz;   // Ry(yaw) * feet_c, x
	float rz = -s * ch->feet_cx + c * ch->feet_cz; // Ry(yaw) * feet_c, z
	ch->pos3[0] = actor_x - rx;
	ch->pos3[2] = actor_z - rz;
}

// Character setup (Build 13): the whole village cast. Each loads its
// J3DM model and its real J3DA clip independently; a missing file
// drops only that character (the boot log names it). Order matters:
// a riding character must come AFTER its parent (Daxter after Jak).
// Defaults for every character: attach=-1, apply_mtx=false,
// fold_invmain=true (the Build 11/12 behaviour), feet_corr=false;
// the exceptions below are all Lane A/B measured (see the placement
// constants and phase1/population/).
static void setupChars(void)
{
	num_chars = 13;
	skin_rate_init = false;
	for (int i = 0; i < num_chars; i++)
	{
		Char* ch = &chars[i];
		ch->attach = -1;
		ch->rate_div = 1; ch->skinned_once = false;
		ch->sub_tq_tk = ch->sub_walk_tk = ch->sub_fold_tk = 0.0;
		ch->sub_bucket_tk = ch->sub_flush_tk = 0.0; ch->sub_n = 0;
		ch->skip_pose_n = 0; ch->skip_rate_n = 0;
		ch->attach_bone = 0;
		ch->apply_mtx = false;
		ch->fold_invmain = true;
		ch->feet_corr = false;
		ch->feet_cx = 0.0f; ch->feet_cz = 0.0f; ch->auth_face = 0.0f;
		mIdent(ch->invmain);
		mIdent(ch->attach_off);
	}

	Char* sage = &chars[0];
	sage->name = "sage-lod0";
	sage->pos3[0] = SAGE_POS[0]; sage->pos3[1] = SAGE_POS[1]; sage->pos3[2] = SAGE_POS[2];
	sage->yaw = SAGE_YAW;
	// apply_mtx=false (Build 11: his 1.5x is a trap), fold ON.

	Char* jak = &chars[1];
	jak->name = "eichar-lod0";
	jak->pos3[0] = JAK_POS[0]; jak->pos3[1] = JAK_POS[1]; jak->pos3[2] = JAK_POS[2];
	jak->yaw = JAK_YAW;
	jak->apply_mtx = true;   // treatment (b): his 1.4 cancels his bind scale

	Char* dax = &chars[2];
	dax->name = "sidekick-lod0";
	dax->pos3[0] = DAX_POS[0]; dax->pos3[1] = DAX_POS[1]; dax->pos3[2] = DAX_POS[2];
	dax->yaw = DAX_YAW;
	dax->attach = 1;        // rides Jak (chars[1])
	dax->attach_bone = 14;  // palette bone 14 = Lshould (jg 13)
	// Lane B shoulder offset in bone-14 space: seat drop + 0.06 m
	// surface clearance (hero-anim-validation.md). W_dax = Wf_jak x
	// world_jak[14] x T(offset) x invmain_dax (drawAllChars).
	mTrans(dax->attach_off, -0.108f, 0.003f, 0.026f);

	// Keira (assistant-11): hut lower floor. Fold OFF (176.5 deg flip
	// main) + feet-centre correction; clip offset +0.032 (Lane B SS5).
	Char* keira = &chars[3];
	keira->name = "assistant-lod0";
	keira->fold_invmain = false;
	keira->feet_corr = true;
	keira->feet_cx = 3.563f; keira->feet_cz = 4.656f;
	keira->auth_face = -1.58933f; // -91.06 deg authored facing
	keira->pos3[1] = KEIRA_GROUND + 0.032f;
	applyFeetCorr(keira, KEIRA_ACTOR[0], KEIRA_ACTOR[1], 0.0f);

	// Explorer (explorer-4): his house floor. Fold OFF (176.6 deg
	// flip main) + feet-centre correction; clip offset +0.016.
	Char* expl = &chars[4];
	expl->name = "explorer-lod0";
	expl->fold_invmain = false;
	expl->feet_corr = true;
	expl->feet_cx = 7.410f; expl->feet_cz = -2.295f;
	expl->auth_face = 3.13287f; // +179.50 deg authored facing
	expl->pos3[1] = EXPL_GROUND + 0.016f;
	applyFeetCorr(expl, EXPL_ACTOR[0], EXPL_ACTOR[1], 0.0f);

	// Farmer (farmer-3): sitting cycle (the janim), fold ON
	// (yaw-dominant main, safe), +1.047 sitting offset.
	Char* farmer = &chars[5];
	farmer->name = "farmer-lod0";
	farmer->pos3[0] = FARMER_POS[0]; farmer->pos3[1] = FARMER_POS[1]; farmer->pos3[2] = FARMER_POS[2];
	farmer->yaw = -0.0002f;

	// The yakow herd (yakow-8..12): fold OFF (104.6 deg X-pitch root
	// frame), no horizontal correction (body centred on origin).
	// Distinct log labels (name is a label only; lookups use the
	// loadMercFor/loadAnimFor string args) so each animal's cost
	// line is separable in the census log.
	static const char* YAKOW_LABELS[5] = {
		"yakow-lod0(8)", "yakow-lod0(9)", "yakow-lod0(10)",
		"yakow-lod0(11)", "yakow-lod0(12)",
	};
	for (int k = 0; k < 5; k++)
	{
		Char* y = &chars[6 + k];
		y->name = YAKOW_LABELS[k];
		y->fold_invmain = false;
		y->pos3[0] = YAKOW_SPOTS[k][0];
		y->pos3[1] = YAKOW_SPOTS[k][1];
		y->pos3[2] = YAKOW_SPOTS[k][2];
		y->yaw = YAKOW_SPOTS[k][3];
	}

	// Sharkey (sharkey-12): sea-surface swim origin, verbatim --
	// no ground exists at its (x,z). Fold either-way safe (11.4 deg
	// yaw main); standard fold ON. His janim loop does NOT close
	// (9.4 cm RMS seam) -- flagged on the test card, not substituted.
	Char* shark = &chars[11];
	shark->name = "sharkey-lod0";
	shark->pos3[0] = SHARK_POS[0]; shark->pos3[1] = SHARK_POS[1]; shark->pos3[2] = SHARK_POS[2];
	shark->yaw = 0.0f;

	// Evilplant (evilplant-2): rooted on the planter ledge by the
	// hut. apply_mtx=FALSE -- its M1 = diag(6) is a Samos-pattern
	// trap (measured exactly 6.00x under FULL, Lane B SS4). Fold ON
	// (pure-yaw main, zero translation).
	Char* evil = &chars[12];
	evil->name = "evilplant-lod0";
	evil->pos3[0] = EVIL_POS[0]; evil->pos3[1] = EVIL_POS[1]; evil->pos3[2] = EVIL_POS[2];
	evil->yaw = EVIL_YAW;

	// Build 17: progress unit = characters loaded (13 in this cast).
	loadProgress("Characters", 0, 13);
	loadMercFor(sage, "sdmc:/jak3ds/village1-merc.j3dm", "sage-lod0");
	loadAnimFor(sage, "sdmc:/jak3ds/sage-lod0.j3da", "sage-idle-ecorocks-breathe");
	loadProgress("Characters", 1, 13);
	loadMercFor(jak, "sdmc:/jak3ds/game-merc.j3dm", "eichar-lod0");
	loadAnimFor(jak, "sdmc:/jak3ds/eichar-lod0.j3da", "eichar-stance-loop");
	loadProgress("Characters", 2, 13);
	loadMercFor(dax, "sdmc:/jak3ds/game-merc.j3dm", "sidekick-lod0");
	loadAnimFor(dax, "sdmc:/jak3ds/sidekick-lod0.j3da", "sidekick-stance-loop");
	loadProgress("Characters", 3, 13);
	loadMercFor(keira, "sdmc:/jak3ds/village1-merc.j3dm", "assistant-lod0");
	loadAnimFor(keira, "sdmc:/jak3ds/assistant-lod0.j3da", "assistant-idle-leaning-right");
	loadProgress("Characters", 4, 13);
	loadMercFor(expl, "sdmc:/jak3ds/village1-merc.j3dm", "explorer-lod0");
	loadAnimFor(expl, "sdmc:/jak3ds/explorer-lod0.j3da", "explorer-idle");
	loadProgress("Characters", 5, 13);
	loadMercFor(farmer, "sdmc:/jak3ds/village1-merc.j3dm", "farmer-lod0");
	loadAnimFor(farmer, "sdmc:/jak3ds/farmer-lod0.j3da", "farmer-sitting-cycle");
	loadProgress("Characters", 6, 13);
	for (int k = 0; k < 5; k++)
	{
		loadMercFor(&chars[6 + k], "sdmc:/jak3ds/village1-merc.j3dm", "yakow-lod0");
		loadAnimFor(&chars[6 + k], "sdmc:/jak3ds/yakow-lod0.j3da", "yakow-idle");
		loadProgress("Characters", 7 + (u32)k, 13);
	}
	loadMercFor(shark, "sdmc:/jak3ds/village1-merc.j3dm", "sharkey-lod0");
	loadAnimFor(shark, "sdmc:/jak3ds/sharkey-lod0.j3da", "sharkey-idle");
	loadProgress("Characters", 12, 13);
	loadMercFor(evil, "sdmc:/jak3ds/village1-merc.j3dm", "evilplant-lod0");
	loadAnimFor(evil, "sdmc:/jak3ds/evilplant-lod0.j3da", "evilplant-idle");
	loadProgress("Characters", 13, 13);
}

// Build 16: the village2 (Rock Village) cast -- additive counterpart
// of setupChars(), selected by config cast=village2. Every constant
// is from the measured spec (phase1/village2/cast-integration.md SS5):
// placements are retail entity-dump trans + probed bundle support,
// clips are the defskelgroup janims, and the per-character traps were
// measured per character (sage-bluehut carries the Samos 1.5x frame-
// matrix trap; assistant-village2 / warrior / geologist carry flip
// mains -> fold OFF + feet-centre correction; flutflut's authored
// offset comes out via the toe-centre correction). Ogreboss is
// EXCLUDED (no support surface exists -- no honest ground to plant
// him on). Village2 merc tex_ids index village2's OWN J3DT (its
// conversion used no --tex-offset), so this cast is correct in
// texcache mode, where the village1 cast is not (its GAME ids live
// in combined.j3dt space) -- see the force-off condition in main().
static void setupCharsVillage2(void)
{
	num_chars = 9;
	skin_rate_init = false;
	for (int i = 0; i < num_chars; i++)
	{
		Char* ch = &chars[i];
		ch->attach = -1;
		ch->rate_div = 1; ch->skinned_once = false;
		ch->sub_tq_tk = ch->sub_walk_tk = ch->sub_fold_tk = 0.0;
		ch->sub_bucket_tk = ch->sub_flush_tk = 0.0; ch->sub_n = 0;
		ch->skip_pose_n = 0; ch->skip_rate_n = 0;
		ch->attach_bone = 0;
		ch->apply_mtx = false; // every village2 char: measured false
		ch->fold_invmain = true;
		ch->feet_corr = false;
		ch->feet_cx = 0.0f; ch->feet_cz = 0.0f; ch->auth_face = 0.0f;
		mIdent(ch->invmain);
		mIdent(ch->attach_off);
	}

	// Sage of the blue hut (sage-bluehut-1): the Samos trap, second
	// instance -- M0 = M1 = diag(1.5) FIXED, authored in bind space,
	// so apply_mtx=false; fold ON (yaw-dominant placement main) with
	// the +1.057 comp offset. 74 joints.
	Char* sage2 = &chars[0];
	sage2->name = "sage-bluehut-lod0";
	sage2->pos3[0] = 387.204f; sage2->pos3[1] = 22.375f + 1.057f; sage2->pos3[2] = -1550.083f;
	sage2->yaw = 0.0f;

	// Keira of the blue hut (assistant-bluehut-1): fold OFF -- her
	// main is a 176.9 deg flip (the village1 Keira rig family) -- +
	// feet-centre correction. 96 joints: exactly ANIM_MAX_JOINTS.
	Char* kei_hut = &chars[1];
	kei_hut->name = "assistant-village2-lod0(hut)";
	kei_hut->fold_invmain = false;
	kei_hut->feet_corr = true;
	kei_hut->feet_cx = -0.386f; kei_hut->feet_cz = 0.110f;
	kei_hut->auth_face = -1.34457f; // -77.04 deg authored facing
	kei_hut->pos3[1] = 22.375f + 0.006f;
	applyFeetCorr(kei_hut, 383.239f, -1550.181f, 0.0f);

	// Keira at the levitator (assistant-levitator-1): same rig, same
	// clip, same treatment; her own support floor.
	Char* kei_lev = &chars[2];
	kei_lev->name = "assistant-village2-lod0(lev)";
	kei_lev->fold_invmain = false;
	kei_lev->feet_corr = true;
	kei_lev->feet_cx = -0.386f; kei_lev->feet_cz = 0.110f;
	kei_lev->auth_face = -1.34457f;
	kei_lev->pos3[1] = 7.777f + 0.006f;
	applyFeetCorr(kei_lev, 355.185f, -1768.879f, 0.0f);

	// Flutflut (flutflut-bluehut-1): shares Keira's blue-hut trans in
	// the dump (retail data -- the bird stands beside her). Fold OFF
	// + TOE-centre correction: his body is authored 7.6 m from his
	// origin, so the offset comes out via the correction path, not
	// the fold. His tail feathers sit 0.17-0.22 m below the toe plane
	// in every treatment (authored pose; do not plant by the tail).
	Char* flut = &chars[3];
	flut->name = "flutflut-bluehut-lod0";
	flut->fold_invmain = false;
	flut->feet_corr = true;
	flut->feet_cx = -5.555f; flut->feet_cz = 5.118f;
	flut->auth_face = 2.24350f; // +128.54 deg authored facing
	flut->pos3[1] = 22.375f + 0.000f;
	applyFeetCorr(flut, 383.239f, -1550.181f, 0.0f);

	// Warrior (warrior-1): fold OFF (158 deg flip main -- folding
	// stands him on his head) + feet-centre correction. His janim is
	// a slow deep bow, his only clip.
	Char* warr = &chars[4];
	warr->name = "warrior-lod0";
	warr->fold_invmain = false;
	warr->feet_corr = true;
	warr->feet_cx = -0.160f; warr->feet_cz = -0.061f;
	warr->auth_face = -1.93732f; // -111.00 deg authored facing
	warr->pos3[1] = 9.406f + 0.006f;
	applyFeetCorr(warr, 319.160f, -1620.295f, 0.0f);

	// Gambler (gambler-1): fold ON (58.2 deg yaw-dominant main,
	// comp-space landmarks rock-stable) with the +1.431 offset.
	Char* gamb = &chars[5];
	gamb->name = "gambler-lod0";
	gamb->pos3[0] = 315.238f; gamb->pos3[1] = 9.406f + 1.431f; gamb->pos3[2] = -1644.594f;
	gamb->yaw = 0.0f;

	// Geologist (geologist-1): fold OFF -- his main is a pure
	// 180.0 deg flip about the horizontal diagonal, the cleanest
	// flip trap in either village -- + feet-centre correction.
	Char* geo = &chars[6];
	geo->name = "geologist-lod0";
	geo->fold_invmain = false;
	geo->feet_corr = true;
	geo->feet_cx = 0.114f; geo->feet_cz = 0.154f;
	geo->auth_face = 1.36332f; // +78.11 deg authored facing
	geo->pos3[1] = 10.292f + 0.003f;
	applyFeetCorr(geo, 189.744f, -1605.137f, 0.0f);

	// Oracle (oracle-2): BIND POSE. Its j3da's only anim is a single
	// 1-frame clip whose frame is exact identity (1,055-byte file;
	// spec SS4 proves playing it is indistinguishable from bind
	// pose), so the clip is loaded for its skeleton and the statue
	// stands at the DUMP trans -- its pedestal is not a probed
	// floor, so support_y does not apply (err +0.677 is the
	// pedestal, not an error).
	Char* orac = &chars[7];
	orac->name = "oracle-lod0";
	orac->fold_invmain = false;
	orac->pos3[0] = 240.547f; orac->pos3[1] = 12.383f; orac->pos3[2] = -1530.380f;
	orac->yaw = 0.0f;

	// Sharkey (sharkey-25): open water, no ground exists -- verbatim
	// dump trans + dump yaw, fold ON (11.4 deg pure-yaw main). His
	// janim loop does NOT close (9.41 cm RMS seam pop every 2.067 s)
	// -- flagged on the test card, not substituted.
	Char* shrk = &chars[8];
	shrk->name = "sharkey-lod0";
	shrk->pos3[0] = 354.610f; shrk->pos3[1] = 0.000f; shrk->pos3[2] = -1697.115f;
	shrk->yaw = 1.4156f;

	// Build 17: progress unit = characters loaded (9 in this cast).
	loadProgress("Characters", 0, 9);
	loadMercFor(sage2, "sdmc:/jak3ds/village2-merc.j3dm", "sage-bluehut-lod0");
	loadAnimFor(sage2, "sdmc:/jak3ds/sage-bluehut-lod0.j3da", "sage-bluehut-idle");
	loadProgress("Characters", 1, 9);
	loadMercFor(kei_hut, "sdmc:/jak3ds/village2-merc.j3dm", "assistant-village2-lod0");
	loadAnimFor(kei_hut, "sdmc:/jak3ds/assistant-village2-lod0.j3da", "assistant-village2-idle-a");
	loadProgress("Characters", 2, 9);
	loadMercFor(kei_lev, "sdmc:/jak3ds/village2-merc.j3dm", "assistant-village2-lod0");
	loadAnimFor(kei_lev, "sdmc:/jak3ds/assistant-village2-lod0.j3da", "assistant-village2-idle-a");
	loadProgress("Characters", 3, 9);
	loadMercFor(flut, "sdmc:/jak3ds/village2-merc.j3dm", "flutflut-bluehut-lod0");
	loadAnimFor(flut, "sdmc:/jak3ds/flutflut-bluehut-lod0.j3da", "flutflut-bluehut-idle-breathe");
	loadProgress("Characters", 4, 9);
	loadMercFor(warr, "sdmc:/jak3ds/village2-merc.j3dm", "warrior-lod0");
	loadAnimFor(warr, "sdmc:/jak3ds/warrior-lod0.j3da", "warrior-idle");
	loadProgress("Characters", 5, 9);
	loadMercFor(gamb, "sdmc:/jak3ds/village2-merc.j3dm", "gambler-lod0");
	loadAnimFor(gamb, "sdmc:/jak3ds/gambler-lod0.j3da", "gambler-idle-tiptoe");
	loadProgress("Characters", 6, 9);
	loadMercFor(geo, "sdmc:/jak3ds/village2-merc.j3dm", "geologist-lod0");
	loadAnimFor(geo, "sdmc:/jak3ds/geologist-lod0.j3da", "geologist-idle");
	loadProgress("Characters", 7, 9);
	loadMercFor(orac, "sdmc:/jak3ds/village2-merc.j3dm", "oracle-lod0");
	loadAnimFor(orac, "sdmc:/jak3ds/oracle-lod0.j3da", "oracle-idle");
	loadProgress("Characters", 8, 9);
	loadMercFor(shrk, "sdmc:/jak3ds/village2-merc.j3dm", "sharkey-lod0");
	loadAnimFor(shrk, "sdmc:/jak3ds/sharkey-lod0.j3da", "sharkey-idle");
	loadProgress("Characters", 9, 9);
}
// Build 18 (Lane A): the citadel cast -- additive counterpart of
// setupCharsVillage2(), selected by level-table cast=3. Every
// constant is measured in phase1/citadel/cast-integration.md
// (measure_citadel_cast.py): placements are retail entity-dump trans
// + probed bundle support, clips are the defskelgroup janims (babak's
// idle is code-driven: babak.gc's nav-enemy idle plays babak-idle-ja;
// its defskelgroup janim is -1). The citadel cast is mostly SUSPENDED
// by design: the four sages hang in their cages ~8 m below the cage
// origin (cage bind spans y -12.38..+0.08), so sages and cages alike
// take fold OFF and the DUMP TRANS VERBATIM -- folding flips the
// cage above its origin and lifts the sage out of the cage. Sage
// facing is corrected by yaw only (actor_yaw - authored facing,
// rotation about the hang origin; NO feet-centre translation -- the
// dangling offset is authored, not a standing offset). Green sage
// carries the SAMOS TRAP (M0 = M1 = diag(1.5) FIXED, 74 joints,
// authored in bind space): apply_mtx=false. Assistant-lavatube-end
// is the Keira rig family (94 joints, strap joints at 0.1033, 175.3
// deg flip main): fold OFF + feet-centre correction, planted on the
// dump trans.y (no support surface exists at the level exit; the
// warpgate actor shares trans.y -39.49). EXCLUDED, measured and
// named in the spec: evilbro/evil sis (no actor rows -- cutscene
// spawns; their only idles are 1-frame bind poses), citb-robotboss
// (9-model assembly, 1-frame idle, no support), citb-bunny (no
// actor row -- citadelcam event spawn).
static void setupCharsCitadel(void)
{
	num_chars = 14;
	skin_rate_init = false; // Build 19 merge: Lane C skin fields, per-cast reset
	for (int i = 0; i < num_chars; i++)
	{
		Char* ch = &chars[i];
		ch->rate_div = 1; ch->skinned_once = false;
		ch->sub_tq_tk = ch->sub_walk_tk = ch->sub_fold_tk = 0.0;
		ch->sub_bucket_tk = ch->sub_flush_tk = 0.0; ch->sub_n = 0;
		ch->skip_pose_n = 0; ch->skip_rate_n = 0;
		ch->attach = -1;
		ch->attach_bone = 0;
		ch->apply_mtx = false; // every citadel char: measured false
		ch->fold_invmain = false; // every citadel char: measured OFF
		ch->feet_corr = false;
		ch->feet_cx = 0.0f; ch->feet_cz = 0.0f; ch->auth_face = 0.0f;
		mIdent(ch->invmain);
		mIdent(ch->attach_off);
	}

	// The babak patrol (babak-391/392/393/394/396): the level's
	// ground anchors. M0 = M1 = identity, bind all unit; main is a
	// 95 deg quadruped pitch frame -- fold OFF (fold buries him at
	// ymin -1.37); ident plants his balls at +0.002 with phase-0
	// skin ymin -0.070, so posY = support_y + 0.070. No feet-centre
	// correction (yakow pattern: quadruped body centred, authored
	// facing L/R splay +/-20 deg about 0). babak-392's trans sits
	// +0.780 above its probed support (prop/slope not in the static
	// bundle -- spec SS2); he is planted on the support like the
	// others. All dump yaws are 0.
	static const char* BABAK_LABELS[5] = {
		"babak-lod0(391)", "babak-lod0(392)", "babak-lod0(393)",
		"babak-lod0(394)", "babak-lod0(396)",
	};
	static const float BABAK_POS[5][3] = {
		{ 2826.851f, -25.097f + 0.070f, -4677.759f },
		{ 2821.868f, -30.740f + 0.070f, -4641.403f },
		{ 2759.858f, -30.019f + 0.070f, -4651.238f },
		{ 2875.688f, -30.335f + 0.070f, -4706.103f },
		{ 2793.388f, -30.052f + 0.070f, -4760.795f },
	};
	for (int k = 0; k < 5; k++)
	{
		Char* b = &chars[k];
		b->name = BABAK_LABELS[k];
		b->pos3[0] = BABAK_POS[k][0]; b->pos3[1] = BABAK_POS[k][1]; b->pos3[2] = BABAK_POS[k][2];
		b->yaw = 0.0f;
	}

	// Keira at the lavatube exit (assistant-lavatube-end-3): fold
	// OFF + feet-centre correction (the village1/village2 Keira
	// treatment, same rig family). Ident skin ymin is a constant
	// -0.0122, so the clip offset is +0.012 on the dump trans.y.
	Char* asst = &chars[5];
	asst->name = "assistant-lavatube-end-lod0";
	asst->feet_corr = true;
	asst->feet_cx = -1.510f; asst->feet_cz = 2.852f;
	asst->auth_face = 2.8293f; // +162.10 deg authored facing (L/R mean)
	asst->pos3[1] = -39.494f + 0.012f;
	applyFeetCorr(asst, 2793.829f, -4443.381f, 0.0f);

	// The four sage cages (the actual sagecage actors) and the four
	// sages inside them (child processes at the same trans in the
	// game; no actor rows of their own). Cage clips are the per-sage
	// citb-sagecage-<sage>-idle anims, frame-count-synced with the
	// sages' own idles (151 f coloured, 92 f green). Cage and sage
	// both: fold OFF, dump trans verbatim, cage yaw = dump yaw.
	// Sage yaw = actor_yaw - authored facing (rotation about the
	// hang origin only): blue 0.384 - 0.00, red 0 - (-1.075),
	// yellow 0 - (+1.247), green 0 - ~0.
	Char* cageB = &chars[6];
	cageB->name = "citb-sagecage-lod0(blue)";
	cageB->pos3[0] = 2758.945f; cageB->pos3[1] = 4.721f; cageB->pos3[2] = -4767.751f;
	cageB->yaw = 0.3840f;
	Char* sageB = &chars[7];
	sageB->name = "bluesage-lod0";
	sageB->pos3[0] = 2758.945f; sageB->pos3[1] = 4.721f; sageB->pos3[2] = -4767.751f;
	sageB->yaw = 0.3840f; // authored facing 0.00 deg

	Char* cageR = &chars[8];
	cageR->name = "citb-sagecage-lod0(red)";
	cageR->pos3[0] = 2872.709f; cageR->pos3[1] = 3.453f; cageR->pos3[2] = -4749.356f;
	cageR->yaw = 0.0f;
	Char* sageR = &chars[9];
	sageR->name = "redsage-lod0";
	sageR->pos3[0] = 2872.709f; sageR->pos3[1] = 3.453f; sageR->pos3[2] = -4749.356f;
	sageR->yaw = 1.0750f; // authored facing -61.59 deg

	Char* cageY = &chars[10];
	cageY->name = "citb-sagecage-lod0(yellow)";
	cageY->pos3[0] = 2718.630f; cageY->pos3[1] = -11.548f; cageY->pos3[2] = -4753.499f;
	cageY->yaw = 0.0f;
	Char* sageY = &chars[11];
	sageY->name = "yellowsage-lod0";
	sageY->pos3[0] = 2718.630f; sageY->pos3[1] = -11.548f; sageY->pos3[2] = -4753.499f;
	sageY->yaw = -1.2470f; // authored facing +71.45 deg

	Char* cageG = &chars[12];
	cageG->name = "citb-sagecage-lod0(green)";
	cageG->pos3[0] = 2794.537f; cageG->pos3[1] = 2.767f; cageG->pos3[2] = -4626.441f;
	cageG->yaw = 0.0f;
	// The green sage IS Samos's rig (74 joints, beard detail): the
	// SAMOS TRAP, third instance -- apply_mtx stays false (set in
	// the defaults above); FULL would blow him to 4.42-4.52 m
	// against the 2.98 m bind. His authored facing splays
	// +8.6/-9.3 deg about ~0, so yaw = dump yaw.
	Char* sageG = &chars[13];
	sageG->name = "green-sagecage-lod0";
	sageG->pos3[0] = 2794.537f; sageG->pos3[1] = 2.767f; sageG->pos3[2] = -4626.441f;
	sageG->yaw = 0.0f;

	// Build 17 pattern: progress unit = characters loaded (14).
	loadProgress("Characters", 0, 14);
	for (int k = 0; k < 5; k++)
	{
		loadMercFor(&chars[k], "sdmc:/jak3ds/citadel-merc.j3dm", "babak-lod0");
		loadAnimFor(&chars[k], "sdmc:/jak3ds/babak-lod0.j3da", "babak-idle");
		loadProgress("Characters", 1 + (u32)k, 14);
	}
	loadMercFor(asst, "sdmc:/jak3ds/citadel-merc.j3dm", "assistant-lavatube-end-lod0");
	loadAnimFor(asst, "sdmc:/jak3ds/assistant-lavatube-end-lod0.j3da", "assistant-lavatube-end-idle");
	loadProgress("Characters", 6, 14);
	loadMercFor(cageB, "sdmc:/jak3ds/citadel-merc.j3dm", "citb-sagecage-lod0");
	loadAnimFor(cageB, "sdmc:/jak3ds/citb-sagecage-lod0.j3da", "citb-sagecage-bluesage-idle");
	loadProgress("Characters", 7, 14);
	loadMercFor(sageB, "sdmc:/jak3ds/citadel-merc.j3dm", "bluesage-lod0");
	loadAnimFor(sageB, "sdmc:/jak3ds/bluesage-lod0.j3da", "bluesage-bluesage-idle");
	loadProgress("Characters", 8, 14);
	loadMercFor(cageR, "sdmc:/jak3ds/citadel-merc.j3dm", "citb-sagecage-lod0");
	loadAnimFor(cageR, "sdmc:/jak3ds/citb-sagecage-lod0.j3da", "citb-sagecage-redsage-idle");
	loadProgress("Characters", 9, 14);
	loadMercFor(sageR, "sdmc:/jak3ds/citadel-merc.j3dm", "redsage-lod0");
	loadAnimFor(sageR, "sdmc:/jak3ds/redsage-lod0.j3da", "redsage-redsage-idle");
	loadProgress("Characters", 10, 14);
	loadMercFor(cageY, "sdmc:/jak3ds/citadel-merc.j3dm", "citb-sagecage-lod0");
	loadAnimFor(cageY, "sdmc:/jak3ds/citb-sagecage-lod0.j3da", "citb-sagecage-yellowsage-idle");
	loadProgress("Characters", 11, 14);
	loadMercFor(sageY, "sdmc:/jak3ds/citadel-merc.j3dm", "yellowsage-lod0");
	loadAnimFor(sageY, "sdmc:/jak3ds/yellowsage-lod0.j3da", "yellowsage-yellowsage-idle");
	loadProgress("Characters", 12, 14);
	loadMercFor(cageG, "sdmc:/jak3ds/citadel-merc.j3dm", "citb-sagecage-lod0");
	loadAnimFor(cageG, "sdmc:/jak3ds/citb-sagecage-lod0.j3da", "citb-sagecage-green-sagecage-idle");
	loadProgress("Characters", 13, 14);
	loadMercFor(sageG, "sdmc:/jak3ds/citadel-merc.j3dm", "green-sagecage-lod0");
	loadAnimFor(sageG, "sdmc:/jak3ds/green-sagecage-lod0.j3da", "green-sagecage-green-sagecage-idle");
	loadProgress("Characters", 14, 14);
}

// ---- Build 18: CastEntry table + the lavatube cast --------------------------
// The village2 lane's CastEntry design (phase1/village2/
// cast-integration.md SS5), adopted for lavatube: one static table
// per level, one loader loop. clip == NULL means BIND POSE (the
// .j3da is not loaded at all; the character renders from the J3DM
// bind pose and the log says anim=NONE -- deliberate where noted).
typedef struct {
	const char* label;      // log label (ch->name)
	const char* merc_file;  // bundle in sdmc:/jak3ds/
	const char* model;      // J3DM model name
	const char* j3da_file;  // .j3da in sdmc:/jak3ds/ (may be NULL if clip is)
	const char* clip;       // clip name, NULL = bind pose
	float pos[3];           // final pos3 (support_y + offset applied);
	                        // with feet_corr, pos[0]/pos[2] are the ACTOR
	                        // xz and applyFeetCorr rewrites them
	float yaw;              // actor yaw before feet-correction
	bool  apply_mtx;
	bool  fold_invmain;
	bool  feet_corr;
	float feet_cx, feet_cz; // model-space feet centre
	float auth_face;        // radians
} CastEntry;

// Lavatube cast (phase1/lavatube/cast-integration.md -- every number
// measured there from the LAV.DGO extraction + placements.csv):
// Keira at the tube entrance is the level's one character actor;
// the energy-hub set-piece (hub / base / doors) completes the cast.
// Mass-instance animated props are measured non-placements (spec
// SS4), not cast rows.
static const CastEntry CAST_LAVATUBE[] = {
	// Keira (assistant-lavatube-start-1): the village Keira rig
	// family -- M0 = M1 = identity (apply_mtx=false); main f0 is a
	// 178.4 deg Z-flip, so fold OFF + feet-centre correction
	// (feet_c stable to +-0.001 across all phases and both clips;
	// skin ymin +0.976 ankle-boned -> offset -0.976 off the probed
	// support 32.312). 94 joints / K=92, inside ANIM_MAX_JOINTS 96.
	{ "assistant-lavatube-start-lod0", "lavatube-merc.j3dm",
	  "assistant-lavatube-start-lod0",
	  "assistant-lavatube-start-lod0.j3da",
	  "assistant-lavatube-start-idle",
	  { 1335.821f, 32.312f - 0.976f, -3560.399f }, 0.0f,
	  false, false, true, 4.804f, 5.717f, 3.01593f },
	// Energy hub (energyhub-1): its only clip is 1 frame at exact
	// identity -- bind pose by the oracle rule, clip loaded for the
	// skeleton. No static support exists (the hub floor is the
	// set-piece's own merc geometry): dump trans verbatim.
	{ "energyhub-lod0", "lavatube-merc.j3dm", "energyhub-lod0",
	  "energyhub-lod0.j3da", "energyhub-idle",
	  { 2386.344f, -9.964f, -3445.385f }, 0.0090f,
	  false, false, false, 0.0f, 0.0f, 0.0f },
	// Energy base (energybase-2): real 31-frame idle; main is a
	// pure +18.576 m Y translation (authored placement of the base
	// under the hub) -- fold OFF (folding buries it at ymin -11.5).
	// Dump trans + dump yaw, no support exists.
	{ "energybase-lod0", "lavatube-merc.j3dm", "energybase-lod0",
	  "energybase-lod0.j3da", "energybase-idle",
	  { 2386.327f, -10.041f, -3445.427f }, -3.1170f,
	  false, false, false, 0.0f, 0.0f, 0.0f },
	// Energy doors (energydoor-3/-4): BIND POSE, no clip loaded.
	// The janim energydoor-idle-ja is a one-shot open/close cycle
	// the game seeks through (lavatube-energy.gc states); looped
	// it would slam every 2.133 s (measured seam RMS 23.88 m).
	// The doors' resting state is closed = bind pose. Dump trans.
	{ "energydoor-lod0(3)", "lavatube-merc.j3dm", "energydoor-lod0",
	  NULL, NULL,
	  { 2391.444f, 0.795f, -3539.443f }, -1.6126f,
	  false, false, false, 0.0f, 0.0f, 0.0f },
	{ "energydoor-lod0(4)", "lavatube-merc.j3dm", "energydoor-lod0",
	  NULL, NULL,
	  { 2292.417f, -2.662f, -3445.490f }, 0.0044f,
	  false, false, false, 0.0f, 0.0f, 0.0f },
};
#define NUM_CAST_LAVATUBE ((int)(sizeof(CAST_LAVATUBE) / sizeof(CAST_LAVATUBE[0])))

static void setupCharsLavatube(void)
{
	num_chars = NUM_CAST_LAVATUBE;
	skin_rate_init = false; // Build 19 merge: Lane C skin fields, per-cast reset
	loadProgress("Characters", 0, (u32)num_chars);
	for (int i = 0; i < num_chars; i++)
	{
		const CastEntry* e = &CAST_LAVATUBE[i];
		Char* ch = &chars[i];
		ch->rate_div = 1; ch->skinned_once = false;
		ch->sub_tq_tk = ch->sub_walk_tk = ch->sub_fold_tk = 0.0;
		ch->sub_bucket_tk = ch->sub_flush_tk = 0.0; ch->sub_n = 0;
		ch->skip_pose_n = 0; ch->skip_rate_n = 0;
		ch->attach = -1;
		ch->attach_bone = 0;
		ch->apply_mtx = e->apply_mtx;
		ch->fold_invmain = e->fold_invmain;
		ch->feet_corr = e->feet_corr;
		ch->feet_cx = e->feet_cx; ch->feet_cz = e->feet_cz;
		ch->auth_face = e->auth_face;
		mIdent(ch->invmain);
		mIdent(ch->attach_off);
		ch->name = e->label;
		ch->pos3[0] = e->pos[0]; ch->pos3[1] = e->pos[1]; ch->pos3[2] = e->pos[2];
		ch->yaw = e->yaw;
		if (e->feet_corr)
			applyFeetCorr(ch, e->pos[0], e->pos[2], e->yaw);
		char path[128];
		snprintf(path, sizeof(path), "sdmc:/jak3ds/%s", e->merc_file);
		loadMercFor(ch, path, e->model);
		if (e->clip)
		{
			snprintf(path, sizeof(path), "sdmc:/jak3ds/%s", e->j3da_file);
			loadAnimFor(ch, path, e->clip);
		}
		loadProgress("Characters", (u32)(i + 1), (u32)num_chars);
	}
}
// ---- Stats (house style: distinct frames only) -----------------------------
#define TICKS_PER_MS 268123.480 // svcGetSystemTick runs at 268123480 Hz
// Build 18: defined with the frustum block in the Scene section;
// declared here (tentative) because printStats reports them.
static bool frustum_valid;
static u64 cull_stat_frames, cull_stat_tris, cull_stat_draws;
static u64 stat_frames = 0;       // distinct presented frames, total
static double stat_sum_ms = 0.0;  // sum of distinct-frame times
static double stat_max_ms = 0.0;  // worst distinct frame
static u64 win_frames = 0;        // rolling window (reset on each print)
static double win_sum_ms = 0.0, win_max_ms = 0.0;
// Walk branch: the test-shape label on every STAT/FINAL line. The
// existing mode= field is the data-bundle name (it has meant that
// since the early builds and verdict tooling keys on it), so the
// shape rides its own field: runmode=fly for the bench flights,
// runmode=walk for walk mode. Walk numbers never read as bench
// numbers. Set at each loop's entry.
static const char* g_runmode = "fly";

// logFile + logLine live in the Boot UI section (Build 17 moved them
// up: the loaders report progress -- and log it -- before printStats
// ever runs). The no-flush discipline documented there still applies.

static void printStats(int draws, bool final)
{
	// Build 22 (flush spec SS4.3): the FINAL block is emitted after
	// the flight loop breaks -- no timed frame follows -- so it
	// flushes per line and survives a later hang. STAT calls (final
	// == false) keep the Build 4 buffered discipline exactly.
	bool saved_flush = log_flush_load;
	if (final)
		log_flush_load = true;
	// Build 30: the FINAL block closes the visit -- flush the
	// last rendered frame's TEXMISS flag (geoWindowUpdate
	// flushes every other frame's at the next service call).
	if (final && texmiss_this_frame)
	{
		texmiss_frames++;
		texmiss_this_frame = false;
	}
	double fps = win_sum_ms > 0 ? (win_frames * 1000.0 / win_sum_ms) : 0.0;
	double avg = win_frames ? (win_sum_ms / win_frames) : 0.0;
	printf("\x1b[1;0HJakP0-Build %d  spike2\n", BUILD_NUM);
	if (real_mode)
	{
		printf("mode        : REAL %s\n", cfg_data);
		printf("scene draws : %lu x repeat %d = %lu/frame\n",
			real_total_draws, cfg_repeat, real_total_draws * cfg_repeat);
		printf("tris/frame  : %lu\n", real_total_tris * cfg_repeat);
		printf("textures    : %lu %s\n", bundle_textures,
			textures_loaded ? "(real, see log)" : "(CHECKER fallback)");
	}
	else
	{
		printf("mode        : synthetic (no data file)\n");
		printf("draws/frame : %d (strips of %d tris)\n", draws, TRIS_PER_BATCH);
		printf("tris/frame  : %d\n", draws * TRIS_PER_BATCH);
	}
	printf("FPS         : %.1f  (distinct frames)\n", fps);
	printf("AVG ms      : %.2f\n", avg);
	printf("MAX ms      : %.2f\n", win_max_ms);
	printf("frames total: %llu\n", stat_frames);
	{
		bool any_char = false;
		for (int i = 0; i < num_chars; i++)
		{
			Char* ch = &chars[i];
			if (!ch->loaded)
				continue;
			any_char = true;
			double skin_avg = ch->skin_win_n ? ch->skin_win_sum / ch->skin_win_n : 0.0;
			printf("merc        : %s %lu verts %lu tris %lu draws %d bones\n",
				ch->name, ch->vcount, ch->tris, ch->dcount, ch->bones);
			printf("skin ms     : avg %.3f  max %.3f  (window)\n", skin_avg, ch->skin_win_max);
			printf("anim        : %s  eval avg %.3f ms (window)\n",
				ch->anim_loaded ? ch->clip : "NONE (bind pose)",
				ch->anim_win_n ? ch->anim_win_tk / ch->anim_win_n / TICKS_PER_MS : 0.0);
		}
		if (any_char)
			printf("cam shot    : %s\n", SHOT_NAMES[cam_phase - 1]);
	}
	if (real_mode)
		printf("\nD-Up/D-Down: repeat +/-1\nSTART: exit (log -> sdmc:/jak3ds/jakp0-s2-log.txt)\n");
	else
		printf("\nD-Up/D-Down: draws +/-50\nSTART: exit (log -> sdmc:/jak3ds/jakp0-s2-log.txt)\n");

	char buf[1024]; // Build 24: 448 -> 768 (the window line grew);
	                // Build 25: -> 1024 (the cmdbuf fields)
	snprintf(buf, sizeof(buf),
		"%s mode=%s runmode=%s draws=%lu repeat=%d tris=%lu win_frames=%llu FPS=%.1f AVG=%.2f MAX=%.2f total_frames=%llu total_AVG=%.2f total_MAX=%.2f cull=%s vis=%d drawn_tris_avg=%.0f drawn_draws_avg=%.1f cmdbuf_hw=%lu cmdbuf_run=%lu cmdbuf_seg=%lu cmdbuf_splits=%lu cmdbuf_cap=%lu\n",
		final ? "FINAL" : "STAT", real_mode ? cfg_data : "synthetic",
		g_runmode,
		real_mode ? real_total_draws : (u32)draws, cfg_repeat,
		real_mode ? real_total_tris * cfg_repeat : (u32)(draws * TRIS_PER_BATCH),
		win_frames, fps, avg, win_max_ms,
		stat_frames, stat_frames ? stat_sum_ms / stat_frames : 0.0, stat_max_ms,
		(cfg_cull_active && frustum_valid) ? "on" : "off",
		// Build 27: the arm this flight actually flew (knob on,
		// trailer present, frustum armed) -- same convention as
		// cull= above it, so a log self-describes its A/B arm.
		(cfg_vis_active && vis_has && frustum_valid) ? 1 : 0,
		cull_stat_frames ? (double)cull_stat_tris / (double)cull_stat_frames : 0.0,
		cull_stat_frames ? (double)cull_stat_draws / (double)cull_stat_frames : 0.0,
		(unsigned long)cmdbuf_hw_window, (unsigned long)cmdbuf_hw_run,
		(unsigned long)cmdbuf_seg_max, (unsigned long)cmdbuf_splits,
		(unsigned long)CMDBUF_WORDS);
	logLine(buf);

	if (cfg_window_active && win_tiles)
	{
		double secs = stat_sum_ms / 1000.0;
		// Build 24: per-window deltas ride the same line (the
		// B23 verdict had to be reconstructed by differencing
		// cumulative counters across 30-frame windows by hand).
		// reads_win/read_avg isolate the loader thread's pace --
		// the core-1 move's measurable effect. cap/horizon print
		// the adaptation state the NEXT window will run under.
		static u64 pw_miss_tiles = 0, pw_miss_frames = 0;
		static u64 pw_loads = 0, pw_evicts = 0, pw_reads = 0;
		static double pw_read_ms = 0.0;
		// Build 30: TEXMISS per-window deltas, same discipline.
		static u64 pw_texmiss_draws = 0, pw_texmiss_frames = 0;
		// deltas are guarded: a fresh window open resets the
		// cumulative counters but not these snapshots, so a
		// counter that went backwards reports itself whole
		// instead of wrapping.
		u64 d_reads = win_read_count >= pw_reads ?
			win_read_count - pw_reads : win_read_count;
		double d_read_ms = win_read_ms_sum >= pw_read_ms ?
			win_read_ms_sum - pw_read_ms : win_read_ms_sum;
		u64 d_miss_tiles = win_geomiss_tiles >= pw_miss_tiles ?
			win_geomiss_tiles - pw_miss_tiles : win_geomiss_tiles;
		u64 d_miss_frames = win_geomiss_frames >= pw_miss_frames ?
			win_geomiss_frames - pw_miss_frames : win_geomiss_frames;
		u64 d_loads = win_loads >= pw_loads ? win_loads - pw_loads : win_loads;
		u64 d_evicts = win_evicts >= pw_evicts ?
			win_evicts - pw_evicts : win_evicts;
		u64 d_texmiss_draws = texmiss_draws >= pw_texmiss_draws ?
			texmiss_draws - pw_texmiss_draws : texmiss_draws;
		u64 d_texmiss_frames = texmiss_frames >= pw_texmiss_frames ?
			texmiss_frames - pw_texmiss_frames : texmiss_frames;
		snprintf(buf, sizeof(buf),
			"%s window resident=%lu KiB peak=%lu KiB loads=%llu evicts=%llu streamed=%.2f MiB (%.2f MiB/s) geomiss_tiles=%llu geomiss_frames=%llu install_avg=%.3f ms install_max=%.3f ms arena_free_blocks=%d geomiss_win_tiles=%llu geomiss_win_frames=%llu loads_win=%llu evicts_win=%llu reads_win=%llu read_avg=%.2f ms cap=%u horizon=%.0f texmiss_draws=%llu texmiss_frames=%llu texmiss_win_draws=%llu texmiss_win_frames=%llu texstream=%d\n",
			final ? "FINAL" : "STAT",
			(unsigned long)(win_resident_bytes / 1024),
			(unsigned long)(win_peak_bytes / 1024),
			(unsigned long long)win_loads, (unsigned long long)win_evicts,
			win_streamed_bytes / 1048576.0,
			secs > 0.0 ? win_streamed_bytes / 1048576.0 / secs : 0.0,
			(unsigned long long)win_geomiss_tiles,
			(unsigned long long)win_geomiss_frames,
			win_install_frames ? win_install_ms_sum / (double)win_install_frames : 0.0,
			win_install_ms_max, win_nblocks,
			(unsigned long long)d_miss_tiles,
			(unsigned long long)d_miss_frames,
			(unsigned long long)d_loads,
			(unsigned long long)d_evicts,
			(unsigned long long)d_reads,
			d_reads ? d_read_ms / (double)d_reads : 0.0,
			(unsigned)win_cap_now, (double)win_horizon,
			(unsigned long long)texmiss_draws,
			(unsigned long long)texmiss_frames,
			(unsigned long long)d_texmiss_draws,
			(unsigned long long)d_texmiss_frames,
			texstream_on ? 1 : 0);
		logLine(buf);
		pw_miss_tiles = win_geomiss_tiles;
		pw_miss_frames = win_geomiss_frames;
		pw_loads = win_loads;
		pw_evicts = win_evicts;
		pw_reads = win_read_count;
		pw_read_ms = win_read_ms_sum;
		pw_texmiss_draws = texmiss_draws;
		pw_texmiss_frames = texmiss_frames;
	}

	if (coal_vruns_in)
	{
		// Build 28: the coalescing merge ratio for this level
		// visit so far (counters reset in unloadLevel). vruns_in
		// is what B27 would have submitted one-by-one;
		// submissions is what B28 actually issued -- the same
		// denominator drawn_draws_avg now reads per frame.
		snprintf(buf, sizeof(buf),
			"%s COALESCE vruns_in=%llu submissions=%llu merge=%.2f\n",
			final ? "FINAL" : "STAT",
			(unsigned long long)coal_vruns_in,
			(unsigned long long)coal_subs_out,
			coal_subs_out ?
				(double)coal_vruns_in / (double)coal_subs_out : 0.0);
		logLine(buf);
	}

	if (final && cfg_texcache)
	{
		TexCacheStats st;
		texcache_get_stats(&st);
		snprintf(buf, sizeof(buf),
			"FINAL texcache hits=%llu misses=%llu loads=%llu partial=%llu upgrades=%llu purges=%llu resident=%llu peak=%llu budget=%lu\n",
			(unsigned long long)st.hits, (unsigned long long)st.misses,
			(unsigned long long)st.loads, (unsigned long long)st.partial_loads,
			(unsigned long long)st.upgrades, (unsigned long long)st.purges,
			(unsigned long long)st.bytes_resident,
			(unsigned long long)st.peak_bytes_resident,
			(unsigned long)texcache_budget());
		logLine(buf);
	}

	if (vstream_on)
	{
		// Build 31 (lane 2): the village streaming read --
		// residency growth, geomiss discipline, texture demand
		// coverage (resident vs the referenced union).
		int resident = 0;
		for (int c = 0; c < num_chunks; c++)
			if (chunks[c].resident)
				resident++;
		snprintf(buf, sizeof(buf),
			"%s VSTREAM chunks=%d/%d installs=%llu install_bytes=%llu install_avg_ms=%.2f install_max_ms=%.2f geomiss_tiles=%llu geomiss_frames=%llu tex_resident=%lu/%lu tex_entry_bytes=%lu tex_referenced_bytes=%lu tex_served=%llu texmiss_draws=%llu texmiss_frames=%llu texmip=%d\n",
			final ? "FINAL" : "STAT",
			resident, num_chunks,
			(unsigned long long)vs_installs,
			(unsigned long long)vs_install_bytes,
			vs_installs ? vs_install_ms_sum / (double)vs_installs : 0.0,
			vs_install_ms_max,
			(unsigned long long)vs_geomiss_tiles,
			(unsigned long long)vs_geomiss_frames,
			(unsigned long)vs_tex_resident,
			(unsigned long)vs_tex_count,
			(unsigned long)vs_tex_entry_bytes,
			(unsigned long)vs_tex_referenced_bytes,
			(unsigned long long)vs_tex_service_bytes,
			(unsigned long long)texmiss_draws,
			(unsigned long long)texmiss_frames,
			texmip_clamp ? 0 : 1);
		logLine(buf);
	}

	if (lod_on)
	{
		// Build 31 (lane 3): the LOD read -- tree histogram at
		// print time + the swap count.
		int h[3] = { 0, 0, 0 };
		for (int t = 0; t < lod_ntrees; t++)
			h[lod_trees[t].geo]++;
		snprintf(buf, sizeof(buf),
			"%s LOD trees=%d geo=[%d %d %d] swaps=%llu\n",
			final ? "FINAL" : "STAT",
			lod_ntrees, h[0], h[1], h[2],
			(unsigned long long)lod_swaps);
		logLine(buf);
	}

	if (final && texstream_on)
	{
		// Build 30 (streaming proof 1): the visit's streaming
		// summary -- entry preload vs the full preload it
		// replaced, the priced budget, what the frame service
		// installed after entry, and the cache's own resident
		// peak (the card's TEX read).
		TexCacheStats st;
		texcache_get_stats(&st);
		snprintf(buf, sizeof(buf),
			"FINAL TEXSTREAM mode=stream entry_preload=%lu referenced=%lu cast=%lu budget=%lu served=%llu tex_res_peak=%llu texmiss_draws=%llu texmiss_frames=%llu\n",
			(unsigned long)texstream_entry_bytes,
			(unsigned long)texstream_referenced_bytes,
			(unsigned long)texstream_cast_bytes,
			(unsigned long)texcache_budget(),
			(unsigned long long)tex_service_bytes,
			(unsigned long long)st.peak_bytes_resident,
			(unsigned long long)texmiss_draws,
			(unsigned long long)texmiss_frames);
		logLine(buf);
	}

	for (int i = 0; i < num_chars; i++)
	{
		Char* ch = &chars[i];
		if (!ch->loaded)
			continue;
		double skin_avg = ch->skin_win_n ? ch->skin_win_sum / ch->skin_win_n : 0.0;
		double skin_tot_avg = ch->skin_tot_n ? ch->skin_tot_sum / ch->skin_tot_n : 0.0;
		double anim_avg = ch->anim_win_n ? ch->anim_win_tk / ch->anim_win_n / TICKS_PER_MS : 0.0;
		double anim_tot_avg = ch->anim_tot_n ? ch->anim_tot_tk / ch->anim_tot_n / TICKS_PER_MS : 0.0;
		snprintf(buf, sizeof(buf),
			"%s merc=%s phase=%c skin_avg=%.3f skin_max=%.3f skin_total_avg=%.3f skin_total_max=%.3f skin_frames=%llu anim=%s anim_avg=%.3f anim_max=%.3f anim_total_avg=%.3f\n",
			final ? "FINAL" : "STAT", ch->name, 'A' + cam_phase - 1,
			skin_avg, ch->skin_win_max, skin_tot_avg, ch->skin_tot_max, ch->skin_tot_n,
			ch->anim_loaded ? ch->clip : "NONE",
			anim_avg, ch->anim_win_maxtk / TICKS_PER_MS, anim_tot_avg);
		logLine(buf);
		// Lane C sub-timer decomposition (totals; appended line so the
		// A/B-comparable line above stays byte-stable). tq+walk = the
		// anim eval; fold+bucket+flush = skinChar. skin_total_avg is
		// amortised: half-rate skipped frames count as 0-cost samples.
		snprintf(buf, sizeof(buf),
			"%s merc=%s sub_tq=%.3f sub_walk=%.3f sub_fold=%.3f sub_bucket=%.3f sub_flush=%.3f evals=%llu skins=%llu skip_pose=%llu skip_rate=%llu rate_div=%d b1_unit=%d\n",
			final ? "FINAL" : "STAT", ch->name,
			ch->anim_tot_n ? ch->sub_tq_tk / ch->anim_tot_n / TICKS_PER_MS : 0.0,
			ch->anim_tot_n ? ch->sub_walk_tk / ch->anim_tot_n / TICKS_PER_MS : 0.0,
			ch->sub_n ? ch->sub_fold_tk / ch->sub_n / TICKS_PER_MS : 0.0,
			ch->sub_n ? ch->sub_bucket_tk / ch->sub_n / TICKS_PER_MS : 0.0,
			ch->sub_n ? ch->sub_flush_tk / ch->sub_n / TICKS_PER_MS : 0.0,
			(unsigned long long)ch->anim_tot_n, (unsigned long long)ch->sub_n,
			(unsigned long long)ch->skip_pose_n, (unsigned long long)ch->skip_rate_n,
			ch->rate_div, ch->layout.b1_unit);
		logLine(buf);
		ch->skin_win_sum = 0.0; ch->skin_win_max = 0.0; ch->skin_win_n = 0;
		ch->anim_win_tk = 0.0; ch->anim_win_maxtk = 0.0; ch->anim_win_n = 0;
	}
	win_frames = 0; win_sum_ms = 0.0; win_max_ms = 0.0;
	cmdbuf_hw_window = 0; // Build 25: window high-water resets with it
	log_flush_load = saved_flush; // Build 22: restore caller's regime
}

// ---- Scene ------------------------------------------------------------------
// Shader program / uniforms / projection globals live in the Boot UI
// section (Build 17): bootGfxInit() creates them before the first
// load so the loading bar can present. What remains here is the
// per-flight state, re-applied before every flight (the boot UI and
// the selector leave TEV/depth/BufInfo in UI configurations).
static bool checker_made = false;

static bool source_lake_color_active,source_original_rgb_active;
static void sceneInitFlight(void)
{
	if (!real_mode)
	{
		if (!vbo_data)
			buildBatches();
		C3D_BufInfo* bufInfo = C3D_GetBufInfo();
		BufInfo_Init(bufInfo);
		BufInfo_Add(bufInfo, vbo_data, sizeof(vertex), 3, 0x210);
	}

	if (!checker_made)
	{
		makeCheckerTexture();
		checker_made = true;
	}
	C3D_TexBind(0, &checker_tex);
	bound_tex_id = -2;

	// Known depth state (Build 4 applies per-draw depth-write from the
	// bundle flags, so the default is pinned explicitly instead of
	// relying on citro3d's implicit one).
	C3D_DepthTest(true, GPU_GREATER, GPU_WRITE_ALL);
	C3D_AlphaTest(false, GPU_GREATER, 0);

	// TEV stage 0: texture x vertex colour (tfrag at baked midday).
	C3D_TexEnv* env = C3D_GetTexEnv(0);
	C3D_TexEnvInit(env);
	C3D_TexEnvSrc(env, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
	C3D_TexEnvFunc(env, C3D_Both, GPU_MODULATE);
    source_original_rgb_active=false;
    C3D_TexEnvInit(C3D_GetTexEnv(1));
    source_lake_color_active=false;
}

// Per-draw render state from the v3 flags word. Only touches the GPU
// state that actually changed since the previous draw.
#define SOURCE_TRAINING_LAKE_DRAW 0x08000000u
#define SOURCE_ORIGINAL_RGB_X2 0x04000000u
static u32 applied_state = 0xFFFFFFFFu;
static void applyDrawState(u32 flags)
{
	const u32 SOURCE_TRAINING_CLOUD_DRAW=0x40000000u;
	u32 key = flags & (0xFF07u|SOURCE_TRAINING_CLOUD_DRAW|SOURCE_TRAINING_LAKE_DRAW|SOURCE_ORIGINAL_RGB_X2);
	if (key == applied_state)
		return;
	applied_state = key;
    const bool rgb2=(flags&SOURCE_ORIGINAL_RGB_X2)!=0;
    if(rgb2!=source_original_rgb_active)
    {
        C3D_TexEnvScale(C3D_GetTexEnv(0),C3D_RGB,rgb2?GPU_TEVSCALE_2:GPU_TEVSCALE_1);
        source_original_rgb_active=rgb2;
    }
    const bool lake=(flags&SOURCE_TRAINING_LAKE_DRAW)!=0;
    if(lake!=source_lake_color_active)
    {
        C3D_TexEnv *tint=C3D_GetTexEnv(1);
        C3D_TexEnvInit(tint);
        if(lake)
        {
            /* stock training-water draw color-mult: .01/.45/.50/.75 */
            C3D_TexEnvSrc(tint,C3D_Both,GPU_PREVIOUS,GPU_CONSTANT,0);
            C3D_TexEnvFunc(tint,C3D_Both,GPU_MODULATE);
            C3D_TexEnvColor(tint,0xBF807303u);
        }
        source_lake_color_active=lake;
    }
    if(flags&SOURCE_TRAINING_CLOUD_DRAW)
    {
        C3D_AlphaBlend(GPU_BLEND_ADD,GPU_BLEND_ADD,GPU_ONE,GPU_ONE,GPU_ONE,GPU_ONE);
        C3D_DepthTest(true,GPU_GEQUAL,GPU_WRITE_ALL);
        C3D_AlphaTest(false,GPU_ALWAYS,0);
        return;
    }
	if (flags & 1)
		C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD,
			GPU_SRC_ALPHA, GPU_ONE_MINUS_SRC_ALPHA,
			GPU_SRC_ALPHA, GPU_ONE_MINUS_SRC_ALPHA);
	else
		C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD,
			GPU_ONE, GPU_ZERO, GPU_ONE, GPU_ZERO);
	C3D_DepthTest(true, GPU_GREATER, (flags & 2) ? GPU_WRITE_COLOR : GPU_WRITE_ALL);
	if (flags & 4)
		C3D_AlphaTest(true, GPU_GREATER, (int)((flags >> 8) & 0xFF));
	else
		C3D_AlphaTest(false, GPU_GREATER, 0);
}

// Build 12: skin + draw every loaded character once per frame
// (outside the repeat loop). Each char's compose+skin is timed into
// its own skin_* counters (the anim-eval subset is timed separately
// inside composeBonesFor), NOT hidden inside the frame time (it is
// inside the frame interval too -- the log reports both, so the
// price is visible either way).
static u64 skin_frame_no = 0; // frames since boot (half-rate phase)

#include "gs_ps2.h"
#include "source-hero-eyes.inc"
#if defined(JAK_GPU_HEROES) && JAK_GPU_HEROES
#include "native-hero-gpu.inc"
#endif
#if JAK_MERC
static bool merc_owns(const char *model);
#endif
static void drawCharPalette(Char* ch, int idx, float t, const float* Wf, bool use_live_palette)
{
#if JAK_MERC
	/* The game's own merc request draws this model this frame. */
	if (ch->name && merc_owns(ch->name)) return;
#endif
	// Lane C half-rate evaluation for background cast (rate_div=2,
	// assigned in drawAllChars): on off frames the character keeps the
	// previously evaluated pose verbatim -- anim eval AND skinning are
	// both skipped. TRADEOFF (named): background idle motion updates
	// at half the frame rate (~10-13 Hz at current frame times);
	// heroes (indices 0-2), riders and rider-parents stay full-rate.
	bool rate_skip = ch->rate_div > 1 && ch->skinned_once &&
		((skin_frame_no + (u64)idx) % (u64)ch->rate_div) != 0;
	if (!rate_skip)
	{
		u64 t0 = svcGetSystemTick();
		if(!use_live_palette)composeBonesFor(ch, ch->t_override_on ? ch->t_override : t);
		// Lane C unchanged-pose skip (bit-exact): skinChar is a pure
		// function of (pal, Wf, layout); if both are bit-identical to
		// the last skinned frame, the position buffer already holds
		// exactly what skinChar would write (and was already flushed),
		// so palette fold + buckets + flush are all skipped.
		bool pose_same = ch->skinned_once &&
			memcmp(ch->pal, ch->prev_pal, sizeof(float) * 16 * (size_t)ch->bones) == 0 &&
			memcmp(Wf, ch->prev_Wf, sizeof(float) * 16) == 0;
#if defined(JAK_GPU_HEROES) && JAK_GPU_HEROES
        if(!pose_same&&hero_skin_view&&idx>=0&&idx<2&&hero_skin_draw(ch,Wf,(unsigned)idx))
            return;
#endif
		if (pose_same)
			ch->skip_pose_n++;
		else
		{
			skinChar(ch, Wf);
			memcpy(ch->prev_pal, ch->pal, sizeof(float) * 16 * (size_t)ch->bones);
			memcpy(ch->prev_Wf, Wf, sizeof(float) * 16);
			ch->skinned_once = true;
		}
		double ms = (svcGetSystemTick() - t0) / TICKS_PER_MS;
		ch->skin_win_sum += ms; if (ms > ch->skin_win_max) ch->skin_win_max = ms; ch->skin_win_n++;
		ch->skin_tot_sum += ms; if (ms > ch->skin_tot_max) ch->skin_tot_max = ms; ch->skin_tot_n++;
	}
	else
	{
		// Amortised accounting: a skipped frame costs ~0, and the
		// per-frame averages in the FINAL line should say so.
		ch->skip_rate_n++;
		ch->skin_win_n++;
		ch->skin_tot_n++;
	}

	C3D_BufInfo* bufInfo = C3D_GetBufInfo();
	BufInfo_Init(bufInfo);
	// Build 10 split buffers: positions (v0) from the dynamic buffer,
	// texcoord (v1) + colour (v2) from the static one.
	BufInfo_Add(bufInfo, ch->pos, sizeof(float) * 3, 1, 0x0);
	BufInfo_Add(bufInfo, ch->sbuf, sizeof(merc_static_vert), 2, 0x21);
	for (u32 d = 0; d < ch->dcount; d++)
	{
		const int eye=source_hero_eye_material(ch,ch->draws[d].eye_id);
        if(eye>=0&&(source_hero_eye_valid&(1u<<eye))){
            C3D_TexBind(0,&source_hero_eye_tex[eye]);bound_tex_id=-2;
        }else bindDrawTexture(ch->draws[d].tex_id);
		applyDrawState(ch->draws[d].flags);
		C3D_DrawElements(GPU_TRIANGLES, ch->draws[d].index_count,
			C3D_UNSIGNED_SHORT, ch->idx + ch->draws[d].index_start);
        if(eye>=0)source_hero_eye_draws|=1u<<eye;
	}
}

// Folded world matrix for a ground-placed char: T(pos) * Ry(yaw) *
// invmain (the clip's authored placement folded out, Build 11).
static void groundWf(const Char* ch, float* Wf)
{
	float W[16], Ry[16], Tp[16];
	mRotY(Ry, ch->yaw);
	mTrans(Tp, ch->pos3[0], ch->pos3[1], ch->pos3[2]);
	mMul(W, Tp, Ry);
	mMul(Wf, W, ch->invmain);
}

static void drawChar(Char* ch, int idx, float t, const float* Wf){drawCharPalette(ch,idx,t,Wf,false);}

static void drawAllChars(float t)
{
	if (!skin_rate_init)
	{
		// Lane C: full rate for the heroes (indices 0-2), any rider,
		// and any char a rider attaches to; half rate for the rest of
		// the background cast.
		for (int i = 0; i < num_chars; i++)
		{
			Char* ch = &chars[i];
			ch->rate_div = 1;
			if (i >= 3 && ch->attach < 0)
			{
				bool is_parent = false;
				for (int j = 0; j < num_chars; j++)
					if (chars[j].attach == i)
						is_parent = true;
				if (!is_parent)
					ch->rate_div = 2;
			}
		}
		skin_rate_init = true;
	}
	skin_frame_no++;
	float Wf[MAX_CHARS][16];
	bool have[MAX_CHARS] = { false, false, false };
	for (int i = 0; i < num_chars; i++)
	{
		Char* ch = &chars[i];
		if (!ch->loaded)
			continue;
		if (ch->attach >= 0 && have[ch->attach])
		{
			// Riding the parent char's bone: the parent's bone worlds
			// for THIS frame were composed during its drawChar above
			// (chars are ordered parent-before-rider).
			// Wf = parent Wf x parent world[bone] x attach_off x invmain.
			Char* par = &chars[ch->attach];
			float tmp[16], tmp2[16];
			mMul(tmp, Wf[ch->attach], par->world[ch->attach_bone]);
			mMul(tmp2, tmp, ch->attach_off);
			mMul(Wf[i], tmp2, ch->invmain);
		}
		else
		{
			groundWf(ch, Wf[i]);
		}
		have[i] = true;
		drawChar(ch, i, t, Wf[i]);
	}
}
// ---- Build 18: CPU frustum for spatial-cell culling -------------------------
// Plain-math replica of the flight camera (the same formulas as the
// host bench, phase1/lavatube/host_culling_bench.py): view space
// x=right, y=up, z=-forward; a cell is culled only if its AABB is
// fully outside one plane (extent test). Set by sceneRender's
// camera branches each frame (Build 27: the village1 tour arms it
// too -- before B27 only the generic-orbit branch did, so the
// tour could not cull at all). Projection constants are
// bootGfxInit's: 60 deg vertical FOV, 400/240 aspect, near 0.5,
// far 900.
static float fr_eye[3], fr_fwd[3], fr_rgt[3], fr_up[3];
static float fr_cosH, fr_sinH, fr_cosV, fr_sinV;
static bool frustum_consts_done = false;
// Submitted-work counters (cull_stat_*, declared in the Stats
// section): counted in BOTH cull modes -- the OFF flight's drawn
// totals are the A/B baseline. Reset per flight in flightLoop().

static void frustumConstsInit(void)
{
	if (frustum_consts_done)
		return;
	float tanV = tanf(30.0f * (float)M_PI / 180.0f);
	float tanH = tanV * (400.0f / 240.0f);
	fr_cosV = cosf(30.0f * (float)M_PI / 180.0f);
	fr_sinV = sinf(30.0f * (float)M_PI / 180.0f);
	fr_cosH = 1.0f / sqrtf(1.0f + tanH * tanH);
	fr_sinH = tanH * fr_cosH;
	frustum_consts_done = true;
}

static bool cellVisible(const float* bmin, const float* bmax)
{
	frustumConstsInit();
	float c[3], e[3], d[3];
	for (int a = 0; a < 3; a++)
	{
		c[a] = (bmin[a] + bmax[a]) * 0.5f;
		e[a] = (bmax[a] - bmin[a]) * 0.5f;
		d[a] = c[a] - fr_eye[a];
	}
	float vx = d[0] * fr_rgt[0] + d[1] * fr_rgt[1] + d[2] * fr_rgt[2];
	float vy = d[0] * fr_up[0] + d[1] * fr_up[1] + d[2] * fr_up[2];
	float vz = -(d[0] * fr_fwd[0] + d[1] * fr_fwd[1] + d[2] * fr_fwd[2]);
	float ex = fabsf(fr_rgt[0]) * e[0] + fabsf(fr_rgt[1]) * e[1] + fabsf(fr_rgt[2]) * e[2];
	float ey = fabsf(fr_up[0]) * e[0] + fabsf(fr_up[1]) * e[1] + fabsf(fr_up[2]) * e[2];
	float ez = fabsf(fr_fwd[0]) * e[0] + fabsf(fr_fwd[1]) * e[1] + fabsf(fr_fwd[2]) * e[2];
	if (vz - ez > -0.5f) return false;   // fully behind the near plane
	if (vz + ez < -fr_far) return false; // fully beyond the far plane (residency lane: fr_far)
	if (-vx * fr_cosH - vz * fr_sinH + (ex * fr_cosH + ez * fr_sinH) < 0.0f) return false;
	if ( vx * fr_cosH - vz * fr_sinH + (ex * fr_cosH + ez * fr_sinH) < 0.0f) return false;
	if (-vy * fr_cosV - vz * fr_sinV + (ey * fr_cosV + ez * fr_sinV) < 0.0f) return false;
	if ( vy * fr_cosV - vz * fr_sinV + (ey * fr_cosV + ez * fr_sinV) < 0.0f) return false;
	return true;
}

// Build 27 (VIS): sphere analogue of cellVisible -- the same
// plane set in distance form (the vis_proto gate math verbatim):
// the sphere is culled only if it lies fully outside one plane,
// i.e. its centre's signed distance to the plane is < -r. The
// trailer's spheres bound every vertex their segment references,
// so a culled sphere's triangles are provably off-frustum.
static bool sphereVisible(const j3d_sphere* s)
{
	frustumConstsInit();
	float d[3] = { s->c[0] - fr_eye[0], s->c[1] - fr_eye[1], s->c[2] - fr_eye[2] };
	float vx = d[0] * fr_rgt[0] + d[1] * fr_rgt[1] + d[2] * fr_rgt[2];
	float vy = d[0] * fr_up[0] + d[1] * fr_up[1] + d[2] * fr_up[2];
	float vz = -(d[0] * fr_fwd[0] + d[1] * fr_fwd[1] + d[2] * fr_fwd[2]);
	float r = s->r;
	if (vz - r > -0.5f) return false;   // fully behind the near plane
	if (vz + r < -fr_far) return false; // fully beyond the far plane
	if (-vx * fr_cosH - vz * fr_sinH < -r) return false;
	if ( vx * fr_cosH - vz * fr_sinH < -r) return false;
	if (-vy * fr_cosV - vz * fr_sinV < -r) return false;
	if ( vy * fr_cosV - vz * fr_sinV < -r) return false;
	return true;
}

// Build 27: arm the CPU frustum from a resolved eye/target pair
// (the basis computation the orbit branch has always done, now
// shared with the tour branch). right = normalize(cross(fwd,+Y)),
// up = cross(right, fwd) -- identical formulas in both branches.
static void frustumArm(float ex, float ey, float ez, float tx, float ty, float tz)
{
	fr_eye[0] = ex; fr_eye[1] = ey; fr_eye[2] = ez;
	float fx = tx - ex, fy = ty - ey, fz = tz - ez;
	float fl = sqrtf(fx * fx + fy * fy + fz * fz);
	fr_fwd[0] = fx / fl; fr_fwd[1] = fy / fl; fr_fwd[2] = fz / fl;
	float rx = -fr_fwd[2], rz = fr_fwd[0];
	float rl = sqrtf(rx * rx + rz * rz);
	fr_rgt[0] = rx / rl; fr_rgt[1] = 0.0f; fr_rgt[2] = rz / rl;
	fr_up[0] = fr_rgt[1] * fr_fwd[2] - fr_rgt[2] * fr_fwd[1];
	fr_up[1] = fr_rgt[2] * fr_fwd[0] - fr_rgt[0] * fr_fwd[2];
	fr_up[2] = fr_rgt[0] * fr_fwd[1] - fr_rgt[1] * fr_fwd[0];
	frustum_valid = true;
}

// Build 13 camera tour helpers (see sceneRender). Shot indices:
// 0 route, 1 fields, 2 explorer, 3 Keira, 4 hut. Blend windows start
// at 23/46/61/76 s and run 2.5 s; shotAt counts completed blends.
static int shotAt(float t)
{
	static const float BLEND_END[4] = { 25.5f, 48.5f, 63.5f, 78.5f };
	int s = 0;
	for (int i = 0; i < 4; i++)
		if (t >= BLEND_END[i])
			s = i + 1;
	return s;
}
static void shotPose(int shot, float t, float* ex, float* ey, float* ez,
	float* tx, float* ty, float* tz)
{
	if (shot == 0)
	{
		// The Build 9-12 route: ~75 s circular flight around the
		// village1 centre (36.6, 20.8), radius 55 m, height ~9 m.
		float th = t * (2.0f * (float)M_PI / 75.0f);
		*ex = 36.6f + 55.0f * sinf(th);
		*ez = 20.8f + 55.0f * cosf(th);
		*ey = 9.0f + 2.0f * sinf(t * 0.23f);
		*tx = 36.6f; *ty = 3.0f; *tz = 20.8f;
		return;
	}
	// Orbit shots: centre, radius, eye Y, look point, period.
	static const float ORB[4][8] = {
		// cx, cy, cz, r, eyeY, lookY, period, (pad)
		{ 35.0f, 1.5f, -78.0f, 22.0f, 7.0f, 1.2f, 30.0f, 0.0f },        // fields
		{ -58.901f, 11.0f, 33.158f, 3.2f, 12.55f, 12.35f, 18.0f, 0.0f }, // explorer
		{ -134.468f, 34.141f, 202.410f, 3.4f, 35.74f, 35.45f, 18.0f, 0.0f }, // Keira
		{ 0.0f, 0.0f, 0.0f, 5.5f, 0.0f, 0.0f, 22.0f, 0.0f },            // hut (SAGE_POS below)
	};
	const float* o = ORB[shot - 1];
	float cx = o[0], cy = o[1], cz = o[2], eyv = o[4], ly = o[5];
	if (shot == 4)
	{
		cx = SAGE_POS[0]; cy = SAGE_POS[1]; cz = SAGE_POS[2];
		eyv = SAGE_POS[1] + 1.7f; ly = SAGE_POS[1] + 1.45f;
	}
	float th = t * (2.0f * (float)M_PI / o[6]);
	*ex = cx + o[3] * sinf(th);
	*ez = cz + o[3] * cosf(th);
	*ey = eyv;
	*tx = cx; *ty = ly; *tz = cz;
	(void)cy;
}

// Build 25: GPU command-buffer gauge + mid-frame split guard
// (see CMDBUF_BYTES; state declared with the defines). The guard
// runs per chunk inside sceneRender: when the live fill crosses
// 75% of capacity it banks the segment's words into the frame
// accumulator and splits, so one frame's production is the SUM
// of its segments and the STAT high-water is honest. Sampling
// point for the final segment is flightLoop, right after
// sceneRender returns.
static void cmdbufGuard(void)
{
	if (gpuCmdBufOffset >= CMDBUF_SPLIT_WORDS)
	{
		cmdbuf_frame_words += gpuCmdBufOffset;
		if (gpuCmdBufOffset > cmdbuf_seg_max)
			cmdbuf_seg_max = gpuCmdBufOffset;
		C3D_FrameSplit(0);
		cmdbuf_splits++;
	}
}

// Called by flightLoop after sceneRender: fold the frame's last
// segment into the totals and update the high-waters.
static void cmdbufFrameDone(void)
{
	JakWitnessStamp(JAK_WP_REWIND); // Build 69 (Witness)
	u32 total = cmdbuf_frame_words + gpuCmdBufOffset;
	if (gpuCmdBufOffset > cmdbuf_seg_max)
		cmdbuf_seg_max = gpuCmdBufOffset;
	if (total > cmdbuf_hw_window)
		cmdbuf_hw_window = total;
	if (total > cmdbuf_hw_run)
		cmdbuf_hw_run = total;
	cmdbuf_frame_words = 0;
}

// Walk branch: the follow camera walkLoop computes each frame
// (eye + target, world space). sceneRender's real-mode camera chain
// takes it as its first branch when walk_active; every other branch
// (orbit, tour, free cam) is untouched. Defined here because
// sceneRender consumes them; the walk section below owns them.
static bool walk_active = false;
static float walk_eye[3], walk_tgt[3];
static bool source_opening_up_active;
static float source_opening_up[3];

#include "native-source-training-background.inc"
/* A J3DL ground draw encodes the original clamp at bit 16 (S) and
 * bit 17 (T). The same image can be used by both clamp and repeat
 * materials, so keep the GPU memory shared but choose sampler state
 * on each authored Training terrain draw. */
static void sourceBindTrainingMaterialTexture(s32 texture_id, u32 flags, bool training_cell)
{
    const u32 sampler_flags = flags & 0x00030000u;
    if(!training_cell||!sampler_flags||vstream_on||
       ((texstream_on||cfg_texcache)&&tc_slot>=0)||
       !textures_loaded||texture_id<0||(u32)texture_id>=tex_count_loaded)
    {
        ex_scope=training_cell;
        bindDrawTexture(texture_id);
        ex_scope=false;
        return;
    }
    /* Citro3D holds the sampler pointer until it emits this draw. Do not
     * put this view on the stack or change the owned texture parameters. */
    static C3D_Tex authored_sampler_view;
    C3D_Tex *v=ex_view(texture_id,sampler_flags);
    if(v){C3D_TexBind(0,v);bound_tex_id=-2;return;}
    authored_sampler_view=bundle_tex[texture_id];
    C3D_TexSetWrap(&authored_sampler_view,
        (sampler_flags&0x00010000u)?GPU_CLAMP_TO_EDGE:GPU_REPEAT,
        (sampler_flags&0x00020000u)?GPU_CLAMP_TO_EDGE:GPU_REPEAT);
    C3D_TexBind(0,&authored_sampler_view);
    bound_tex_id=-2; /* Subsequent repeat/cast materials must bind afresh. */
}
#include "native-opaque-fps.h"
static inline u32 ex_opaque(s32 id,u32 flags,bool admitted)
{
    if(!admitted||vstream_on||((texstream_on||cfg_texcache)&&tc_slot>=0)||
       !textures_loaded||id<0||(u32)id>=tex_count_loaded)return flags;
    const C3D_Tex *tex=bundle_tex+id;
    return source_opaque_fps_state(flags,tex->param,tex->lodParam,tex->data&&tex->fmt==GPU_RGB8);
}
#include "native-startup-coast.inc"
static void guide_draw(uint32_t level,const C3D_Mtx *camera);
static void source_money_draw(const C3D_Mtx *camera);
static void source_crates_draw(uint32_t level,const C3D_Mtx *camera);
static void source_power_cell_draw(uint32_t level,const C3D_Mtx *camera);
static void source_eco_world_draw(uint32_t level,const C3D_Mtx *camera);
static void source_pontoon_draw(uint32_t level,const C3D_Mtx *camera);
static void source_warp_switch_draw(uint32_t level,const C3D_Mtx *camera);
static void source_eco_lift_draw(uint32_t level,const C3D_Mtx *camera);
static uint32_t source_money_level;
#if JAK_TRAINING_RANGE_CULL && JAK_TRAINING_RANGE_PLANES && JAK_TERRAIN_SPARSE
typedef struct { unsigned first,n; } TrainingEndpointSpan;
static bool source_training_endpoint_plan(unsigned,unsigned,const C3D_Mtx *,const SourceRangePlanes *,TrainingEndpointSpan *);
#endif
#if JAK_LEVEL_ACTORS && !JAK_BG3_LEVELS
#error JAK_LEVEL_ACTORS needs JAK_BG3_LEVELS (the levels it covers)
#endif
#if JAK_MERC && !JAK_BG3
#error JAK_MERC needs JAK_BG3 (merc models live in the BG3 files)
#endif
/* JAK_FRAME_PACE: a gameplay frame waits for the screen's refresh only when
 * it is shorter than one refresh (native-source-world.inc), not at every
 * frame's start as C3D_FRAME_SYNCDRAW does. */
#ifndef JAK_FRAME_PACE
#define JAK_FRAME_PACE 0
#endif
#if defined(JAK_GPU_EARLY) && JAK_GPU_EARLY
extern bool gk_gpu_early_on, gk_gpu_early_active;
extern uint32_t gk_gpu_early_frames, gk_gpu_early_flushes;
bool gk_gpu_early_start(void);
u8 gk_gpu_early_end_flags(void);
void gk_gpu_early_frame_done(void);
void gk_gpu_early_touch(void);
#endif
#include "native-world-time.inc"
#if JAK_FOG
static bool source_vs_span(u32 p,size_t n);
#include "native-fog.inc"
#endif
#if JAK_SPRITE
static bool source_vs_span(u32 p,size_t n);
static u32 source_vs_word(u32 p);
#include "native-sprite.inc"
#include "native-direct.inc"
#endif
#ifndef JAK_BG3_HUB
#define JAK_BG3_HUB 0
#endif
/* JAK_BG3_TRAINING: Geyser Rock the same way as Sandover and the Beach with
 * JAK_BG3_HUB and every later level: its ground from training.bg3 (the
 * game's own tfrag, ties and visibility data) and everything on it from the
 * game itself, in place of the hand-built export (training-full-tfrag.j3dl)
 * and the port's own drawers for its iris door, Orbs, crates, Power Cells,
 * Scout Flies, pontoons, warp switch, lift, speaker, eco vents and pond
 * (stand-ins 6, 7, 8 and 10). Without training.bg3 the hand-built scene
 * stays. */
#ifndef JAK_BG3_TRAINING
#define JAK_BG3_TRAINING 0
#endif
#if JAK_BG3_TRAINING && !JAK_BG3_HUB
#error JAK_BG3_TRAINING needs JAK_BG3_HUB (the same general path as Sandover and the Beach)
#endif
#if JAK_BG3_HUB && !(JAK_BG3_LEVELS && JAK_MERC && JAK_LEVEL_ACTORS && JAK_SKY && JAK_OCEAN)
#error JAK_BG3_HUB needs JAK_BG3_LEVELS, JAK_MERC, JAK_LEVEL_ACTORS, JAK_SKY and JAK_OCEAN (the game draws all of Sandover and the Beach then)
#endif
#if JAK_BG3 && !JAK_TIME_OF_DAY
#error JAK_BG3 needs JAK_TIME_OF_DAY (the colours of the ground follow the mood itimes that update-time-of-day sets; without it they stay zero and the ground draws black)
#endif
#if JAK_SKY && !(JAK_SPRITE && JAK_TIME_OF_DAY && JAK_MIPS2C && JAK_MIPS2C_SKY)
#error JAK_SKY needs JAK_SPRITE, JAK_TIME_OF_DAY and JAK_MIPS2C_SKY (the sky renderer mips2c helpers)
#endif
#if JAK_SKY
#include "native-sky.inc"
#endif
#if JAK_OCEAN
#include "native-ocean.inc"
#endif
#if JAK_BG3
static bool source_vs_span(u32 p,size_t n); /* native-bg3.inc reads the game's camera */
#include "native-bg3.inc"
#if JAK_MERC
static bool source_vs_span(u32 p,size_t n);
bool gk_source_intro_owns_level_boundaries(void);
#include "native-merc.inc"
#if JAK_GENERIC
static u32 source_vs_word(u32 p);
#endif
#include "native-generic.inc"
#if JAK_SHADOW
#include "native-shadow.inc" /* uses merc_clip_matrix */
#endif
#endif
/* Ground inputs gathered by source_render_world for this frame. */
#ifndef JAK_BG3_VIS
#define JAK_BG3_VIS 0
#endif
typedef struct { bool valid; float dists[4]; int32_t itimes[4][4];
#if JAK_BG3_VIS
    bool vis_valid; u8 vis[2048]; /* the level's vis-bits (precomputed visibility) */
#endif
} SourceBg3Frame;
static SourceBg3Frame source_bg3_frame;
#if JAK_BG3_BOTH
static SourceBg3Frame source_bg3_frame2; /* the game's other level */
static bool source_bg3_second_first;     /* it comes first in *level* */
#endif
static bool source_bg3_draw(const C3D_Mtx *proj,const C3D_Mtx *view)
{
    Bg3View v[2];
    u32 n=0;
#if JAK_BG3_VIS
#define SOURCE_BG3_VIEW(l,f) (Bg3View){&(l),(f).dists,(const int32_t (*)[4])(f).itimes,(f).vis_valid?(f).vis:NULL}
#else
#define SOURCE_BG3_VIEW(l,f) (Bg3View){&(l),(f).dists,(const int32_t (*)[4])(f).itimes,NULL}
#endif
#if JAK_BG3_BOTH
    const bool two=source_bg3_frame2.valid&&bg3_second.loaded;
    if(two&&source_bg3_second_first)v[n++]=SOURCE_BG3_VIEW(bg3_second,source_bg3_frame2);
    if(source_bg3_frame.valid)v[n++]=SOURCE_BG3_VIEW(bg3_level,source_bg3_frame);
    if(two&&!source_bg3_second_first)v[n++]=SOURCE_BG3_VIEW(bg3_second,source_bg3_frame2);
#else
    if(source_bg3_frame.valid)v[n++]=SOURCE_BG3_VIEW(bg3_level,source_bg3_frame);
#endif
#undef SOURCE_BG3_VIEW
    return bg3_draw(proj,view,v,n);
}
#if JAK_BG3_LEVELS
static bool source_bg3_generic; /* this frame is a level with no hand-built scene */
#endif
#endif
static void sceneRenderNative(int draws,float t,bool native_geyser);
static void sceneRender(int draws,float t){sceneRenderNative(draws,t,false);}
static void sceneRenderNative(int draws,float t,bool native_geyser)
{
	(void)native_geyser;
	C3D_Mtx modelView;
	frustum_valid = false; // Build 18: the orbit branch re-arms it
	if (real_mode)
	{
		// Build 13 camera: a 5-shot tour so the whole cast is on
		// screen at some point (the cast now spans the whole level;
		// Build 12's route + Samos close-up would miss most of it).
		//   A route   0-23 s   the Build 9-12 village route, unchanged
		//   B fields 25-46 s   orbit on the farmer/yakow paddock
		//   C expl.  48-61 s   close orbit INSIDE the explorer's house
		//   D Keira  63-76 s   close orbit on the hut's lower floor
		//   E hut    78-90 s   close orbit on Samos/Jak/Daxter (+plant)
		// Blends run 2.5 s before each hold (smoothstep on eye+target).
		// Sharkey gets no shot: his swim origin is 260 m offshore and
		// a 20 s detour for one 1.4k-vert swimmer is not worth a cast
		// member's slot; he is placed and priced in the log regardless.
		// Frame cost is camera-independent (no culling), so the FINAL
		// totals stay comparable with Build 12.
		float ex, ey, ez, tx, ty, tz;
		if (walk_active)
		{
			// Walk branch: the follow camera walkLoop resolved
			// this frame (already ground-clamped there). Arm the
			// frustum exactly like the orbit branch so cell/VIS
			// culling stay live in walk mode.
			ex = walk_eye[0]; ey = walk_eye[1]; ez = walk_eye[2];
			tx = walk_tgt[0]; ty = walk_tgt[1]; tz = walk_tgt[2];
			cam_phase = 1;
			frustumArm(ex, ey, ez, tx, ty, tz);
		}
		else if (cfg_cam_r > 0.0f)
		{
			// Build 15 generic orbit (any level, config-driven):
			// circle the configured centre at the configured height.
			float th = t * (2.0f * (float)M_PI / cfg_cam_period);
			ex = cfg_cam_cx + cfg_cam_r * sinf(th);
			ez = cfg_cam_cz + cfg_cam_r * cosf(th);
			ey = cfg_cam_ey + 2.0f * sinf(t * 0.23f);
			tx = cfg_cam_cx; ty = cfg_cam_ly; tz = cfg_cam_cz;
			cam_phase = 1;
			// Build 18: arm the CPU frustum from this frame's
			// orbit camera. Build 27: the basis computation is
			// frustumArm(), shared with the tour branch (same
			// formulas the host bench uses).
			frustumArm(ex, ey, ez, tx, ty, tz);
		}
		else
		{
		shotPose(shotAt(t), t, &ex, &ey, &ez, &tx, &ty, &tz);
		{
			// blend into the next shot during its window, if any
			static const float BLEND_T[4] = { 23.0f, 46.0f, 61.0f, 76.0f };
			for (int i = 0; i < 4; i++)
			{
				float b = (t - BLEND_T[i]) / 2.5f;
				if (b > 0.0f && b < 1.0f)
				{
					float e2, e2y, e2z, t2x, t2y, t2z;
					shotPose(i + 1, t, &e2, &e2y, &e2z, &t2x, &t2y, &t2z);
					b = b * b * (3.0f - 2.0f * b); // smoothstep
					ex += (e2 - ex) * b; ey += (e2y - ey) * b; ez += (e2z - ez) * b;
					tx += (t2x - tx) * b; ty += (t2y - ty) * b; tz += (t2z - tz) * b;
				}
			}
		}
		// Build 27: arm the CPU frustum from the tour's resolved
		// (post-blend) camera. Before B27 only the orbit branch
		// armed it, so the village1 tour could not cull at all;
		// this is the precondition for village1 cells AND VIS
		// (spec SS3.1). Same basis math as the orbit branch.
		frustumArm(ex, ey, ez, tx, ty, tz);
		cam_phase = shotAt(t) + 1;
		} // end village1 tour (else)
		Mtx_LookAt(&modelView,
			FVec4_New(ex, ey, ez, 1.0f),
			FVec4_New(tx, ty, tz, 1.0f),
            source_opening_up_active?
                FVec4_New(source_opening_up[0],source_opening_up[1],source_opening_up[2],0.f):
                FVec4_New(0.f,1.f,0.f,0.f),
			false);
		// Build 31: last frame's eye, for the pre-frame services.
		cam_eye_x = ex; cam_eye_y = ey; cam_eye_z = ez;
		cam_eye_valid = true;
	}
	else
	{
		// Free camera: slow orbit + bob, rebuilt from scratch every frame.
		float ex = 14.0f * sinf(t * 0.11f);
		float ez = -20.0f + 14.0f * cosf(t * 0.11f);
		float ey = 6.0f + 2.0f * sinf(t * 0.23f);
		Mtx_LookAt(&modelView,
			FVec4_New(ex, ey, ez, 1.0f),
			FVec4_New(0.0f, 0.0f, -30.0f, 1.0f),
			FVec4_New(0.0f, 1.0f, 0.0f, 0.0f),
			false);
	}

	C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uLoc_projection, &projection);
	C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uLoc_modelView, &modelView);

	if (real_mode)
	{
		// Real StripDraw batching: per chunk, bind its vertex buffer once,
		// then one indexed draw per upstream StripDraw, with the draw's
		// texture (wiring point) and DrawMode state applied. repeat=N
		// redraws the whole scene N times (submission-cost probe).
		applied_state = 0xFFFFFFFFu; // state re-applied from draw 0 each frame
#if JAK_SPRITE
        sprite_tex_begin_frame();
#endif
#if JAK_SKY
        /* The game's own sky (render-sky-tng or its erase colour) behind
           everything; the port's baked sky roofs then stay off. */
        const bool game_sky=sky_draw_frame(&projection,&modelView);
        const bool title_sky_drawn=!game_sky&&source_draw_title_sky(&modelView);
        const bool beach_sky_drawn=game_sky?source_beach_sky_roof():source_draw_beach_sky(&modelView);
#else
        const bool title_sky_drawn=source_draw_title_sky(&modelView);
        const bool beach_sky_drawn=source_draw_beach_sky(&modelView);
#endif
#if JAK_OCEAN
        /* The game's ocean, bucket 4 (the far and mid ocean): right after
           the sky, before the world, its place in the bucket order. */
        WORLD_LAP(sky);
        ocean_draw_mid_far(&projection,&modelView);
        WORLD_LAP(far_sea);
#endif
		cull_stat_frames++;
		// Build 18: cell-culled submission only when the level
		// enabled culling, the partition exists and this frame's
		// camera armed the frustum; otherwise the original loop.
		bool use_cull = cfg_cull_active && frustum_valid;
        C3D_Mtx source_clip;
        const bool source_draw_cull=JAK_SAFE_TRAINING_DRAW_CULL&&source_training_cull&&frustum_valid;
        unsigned source_draw_tests=0,source_draw_skip=0,source_draw_skip_tris=0;
#if JAK_TRAINING_RANGE_CULL
        unsigned subrun_tests=0,subrun_skip_tris=0,subrun_draws=0,subrun_stock_draws=0;
#endif
        if(source_open_bc_cull||source_draw_cull)Mtx_Multiply(&source_clip,&projection,&modelView);
#if JAK_TRAINING_RANGE_CULL && JAK_TRAINING_RANGE_PLANES
        SourceRangePlanes range_planes;
        if(source_draw_cull)source_range_planes_bind(&range_planes,&source_clip);
#endif
		// Build 27 (VIS): group gating is live only when the
		// knob resolved on AND this level's bundle carried a
		// valid trailer AND the frustum is armed.
		bool use_vis = cfg_vis_active && vis_has && frustum_valid;
		if (use_vis)
		{
			// Hoisted per-frame evaluation (spec SS3.2): every
			// sphere once, every cell once (cellVisible verbatim,
			// verdicts banked in ch->cell_vis) -- the submission
			// loops below only READ verdicts, so repeat=N does
			// not re-test.
			for (u32 s = 0; s < vis_nspheres; s++)
				vis_sphere_vis[s] = sphereVisible(&vis_spheres[s]) ? 1 : 0;
			if (use_cull)
				for (int c = 0; c < num_chunks; c++)
				{
					j3d_chunk* ch = &chunks[c];
					if (!ch->vruns || !ch->cell_vis)
						continue;
					for (u32 ci = 0; ci < ch->cell_count; ci++)
						ch->cell_vis[ci] =
							cellVisible(ch->cells[ci].bmin, ch->cells[ci].bmax) ? 1 : 0;
				}
		}
#if JAK_TERRAIN_SPARSE
        const bool sparse_eligible=source_training_cull&&terrain_sparse_ready&&
            terrain_sparse_matrices(&projection,&modelView);
        bool sparse_bound=false;
#if JAK_TERRAIN_PACKED_VERTS
        /* 0 = stock program/attributes, 1 = sparse float, 2 = sparse packed. */
        int terrain_mode=0;
        float packed_scale_bound=0.f;
        C3D_AttrInfo float_attrs=*C3D_GetAttrInfo();
#endif
#endif
#if JAK_TRAINING_RANGE_CULL && JAK_TRAINING_RANGE_PLANES && JAK_TERRAIN_SPARSE
        const bool endpoint_eligible=native_geyser&&source_draw_cull&&sparse_eligible&&
            !cfg_window_active&&!vstream_on&&!lod_on&&!use_vis&&!source_d2_layer&&
            !source_open_bc_cull&&cfg_repeat==1&&num_chunks==51&&textures_loaded;
#endif
        const int c_begin=source_d2_layer==2?6:0;
        const int c_end=source_d2_layer==1?6:
            (source_d2_layer==2&&!source_d2_ground_active?9:num_chunks);
#if JAK_BG3
        /* The general ground replaces the Geyser Rock terrain chunks. The
           sky (chunk 0) and the pond (last chunk) are not tfrag and stay. */
        bool bg3_drawn=false;
#if JAK_BG3_LEVELS
        if(source_bg3_generic&&!source_d2_layer)
            bg3_drawn=source_bg3_draw(&projection,&modelView);
        else
#endif
        if(source_training_cull&&source_bg3_frame.valid&&!source_d2_layer&&cfg_repeat==1&&num_chunks>2)
            bg3_drawn=source_bg3_draw(&projection,&modelView);
        WORLD_LAP(ground_draw);
#if defined(JAK_GPU_EARLY) && JAK_GPU_EARLY && JAK_BG3_LEVELS
        /* the sky, far sea and ground go to the GPU now (gpu-early.c) */
        if(source_bg3_generic&&bg3_drawn&&!source_d2_layer){
            const u32 words=gpuCmdBufOffset;
            if(gk_gpu_early_start())cmdbuf_frame_words+=words;
        }
#endif
#if JAK_MERC
        /* The game's own merc draw requests for this frame. */
        if(gs_merc_req_count){
            const C3D_AttrInfo merc_saved=*C3D_GetAttrInfo();
#if JAK_SHADOW
            /* the buckets before the shadow bucket; the rest after it */
            merc_draw_frame(&projection,&modelView,0u,MERC_SHADOW_BUCKET-1u);
#else
            merc_draw_frame(&projection,&modelView,0u,255u);
#endif
            bg3_restore_stock(&projection,&modelView,&merc_saved);
        }
        else merc_note_empty_frame();
        WORLD_LAP(characters);
#endif
#if JAK_GENERIC
        /* The game's generic fragments (mercneric) for this frame. */
        if(gs_gen_frag_count){
            const C3D_AttrInfo gen_saved=*C3D_GetAttrInfo();
#if JAK_SHADOW
            generic_draw_frame(&projection,&modelView,0u,MERC_SHADOW_BUCKET-1u);
#else
            generic_draw_frame(&projection,&modelView,0u,255u);
#endif
            bg3_restore_stock(&projection,&modelView,&gen_saved);
        }
#endif
#endif
        WORLD_LAP(generic);
		for (int rep = 0; rep < cfg_repeat; rep++)
		{
			for (int c = c_begin; c < c_end; c++)
			{
#if JAK_BG3
#if JAK_SKY
                /* chunk 0 is Geyser Rock's baked sky */
                if(bg3_drawn&&(c>0||game_sky)&&c<num_chunks-1)continue;
#else
                if(bg3_drawn&&c>0&&c<num_chunks-1)continue;
#endif
#endif
				j3d_chunk* ch = &chunks[c];
                const SourceTrainingSceneBox *box=source_training_boxes+c;
                const bool authored_training_material=source_training_cull&&box->ready;
                if(source_training_cull&&frustum_valid&&box->ready&&
                   !cellVisible(box->lo,box->hi))continue;
                if(source_open_bc_cull&&box->ready&&
                   !source_original_cell_visible(box,&source_clip))continue;
				if (cfg_window_active && !ch->resident)
					continue; // GEOMISS: counted by the window policy;
					          // the tile is simply not drawn (no stall)
				if (vstream_on && !ch->resident)
					continue; // Build 31: same discipline on the
					          // village path (VSMISS counts it)
				if (lod_on && !ch->resident)
					continue; // Build 32: citadel's sliced LOD
					          // swaps leave a tree's chunks
					          // non-resident for a few frames;
					          // a hole beats a NULL-verts draw
	#if JAK_TERRAIN_SPARSE
                const bool use_sparse=sparse_eligible&&authored_training_material;
#if JAK_TERRAIN_PACKED_VERTS
                const bool use_packed=use_sparse&&terrain_packed_ready&&c<MAX_CHUNKS&&
                    packed_verts[c]&&ch->verts&&ch->resident;
                const int want_mode=use_packed?2:use_sparse?1:0;
                if(want_mode!=terrain_mode){
                    if(want_mode==2){
                        C3D_BindProgram(&terrain_packed_program);
                        C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,terrain_packed_projection,&projection);
                        C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,terrain_packed_view,&modelView);
                        C3D_FVUnifSet(GPU_VERTEX_SHADER,terrain_packed_scale,
                            projection.r[0].y,projection.r[1].x,0.f,projection.r[3].z);
                        C3D_FVUnifSet(GPU_VERTEX_SHADER,terrain_packed_clr,
                            1.f/255.f,1.f/255.f,1.f/255.f,1.f);
                        C3D_AttrInfo *a=C3D_GetAttrInfo();
                        AttrInfo_Init(a);
                        AttrInfo_AddLoader(a,0,GPU_FLOAT,3);
                        AttrInfo_AddLoader(a,1,GPU_SHORT,2);
                        AttrInfo_AddLoader(a,2,GPU_UNSIGNED_BYTE,3);
                        packed_scale_bound=0.f;
                        sparse_bound=true;
                    }else{
                        if(terrain_mode==2)*C3D_GetAttrInfo()=float_attrs;
                        sparse_bound=!use_sparse; /* force the stock bind below */
                    }
                    terrain_mode=want_mode;
                }
                if(use_packed&&packed_uv_scale[c]!=packed_scale_bound){
                    packed_scale_bound=packed_uv_scale[c];
                    C3D_FVUnifSet(GPU_VERTEX_SHADER,terrain_packed_tex,
                        packed_scale_bound,packed_scale_bound,1.f,1.f);
                }
                if(!use_packed&&use_sparse!=sparse_bound){
#else
                if(use_sparse!=sparse_bound){
#endif
                    C3D_BindProgram(use_sparse?&terrain_sparse_program:&program);
                    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,use_sparse?terrain_sparse_projection:uLoc_projection,&projection);
                    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,use_sparse?terrain_sparse_view:uLoc_modelView,&modelView);
                    if(use_sparse)
                        C3D_FVUnifSet(GPU_VERTEX_SHADER,terrain_sparse_scale,
                            projection.r[0].y,projection.r[1].x,0.f,projection.r[3].z);
                    sparse_bound=use_sparse;
                }
#endif
                bool ex_admitted=endpoint_eligible&&use_sparse&&c>0&&c<50;
			cmdbufGuard(); // Build 25: split before this chunk's
				               // draws can fill the command buffer
				C3D_BufInfo* bufInfo = C3D_GetBufInfo();
				BufInfo_Init(bufInfo);
#if JAK_TERRAIN_PACKED_VERTS && JAK_TERRAIN_SPARSE
				if(use_packed)BufInfo_Add(bufInfo, packed_verts[c], sizeof(packed_vertex), 3, 0x210);
				else
#endif
				BufInfo_Add(bufInfo, ch->verts, sizeof(vertex), 3, 0x210);
				if (use_vis && use_cull && ch->vruns)
				{
					// Build 28 coalescing (B27 verdict's named
					// fallback, on its evidence: culling beat the
					// prediction -- lavatube drew 15.5% -- but
					// submissions went 536 -> 2,622/frame and
					// total_AVG ROSE 32.19 -> 39.86 ms; the tri
					// savings were eaten by per-submission cost).
					// The visible vruns are walked in order and
					// accumulated into a pending submission: a
					// vrun extends the pending range iff it
					// shares the pending draw state (same
					// tex_id AND same flags -- the only state
					// the loop sets) AND starts exactly where
					// the pending range ends in the chunk's
					// index buffer. A culled vrun, a state
					// change or a gap flushes the pending range
					// as ONE DrawElements. The gates above are
					// untouched, so the drawn triangle set is
					// B27's vis=1 set exactly (host-proven:
					// host_coal.cpp partitions B27's visible
					// vrun list into these merged ranges with
					// identical tri totals on all four levels);
					// only the submission granularity changes.
					// cull_stat_draws now counts submissions --
					// the card's drawn_draws_avg reads the merge
					// directly -- and the COALESCE log line
					// carries the vruns_in denominator.
					bool coal_open = false;
					s32 coal_tex = 0;
					u32 coal_flags = 0, coal_start = 0, coal_count = 0;
					for (u32 vi = 0; vi < ch->vrun_count; vi++)
					{
						const j3d_vrun* vr = &ch->vruns[vi];
						bool pass = ch->cell_vis[vr->cell] &&
							(vr->sphere < 0 || vis_sphere_vis[vr->sphere]);
						const j3d_draw* dr = pass ?
							&ch->draws[ch->cells[vr->cell].draw] : NULL;
						if (pass && coal_open &&
							dr->tex_id == coal_tex &&
							dr->flags == coal_flags &&
							vr->index_start == coal_start + coal_count)
						{
							coal_count += vr->index_count;
							coal_vruns_in++;
							cull_stat_tris += vr->index_count / 3;
							continue;
						}
						if (coal_open)
						{
							sourceBindTrainingMaterialTexture(coal_tex,coal_flags,authored_training_material);
							applyDrawState(coal_flags);
							C3D_DrawElements(GPU_TRIANGLES, coal_count,
								C3D_UNSIGNED_SHORT, ch->indices + coal_start);
							cull_stat_draws++;
							coal_subs_out++;
							coal_open = false;
						}
						if (pass)
						{
							coal_open = true;
							coal_tex = dr->tex_id;
							coal_flags = dr->flags;
							coal_start = vr->index_start;
							coal_count = vr->index_count;
							coal_vruns_in++;
							cull_stat_tris += vr->index_count / 3;
						}
					}
					if (coal_open)
					{
						sourceBindTrainingMaterialTexture(coal_tex,coal_flags,authored_training_material);
						applyDrawState(coal_flags);
						C3D_DrawElements(GPU_TRIANGLES, coal_count,
							C3D_UNSIGNED_SHORT, ch->indices + coal_start);
						cull_stat_draws++;
						coal_subs_out++;
					}
				}
				else if (use_vis && !use_cull)
				{
					// Build 27 VIS-only arm (spec SS3.4): no
					// partition exists (cull=0 leaves the draws in
					// file order, which is the segments' order), so
					// submit each draw's visible segment ranges;
					// shrub draws (no segments) submit whole.
					for (u32 d = 0; d < ch->dcount; d++)
					{
						const j3d_draw* dr = &ch->draws[d];
#if JAK_OCEAN
						if (ocean_skip_draw(c, d)) continue;
#endif
						if (!ch->seg_first || ch->seg_first[d] == 0xFFFFFFFFu)
						{
							sourceBindTrainingMaterialTexture(dr->tex_id,dr->flags,authored_training_material);
							applyDrawState(dr->flags);
							C3D_DrawElements(GPU_TRIANGLES, dr->index_count,
								C3D_UNSIGNED_SHORT, ch->indices + dr->index_start);
							cull_stat_tris += dr->index_count / 3;
							cull_stat_draws++;
							continue;
						}
						bool bound = false;
						for (u32 s = ch->seg_first[d];
						     s < ch->seg_first[d] + ch->seg_nseg[d]; s++)
						{
							const j3d_seg* sg = &ch->segs[s];
							if (!vis_sphere_vis[sg->sphere])
								continue;
							if (!bound)
							{
								sourceBindTrainingMaterialTexture(dr->tex_id,dr->flags,authored_training_material);
								applyDrawState(dr->flags);
								bound = true;
							}
							C3D_DrawElements(GPU_TRIANGLES, sg->index_count,
								C3D_UNSIGNED_SHORT, ch->indices + sg->index_start);
							cull_stat_tris += sg->index_count / 3;
							cull_stat_draws++;
						}
					}
				}
				else if (use_cull && ch->cells)
				{
					for (u32 ci = 0; ci < ch->cell_count; ci++)
					{
						j3d_cell* cell = &ch->cells[ci];
						if (!cellVisible(cell->bmin, cell->bmax))
							continue;
#if JAK_OCEAN
						if (ocean_skip_draw(c, cell->draw)) continue;
#endif
						const j3d_draw* dr = &ch->draws[cell->draw];
						sourceBindTrainingMaterialTexture(dr->tex_id,dr->flags,authored_training_material);
						applyDrawState(dr->flags);
						C3D_DrawElements(GPU_TRIANGLES, cell->index_count,
							C3D_UNSIGNED_SHORT, ch->indices + cell->index_start);
						cull_stat_tris += cell->index_count / 3;
						cull_stat_draws++;
					}
				}
				else
				{
					for (u32 d = 0; d < ch->dcount; d++)
					{
                        if(d==0&&((c==source_beach_sky_chunk&&beach_sky_drawn)||
                           (c==0&&title_sky_drawn&&(ch->draws[d].flags&SOURCE_TITLE_HORIZON))))continue;
#if JAK_OCEAN
                        if(ocean_skip_draw(c,d))continue;
#endif
                        if(source_draw_cull&&authored_training_material&&d<source_training_draw_count[c]){
                            const SourceTrainingSceneBox *db=source_training_draw_boxes[c]+d;
                            if(db->ready){
                                ++source_draw_tests;
                                if(!source_original_cell_visible(db,&source_clip)){
                                    ++source_draw_skip;
                                    source_draw_skip_tris+=ch->draws[d].index_count/3u;
                                    continue;
                                }
                            }
                        }
#if JAK_TRAINING_RANGE_CULL
                        if(source_draw_cull&&authored_training_material&&
                           source_training_subruns[c]&&d<source_training_draw_count[c]){
                            const SourceTrainingSubruns *sub=source_training_subruns[c]+d;
                            if(sub->count>1u){
                                const j3d_draw *rd=ch->draws+d;
                                const unsigned step=source_training_subrun_step(rd);
                                unsigned offset=0,run_start=0,run_count=0;
                                bool bound=false;
                                ++subrun_stock_draws;
                                for(unsigned k=0;k<=sub->count;++k){
                                    const unsigned left=rd->index_count-offset;
                                    const unsigned count=left<step?left:step;
                                    if(k<sub->count)++subrun_tests;
#if JAK_TRAINING_RANGE_PLANES
                                    if(k<sub->count&&source_range_plane_visible(sub->box+k,&source_clip,&range_planes)){
#else
                                    if(k<sub->count&&source_original_cell_visible(sub->box+k,&source_clip)){
#endif
                                        if(!run_count)run_start=offset;
                                        run_count+=count;
                                    }else{
                                        subrun_skip_tris+=count/3u;
                                        if(run_count){
                                            if(!bound){
                                                sourceBindTrainingMaterialTexture(rd->tex_id,rd->flags,authored_training_material);
                                                applyDrawState(ex_opaque(rd->tex_id,rd->flags,ex_admitted));
                                                bound=true;
                                            }
                                            /* Bound command-buffer pressure even with multiple runs. */
                                            cmdbufGuard();
                                            C3D_DrawElements(GPU_TRIANGLES,run_count,C3D_UNSIGNED_SHORT,
                                                ch->indices+rd->index_start+run_start);
                                            cull_stat_tris+=run_count/3u;
                                            ++cull_stat_draws;++subrun_draws;
                                            run_count=0;
                                        }
                                    }
                                    offset+=count;
                                }
                                continue;
                            }
                        }
#endif
                        sourceBindTrainingMaterialTexture(ch->draws[d].tex_id,ch->draws[d].flags,authored_training_material);
						applyDrawState(ex_opaque(ch->draws[d].tex_id,ch->draws[d].flags,ex_admitted));
                        unsigned first=0, count=ch->draws[d].index_count;
#if JAK_TRAINING_RANGE_CULL && JAK_TRAINING_RANGE_PLANES && JAK_TERRAIN_SPARSE
                        TrainingEndpointSpan kept;
                        if(endpoint_eligible&&use_sparse&&
                           source_training_endpoint_plan((unsigned)c,d,&source_clip,&range_planes,&kept)){
                            first=kept.first;count=kept.n;
                        }
#endif
                        C3D_DrawElements(GPU_TRIANGLES,count,C3D_UNSIGNED_SHORT,
                            ch->indices+ch->draws[d].index_start+first);
                        cull_stat_tris+=count/3u;
						cull_stat_draws++;
					}
				}
			}
		}
        if(source_draw_cull){
            static unsigned cull_report_clock;
            if((++cull_report_clock%120u)==1u){
#if JAK_TRAINING_RANGE_CULL
                gk_logf("SOURCE Geyser subruns tests=%u skip_tris=%u stock_draws=%u draws=%u",
                        subrun_tests,subrun_skip_tris,subrun_stock_draws,subrun_draws);
#endif
                gk_logf("SOURCE Geyser terrain range reject count=%u/%u triangles=%u",
                        source_draw_skip,source_draw_tests,source_draw_skip_tris);
            }
        }
#if JAK_TERRAIN_SPARSE
#if JAK_TERRAIN_PACKED_VERTS
        if(terrain_mode==2)*C3D_GetAttrInfo()=float_attrs;
#endif
        if(sparse_bound){
            C3D_BindProgram(&program);
            C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_projection,&projection);
            C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,&modelView);
        }
#endif
		cmdbufGuard(); // Build 25: the cast draws behind the same guard
#if defined(JAK_GPU_HEROES) && JAK_GPU_HEROES
        if(source_training_cull)hero_skin_view=&modelView;
#endif
        WORLD_LAP(scene);
		if(!source_movie_power_only)drawAllChars(t);
#if defined(JAK_GPU_HEROES) && JAK_GPU_HEROES
        hero_skin_view=NULL;
#endif
		source_money_draw(&modelView);
		source_crates_draw(source_money_level,&modelView);
		source_power_cell_draw(source_money_level,&modelView);
		source_pontoon_draw(source_money_level,&modelView);
        source_warp_switch_draw(source_money_level,&modelView);
		source_eco_lift_draw(source_money_level,&modelView);
        guide_draw(source_money_level,&modelView);
#if JAK_SPRITE && JAK_MIPS2C
        /* The game's own particle launchers now make the eco vents and the
           pickup flashes; the port's stand-in for them steps aside. */
        (void)source_eco_world_draw;
#else
        source_eco_world_draw(source_money_level,&modelView);
#endif
#if JAK_SHADOW
        /* The game's own shadow volumes, in the shadow bucket's place (47):
           after the world's buckets and before the characters' (pris and
           water merc and generic, 48 to 62), so shadows fall on the world
           and never on the characters. */
        WORLD_LAP(port_actors);
        shadow_draw_frame(&projection,&modelView);
        WORLD_LAP(shadows);
        if(gs_merc_req_count){
            const C3D_AttrInfo merc_saved=*C3D_GetAttrInfo();
            merc_draw_frame(&projection,&modelView,MERC_SHADOW_BUCKET,255u);
            bg3_restore_stock(&projection,&modelView,&merc_saved);
        }
        WORLD_LAP(characters);
#if JAK_GENERIC
        if(gs_gen_frag_count){
            const C3D_AttrInfo gen_saved=*C3D_GetAttrInfo();
            generic_draw_frame(&projection,&modelView,MERC_SHADOW_BUCKET,255u);
            bg3_restore_stock(&projection,&modelView,&gen_saved);
        }
        WORLD_LAP(generic);
#endif
#else
        WORLD_LAP(port_actors);
#endif
#if JAK_OCEAN
        /* The game's ocean, bucket 63 (the near ocean): after the world, the
           shadows and the characters, before the sprites. */
        ocean_draw_near(&projection,&modelView);
        ocean_frame_log();
        WORLD_LAP(near_sea);
#endif
#if JAK_SPRITE
        /* The game's own sprite chunks, after everything else in the world
           (the sprite bucket comes after the world's), then its HUD sprites. */
        sprite_draw_frame(&projection,&modelView);
        WORLD_LAP(sprites);
#endif
#if JAK_DIRECT
        /* the game's HUD text, menus and subtitles (debug, debug-no-zbuf
           and subtitle buckets), last, over everything */
        direct_draw_frame();
#endif
		return;
	}

	// The tfrag stand-in loop: N independent strip draws out of the one
	// static buffer. No buffer re-upload, no per-frame vertex work.
	for (int i = 0; i < draws; i++)
		C3D_DrawArrays(GPU_TRIANGLE_STRIP, i * VERTS_PER_BATCH, VERTS_PER_BATCH);
}

// ---- Level table + selector (Build 17) --------------------------------------
// Nate's rule: the harness picks the level, never a config swap. A
// level is offered iff its geometry bundle is actually on the card
// (sdmc:/jak3ds/<geo>); the table below carries everything else the
// level needs (texture route, cast, camera) so one launch can visit
// every level present. Camera values: village1 flies its 5-shot tour
// (cam_r = 0); village2's orbit is the Build 16 config's, verbatim;
// lavatube/citadel orbits are first approximations derived from the
// bundles' own vertex bounds (phase1/build17/level-bounds.md) -- the
// scene is drawn unculled, so any orbit frames the level; Nate's
// eyes verdict tunes them, as village2's were tuned before.
// cast: 0 = no cast integrated yet (named, not hidden), 1 = village1
// cast (setupChars), 2 = village2 cast (setupCharsVillage2),
// 3 = citadel cast (setupCharsCitadel, Build 18 Lane A),
// 4 = lavatube cast (setupCharsLavatube, Build 18 Lane B).
// cull/cell (Build 18 Lane B): cull != 0 partitions the level's
// geometry into cell-metre spatial cells at load and frustum-culls
// them in flight (config cull=0/1 overrides per run for the A/B).
// vis (Build 27): vis != 0 enables visgroup gating when the
// bundle carries a J3DV trailer (config vis=0/1 overrides per run
// for the A/B, on the cull= pattern -- spec SS4). B27 defaults:
// every level vis=1 AND cull=1/cell=100 (before B27 only lavatube
// culled), so the partition+vrun build is part of every level's
// load; cull=0 in config still disables the partition for the
// pure-VIS and legacy arms.
typedef struct {
	const char* id;        // log/selector id
	const char* title;     // selector display name
	const char* geo;       // geometry bundle in sdmc:/jak3ds/
	const char* texbundle; // J3DT for texcache levels ("" = legacy chain)
	int use_texcache;
	int cast;
	float cam_cx, cam_cz, cam_r, cam_ey, cam_ly, cam_period;
	int cull;
	float cell;
	int vis;
	int window;     // residency lane: 1 = stream this level's tiles
	float farclamp; // residency lane: orbit far-plane clamp (0 = none)
} LevelDef;

#define NUM_LEVELS 4
static const LevelDef LEVELS[NUM_LEVELS] = {
	{ "village1", "Sandover Village", "village1-full-shrub-geo0.bin",
	  "", 0, 1, 0.0f, 0.0f, 0.0f, 9.0f, 3.0f, 75.0f, 1, 100.0f, 1, 0, 0.0f },
	{ "village2", "Rock Village", "village2-full-shrub-geo0.bin",
	  "village2.j3dt", 1, 2, 300.0f, -1640.0f, 85.0f, 26.0f, 10.0f, 75.0f, 1, 100.0f, 1, 0, 0.0f },
	{ "lavatube", "Lavatube", "lavatube-full-shrub-geo0.bin",
	  "lavatube.j3dt", 1, 4, 2075.0f, -3928.0f, 619.0f, 10.0f, -6.0f, 75.0f, 1, 100.0f, 1, 1, 600.0f },
	{ "citadel", "The Citadel", "citadel-full-shrub-geo0.bin",
	  "citadel.j3dt", 1, 3, 2556.0f, -4712.0f, 324.0f, -14.0f, -30.0f, 75.0f, 1, 100.0f, 1, 0, 0.0f },
};
#define SEL_SYNTHETIC NUM_LEVELS // extra selector entry: the dev fallback
#define SEL_WALK_BASE (NUM_LEVELS + 1) // walk entries: base + level idx
                                       // (v1: village1 only, offered
                                       // by runSelector; walkInit
                                       // re-validates the cast)
#define SEL_PROPER (NUM_LEVELS + 2) // Build 33 (PROPER-0): the gk-lite
                                       // proof section entry; always
                                       // offered, like SEL_SYNTHETIC
#define SEL_BOOT (NUM_LEVELS + 3) // Build 54: real game DiskBoot / title

static bool levelAvailable(const LevelDef* lv)
{
	char path[128];
	snprintf(path, sizeof(path), "sdmc:/jak3ds/%s", lv->geo);
	FILE* f = fopen(path, "rb");
	if (!f)
		return false;
	fclose(f);
	return true;
}

// Point every cfg_* global at the chosen level. config.txt values
// for these keys are parsed (back-compat) but always overridden
// here -- the selector is the single source of level truth.
static void applyLevel(const LevelDef* lv)
{
	strncpy(cfg_data, lv->geo, sizeof(cfg_data) - 1);
	cfg_data[sizeof(cfg_data) - 1] = 0;
	strncpy(cfg_texbundle, lv->texbundle, sizeof(cfg_texbundle) - 1);
	cfg_texbundle[sizeof(cfg_texbundle) - 1] = 0;
	cfg_texcache = lv->use_texcache;
	cfg_chars = lv->cast != 0;
	strncpy(cfg_cast, lv->cast == 2 ? "village2" : lv->cast == 3 ? "citadel" : lv->cast == 4 ? "lavatube" : "",
		sizeof(cfg_cast) - 1);
	cfg_cast[sizeof(cfg_cast) - 1] = 0;
	// Build 18: culling resolution (config cull= wins over the table).
	cfg_cull_active = cfg_cull >= 0 ? (cfg_cull != 0) : (lv->cull != 0);
	cfg_cell_size = lv->cell;
	// Build 27: VIS resolution, same pattern (config vis= wins).
	cfg_vis_active = cfg_vis >= 0 ? (cfg_vis != 0) : (lv->vis != 0);
	// Residency lane: window resolution (config window= wins).
	cfg_window_active = cfg_window >= 0 ? (cfg_window != 0) : (lv->window != 0);
	if (cfg_far_clamp <= 0.0f)
		cfg_far_clamp = lv->farclamp;
	cfg_cam_cx = lv->cam_cx; cfg_cam_cz = lv->cam_cz; cfg_cam_r = lv->cam_r;
	cfg_cam_ey = lv->cam_ey; cfg_cam_ly = lv->cam_ly;
	cfg_cam_period = lv->cam_period;
}

// Free everything one level's load allocated and reset the globals
// the next load/flight reads. The shader program, render target,
// checker texture and synthetic VBO are app-lifetime and stay.
// ============================================================================
// Build 30 -- streaming proof 1: demand-driven texture policy for
// the window level (phase1/streaming-scope.md SS3-SS4).
//
// The demand index is per-tile (win_tile.texset, built above at
// install or by the completion scan below). The policy:
//   entry preload = entry demand (the resident tiles' union) +
//                   the cast set -- everything the opening frames
//                   can draw, installed synchronously at load;
//   budget        = referenced (the whole level's union) + cast,
//                   so the service never evicts what the level
//                   can still reference (scope SS3.4);
//   service       = a queued pass in the window's pre-frame slot
//                   (geoWindowUpdate, after the geometry
//                   service), installing the wanted/resident
//                   tiles' demand under a measured per-frame cap;
//   bind          = non-blocking (bindDrawTexture): resident
//                   binds, absent draws the checker and counts
//                   TEXMISS -- the GEOMISS discipline.
// texstream=0 in config.txt selects the pre-B30 preload path
// bit-for-bit (the A/B arm); nothing in this section runs then.
// ============================================================================

// Measured texture-service cap (scope SS3.2): the SD read
// benchmark's ~2.8 MB/s sustained makes 512 KiB a ~0.19 s
// worst-case frame hit, and it covers the largest single
// lavatube texture chain many times over.
#define TEX_SERVICE_CAP (512u * 1024u)

static int ts_stamp[TEXCACHE_MAX_ENTRIES];
static int ts_gen = 0;
static s32 tex_demand_scratch[TEXCACHE_MAX_ENTRIES];
static s32* cast_texset = NULL;
static int cast_texset_n = 0;
static u32 texstream_entry_ids = 0, texstream_cast_ids = 0;
// Drawn-but-absent ids the tile index did not predict (cast
// overlap, VIS-only draws): the bind path records them and the
// service installs them like any other demand. Capped, deduped
// on insert, cleared per visit.
#define TEX_EXTRA_MAX 64
static s32 tex_extra[TEX_EXTRA_MAX];
static int tex_extra_n = 0;

static void texExtraDemand(s32 id)
{
	if (id < 0 || id >= TEXCACHE_MAX_ENTRIES)
		return;
	for (int i = 0; i < tex_extra_n; i++)
		if (tex_extra[i] == id)
			return;
	if (tex_extra_n < TEX_EXTRA_MAX)
		tex_extra[tex_extra_n++] = id;
}

// Dedupe-append id into out[] (stamp discipline); returns the
// new count. Ids outside the cache's id space are dropped.
static int tsPush(s32* out, int n, s32 id)
{
	if (id < 0 || id >= TEXCACHE_MAX_ENTRIES)
		return n;
	if (ts_stamp[id] == ts_gen)
		return n;
	ts_stamp[id] = ts_gen;
	out[n++] = id;
	return n;
}

static void winTileBuildTexset(int t)
{
	if (t < 0 || t >= win_ntiles || win_tiles[t].texset_built)
		return;
	win_tiles[t].texset_built = true;
	if (!chunks[t].draws || chunks[t].dcount <= 0)
		return;
	s32* set = (s32*)malloc(sizeof(s32) *
		(chunks[t].dcount > 0 ? chunks[t].dcount : 1));
	if (!set)
		return;
	ts_gen++;
	int n = 0;
	for (u32 d = 0; d < chunks[t].dcount; d++)
		n = tsPush(set, n, chunks[t].draws[d].tex_id);
	win_tiles[t].texset = set;
	win_tiles[t].texset_n = n;
}

// Complete the demand index for tiles the entry drain did not
// install: read ONLY their draw records from the bundle file
// (the draws-only scan of streaming-scope SS3.1 -- geometry is
// never read for an uninstalled tile). Then price every tile's
// set against the open J3DT and compute the whole-level
// referenced union. Runs once per streaming visit, after the
// entry drain and before the entry preload.
static void texDemandCompleteIndex(void)
{
	FILE* f = NULL;
	for (int t = 0; t < win_ntiles; t++)
	{
		if (win_tiles[t].texset_built)
			continue;
		win_tiles[t].texset_built = true;
		if (!f)
			f = fopen(win_path, "rb");
		if (!f)
			break;
		u32 vc = win_tiles[t].vc, ic = win_tiles[t].ic,
		    dc = win_tiles[t].dc;
		if (dc == 0)
			continue;
		j3d_draw* dr = (j3d_draw*)malloc(sizeof(j3d_draw) * dc);
		if (!dr)
			continue;
		long off = (long)win_tiles[t].payload_off +
			(long)vc * 32 + (long)ic * 2;
		size_t got = 0;
		if (fseek(f, off, SEEK_SET) == 0)
			got = fread(dr, sizeof(j3d_draw), dc, f);
		if (got == dc)
		{
			s32* set = (s32*)malloc(sizeof(s32) * dc);
			if (set)
			{
				ts_gen++;
				int n = 0;
				for (u32 d = 0; d < dc; d++)
					n = tsPush(set, n, dr[d].tex_id);
				win_tiles[t].texset = set;
				win_tiles[t].texset_n = n;
			}
		}
		free(dr);
	}
	if (f)
		fclose(f);
	// Price the sets and total the referenced union.
	ts_gen++;
	u64 ref_bytes = 0;
	for (int t = 0; t < win_ntiles; t++)
	{
		u32 tb = 0;
		for (int i = 0; i < win_tiles[t].texset_n; i++)
		{
			s32 id = win_tiles[t].texset[i];
			tb += texcache_record_bytes(tc_slot, id);
			if (id >= 0 && id < TEXCACHE_MAX_ENTRIES &&
			    ts_stamp[id] != ts_gen)
			{
				ts_stamp[id] = ts_gen;
				ref_bytes += texcache_record_bytes(tc_slot, id);
			}
		}
		win_tiles[t].texset_bytes = tb;
	}
	texstream_referenced_bytes = (u32)ref_bytes;
}

// Entry preload: install the resident tiles' demand union, full
// chains, with byte-granular LOADPROGRESS (the card reads this
// stage's total against the 1,358,944 B full preload). Returns
// the demand total in bytes.
static u32 texEntryPreload(void)
{
	ts_gen++;
	int n = 0;
	for (int t = 0; t < win_ntiles; t++)
	{
		if (!chunks[t].resident)
			continue;
		for (int i = 0; i < win_tiles[t].texset_n; i++)
			n = tsPush(tex_demand_scratch, n, win_tiles[t].texset[i]);
	}
	u32 total = 0;
	for (int i = 0; i < n; i++)
		total += texcache_record_bytes(tc_slot, tex_demand_scratch[i]);
	u32 done = 0;
	loadProgress("Textures", 0, total);
	for (int i = 0; i < n; i++)
	{
		if (texcache_install(tc_slot, tex_demand_scratch[i], false) == 2)
			done += texcache_record_bytes(tc_slot, tex_demand_scratch[i]);
		loadProgress("Textures", done, total);
	}
	texstream_entry_ids = (u32)n;
	return total;
}

// Cast set: the union of tex_ids over every loaded character's
// draws. Characters are drawn from the first frame (the cast
// block in loadLevelData runs before the first render), so
// their textures are entry demand too (scope SS3.3).
static void texCollectCastSet(void)
{
	free(cast_texset);
	cast_texset = NULL;
	cast_texset_n = 0;
	int cap = 0;
	for (int i = 0; i < num_chars; i++)
		if (chars[i].loaded && chars[i].draws)
			cap += (int)chars[i].dcount;
	if (cap <= 0)
		return;
	cast_texset = (s32*)malloc(sizeof(s32) * cap);
	if (!cast_texset)
		return;
	ts_gen++;
	int n = 0;
	for (int i = 0; i < num_chars; i++)
	{
		if (!chars[i].loaded || !chars[i].draws)
			continue;
		for (u32 d = 0; d < chars[i].dcount; d++)
			n = tsPush(cast_texset, n, chars[i].draws[d].tex_id);
	}
	cast_texset_n = n;
}

// Preload the cast set (continuing the Textures progress stage
// to the combined entry+cast total), then set the streaming
// budget and print the TEXSTREAM line.
static void texStreamCastPreload(void)
{
	texCollectCastSet();
	u32 cast_bytes = 0;
	for (int i = 0; i < cast_texset_n; i++)
		cast_bytes += texcache_record_bytes(tc_slot, cast_texset[i]);
	u32 combined = texstream_entry_bytes + cast_bytes;
	u32 done = texstream_entry_bytes;
	for (int i = 0; i < cast_texset_n; i++)
	{
		if (texcache_install(tc_slot, cast_texset[i], false) == 2)
			done += texcache_record_bytes(tc_slot, cast_texset[i]);
		loadProgress("Textures", done, combined);
	}
	texstream_cast_bytes = cast_bytes;
	texstream_cast_ids = (u32)cast_texset_n;
	u32 budget = texstream_referenced_bytes + cast_bytes;
	texcache_set_budget(budget);
	char buf[256];
	snprintf(buf, sizeof(buf),
		"TEXSTREAM mode=stream entry=%lu entry_ids=%lu referenced=%lu cast=%lu cast_ids=%lu budget=%lu full_preload=%lu\n",
		(unsigned long)texstream_entry_bytes,
		(unsigned long)texstream_entry_ids,
		(unsigned long)texstream_referenced_bytes,
		(unsigned long)cast_bytes,
		(unsigned long)texstream_cast_ids,
		(unsigned long)budget,
		(unsigned long)texcache_bundle_total_bytes(tc_slot));
	logLine(buf);
}

// The frame's demand list: wanted-or-resident tiles in tile
// order, then the cast set, then any drawn-but-absent extras.
// Returns the count written to tex_demand_scratch.
static int texDemandList(void)
{
	ts_gen++;
	int n = 0;
	for (int t = 0; t < win_ntiles; t++)
	{
		if (!win_tiles[t].wanted &&
		    !chunks[t].resident)
			continue;
		for (int i = 0; i < win_tiles[t].texset_n; i++)
			n = tsPush(tex_demand_scratch, n, win_tiles[t].texset[i]);
	}
	for (int i = 0; i < cast_texset_n; i++)
		n = tsPush(tex_demand_scratch, n, cast_texset[i]);
	for (int i = 0; i < tex_extra_n; i++)
		n = tsPush(tex_demand_scratch, n, tex_extra[i]);
	return n;
}

// Queued texture service: the window's pre-frame slot (called
// from geoWindowUpdate after the geometry service). Pass 1
// installs absent demand -- full chain when it fits the
// remaining cap, mip-0 partial when only that fits (it serves
// soft instead of checker); pass 2 upgrades demanded partials.
// Never blocks a bind; whatever does not fit waits for the
// next frame, exactly like the geometry queue.
static void texServiceFrame(void)
{
	if (!texstream_on || tc_slot < 0 || !win_tiles)
		return;
	int n = texDemandList();
	u32 served = 0;
	for (int i = 0; i < n; i++)
	{
		s32 id = tex_demand_scratch[i];
		if (texcache_resident_state(tc_slot, id) != 0)
			continue;
		u32 full = texcache_record_bytes(tc_slot, id);
		if (full == 0)
			continue;
		if (served == 0 || served + full <= TEX_SERVICE_CAP)
		{
			if (texcache_install(tc_slot, id, false) == 2)
				served += full;
		}
		else
		{
			u32 l0 = texcache_record_level0_bytes(tc_slot, id);
			if (l0 && served + l0 <= TEX_SERVICE_CAP &&
			    texcache_install(tc_slot, id, true) == 1)
				served += l0;
		}
		if (served >= TEX_SERVICE_CAP)
			break;
	}
	for (int i = 0; i < n; i++)
	{
		if (served >= TEX_SERVICE_CAP)
			break;
		s32 id = tex_demand_scratch[i];
		if (texcache_resident_state(tc_slot, id) != 1)
			continue;
		u32 full = texcache_record_bytes(tc_slot, id);
		u32 l0 = texcache_record_level0_bytes(tc_slot, id);
		u32 delta = full > l0 ? full - l0 : full;
		if ((served == 0 || served + delta <= TEX_SERVICE_CAP) &&
		    texcache_install(tc_slot, id, false) == 2)
			served += delta;
	}
	tex_service_bytes += served;
}

static void source_hero_motion_clear(void);
static void guide_revoke(void);
static void unloadLevel(void)
{
#if JAK_BG3
    bg3_unload();
#endif
#if JAK_TERRAIN_PACKED_VERTS && JAK_TERRAIN_SPARSE
    packed_verts_release();
#endif
    ex_revoke();
    guide_revoke();
#if defined(JAK_GPU_HEROES) && JAK_GPU_HEROES
    hero_gpu_release();
#endif
	/* Detached gameplay animation clips outlive the active Char only until unload. */
	source_hero_motion_clear();
	// Build 31: vstream/LOD state dies first (its texture
	// cleanup zeroes tex_count_loaded so the loop below does
	// not double-delete; chunk payloads/draws stay this
	// function's to free, as its frees expect).
	vsUnload();
	vstream_on = false;
	cam_eye_valid = false;
	if (cfg_texcache && tc_slot >= 0)
	{
		texcache_purge_bundle(tc_slot);
		texcache_close_bundle(tc_slot);
		tc_slot = -1;
	}
	for (u32 i = 0; i < tex_count_loaded; i++)
		C3D_TexDelete(&bundle_tex[i]);
	tex_count_loaded = 0;
	textures_loaded = false;
	bundle_textures = 0;
	bound_tex_id = -2;
	bool was_window = cfg_window_active && win_tiles != NULL;
	if (was_window)
		geoWindowClose(); // frees the arena once + tile draws/cells;
		                  // chunk verts/indices point INTO the arena
	for (int c = 0; c < num_chunks; c++)
	{
		if (!was_window)
		{
			linearFree(chunks[c].verts);
			linearFree(chunks[c].indices);
		}
		free(chunks[c].draws);
		free(chunks[c].cells); // Build 18 partition (NULL when none)
		// Build 27 (VIS): plain-path chunks own their segments;
		// window chunks arrive here already NULLed by
		// geoWindowClose (tile-owned), so every free is safe.
		free(chunks[c].segs);
		free(chunks[c].seg_first);
		free(chunks[c].seg_nseg);
		free(chunks[c].vruns);
		free(chunks[c].cell_vis);
		chunks[c].verts = NULL; chunks[c].indices = NULL; chunks[c].draws = NULL;
		chunks[c].cells = NULL; chunks[c].cell_count = 0;
		chunks[c].segs = NULL; chunks[c].seg_count = 0;
		chunks[c].seg_first = NULL; chunks[c].seg_nseg = NULL;
		chunks[c].vruns = NULL; chunks[c].vrun_count = 0;
		chunks[c].cell_vis = NULL;
	}
	// Build 27 (VIS): the level's sphere table + verdicts are
	// per-level state, freed and reset with the geometry.
	free(vis_spheres);
	free(vis_sphere_vis);
	vis_spheres = NULL;
	vis_sphere_vis = NULL;
	vis_nspheres = 0;
	vis_has = false;
	vis_total_segs = 0;
	vis_total_vruns = 0;
	coal_vruns_in = 0; // Build 28: coalescing is per level visit
	coal_subs_out = 0;
	// Build 30: streaming state is per level visit too.
	texstream_on = false;
	texmiss_draws = 0;
	texmiss_frames = 0;
	texmiss_this_frame = false;
	tex_service_bytes = 0;
	texstream_entry_bytes = 0;
	texstream_referenced_bytes = 0;
	texstream_cast_bytes = 0;
	texstream_entry_ids = 0;
	texstream_cast_ids = 0;
	tex_extra_n = 0;
	free(cast_texset);
	cast_texset = NULL;
	cast_texset_n = 0;
	num_chunks = 0;
	real_total_draws = 0; real_total_tris = 0; real_total_verts = 0;
	real_mode = false;
	for (int i = 0; i < num_chars; i++)
	{
		Char* ch = &chars[i];
		// Build 22 (item 11, bug-class registry #38 --
		// programme-support/audit-class38.md SS2.2/SS2.3): the anim
		// block is reset for EVERY slot, not only loaded ones.
		// Before this fix, free(ch->tq) left the pointer dangling
		// and anim_loaded/K/frames stale, and fm_frame[] was never
		// freed at all: on the next level, a char whose merc loaded
		// but whose .j3da failed would skin from its predecessor's
		// freed, likely-reused tq block (composeBonesFor gates on
		// anim_loaded alone), and a fixed-matrix clip would be posed
		// by the previous char's fm_frame matrices. NULL + reset
		// here makes a failed anim load land on the identity/bind
		// pose path instead.
		free(ch->tq);
		ch->tq = NULL;
		free(ch->fm_frame[0]);
		free(ch->fm_frame[1]);
		ch->fm_frame[0] = NULL;
		ch->fm_frame[1] = NULL;
		ch->fm_have_fixed[0] = false;
		ch->fm_have_fixed[1] = false;
		ch->anim_loaded = false;
		ch->K = 0;
		ch->frames = 0;
		// Build 24 (skinning round 3): the WALK stage's load-time
		// proofs reset with the rest of the anim block (same
		// class-38 reasoning: a later char whose anim load fails
		// must not inherit its predecessor's pal_flags -- with
		// anim_loaded false composeBonesFor takes the identity
		// path anyway, but the flags are per-slot state and are
		// reset like everything else they describe).
		ch->walk_inv_affine = 0;
		ch->walk_fm_affine = 0;
		memset(ch->pal_flags, 0, sizeof(ch->pal_flags));
		memset(ch->pal_referenced, 0, sizeof(ch->pal_referenced));
		if (!ch->loaded)
			continue;
		linearFree(ch->pos);
		linearFree(ch->sbuf);
		linearFree(ch->idx);
		skinopt_layout_free(&ch->layout);
		free(ch->draws);
		ch->loaded = false;
	}
	num_chars = 0;
}

// Build 22 (F-1) preload reserve: during a level's texture
// preload, texcache stops installing once linearSpaceFree() falls
// below this many bytes, so the cast always attempts against a
// non-empty pool; the rest loads on demand via the miss path.
// Priced from the cast audits (per-char linear = idx 2*ic + pos
// 12*vc + sbuf 20*vc):
//   citadel full cast (Lane E table, build22-citadel-cast-audit.md
//     SS4): 5*131,908 (babak) + 155,096 (assistant) + 4*31,312
//     (cages) + 129,010 (bluesage) + 157,626 (redsage) + 159,174
//     (yellowsage) + 163,970 (green sage)        = 1,549,664 B
//   village2 full cast (build22-village2-drain.md SS1):
//     583,072 (chars 0-3) + 367,276 (chars 4-8)  =   950,348 B
// Worst cast demand = 1,549,664 (citadel). Reserve = worst +
// 512 KiB margin (524,288) = 2,073,952 B.
//
// Build 24 RETIRES the latch (budget re-statement at the real
// pool): the reserve was priced against the .3dsx-era pool of
// 31,660,032 B at level entry, where 2,073,952 was 6.5% of
// everything. The B23 hardware verdict convicted the launcher
// grant as the clamp -- under the CIA exheader, level-entry
// lfree is 82,741,248, and the priced worst case (citadel:
// geometry 30,648,504 + full texture residency 8,798,944 + cast
// 1,549,664 = 40,997,112) leaves 41,744,136 B free, 27x the cast
// demand the latch protected. Its only remaining effect would
// be stopping citadel's preload early and forcing on-demand
// reload churn (B23: preload installed all 1216/1216 anyway --
// the latch never bound, because geometry loads first and the
// check reads lfree, which stayed ~43 MB). The call sites now
// pass 0, which retires the latch with the hook machinery
// intact (texcache.c: reserve 0 = never stop); the define stays
// as the pricing record. TEXBUDGET prints reserve=0 from B24 on.
#define CAST_RESERVE_BYTES 2073952u // retired in Build 24 (see above)

// Load the selected level with the loading bar live. Returns false
// (selector stays in charge) when the geometry bundle fails to load.
static bool loadLevelData(const LevelDef* lv)
{
	JakWitnessLoadBegin(JAK_LOAD_HARNESS); // Build 69 (Witness): harness level-load bracket
	char buf[320];
	snprintf(buf, sizeof(buf), "SELECT level=%s geo=%s\n", lv->id, lv->geo);
	logLine(buf);
	load_fail_reason[0] = 0;
	// Build 31: per-stage wall-clock load timers (B30's
	// instrumentation gap -- the village load carried no total)
	// + the vstream resolution (legacy-path levels only: the
	// window level streams through its own lane, texcache
	// levels through theirs).
	u64 lt_t0 = svcGetSystemTick();
	strncpy(cur_level_id, lv->id, sizeof(cur_level_id) - 1);
	cur_level_id[sizeof(cur_level_id) - 1] = 0;
	vstream_on = !cfg_texcache && !cfg_window_active && cfg_vstream != 0;
	snprintf(buf, sizeof(buf),
		"LOADARM level=%s vstream=%d lod=%d texmip=%d (config vstream=%d lod=%d texmip=%d)\n",
		lv->id, vstream_on ? 1 : 0, cfg_lod, cfg_texmip,
		cfg_vstream, cfg_lod, cfg_texmip);
	logLine(buf);
	// Build 21: linear-heap free space at every level entry --
	// the baseline the Build 20 verdict lacked (is the pool a
	// fresh ~48 MiB at a cold first level, and how much does a
	// previous level's residency cost the next one?).
	snprintf(buf, sizeof(buf), "HEAP level=%s lfree=%lu\n",
		lv->id, (unsigned long)linearSpaceFree());
	logLine(buf);
	printf("\x1b[19;0HLoading %s...          \n", lv->title);

	if (!loadRealData()) // sets real_mode; geometry progress inside
	{
		snprintf(buf, sizeof(buf), "LOAD FAILED: %s did not load -- back to selector reason=%s\n", lv->geo, load_fail_reason);
		logLine(buf);
		printf("\x1b[19;0H%s failed to load.      \n", lv->title);
		JakWitnessLoadEnd(JAK_LOAD_HARNESS); // Build 69 (Witness)
		return false;
	}
	stageProbe("Geometry"); // Build 22 (I-2/I-3)
	u64 lt_geo = svcGetSystemTick();
	// Build 31 (lane 3): citadel's LOD arm rides the preload
	// path (attach + entry swaps) once geometry is resident.
	// Village1 attached inside its vstream scan; window/texcache
	// levels without data stay on the B30 path (the attach
	// self-gates on the sidecar's presence).
	if (!vstream_on && !cfg_window_active)
		lodAttachPreload();

	bool tex_ok;
	if (cfg_texcache)
	{
		// Streaming path (Builds 15/16): open the level's own bundle
		// in the texcache and activate it (full pre-load; the Build 17
		// progress callback fires inside the preload loop -- Lane B).
		// Cast validity in texcache mode is a property of the LEVEL
		// (village2's cast ids are local to its own J3DT; village1's
		// live in combined.j3dt space), already encoded in the table.
		texcache_init(TEXCACHE_DEFAULT_BUDGET);
		// Build 22 (Fix C): where does the pool go? texcache init
		// step of the init-step lfree series (see main()).
		snprintf(buf, sizeof(buf), "INITSTEP texcache lfree=%lu\n",
			(unsigned long)linearSpaceFree());
		logLine(buf);
		texcache_set_progress_cb(tcProgressCb, NULL);
		texcache_set_census_cb(tcCensusCb, NULL); // Build 25: TEXUP
		// Build 22 (F-1): preload stops at the cast reserve.
		// Build 24: reserve 0 -- the latch is retired (see the
		// CAST_RESERVE_BYTES pricing block above); the hook and
		// its lfree callback stay wired so re-arming it is a
		// one-line change if a future level ever prices tight.
		const u32 tc_reserve = 0;
		texcache_set_preload_reserve(tc_reserve, linearSpaceFree);
		char tcpath[128];
		snprintf(tcpath, sizeof(tcpath), "sdmc:/jak3ds/%s",
			cfg_texbundle[0] ? cfg_texbundle : "village1.j3dt");
		int n = texcache_open_bundle(1, tcpath);
		if (n < 0)
		{
			tc_slot = -1;
			textures_loaded = false;
			tex_ok = false;
		}
		else
		{
			tc_slot = 1;
			// Build 22 (Fix A, build22-village2-drain.md SS4): cap
			// the budget 1 MiB below this bundle's full residency
			// so LRU eviction frees real linear room before the
			// cast loads (the 16 MiB default never binds: village2
			// residency is 3,108,544 B, so its budget becomes
			// 3,108,544 - 1,048,576 = 2,059,968 B). Evicted
			// textures reload on demand via the miss path.
			//
			// Build 24 (budget re-statement at the real pool):
			// the trim is RETIRED -- budget = the bundle's full
			// residency. B23 hardware evidence: village2
			// residented 737/737 and citadel 1216/1216 DESPITE
			// the trim (the pool had room for everything; the
			// trim only bought LRU churn against on-demand
			// reloads), and at the CIA pool the priced worst
			// case leaves ~41.7 MB free (see the reserve block
			// above). The LRU machinery stays fully armed --
			// texcache_set_budget still bounds the cache to
			// this bundle's own total, and the negative cache
			// (TC_REMAP_FAILED) is untouched -- it just no
			// longer evicts below full residency. Before/after:
			// village2 budget 2,059,968 -> 3,108,544; citadel
			// 7,750,368 -> 8,798,944; lavatube 310,368 ->
			// 1,358,944. TEXBUDGET's format is unchanged so the
			// line stays comparable across builds.
			u32 tc_total = texcache_bundle_total_bytes(1);
			if (cfg_window_active && win_tiles && cfg_texstream != 0)
			{
				// Build 30 (streaming proof 1, phase1/
				// streaming-scope.md SS4): the window level
				// goes demand-driven. The bundle is marked
				// current WITHOUT the full preload; the
				// demand index is completed, the entry
				// demand (resident tiles' union) preloads
				// with byte progress, and everything else
				// arrives through the pre-frame service
				// under the priced budget (set after the
				// cast preload -- see texStreamCastPreload).
				// The provisional budget is the full bundle
				// total (the B24 policy) so the entry
				// preload cannot evict against a budget
				// that is not priced yet; TEXBUDGET keeps
				// its format, TEXSTREAM carries the priced
				// streaming numbers.
				texstream_on = true;
				texcache_set_active(1);
				texcache_set_budget(tc_total);
				snprintf(buf, sizeof(buf),
					"TEXBUDGET total=%lu budget=%lu reserve=%lu\n",
					(unsigned long)tc_total,
					(unsigned long)tc_total,
					(unsigned long)tc_reserve);
				logLine(buf);
				texDemandCompleteIndex();
				texstream_entry_bytes = texEntryPreload();
				textures_loaded = texcache_resident_count(1) > 0;
				snprintf(buf, sizeof(buf), "TEX resident=%d/%d\n",
					texcache_resident_count(1), n);
				logLine(buf);
			}
			else
			{
				u32 tc_budget = tc_total;
				texcache_set_budget(tc_budget);
				snprintf(buf, sizeof(buf),
					"TEXBUDGET total=%lu budget=%lu reserve=%lu\n",
					(unsigned long)tc_total, (unsigned long)tc_budget,
					(unsigned long)tc_reserve);
				logLine(buf);
				int act = texcache_activate(1);
				// Build 22 (F-2): textures_loaded derives from the
				// activate result (Build 21 set it unconditionally).
				textures_loaded = (act > 0);
				// Build 22 (F-2): the preload's true residency, in
				// the log -- progress counts entries processed.
				snprintf(buf, sizeof(buf), "TEX resident=%d/%d\n",
					texcache_resident_count(1), n);
				logLine(buf);
			}
			bundle_textures = (u32)n;
			strncpy(tex_bundle_name,
				cfg_texbundle[0] ? cfg_texbundle : "village1.j3dt",
				sizeof(tex_bundle_name) - 1);
			tex_ok = true;
		}
	}
	else
	{
		tex_ok = loadTextureBundle(); // combined.j3dt (village1.j3dt fallback); checker if absent
	}
	stageProbe("Textures"); // Build 22 (I-2/I-3)
	u64 lt_tex = svcGetSystemTick();
	if (cfg_chars)
	{
		if (strcmp(cfg_cast, "village2") == 0)
			setupCharsVillage2(); // Rock Village cast
		else if (strcmp(cfg_cast, "lavatube") == 0)
			setupCharsLavatube(); // Build 18: lavatube cast (CastEntry table)
		else if (strcmp(cfg_cast, "citadel") == 0)
			setupCharsCitadel(); // Citadel cast (Build 18 Lane A)
		else
			setupChars(); // village1 cast: J3DM models + real J3DA clips
		// Build 22 (F-2): the cast's true success count, in the log.
		{
			int loaded_n = 0;
			for (int i = 0; i < num_chars; i++)
				if (chars[i].loaded)
					loaded_n++;
			snprintf(buf, sizeof(buf), "CAST loaded=%d/%d\n",
				loaded_n, num_chars);
			logLine(buf);
		}
		stageProbe("Characters"); // Build 22 (I-2/I-3)
	}
	// Build 30 (streaming proof 1): with the cast loaded, its
	// texture set joins the entry preload and the streaming
	// budget gets priced (referenced + cast). Inert on preload
	// visits: texstream_on is false there.
	if (texstream_on)
		texStreamCastPreload();

	// Build 31: the load's wall-clock partition + entry total
	// (the number Nate's "almost fell asleep" gets), and the
	// texmip arm applied to everything the load installed.
	{
		u64 lt_end = svcGetSystemTick();
		snprintf(buf, sizeof(buf),
			"LOADTIME level=%s total_s=%.2f geo_s=%.2f tex_s=%.2f cast_s=%.2f mode=%s lod=%d\n",
			lv->id,
			(lt_end - lt_t0) / TICKS_PER_MS / 1000.0,
			(lt_geo - lt_t0) / TICKS_PER_MS / 1000.0,
			(lt_tex - lt_geo) / TICKS_PER_MS / 1000.0,
			(lt_end - lt_tex) / TICKS_PER_MS / 1000.0,
			cfg_window_active ? "window" :
				vstream_on ? "vstream" : "preload",
			lod_on ? 1 : 0);
		logLine(buf);
	}
	texmipApply(cfg_texmip == 0);

	// Per-level log header (the pre-Build 17 main() block, verbatim
	// formats: config line, level cfg line, merc lines).
	if (real_mode)
		snprintf(buf, sizeof(buf), "config mode=real data=%s chunks=%d verts=%lu draws=%lu tris=%lu repeat=%d bench_seconds=%d bundle_textures=%lu (real count loaded from %s; 0 = bundle missing/failed, checker stand-in everywhere)\n",
			cfg_data, num_chunks, real_total_verts, real_total_draws,
			real_total_tris, cfg_repeat, cfg_bench_seconds, bundle_textures,
			tex_bundle_name);
	else
		snprintf(buf, sizeof(buf), "config mode=synthetic draws=%d bench_seconds=%d max_batches=%d tris_per_batch=%d vbo_bytes=%u bundle_textures=%lu\n",
			cfg_draws, cfg_bench_seconds, MAX_BATCHES, TRIS_PER_BATCH,
			(unsigned)(sizeof(vertex) * VERTS_PER_BATCH * MAX_BATCHES), bundle_textures);
	logLine(buf);
	snprintf(buf, sizeof(buf), "build15 level cfg data=%s texbundle=%s chars=%d texcache=%d orbit centre=(%.1f,%.1f) r=%.1f ey=%.1f ly=%.1f period=%.1f\n",
		cfg_data, tex_bundle_name, cfg_chars, cfg_texcache,
		cfg_cam_cx, cfg_cam_cz, cfg_cam_r, cfg_cam_ey, cfg_cam_ly,
		cfg_cam_period);
	logLine(buf);
	if (!tex_ok)
	{
		snprintf(buf, sizeof(buf), "textures FALLBACK: sdmc:/jak3ds/combined.j3dt / village1.j3dt not loaded -- checker stand-in on every draw (setup issue, not a renderer failure)\n");
		logLine(buf);
	}
	for (int i = 0; i < num_chars; i++)
	{
		Char* ch = &chars[i];
		if (ch->loaded)
		{
			snprintf(buf, sizeof(buf), "merc model=%s verts=%lu tris=%lu draws=%lu bones=%d pos=(%.1f,%.2f,%.1f) anim=%s fps=%.2f loop=%.2fs placement=%s fmtx=%s fold=%s tour=A route 0-23s B fields 25-46s C explorer 48-61s D keira 63-76s E hut 78-90s\n",
				ch->name, ch->vcount, ch->tris, ch->dcount, ch->bones,
				ch->pos3[0], ch->pos3[1], ch->pos3[2],
				ch->anim_loaded ? ch->clip : "NONE (j3da not loaded -- bind pose; setup issue, not a renderer failure)",
				ch->fps,
				(ch->frames > 0 && ch->fps > 0.0f) ? ch->frames / ch->fps : 0.0f,
				ch->attach >= 0 ? "shoulder" : "ground",
				ch->apply_mtx ? "FULL" : "ident",
				ch->fold_invmain ? "invmain" : "OFF");
			logLine(buf);
		}
		else
		{
			snprintf(buf, sizeof(buf), "merc FALLBACK: %s not loaded -- character absent this run (setup issue, not a renderer failure)\n",
				ch->name);
			logLine(buf);
		}
	}
	JakWitnessLoadEnd(JAK_LOAD_HARNESS); // Build 69 (Witness)
	return true;
}

// Build 26: TEXPROBE in-level overlay -- state and entry
// points are defined in the TEXPROBE section below; the loops
// drive the overlay window, so the state they read is declared
// here (tentative declarations; the initialised definitions
// live with the probe code) and the entry points are
// prototyped. Build 31: both loops drive it (flight AND walk),
// on any level, through the visit API.
// flight_level_id: id of the level the current flight belongs
// to ("" for the synthetic fallback); set by main() before
// every flightLoop() call.
static const char* flight_level_id = "";
static int probe_count;
static bool probe_announced;
static int probe_flight_frames;
static void probeDrawOverlay(void);
static void probePrintMap(void);
static void probeVisitBegin(void);          // Build 31
static bool probeFramePre(u32 kDown, u32 dismiss_key); // Build 31
static void probeFramePost(void);           // Build 31

// ---- Walk mode (branch off Build 27; design: phase1/walk-mode-design.md)
// Nate's steer (Dec 4, 2026): "change up the test completely and try
// to get me in the game." The player spawns in village1 ON FOOT:
// Jak (the cast's eichar, chars[] entry playing eichar-stance-loop)
// becomes the player with stance/walk/run/jump-loop clip banks, a
// follow camera on the C-stick (right stick -- the PS2 dual-analog
// layout, Nate's hard requirement), circle pad movement (left
// stick), and ground sampled from the resident render mesh -- the
// bundles carry NO collision section (the retail collide mesh was
// never extracted; see the design note SS2 for the data answer and
// the named limits). bench_seconds does NOT end a walk; START does.
// STAT/FINAL lines carry runmode=walk (see printStats).
#define WALK_SLOPE_NY   0.50f  // walkable iff |normal.y| >= this
#define WALK_STEP_UP    0.55f  // support may be at most this above feet
#define WALK_SNAP       0.90f  // grounded follow: max drop per step
#define WALK_GRAV       (-22.0f)
#define WALK_JUMP_VEL   8.5f   // apex ~1.64 m, airtime ~0.77 s
#define WALK_SEA_Y      0.0f   // village1 sea level (water-vol y=0)
#define WALK_KILL_Y     (-40.0f)
#define WALK_FEET_OFF   1.033f // eichar origin above feet (invmain fold
                               // invariant, measured at the JAK_POS spot)
#define WALK_WALK_SPEED 2.4f   // m/s at full walk tilt
#define WALK_RUN_SPEED  6.0f   // m/s at full run tilt (Jak's run)
#define WALK_RUN_TILT   0.45f  // stick magnitude: walk band below, run above
#define WALK_PAD_DEAD   12.0f  // circle pad deadzone (of ~156 full scale)
#define WALK_CSTICK_DEAD 28.0f // nub deadzone: above resting jitter,
                               // below any deliberate push
#define WALK_CSTICK_YAW_RATE   2.2f // rad/s at full push (post-curve)
#define WALK_CSTICK_PITCH_RATE 1.4f
#define WALK_LR_RATE    1.6f   // L/R fallback orbit rate (Old 3DS)
#define WALK_CAM_DIST   6.5f
#define WALK_RUN_CYCLE_DIST  4.27f // m per run cycle (phase lock; tune
                                   // from hardware foot-slide)
#define WALK_WALK_CYCLE_DIST 2.60f // m per walk cycle (same)
#define WALK_RIGHT_SIGN 1.0f   // the one-line flip if hardware shows
                               // mirrored steering (design note SS3)

enum { BANK_STANCE = 0, BANK_WALK, BANK_RUN, BANK_AIR, NUM_BANKS };
static AnimClip walk_banks[NUM_BANKS];
static int walk_bank_phys[NUM_BANKS] = { 0, 1, 2, 3 }; // alias map
static int walk_bank_cur = BANK_STANCE;   // logical bank in the player
static Char* walk_player = NULL;
static bool walk_irrst_live = false;
static bool walk_cstick_seen = false;

// player state (feet position; the origin rides at feet + FEET_OFF)
static float wk_x, wk_y, wk_z, wk_yaw, wk_vy, wk_vx, wk_vz;
static float wk_cam_yaw, wk_cam_pitch, wk_cam_idle;
static float wk_spawn_x, wk_spawn_y, wk_spawn_z;
static bool wk_grounded = true;
static float wk_bank_dist = 0.0f;   // distance in the current bank
static float wk_air_time = 0.0f;
static double wk_dist_total = 0.0, wk_air_total = 0.0;
static u64 wk_respawns = 0, wk_respawn_water = 0, wk_respawn_fall = 0;
static u64 wk_blocked = 0, wk_jumps = 0;
static float wk_support_now = 0.0f; // support under the feet (POS log)

// ---- ground grid: a uniform 4 m XZ grid of triangle refs over the
// resident chunks, built at walk entry from the chunks' index
// buffers read as flat triangle streams (the triangle SET is the
// same with or without the cell partition's reordering, so one code
// path serves both). Mirrors phase1/walk/ground_walk_test.py.
//
// Build 32 (item 2): INCREMENTAL. B31 rebuilt the whole grid over
// the full resident set (~458k tris) on every install landing --
// 49 rebuilds, 777-1,739 ms each, 65.2 s of the walk, ~+6.0
// ms/frame, which spent LOD's entire frame win. The grid is now
// per-cell linked lists over a growable ref pool: installing a
// chunk links ONLY that chunk's triangles in (vsServiceFrame),
// freeing a chunk unlinks exactly its own (chunkFreePayload),
// and the extent is fixed once at build from ALL chunks' AABBs
// (the vs_slots carry them even for non-resident chunks), so a
// late install can never outgrow the grid. walkSupport's rules
// are untouched -- same triangle set per cell, same best-surface
// pick (order-independent: it takes the max valid y) -- so the
// host gate's byte-identical walk proofs stand.
#define WG_CELL 4.0f
static int* wg_head = NULL;            // per cell: pool idx or -1
static u32* wg_refs = NULL;            // pool: (chunk<<25)|tri
static int* wg_next = NULL;            // pool: cell/free list link
static u32 wg_pool_cap = 0, wg_pool_n = 0;
static int wg_free_head = -1;
static int wg_gx0 = 0, wg_gz0 = 0, wg_nx = 0, wg_nz = 0;
static u32 wg_tris = 0, wg_ref_count = 0;
static u64 wg_adds = 0, wg_removes = 0;
static double wg_op_ms_sum = 0.0, wg_op_ms_max = 0.0;

static int wgPoolAlloc(void)
{
	if (wg_free_head >= 0)
	{
		int e = wg_free_head;
		wg_free_head = wg_next[e];
		return e;
	}
	if (wg_pool_n >= wg_pool_cap)
	{
		u32 ncap = wg_pool_cap ? wg_pool_cap * 2 : 65536;
		u32* nr = (u32*)realloc(wg_refs, (size_t)ncap * sizeof(u32));
		int* nn = (int*)realloc(wg_next, (size_t)ncap * sizeof(int));
		if (!nr || !nn)
		{
			if (nr) wg_refs = nr;
			if (nn) wg_next = nn;
			return -1;
		}
		wg_refs = nr;
		wg_next = nn;
		wg_pool_cap = ncap;
	}
	return (int)wg_pool_n++;
}

// Clamped grid-cell range covered by one triangle (B31's rule).
static void wgTriCells(const float* a, const float* b, const float* d,
	int* gx0, int* gx1, int* gz0, int* gz1)
{
	float lo_x = fminf(a[0], fminf(b[0], d[0]));
	float hi_x = fmaxf(a[0], fmaxf(b[0], d[0]));
	float lo_z = fminf(a[2], fminf(b[2], d[2]));
	float hi_z = fmaxf(a[2], fmaxf(b[2], d[2]));
	*gx0 = (int)floorf(lo_x / WG_CELL) - wg_gx0;
	*gx1 = (int)floorf(hi_x / WG_CELL) - wg_gx0;
	*gz0 = (int)floorf(lo_z / WG_CELL) - wg_gz0;
	*gz1 = (int)floorf(hi_z / WG_CELL) - wg_gz0;
	if (*gx0 < 0) *gx0 = 0;
	if (*gz0 < 0) *gz0 = 0;
	if (*gx1 >= wg_nx) *gx1 = wg_nx - 1;
	if (*gz1 >= wg_nz) *gz1 = wg_nz - 1;
}

static void wgOpNote(u64 t0)
{
	double ms = (svcGetSystemTick() - t0) / TICKS_PER_MS;
	wg_op_ms_sum += ms;
	if (ms > wg_op_ms_max)
		wg_op_ms_max = ms;
}

// Link one resident chunk's triangles into the grid.
static bool walkGridAddChunk(int c)
{
	if (!wg_live)
		return false;
	j3d_chunk* ch = &chunks[c];
	if (!ch->resident || !ch->verts || !ch->indices)
		return false;
	u64 t0 = svcGetSystemTick();
	for (u32 i = 0; i + 2 < ch->icount; i += 3)
	{
		const float* a = ch->verts[ch->indices[i]].position;
		const float* b = ch->verts[ch->indices[i + 1]].position;
		const float* d = ch->verts[ch->indices[i + 2]].position;
		int gx0, gx1, gz0, gz1;
		wgTriCells(a, b, d, &gx0, &gx1, &gz0, &gz1);
		for (int gz = gz0; gz <= gz1; gz++)
			for (int gx = gx0; gx <= gx1; gx++)
			{
				size_t cell = (size_t)gz * (size_t)wg_nx + (size_t)gx;
				int e = wgPoolAlloc();
				if (e < 0)
				{
					walkGridRemoveChunk(c); // roll back the
					                        // partial chunk
					wgOpNote(t0);
					return false;
				}
				wg_refs[e] = ((u32)c << 25) | (i / 3);
				wg_next[e] = wg_head[cell];
				wg_head[cell] = e;
				wg_ref_count++;
			}
		wg_tris++;
	}
	wg_adds++;
	wgOpNote(t0);
	return true;
}

// Unlink one chunk's triangles (called from chunkFreePayload
// while the chunk's verts/indices are still valid). The first
// tri touching a cell unlinks ALL of the chunk's entries in
// that cell; later tris find none -- total work is bounded by
// the chunk's own footprint, not the resident set's.
static void walkGridRemoveChunk(int c)
{
	if (!wg_live)
		return;
	j3d_chunk* ch = &chunks[c];
	if (!ch->verts || !ch->indices)
		return;
	u64 t0 = svcGetSystemTick();
	for (u32 i = 0; i + 2 < ch->icount; i += 3)
	{
		const float* a = ch->verts[ch->indices[i]].position;
		const float* b = ch->verts[ch->indices[i + 1]].position;
		const float* d = ch->verts[ch->indices[i + 2]].position;
		int gx0, gx1, gz0, gz1;
		wgTriCells(a, b, d, &gx0, &gx1, &gz0, &gz1);
		for (int gz = gz0; gz <= gz1; gz++)
			for (int gx = gx0; gx <= gx1; gx++)
			{
				size_t cell = (size_t)gz * (size_t)wg_nx + (size_t)gx;
				int* link = &wg_head[cell];
				while (*link >= 0)
				{
					if ((wg_refs[*link] >> 25) == (u32)c)
					{
						int dead = *link;
						*link = wg_next[dead];
						wg_next[dead] = wg_free_head;
						wg_free_head = dead;
						wg_ref_count--;
					}
					else
						link = &wg_next[*link];
				}
			}
		if (wg_tris)
			wg_tris--;
	}
	wg_removes++;
	wgOpNote(t0);
}

static void walkGridFree(void); // below; build's failure path

static bool walkGridBuild(void)
{
	// Extent over ALL chunks (slot AABBs when the vstream scan
	// ran -- they cover non-resident chunks too; otherwise the
	// resident set, which on the preload path is everything).
	float minx = 1e30f, maxx = -1e30f, minz = 1e30f, maxz = -1e30f;
	if (vs_slots)
	{
		for (int c = 0; c < num_chunks; c++)
		{
			if (vs_slots[c].bmin[0] < minx) minx = vs_slots[c].bmin[0];
			if (vs_slots[c].bmax[0] > maxx) maxx = vs_slots[c].bmax[0];
			if (vs_slots[c].bmin[2] < minz) minz = vs_slots[c].bmin[2];
			if (vs_slots[c].bmax[2] > maxz) maxz = vs_slots[c].bmax[2];
		}
	}
	else
	{
		for (int c = 0; c < num_chunks; c++)
		{
			j3d_chunk* ch = &chunks[c];
			if (!ch->resident || !ch->verts || !ch->indices)
				continue;
			for (u32 v = 0; v < ch->vcount; v++)
			{
				float x = ch->verts[v].position[0], z = ch->verts[v].position[2];
				if (x < minx) minx = x;
				if (x > maxx) maxx = x;
				if (z < minz) minz = z;
				if (z > maxz) maxz = z;
			}
		}
	}
	if (minx > maxx)
		return false;
	wg_gx0 = (int)floorf(minx / WG_CELL); wg_gz0 = (int)floorf(minz / WG_CELL);
	wg_nx = (int)floorf(maxx / WG_CELL) - wg_gx0 + 1;
	wg_nz = (int)floorf(maxz / WG_CELL) - wg_gz0 + 1;
	size_t ncells = (size_t)wg_nx * (size_t)wg_nz;
	wg_head = (int*)malloc(ncells * sizeof(int));
	if (!wg_head)
		return false;
	for (size_t i = 0; i < ncells; i++)
		wg_head[i] = -1;
	wg_tris = 0; wg_ref_count = 0;
	wg_live = true;
	for (int c = 0; c < num_chunks; c++)
		if (chunks[c].resident)
			if (!walkGridAddChunk(c))
			{
				walkGridFree();
				return false;
			}
	return true;
}

static void walkGridFree(void)
{
	free(wg_head); free(wg_refs); free(wg_next);
	wg_head = NULL; wg_refs = NULL; wg_next = NULL;
	wg_pool_cap = 0; wg_pool_n = 0; wg_free_head = -1;
	wg_live = false;
}

// Highest walkable surface at (x,z) at or below ref_y + STEP_UP.
// The exact rules the host gate simulates (design note SS4).
static bool walkSupport(float x, float z, float ref_y, float* out_y)
{
	if (!wg_live || !wg_head)
		return false;
	int gx = (int)floorf(x / WG_CELL) - wg_gx0;
	int gz = (int)floorf(z / WG_CELL) - wg_gz0;
	if (gx < 0 || gz < 0 || gx >= wg_nx || gz >= wg_nz)
		return false;
	size_t cell = (size_t)gz * (size_t)wg_nx + (size_t)gx;
	float best = 0.0f;
	bool found = false;
	// Build 32: the cell's refs are a linked list now (same set,
	// same pick -- the loop takes the max valid y, so order is
	// immaterial to the result).
	for (int e = wg_head[cell]; e >= 0; e = wg_next[e])
	{
		u32 ref = wg_refs[e];
		j3d_chunk* ch = &chunks[ref >> 25];
		u32 base = (ref & 0x1FFFFFFu) * 3;
		const float* A = ch->verts[ch->indices[base]].position;
		const float* B = ch->verts[ch->indices[base + 1]].position;
		const float* C = ch->verts[ch->indices[base + 2]].position;
		float ux = B[0] - A[0], uz = B[2] - A[2];
		float vx = C[0] - A[0], vz = C[2] - A[2];
		float ny = uz * vx - ux * vz;
		float uy = B[1] - A[1], vy = C[1] - A[1];
		float nx = uy * vz - uz * vy, nz = ux * vy - uy * vx;
		float L = sqrtf(nx * nx + ny * ny + nz * nz);
		if (L <= 0.0f || fabsf(ny) / L < WALK_SLOPE_NY)
			continue;
		float den = (B[2] - C[2]) * (A[0] - C[0]) + (C[0] - B[0]) * (A[2] - C[2]);
		if (fabsf(den) < 1e-12f)
			continue;
		float w1 = ((B[2] - C[2]) * (x - C[0]) + (C[0] - B[0]) * (z - C[2])) / den;
		float w2 = ((C[2] - A[2]) * (x - C[0]) + (A[0] - C[0]) * (z - C[2])) / den;
		float w3 = 1.0f - w1 - w2;
		if (w1 < -1e-6f || w2 < -1e-6f || w3 < -1e-6f)
			continue;
		float y = w1 * A[1] + w2 * B[1] + w3 * C[1];
		if (y > ref_y + WALK_STEP_UP)
			continue;
		if (!found || y > best)
		{
			best = y;
			found = true;
		}
	}
	if (found)
		*out_y = best;
	return found;
}

static void walkSetBank(int logical)
{
	int phys = walk_bank_phys[logical];
	int cur_phys = walk_bank_phys[walk_bank_cur];
	if (phys == cur_phys)
	{
		walk_bank_cur = logical;
		return;
	}
	clipSnapshot(walk_player, &walk_banks[cur_phys]);
	clipCommit(walk_player, &walk_banks[phys]);
	walk_bank_cur = logical;
	wk_bank_dist = 0.0f;
}

static const char* walkBankName(int logical)
{
	switch (logical)
	{
	case BANK_WALK: return "walk";
	case BANK_RUN: return "run";
	case BANK_AIR: return "air";
	default: return "stance";
	}
}

static void walkRespawn(const char* reason)
{
	char buf[192];
	snprintf(buf, sizeof(buf),
		"WALK RESPAWN reason=%s at=(%.1f,%.2f,%.1f) n=%llu\n",
		reason, wk_x, wk_y, wk_z, (unsigned long long)(wk_respawns + 1));
	logLine(buf);
	wk_respawns++;
	if (reason[0] == 'w')
		wk_respawn_water++;
	else
		wk_respawn_fall++;
	wk_x = wk_spawn_x; wk_y = wk_spawn_y; wk_z = wk_spawn_z;
	wk_vy = wk_vx = wk_vz = 0.0f;
	wk_grounded = true;
	walkSetBank(BANK_STANCE);
}

static void walkLoop_bottomUiArm(void)
{
	bottomUiSetState(BUI_INGAME);
	bottomUiSetStatus(cur_level_id[0] ? cur_level_id : "In game");
	bottomUiPresent();
}

static bool walkInit(void)
{
	// The player is the cast's Jak: the char playing
	// eichar-stance-loop (setupChars loads him from game-merc).
	walk_player = NULL;
	for (int i = 0; i < num_chars; i++)
	{
		Char* ch = &chars[i];
		if (ch->loaded && ch->anim_loaded && ch->attach < 0 &&
		    strcmp(ch->clip, "eichar-stance-loop") == 0)
		{
			walk_player = ch;
			break;
		}
	}
	if (!walk_player)
	{
		logLine("WALK INIT FAIL: no eichar-stance-loop char (walk is village1-only in v1)\n");
		return false;
	}
	// Banks via loadAnimFor + snapshot (the parse is reused
	// verbatim). The player starts holding his stance clip.
	for (int b = 0; b < NUM_BANKS; b++)
		memset(&walk_banks[b], 0, sizeof(walk_banks[b]));
	for (int b = 0; b < NUM_BANKS; b++)
		walk_bank_phys[b] = b;
	clipSnapshot(walk_player, &walk_banks[BANK_STANCE]);
	walk_player->anim_loaded = false;
	const char* art = "sdmc:/jak3ds/eichar-lod0.j3da";
	struct { int bank; const char* clip; } want[3] = {
		{ BANK_RUN, "eichar-run" }, { BANK_WALK, "eichar-walk" },
		{ BANK_AIR, "eichar-jump-loop" },
	};
	for (int w = 0; w < 3; w++)
	{
		if (loadAnimFor(walk_player, art, want[w].clip))
		{
			clipSnapshot(walk_player, &walk_banks[want[w].bank]);
			walk_player->anim_loaded = false;
			char buf[160];
			snprintf(buf, sizeof(buf), "WALK BANK %s clip=%s frames=%d fps=%.2f\n",
				walkBankName(want[w].bank), walk_banks[want[w].bank].clip,
				walk_banks[want[w].bank].frames,
				(double)walk_banks[want[w].bank].fps);
			logLine(buf);
		}
		else
		{
			char buf[160];
			snprintf(buf, sizeof(buf),
				"WALK BANK %s MISSING (%s) -- aliasing the run bank\n",
				walkBankName(want[w].bank), want[w].clip);
			logLine(buf);
			walk_bank_phys[want[w].bank] = BANK_RUN;
		}
	}
	if (!walk_banks[BANK_RUN].loaded)
	{
		clipCommit(walk_player, &walk_banks[BANK_STANCE]);
		logLine("WALK INIT FAIL: eichar-run did not load\n");
		return false;
	}
	clipCommit(walk_player, &walk_banks[BANK_STANCE]);
	walk_bank_cur = BANK_STANCE;

	if (!walkGridBuild())
	{
		logLine("WALK INIT FAIL: ground grid build (no resident geometry)\n");
		return false;
	}
	// Spawn: the south path (support probed on the flown bundle,
	// design note SS2); the fields-mid spot is the fallback.
	float sy;
	if (walkSupport(0.0f, -30.0f, 1e6f, &sy))
	{
		wk_spawn_x = 0.0f; wk_spawn_z = -30.0f; wk_spawn_y = sy;
	}
	else if (walkSupport(25.0f, -50.0f, 1e6f, &sy))
	{
		wk_spawn_x = 25.0f; wk_spawn_z = -50.0f; wk_spawn_y = sy;
	}
	else
	{
		logLine("WALK INIT FAIL: no support at either spawn candidate\n");
		return false;
	}
	wk_x = wk_spawn_x; wk_y = wk_spawn_y; wk_z = wk_spawn_z;
	wk_yaw = 0.0f; // facing +Z: the village from the south path
	wk_cam_yaw = 0.0f; wk_cam_pitch = 0.30f; wk_cam_idle = 0.0f;
	wk_vy = wk_vx = wk_vz = 0.0f;
	wk_grounded = true;
	wk_bank_dist = 0.0f; wk_air_time = 0.0f;
	wk_dist_total = 0.0; wk_air_total = 0.0;
	wk_respawns = wk_respawn_water = wk_respawn_fall = 0;
	wk_blocked = 0; wk_jumps = 0;
	wk_support_now = wk_spawn_y;
	walk_player->t_override_on = false;
	walk_player->pos3[0] = wk_x;
	walk_player->pos3[1] = wk_y + WALK_FEET_OFF;
	walk_player->pos3[2] = wk_z;
	walk_player->yaw = wk_yaw;

	// C-stick (right stick): the IRRST analog path. Init once per
	// app session; the entry line + the first non-zero read are
	// the hardware proof the nub is being read (design note SS3).
	bool n3ds = false;
	APT_CheckNew3DS(&n3ds);
	if (!walk_irrst_live)
	{
		Result r = irrstInit();
		walk_irrst_live = (r == 0);
		char buf[160];
		snprintf(buf, sizeof(buf), "WALK CSTICK irrstInit=0x%08lX live=%d n3ds=%d\n",
			(unsigned long)r, walk_irrst_live ? 1 : 0, n3ds ? 1 : 0);
		logLine(buf);
	}
	else
	{
		char buf[128];
		snprintf(buf, sizeof(buf), "WALK CSTICK irrstInit=skip(live) n3ds=%d\n",
			n3ds ? 1 : 0);
		logLine(buf);
	}
	{
		char buf[256];
	walkLoop_bottomUiArm();
		snprintf(buf, sizeof(buf),
			"WALK ENTER level=village1 spawn=(%.1f,%.2f,%.1f) grid_tris=%lu grid_refs=%lu grid_cells=%dx%d banks stance=%d walk=%d run=%d air=%d frames\n",
			wk_spawn_x, wk_spawn_y, wk_spawn_z,
			(unsigned long)wg_tris, (unsigned long)wg_ref_count,
			wg_nx, wg_nz,
			walk_banks[BANK_STANCE].frames, walk_banks[BANK_WALK].frames,
			walk_banks[BANK_RUN].frames, walk_banks[BANK_AIR].frames);
		logLine(buf);
	}
	return true;
}

static void walkTeardown(void)
{
	if (walk_player)
	{
		// Leave the player holding a valid bank for unloadLevel;
		// every bank's own pointers are freed exactly once here.
		for (int b = 0; b < NUM_BANKS; b++)
			clipFree(&walk_banks[b]);
		walk_player->t_override_on = false;
		walk_player = NULL;
	}
	walkGridFree();
}

static float walkWrapPi(float a)
{
	while (a > (float)M_PI) a -= 2.0f * (float)M_PI;
	while (a < -(float)M_PI) a += 2.0f * (float)M_PI;
	return a;
}

// One frame of walk: input -> bank/phase -> physics -> camera ->
// player writeback -> 1 Hz position trace. dt is the PREVIOUS
// frame's duration (the flight loop's sampling convention), clamped.
static void walkUpdate(float dt, u32 kDown, u32 kHeld)
{
	if (dt < 0.0f) dt = 0.0f;
	if (dt > 0.05f) dt = 0.05f;

	// --- left stick: circle pad = movement
	circlePosition cp = { 0, 0 };
	hidCircleRead(&cp);
	float mag_raw = sqrtf((float)cp.dx * cp.dx + (float)cp.dy * cp.dy);
	float mag = 0.0f;
	if (mag_raw > WALK_PAD_DEAD)
		mag = (mag_raw - WALK_PAD_DEAD) / (156.0f - WALK_PAD_DEAD);
	if (mag > 1.0f) mag = 1.0f;
	bool stick = mag > 0.001f;
	float in_x = 0.0f, in_y = 0.0f;
	if (stick && mag_raw > 0.0f)
	{
		in_x = (float)cp.dx / mag_raw;
		in_y = (float)cp.dy / mag_raw;
	}

	// --- right stick: the C-stick nub via IRRST = camera orbit.
	// Deadzone + signed-square curve (design note SS3): the nub is
	// a pressure stick with a small throw and resting jitter.
	bool cam_input = false;
	if (walk_irrst_live)
	{
		circlePosition cs = { 0, 0 };
		irrstCstickRead(&cs);
		float cmag = sqrtf((float)cs.dx * cs.dx + (float)cs.dy * cs.dy);
		if (cmag > WALK_CSTICK_DEAD)
		{
			if (!walk_cstick_seen)
			{
				walk_cstick_seen = true;
				char buf[128];
				snprintf(buf, sizeof(buf), "WALK CSTICK first=(%d,%d)\n",
					cs.dx, cs.dy);
				logLine(buf);
			}
			float n = (cmag - WALK_CSTICK_DEAD) / (156.0f - WALK_CSTICK_DEAD);
			if (n > 1.0f) n = 1.0f;
			float curved = n * n;
			wk_cam_yaw -= (float)cs.dx / cmag * curved *
				WALK_CSTICK_YAW_RATE * dt;
			wk_cam_pitch += (float)cs.dy / cmag * curved *
				WALK_CSTICK_PITCH_RATE * dt;
			cam_input = true;
		}
	}
	// --- L/R fallback orbit (Old 3DS has no nub)
	if (kHeld & KEY_L) { wk_cam_yaw += WALK_LR_RATE * dt; cam_input = true; }
	if (kHeld & KEY_R) { wk_cam_yaw -= WALK_LR_RATE * dt; cam_input = true; }
	if (wk_cam_pitch < -0.17f) wk_cam_pitch = -0.17f;
	if (wk_cam_pitch > 0.96f) wk_cam_pitch = 0.96f;
	wk_cam_yaw = walkWrapPi(wk_cam_yaw);

	// Camera-relative move direction (the engine's own frustum
	// convention: right = cross(fwd, +Y); WALK_RIGHT_SIGN is the
	// one-line flip if hardware shows it mirrored).
	float cf_x = sinf(wk_cam_yaw), cf_z = cosf(wk_cam_yaw);
	float move_x = 0.0f, move_z = 0.0f;
	if (stick)
	{
		float rx = -cf_z * WALK_RIGHT_SIGN, rz = cf_x * WALK_RIGHT_SIGN;
		move_x = cf_x * in_y + rx * in_x;
		move_z = cf_z * in_y + rz * in_x;
		float ml = sqrtf(move_x * move_x + move_z * move_z);
		if (ml > 0.0f) { move_x /= ml; move_z /= ml; }
	}
	// Speed by tilt band; the bank follows the band.
	float speed = 0.0f;
	if (stick)
	{
		if (mag < WALK_RUN_TILT)
			speed = (mag / WALK_RUN_TILT) * WALK_WALK_SPEED;
		else
			speed = WALK_WALK_SPEED + (mag - WALK_RUN_TILT) /
				(1.0f - WALK_RUN_TILT) * (WALK_RUN_SPEED - WALK_WALK_SPEED);
	}

	if (wk_grounded)
	{
		// Turn toward the move direction, move along the facing.
		if (stick)
		{
			float want = atan2f(move_x, move_z);
			float dyaw = walkWrapPi(want - wk_yaw);
			float turn = 12.0f * dt;
			if (dyaw > turn) dyaw = turn;
			if (dyaw < -turn) dyaw = -turn;
			wk_yaw = walkWrapPi(wk_yaw + dyaw);
		}
		// Jump (A): leave the ground with the arc.
		if (kDown & KEY_A)
		{
			wk_grounded = false;
			wk_vy = WALK_JUMP_VEL;
			wk_vx = sinf(wk_yaw) * speed;
			wk_vz = cosf(wk_yaw) * speed;
			wk_air_time = 0.0f;
			wk_jumps++;
			walkSetBank(BANK_AIR);
		}
		else if (stick && dt > 0.0f)
		{
			// Grounded step: full, then X-only, then Z-only
			// (wall slide). A step lands only on support within
			// [y-SNAP, y+STEP_UP]; a grounded player NEVER
			// leaves support (design note SS4) -- a hole (a
			// building footprint) blocks like the wall it is.
			float step = speed * dt;
			float dx = sinf(wk_yaw) * step, dz = cosf(wk_yaw) * step;
			float s, moved = 0.0f;
			if (walkSupport(wk_x + dx, wk_z + dz, wk_y, &s) &&
			    s >= wk_y - WALK_SNAP)
			{
				wk_x += dx; wk_z += dz; wk_y = s; moved = step;
			}
			else if (dx != 0.0f && walkSupport(wk_x + dx, wk_z, wk_y, &s) &&
				 s >= wk_y - WALK_SNAP)
			{
				wk_x += dx; wk_y = s; moved = fabsf(dx);
			}
			else if (dz != 0.0f && walkSupport(wk_x, wk_z + dz, wk_y, &s) &&
				 s >= wk_y - WALK_SNAP)
			{
				wk_z += dz; wk_y = s; moved = fabsf(dz);
			}
			else
				wk_blocked++;
			wk_bank_dist += moved;
			wk_dist_total += moved;
			walkSetBank(moved > 0.0f ?
				(mag >= WALK_RUN_TILT ? BANK_RUN : BANK_WALK) :
				BANK_STANCE);
		}
		else
			walkSetBank(BANK_STANCE);
	}
	else
	{
		// Airborne: gravity arc, takeoff momentum, half-authority
		// stick steering of the velocity heading.
		wk_air_time += dt;
		wk_air_total += dt;
		if (stick)
		{
			float want = atan2f(move_x, move_z);
			float cur = atan2f(wk_vx, wk_vz);
			float d = walkWrapPi(want - cur);
			float turn = 3.0f * dt;
			if (d > turn) d = turn;
			if (d < -turn) d = -turn;
			float na = cur + d;
			float spd = sqrtf(wk_vx * wk_vx + wk_vz * wk_vz);
			wk_vx = sinf(na) * spd;
			wk_vz = cosf(na) * spd;
			wk_yaw = walkWrapPi(wk_yaw +
				walkWrapPi(want - wk_yaw) * (dt > 0.0f ? 0.2f : 0.0f));
		}
		float prev_x = wk_x, prev_y = wk_y, prev_z = wk_z;
		wk_vy += WALK_GRAV * dt;
		wk_x += wk_vx * dt;
		wk_z += wk_vz * dt;
		wk_y += wk_vy * dt;
		wk_dist_total += sqrtf(wk_vx * wk_vx + wk_vz * wk_vz) * dt;
		if (wk_vy <= 0.0f)
		{
			// Build 30: SWEPT landing. B29's rule tested only
			// the endpoint: support queried with the post-step
			// height as reference, land iff the feet are
			// already at it. The B29 hardware trace shows the
			// gap (verdict, Build 29 section): an airborne
			// descent at the west channel crossed the
			// sampler's own reported support (-0.32) without
			// landing and fell to the -40.12 respawn -- the
			// grounded rule was never breached (g=0
			// throughout), only the landing test missed the
			// crossing. The swept rule: while descending, a
			// surface is landable iff it lies inside this
			// frame's vertical travel -- at or below the
			// frame-start feet (+ the endpoint test's 0.02
			// tolerance) and at or below the endpoint feet
			// the same way. Candidates are the support under
			// the endpoint XZ and under the frame-start XZ
			// (XZ drift can carry the feet off a narrow patch
			// mid-frame), both queried with the frame-START
			// height as the reference, so a surface crossed
			// this frame is visible to the query even when it
			// sits above the endpoint query's ceiling. The
			// endpoint test still runs and still lands
			// everything it landed in B29 (stacked-surface
			// falls included); the swept candidates only add
			// the crossings it misses. WALK land logs every
			// landing with the crossing delta (support minus
			// the pre-snap endpoint height: how far past the
			// surface the frame had carried the feet) and
			// which test caught it, so a hardware log proves
			// the fix fired.
			float s_land = 0.0f;
			bool land = false;
			const char* via = "";
			float se = 0.0f;
			bool endpoint = walkSupport(wk_x, wk_z,
				wk_y + WALK_SNAP, &se) && wk_y <= se + 0.02f;
			float sc = 0.0f;
			if (walkSupport(wk_x, wk_z, prev_y + WALK_SNAP, &sc) &&
			    sc <= prev_y + 0.02f && wk_y <= sc + 0.02f)
			{
				land = true; s_land = sc;
				via = endpoint ? "endpoint" : "swept";
			}
			if (!land && (prev_x != wk_x || prev_z != wk_z) &&
			    walkSupport(prev_x, prev_z, prev_y + WALK_SNAP, &sc) &&
			    sc <= prev_y + 0.02f && wk_y <= sc + 0.02f)
			{
				land = true; s_land = sc;
				via = "swept-xz";
			}
			if (!land && endpoint)
			{
				land = true; s_land = se;
				via = "endpoint";
			}
			if (land)
			{
				char lbuf[192];
				snprintf(lbuf, sizeof(lbuf),
					"WALK land sup=%.2f yprev=%.2f yend=%.2f cross=%.2f via=%s at=(%.1f,%.1f)\n",
					(double)s_land, (double)prev_y, (double)wk_y,
					(double)(s_land - wk_y), via, wk_x, wk_z);
				logLine(lbuf);
				wk_y = s_land;
				wk_grounded = true;
				wk_vy = wk_vx = wk_vz = 0.0f;
				walkSetBank(BANK_STANCE);
			}
		}
	}
	// Hazards at the resulting position (design note SS4).
	{
		float s;
		if (walkSupport(wk_x, wk_z, wk_y, &s))
		{
			wk_support_now = s;
			if (s < WALK_SEA_Y - 1.0f && wk_y <= WALK_SEA_Y - 0.9f)
				walkRespawn("water");
		}
		if (wk_y < WALK_KILL_Y)
			walkRespawn("fall");
	}

	// Clip phase: run/walk lock to DISTANCE via the per-char
	// t_override (compose computes fmod(t*fps, frames)); the air
	// bank rides air time; stance rides the flight t (override off).
	if (!wk_grounded)
	{
		walk_player->t_override_on = true;
		walk_player->t_override = wk_air_time;
	}
	else if (walk_bank_cur == BANK_RUN || walk_bank_cur == BANK_WALK)
	{
		float cyc = walk_bank_cur == BANK_RUN ?
			WALK_RUN_CYCLE_DIST : WALK_WALK_CYCLE_DIST;
		float phase_frames = (wk_bank_dist / cyc) *
			(float)walk_player->frames;
		walk_player->t_override_on = true;
		walk_player->t_override = walk_player->fps > 0.0f ?
			phase_frames / walk_player->fps : 0.0f;
	}
	else
		walk_player->t_override_on = false;

	// Player writeback: origin = feet + the measured offset.
	walk_player->pos3[0] = wk_x;
	walk_player->pos3[1] = wk_y + WALK_FEET_OFF;
	walk_player->pos3[2] = wk_z;
	walk_player->yaw = wk_yaw;

	// Follow camera: idle recentre behind the player while moving,
	// then resolve eye/target (ground-clamped) for sceneRender.
	if (cam_input)
		wk_cam_idle = 0.0f;
	else
		wk_cam_idle += dt;
	if (wk_cam_idle > 2.5f && wk_grounded && stick)
	{
		float d = walkWrapPi(wk_yaw - wk_cam_yaw);
		float ease = 0.8f * dt;
		if (d > ease) d = ease;
		if (d < -ease) d = -ease;
		wk_cam_yaw = walkWrapPi(wk_cam_yaw + d);
	}
	float tx = wk_x, ty = wk_y + 1.5f, tz = wk_z;
	float horiz = WALK_CAM_DIST * cosf(wk_cam_pitch);
	float ex = tx - cf_x * horiz;
	float ez = tz - cf_z * horiz;
	float ey = ty + WALK_CAM_DIST * sinf(wk_cam_pitch);
	float gs;
	if (walkSupport(ex, ez, wk_y + 6.0f, &gs) && ey < gs + 0.4f)
		ey = gs + 0.4f;
	walk_eye[0] = ex; walk_eye[1] = ey; walk_eye[2] = ez;
	walk_tgt[0] = tx; walk_tgt[1] = ty; walk_tgt[2] = tz;

	// 1 Hz position trace: the streaming proof's ideal input (a
	// real movement trace to replay demand against).
	static float pos_acc = 0.0f;
	pos_acc += dt;
	if (pos_acc >= 1.0f)
	{
		pos_acc = 0.0f;
		char buf[256];
		snprintf(buf, sizeof(buf),
			"WALK pos=(%.1f,%.2f,%.1f) yaw=%.2f camyaw=%.2f pitch=%.2f g=%d bank=%s sup=%.2f resp=%llu blk=%llu dist=%.1f\n",
			wk_x, wk_y, wk_z, (double)wk_yaw, (double)wk_cam_yaw,
			(double)wk_cam_pitch, wk_grounded ? 1 : 0,
			walkBankName(walk_bank_cur), (double)wk_support_now,
			(unsigned long long)wk_respawns,
			(unsigned long long)wk_blocked, wk_dist_total);
		logLine(buf);
	}
}

// The walk loop: flightLoop's frame scaffolding (window service,
// render, cmdbuf gauge, STAT cadence) with walkUpdate in place of
// the bench clock. bench_seconds never ends a walk.
static void walkLoop(void)
{
	g_runmode = "walk";
	stat_frames = 0; stat_sum_ms = 0.0; stat_max_ms = 0.0;
	win_frames = 0; win_sum_ms = 0.0; win_max_ms = 0.0;
	cmdbuf_frame_words = 0; cmdbuf_hw_window = 0; cmdbuf_hw_run = 0;
	cmdbuf_seg_max = 0; cmdbuf_splits = 0;
	cull_stat_frames = 0; cull_stat_tris = 0; cull_stat_draws = 0;
	cam_phase = 1;
	if (!walkInit())
	{
		if (logFile)
			fflush(logFile);
		walkTeardown();
		g_runmode = "fly";
		return;
	}
	walk_active = true;
	probeVisitBegin(); // Build 31: the probe arms in walk too
	u64 prevTick = svcGetSystemTick();
	float t = 0.0f;
	float dt_prev = 0.0f;
	while (aptMainLoop())
	{
		hidScanInput();
		if (walk_irrst_live)
			irrstScanInput();
		u32 kDown = hidKeysDown();
		if (kDown & KEY_START)
			break;
		if (kDown & KEY_Y) // Build 31: the texmip A/B, in-session
		{
			texmipApply(!texmip_clamp);
			logFlush();
		}
		u32 kHeld = hidKeysHeld();
		walkUpdate(dt_prev, kDown, kHeld);
		if (cfg_window_active)
			geoWindowUpdate(t);
		// Build 31: village streaming + LOD services, aimed
		// at the player. Build 32: the ground grid is
		// incremental now -- installs link their chunk in
		// (vsServiceFrame), frees unlink it (chunkFreePayload);
		// the B31 full-resident GRIDREBUILD (49 rebuilds,
		// 65.2 s of the B31 walk, ~+6.0 ms/frame -- LOD's
		// whole frame win) is gone. Also publish the camera
		// view direction for the install ordering.
		{
			float vdx = walk_tgt[0] - walk_eye[0];
			float vdz = walk_tgt[2] - walk_eye[2];
			float vl = sqrtf(vdx * vdx + vdz * vdz);
			if (vl > 0.1f)
			{
				vs_view_dx = vdx / vl;
				vs_view_dz = vdz / vl;
			}
		}
		if (vstream_on)
			vsServiceFrame(wk_x, wk_z);
		lodServiceFrame(wk_x, wk_z);
		bool probe_show = probeFramePre(kDown, KEY_B);
		C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
		C3D_RenderTargetClear(boot_target, C3D_CLEAR_ALL, CLEAR_COLOR, 0);
		C3D_FrameDrawOn(boot_target);
		sceneRender(cfg_draws, t);
		if (probe_show)
		{
			if (!probe_announced)
			{
				probe_announced = true;
				logLine("TEXPROBE showing: panels over the scene -- photo now (B dismisses; the visit runs both texmip arms itself)\n");
				logFlush();
				probePrintMap();
			}
			probeDrawOverlay();
		}
		cmdbufFrameDone();
		C3D_FrameEnd(0);
		if (probe_show)
			probeFramePost();
		u64 nowTick = svcGetSystemTick();
		double ms = (nowTick - prevTick) / TICKS_PER_MS;
		prevTick = nowTick;
		dt_prev = (float)(ms / 1000.0);
		stat_frames++; stat_sum_ms += ms; if (ms > stat_max_ms) stat_max_ms = ms;
		win_frames++; win_sum_ms += ms; if (ms > win_max_ms) win_max_ms = ms;
		t += (float)(ms / 1000.0);
		if (win_frames >= 30)
			printStats(cfg_draws, false);
	}
	printStats(cfg_draws, true);
	{
		char buf[384];
		snprintf(buf, sizeof(buf),
			"WALK FINAL dist=%.1f respawns=%llu (water=%llu fall=%llu) blocked=%llu jumps=%llu air=%.1fs frames=%llu grid_adds=%llu grid_removes=%llu grid_ms_sum=%.1f grid_ms_max=%.2f grid_refs=%lu\n",
			wk_dist_total, (unsigned long long)wk_respawns,
			(unsigned long long)wk_respawn_water,
			(unsigned long long)wk_respawn_fall,
			(unsigned long long)wk_blocked,
			(unsigned long long)wk_jumps, wk_air_total,
			(unsigned long long)stat_frames,
			(unsigned long long)wg_adds,
			(unsigned long long)wg_removes,
			wg_op_ms_sum, wg_op_ms_max,
			(unsigned long)wg_ref_count);
		logLine(buf);
		if (logFile)
			fflush(logFile);
	}
	walk_active = false;
	walkTeardown();
	g_runmode = "fly";
}

// One flight (the pre-Build 17 main loop, unchanged): bench_seconds
// or START ends the flight and returns to the selector.
static void flightLoop(void)
{
	int draws = cfg_draws;
	stat_frames = 0; stat_sum_ms = 0.0; stat_max_ms = 0.0;
	win_frames = 0; win_sum_ms = 0.0; win_max_ms = 0.0;
	// Build 25: the cmdbuf gauge is per-flight, like the rest.
	cmdbuf_frame_words = 0; cmdbuf_hw_window = 0; cmdbuf_hw_run = 0;
	cmdbuf_seg_max = 0; cmdbuf_splits = 0;
	cull_stat_frames = 0; cull_stat_tris = 0; cull_stat_draws = 0; // Build 18
	cam_phase = 1;

	u64 prevTick = svcGetSystemTick();
	u64 startTick = prevTick;
	float t = 0.0f;
	int prev_phase = 1;
	int frame_no = 0; // Build 22 (I-5): flight-local frame index
	u64 spike_prev_mretry = 0; // Build 24: SPIKE discriminator state
	// Build 26: SPIKE phase attribution. ph_prev_stats_ms /
	// ph_prev_spikewrite_ms are the PREVIOUS iteration's tail
	// costs (printStats, and the SPIKE line's own write+flush):
	// the frame interval is sampled right after FrameEnd, so
	// everything the loop does after the sample is charged to
	// the NEXT frame -- the tags report them as prev-phase
	// costs on the frame that actually paid them.
	double ph_prev_stats_ms = 0.0;
	int ph_prev_stats_fired = 0;
	double ph_prev_spikewrite_ms = 0.0;
	// Build 31: TEXPROBE arms per visit, on any level (the
	// probe section owns the window + the dual texmip arms).
	probeVisitBegin();

	while (aptMainLoop())
	{
		hidScanInput();
		u32 kDown = hidKeysDown();
		if (kDown & KEY_START)
			break;
		if (kDown & KEY_Y) // Build 31: the texmip A/B, in-session
		{
			texmipApply(!texmip_clamp);
			logFlush();
		}
		if (real_mode)
		{
			if (kDown & KEY_DUP)   { cfg_repeat++; if (cfg_repeat > 40) cfg_repeat = 40; }
			if (kDown & KEY_DDOWN) { cfg_repeat--; if (cfg_repeat < 1) cfg_repeat = 1; }
		}
		else
		{
			if (kDown & KEY_DUP)   { draws += 50; if (draws > MAX_BATCHES) draws = MAX_BATCHES; }
			if (kDown & KEY_DDOWN) { draws -= 50; if (draws < 1) draws = 1; }
		}

		// Build 31: TEXPROBE overlay window (any level; the
		// probe section owns arms/timing; A dismisses).
		bool probe_show = probeFramePre(kDown, KEY_A);

		// Build 22 (I-5): first-frame brackets on frames 0,1,2,5,10
		// -- flushed logLines around FrameBegin / sceneRender /
		// FrameEnd, plus the texcache miss-retry counters, so a
		// first-frame hang names the exact call it died in and the
		// miss-storm question is answered by fbinds/mretry (the
		// citadel discriminator, build22-citadel-audit.md SS3).
		// These frames only; the flight's buffered discipline is
		// otherwise untouched.
		bool bracket = (frame_no == 0 || frame_no == 1 || frame_no == 2 ||
			frame_no == 5 || frame_no == 10);
		if (bracket)
		{
			char fbuf[128];
			snprintf(fbuf, sizeof(fbuf), "FRAME%d begin mretry=%llu fbinds=%llu\n",
				frame_no, (unsigned long long)texcache_miss_retries(),
				(unsigned long long)texcache_fail_binds());
			logLine(fbuf);
			logFlush();
		}
		u64 ph_t0 = svcGetSystemTick(); // Build 26: phase timer
		if (cfg_window_active)
			geoWindowUpdate(t); // residency lane: mark/evict/install
			                    // (<=256 KiB) before this frame renders
		// Build 31: village streaming + LOD services ride the
		// same pre-frame slot, aimed at last frame's eye.
		// Build 32: publish the view direction (eye -> level
		// centre) for the install service's ordering, and pump
		// citadel's sliced LOD swap installs.
		if (cam_eye_valid)
		{
			float vdx = cfg_cam_cx - cam_eye_x;
			float vdz = cfg_cam_cz - cam_eye_z;
			float vl = sqrtf(vdx * vdx + vdz * vdz);
			if (vl > 1.0f)
			{
				vs_view_dx = vdx / vl;
				vs_view_dz = vdz / vl;
			}
		}
		if (vstream_on)
			vsServiceFrame(cam_eye_valid ? cam_eye_x : 11.0f,
				cam_eye_valid ? cam_eye_z : 21.0f);
		lodServiceFrame(cam_eye_valid ? cam_eye_x : 11.0f,
			cam_eye_valid ? cam_eye_z : 21.0f);
		lodPreloadServiceFrame();
		double ph_win_ms = (svcGetSystemTick() - ph_t0) / TICKS_PER_MS;
		u64 ph_t1 = svcGetSystemTick();
		JakWitnessStamp(JAK_WP_FRAME_BEGIN); // Build 69 (Witness): frame population
		JakWitnessStamp(JAK_WP_FENCE_IN);
		C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
		JakWitnessStamp(JAK_WP_BEGINFRAME);
		JakWitnessStamp(JAK_WP_FENCE_OUT);
			C3D_RenderTargetClear(boot_target, C3D_CLEAR_ALL, CLEAR_COLOR, 0);
			C3D_FrameDrawOn(boot_target);
			JakWitnessStamp(JAK_WP_RENDER_START);
			JakWitnessStamp(JAK_WP_SUBMIT);
			sceneRender(draws, t);
			JakWitnessStamp(JAK_WP_RENDER_END);
			if (probe_show)
			{
				// TEXPROBE panels over the scene, inside the
				// flight's own frame (B26's placement).
				if (!probe_announced)
				{
					probe_announced = true;
					logLine("TEXPROBE showing: panels over the scene -- photo now (A dismisses; the visit runs both texmip arms itself)\n");
					logFlush();
					probePrintMap();
				}
				probeDrawOverlay();
			}
			cmdbufFrameDone(); // Build 25: fold this frame's command
			                   // production into the gauge
		if (bracket)
		{
			char fbuf[128];
			snprintf(fbuf, sizeof(fbuf), "FRAME%d rendered mretry=%llu fbinds=%llu\n",
				frame_no, (unsigned long long)texcache_miss_retries(),
				(unsigned long long)texcache_fail_binds());
			logLine(fbuf);
			logFlush();
		}
		JakWitnessStamp(JAK_WP_SWAP_CALL); // Build 69 (Witness)
		C3D_FrameEnd(0);
		JakWitnessStamp(JAK_WP_ENDFRAME);
		JakWitnessStamp(JAK_WP_SWAP_RET);
		// Build 31 (SELFLOG layer c, per arm): sample the
		// presented framebuffer once each arm has settled.
		if (probe_show)
			probeFramePost();
		double ph_render_ms = (svcGetSystemTick() - ph_t1) / TICKS_PER_MS;
		if (bracket)
		{
			char fbuf[128];
			snprintf(fbuf, sizeof(fbuf), "FRAME%d end mretry=%llu fbinds=%llu\n",
				frame_no, (unsigned long long)texcache_miss_retries(),
				(unsigned long long)texcache_fail_binds());
			logLine(fbuf);
			logFlush();
		}
		frame_no++;

		// One loop iteration = one distinct presented frame. Frame time
		// is measured across the whole iteration (submit + sync/present).
		u64 now = svcGetSystemTick();
		double ms = (now - prevTick) / TICKS_PER_MS;
		prevTick = now;
		t += (float)(ms / 1000.0);

		stat_frames++; stat_sum_ms += ms; if (ms > stat_max_ms) stat_max_ms = ms;
		win_frames++;  win_sum_ms += ms;  if (ms > win_max_ms)  win_max_ms = ms;

		// Build 24 SPIKE discriminator: B23's flight carried one
		// 826.40 ms frame (~frame 480) and the log could not say
		// what the window was doing on it (install_max, 59 ms,
		// was set during the drain). Any frame over 100 ms now
		// logs, flushed, what the window service did on THIS
		// frame -- installs completed, evictions, bytes, cell-
		// partition time, slot states -- plus the texcache
		// miss-retry delta, so the next spike names its owner
		// (or acquits the window entirely).
		// Build 26 phase tags: B25's spikes sit on an exact
		// 420-frame grid and its three largest carry ZERO
		// window activity -- the window fields above acquit
		// the window but nothing named the real owner. The
		// line now also carries the frame's phase split:
		// ph_win (geoWindowUpdate), ph_render (FrameBegin..
		// FrameEnd incl. the SYNCDRAW present wait),
		// ph_stats_prev + stats_fired (the PREVIOUS frame's
		// printStats cost -- sampled after this frame's
		// interval opened, so it is charged here), ph_spike-
		// write_prev (the previous SPIKE line's own write +
		// fflush, same charging), logbuf_pos (the log stdio
		// buffer's fill position, bytes mod 32768 -- a spike
		// whose stats_prev is large AND whose logbuf_pos
		// just rolled over is a stdio flush to SD, named),
		// and ph_tail (the unaccounted remainder: input scan,
		// bracket/SHOT log lines, loop bookkeeping).
		if (ms > 100.0 && cfg_window_active && win_tiles)
		{
			double ph_tail = ms - ph_win_ms - ph_render_ms -
				ph_prev_stats_ms - ph_prev_spikewrite_ms;
			if (ph_tail < 0.0)
				ph_tail = 0.0;
			// Consume the banked spike-write cost: it is
			// reported on exactly one line (this one); this
			// line's own write cost re-banks below.
			ph_prev_spikewrite_ms = 0.0;
			u64 sw_t0 = svcGetSystemTick();
			char sbuf[640];
			snprintf(sbuf, sizeof(sbuf),
				"SPIKE frame=%d ms=%.2f win_loads=%llu win_evicts=%llu win_install_bytes=%llu cell_ms=%.2f slots=%d/%d:%d/%d resident=%lu KiB geomiss_tiles=%llu tex_mretry_delta=%llu ph_win=%.2f ph_render=%.2f ph_stats_prev=%.2f stats_fired=%d ph_spikewrite_prev=%.2f logbuf_pos=%lu ph_tail=%.2f\n",
				frame_no - 1, ms,
				(unsigned long long)win_frame_loads,
				(unsigned long long)win_frame_evicts,
				(unsigned long long)win_frame_install_bytes,
				win_frame_cell_ms,
				win_slot_state[0], win_slot_tile[0],
				win_slot_state[1], win_slot_tile[1],
				(unsigned long)(win_resident_bytes / 1024),
				(unsigned long long)win_geomiss_tiles,
				(unsigned long long)(texcache_miss_retries() -
					spike_prev_mretry),
				ph_win_ms, ph_render_ms,
				ph_prev_stats_ms, ph_prev_stats_fired,
				ph_prev_spikewrite_ms,
				(unsigned long)(log_bytes_total % 32768),
				ph_tail);
			logLine(sbuf);
			logFlush();
			ph_prev_spikewrite_ms =
				(svcGetSystemTick() - sw_t0) / TICKS_PER_MS;
		}
		spike_prev_mretry = texcache_miss_retries();

		if (cam_phase != prev_phase)
		{
			char sbuf[96];
			snprintf(sbuf, sizeof(sbuf), "SHOT %s begins (camera blended over 2.5 s)\n",
				SHOT_NAMES[cam_phase - 1]);
			logLine(sbuf);
			prev_phase = cam_phase;
		}

		if (win_frames >= 30)
		{
			// Build 26: timed for the SPIKE phase tags -- the
			// cost lands in the NEXT frame's interval, so it
			// is banked into ph_prev_stats_* for that frame's
			// SPIKE line to report.
			u64 ps_t0 = svcGetSystemTick();
			printStats(draws, false);
			ph_prev_stats_ms = (svcGetSystemTick() - ps_t0) / TICKS_PER_MS;
			ph_prev_stats_fired = 1;
			if (probe_show)
				probePrintMap(); // printStats owns the console;
				                 // re-print the panel map
		}
		else
		{
			ph_prev_stats_ms = 0.0;
			ph_prev_stats_fired = 0;
		}

		if (cfg_bench_seconds > 0 &&
		    (now - startTick) / TICKS_PER_MS >= (double)cfg_bench_seconds * 1000.0)
			break;
	}

	printStats(draws, true);
}

// The selector: bottom screen lists the levels found on the card,
// top screen shows the (idle, pulsing) bar panel so neither screen
// is ever black. D-Pad moves, A loads, START exits the app.
// Returns a LEVELS index, SEL_SYNTHETIC, or -1 for exit.
static int runSelector(const bool* avail, int n_avail)
{
	/* Build 54: real game boot first. B45 menu look unchanged.
	   Walk / flights / PROPER stay as debug only. */
	int entries[NUM_LEVELS + 4];
	const char* labels[NUM_LEVELS + 4];
	static char label_buf[NUM_LEVELS + 4][40];
	int n_entries = 0;
	entries[n_entries] = SEL_BOOT;
	labels[n_entries] = "Start game";
	n_entries++;
	if (avail[0])
	{
		entries[n_entries] = SEL_WALK_BASE + 0;
		snprintf(label_buf[n_entries], sizeof(label_buf[0]), "%s Walk (debug)", LEVELS[0].title);
		labels[n_entries] = label_buf[n_entries];
		n_entries++;
	}
	for (int i = 0; i < NUM_LEVELS; i++)
		if (avail[i])
		{
			entries[n_entries] = i;
			snprintf(label_buf[n_entries], sizeof(label_buf[0]), "%s (debug)", LEVELS[i].title);
			labels[n_entries] = label_buf[n_entries];
			n_entries++;
		}
	entries[n_entries] = SEL_SYNTHETIC;
	labels[n_entries] = "Synthetic (debug)";
	n_entries++;
	entries[n_entries] = SEL_PROPER;
	labels[n_entries] = "PROPER proof (debug)";
	n_entries++;

	int sel = 0;
	bool redraw = true;
	u64 sel_start = svcGetSystemTick();
	bottomUiSetHeadline("SELECT", "Jak and Daxter",
		"A starts the game   START exits");
	bottomUiSetStatus("Title");
	while (aptMainLoop())
	{
		hidScanInput();
		u32 kDown = hidKeysDown();
		if (kDown & KEY_START)
			return -1;
		if (kDown & KEY_DDOWN) { sel = (sel + 1) % n_entries; redraw = true; }
		if (kDown & KEY_DUP)   { sel = (sel + n_entries - 1) % n_entries; redraw = true; }
		if (kDown & KEY_A)
			return entries[sel];
		if (redraw)
		{
			bottomUiSetSelect(labels, n_entries, sel);
			bottomUiPresent();
			redraw = false;
		}
		double pulse = (svcGetSystemTick() - sel_start) / 268123480.0 * 0.35;
		uiPresent(-1.0f, (float)pulse);
		bottomUiPresent();
	}
	return -1;
}

static void appExit(void)
{
	if (walk_irrst_live)
	{
		irrstExit();
		walk_irrst_live = false;
	}
	C3D_TexDelete(&checker_tex);
	linearFree(vbo_data);
	linearFree(ui_vbo);
	C3D_RenderTargetDelete(boot_target);
#if JAK_TERRAIN_SPARSE
    if(terrain_sparse_dvlb){
        shaderProgramFree(&terrain_sparse_program);
        DVLB_Free(terrain_sparse_dvlb);
    }
#if JAK_TERRAIN_PACKED_VERTS
    if(terrain_packed_dvlb){
        shaderProgramFree(&terrain_packed_program);
        DVLB_Free(terrain_packed_dvlb);
    }
#endif
#endif
	shaderProgramFree(&program);
	DVLB_Free(vshader_dvlb);
}

// ---- TEXPROBE (Build 25 stage; Build 26 in-level) -------------------
// Nate's oldest open eyes item (B23 + B24 verdicts): scene textures
// render "rainbowy or dark or not right" on hardware while every
// bundle verifies perfectly against the converter and Azahar never
// reproduces it -- registry class 42's shape (bytes perfect,
// picture wrong). TEXPROBE is the named discriminator: synthetic
// known-answer images (solids, hue ramp, grey ramp, checker,
// colour bars with an alpha ramp) encoded by the SAME converter
// codec as ETC1 and as ETC1A4 (phase1/textures/texprobe_gen.cpp),
// drawn 1:1 (NEAREST, clamp, one mip) over a magenta backdrop.
// One photo against the converter's software decode of the same
// payloads (texprobe-reference.png in the worklog) separates the
// suspects: block-structured hue shift -> ETC1 endpoint/modifier
// interpretation; uniform darkening -> intensity/gamma; one
// format clean, the other wrong -> the format-specific path. All
// patterns vary along X only (or are symmetric), so the result
// is invariant to texture V orientation. The B25 run's video
// pre-split the symptoms for the photo to judge against: black
// surfaces = absent sampling, rainbow surfaces = sampled noise.
//
// Build 26 moves the panels into the flight renderer. B25's
// boot-stage screen executed perfectly (16/16 census lines,
// declared == passed, 1,563 present frames) and displayed
// NOTHING -- not even the untextured magenta backdrop -- a
// frame-level presentation failure of the first-presenter
// slot, textures acquitted (B25 verdict). The discriminator
// must not depend on a boot-stage screen presenting, so the
// panels now draw as an overlay inside lavatube's opening
// flight frames (flightLoop owns the window: first ~10 s or
// until A), drawn by the renderer whose presentation is
// hardware-proven every build. probeLoad() below is B25's
// stage minus its present loop: same parse, same census
// lines, same payload; the textures and VBO stay resident
// until the overlay ends. One adaptation: the backdrop quad
// covers the panel grid only (not the full screen), so the
// flight stays visible around the card -- the magenta
// composite base under the alpha-ramp panel is unchanged.
#define PROBE_MAX_TEX 32
static C3D_Tex probe_tex[PROBE_MAX_TEX];
static char probe_names[PROBE_MAX_TEX][33];
static int probe_count = 0;
static vertex* probe_vbo = NULL; // backdrop + 3 grids of quads
static int probe_vc = 0;
static bool probe_announced = false;   // first-draw log + map printed
static int probe_flight_frames = 0;    // frames the overlay drew

// Build 31 (lane 1b): the probe is a per-VISIT instrument now,
// not a lavatube one-shot: it arms on any level, in flight AND
// in walk, and it runs BOTH texmip arms inside the one visit --
// arm=ship (the world's shipped filter set: LINEAR + mipmap
// LINEAR, recorded maxLevel) for the first ~4 s, then arm=lvl0
// (maxLevel clamped to 0) for the next ~4 s, framebuffer-sampled
// in each arm. One run therefore answers the B30 discriminator
// for the probe with certainty, whatever the world arm says.
// The probe textures and VBO are app-lifetime (never released
// per visit; ~26 KB), so later visits re-arm cleanly. Three
// grids present the same panels at 1x, 0.5x and 0.25x: B30's
// eyes evidence showed a minification gradient, so the sample
// points exist at every scale.
static u8 probe_maxlvl_orig[PROBE_MAX_TEX];
static bool probe_has_mips[PROBE_MAX_TEX];
static bool probe_visit_live = false;
static u64 probe_visit_t0 = 0;
static int probe_arm = 0;              // 0 = ship, 1 = lvl0
static int probe_arm_frames[2] = { 0, 0 };
static bool probe_arm_fb_done[2] = { false, false };

static void probeSetArm(int arm)
{
	probe_arm = arm;
	for (int i = 0; i < probe_count; i++)
	{
		C3D_Tex* tex = &probe_tex[i];
		if (arm == 0)
		{
			tex->maxLevel = probe_maxlvl_orig[i];
			C3D_TexSetFilter(tex, GPU_LINEAR, GPU_LINEAR);
			if (probe_has_mips[i])
				C3D_TexSetFilterMipmap(tex, GPU_LINEAR);
		}
		else
		{
			if (probe_has_mips[i])
				tex->maxLevel = 0;
			C3D_TexSetFilter(tex, GPU_LINEAR, GPU_LINEAR);
		}
	}
	char buf[128];
	snprintf(buf, sizeof(buf),
		"TEXPROBE arm=%s (probe panels re-filtered; world arm is texmip=%d)\n",
		arm == 0 ? "ship" : "lvl0", texmip_clamp ? 0 : 1);
	logLine(buf);
	logFlush();
}

// Build 32 (item 5): the visit runs the WORLD texmip arm
// itself -- ship arm for the ship sample, lvl0 for the lvl0
// sample, session arm restored at the end -- so the colour
// discriminator fires without Nate pressing anything (B31
// asked for a Y press in a session the loads had already
// eaten; the toggle never happened). The visit is counted in
// PRESENTED OVERLAY FRAMES, not wall-clock (B31's flight
// visits died at frames=2 under an 8 s timeout inside ~5 s
// frames). Y stays as a free in-session bonus toggle.
#define PROBE_ARM_FRAMES 40      // presented frames per arm (FB
                                 // samples at 5; the rest is the
                                 // player's look + settle margin)
#define PROBE_BACKSTOP_MS 900000.0 // anti-wedge only; the frame
                                 // count is the real clock
static bool probe_world_prev = false;

static void probeVisitBegin(void)
{
	if (probe_count <= 0 || !real_mode)
		return;
	probe_visit_live = true;
	probe_visit_t0 = svcGetSystemTick();
	probe_flight_frames = 0;
	probe_arm_frames[0] = probe_arm_frames[1] = 0;
	probe_arm_fb_done[0] = probe_arm_fb_done[1] = false;
	probe_announced = false;
	probe_world_prev = texmip_clamp;
	if (texmip_clamp)
		texmipApply(false); // ship arm first, whatever the
		                    // session's arm was
	probeSetArm(0);
}

// Per-frame window logic; returns true while the overlay
// should draw this frame. dismiss_key ends the visit early.
// Build 32: frame-counted (see probeVisitBegin) -- the arm
// flips once the ship arm's FB sample exists AND the arm has
// presented PROBE_ARM_FRAMES frames; the visit completes the
// same way on the lvl0 arm. The world texmip arm rides the
// probe arm (texmipApply at the flip, session arm restored
// when the visit ends for any reason).
static bool probeFramePre(u32 kDown, u32 dismiss_key)
{
	if (!probe_visit_live)
		return false;
	double el_ms = (svcGetSystemTick() - probe_visit_t0) / TICKS_PER_MS;
	bool end = false;
	const char* reason = "";
	if (kDown & dismiss_key)
	{
		end = true;
		reason = "key";
	}
	else if (probe_arm == 1 && probe_arm_fb_done[1] &&
		probe_arm_frames[1] >= PROBE_ARM_FRAMES)
	{
		end = true;
		reason = "done";
	}
	else if (el_ms > PROBE_BACKSTOP_MS)
	{
		end = true;
		reason = "timeout";
	}
	if (end)
	{
		probe_visit_live = false;
		if (texmip_clamp != probe_world_prev)
			texmipApply(probe_world_prev); // restore session arm
		char pbuf[160];
		snprintf(pbuf, sizeof(pbuf),
			"TEXPROBE visit done frames=%d reason=%s fb_ship=%d fb_lvl0=%d\n",
			probe_flight_frames, reason,
			probe_arm_fb_done[0] ? 1 : 0,
			probe_arm_fb_done[1] ? 1 : 0);
		logLine(pbuf);
		logFlush();
		return false;
	}
	if (probe_arm == 0 && probe_arm_fb_done[0] &&
		probe_arm_frames[0] >= PROBE_ARM_FRAMES)
	{
		probeSetArm(1);
		texmipApply(true); // the visit runs the world arm itself
	}
	return true;
}

// Build 30 (TEXPROBE-SELFLOG): FNV-1a 32, the checksum pair the
// colour question (class 42, Jak cell) is separated with --
// (a) the panel's bytes in the bundle, (b) the uploaded
// texture's own memory read back after the upload (the JK
// programme's DEMOTECHK discipline: checksum the destination,
// not the staging). (a) == (b) exonerates the upload; the
// framebuffer sample in probeSampleFramebuffer then separates
// sampling/TEV from the converter, whose host-side reference
// decode of the same panels is filed at
// phase1/texprobe-selflog-reference.md.
static u32 probeFnv1aCont(u32 h, const u8* p, size_t n)
{
	for (size_t i = 0; i < n; i++)
	{
		h ^= p[i];
		h *= 16777619u;
	}
	return h;
}
static u32 probeFnv1a(const u8* p, size_t n)
{
	return probeFnv1aCont(2166136261u, p, n);
}

static void probeQuad(vertex* vbo, int* vc, float px0, float py0,
	float px1, float py1, float r, float g, float b, bool textured)
{
	// Same winding/NDC convention as uiQuad.
	float x0 = px0 / 200.0f - 1.0f, x1 = px1 / 200.0f - 1.0f;
	float y0 = 1.0f - py0 / 120.0f, y1 = 1.0f - py1 / 120.0f;
	const float tri[6][4] = { // x, y, u, v
		{ x0, y0, 0.0f, 0.0f }, { x1, y0, 1.0f, 0.0f },
		{ x0, y1, 0.0f, 1.0f },
		{ x1, y0, 1.0f, 0.0f }, { x1, y1, 1.0f, 1.0f },
		{ x0, y1, 0.0f, 1.0f },
	};
	for (int i = 0; i < 6; i++)
	{
		vertex* v = &vbo[(*vc)++];
		v->position[0] = tri[i][0]; v->position[1] = tri[i][1];
		v->position[2] = 0.0f;
		v->texcoord[0] = textured ? tri[i][2] : 0.0f;
		v->texcoord[1] = textured ? tri[i][3] : 0.0f;
		v->color[0] = r; v->color[1] = g; v->color[2] = b;
	}
}

static void probeLoadOne(const char* path, const char* tag)
{
	FILE* f = fopen(path, "rb");
	if (!f)
	{
		char abuf[160]; snprintf(abuf, sizeof(abuf), "TEXPROBE absent: %s not on card -- skipped\n", path); logLine(abuf);
		return;
	}
	fseek(f, 0, SEEK_END);
	long fsize = ftell(f);
	fseek(f, 0, SEEK_SET);
	u8* filebuf = NULL;
	bool ok = false;
	if (fsize >= 24)
	{
		filebuf = (u8*)malloc((size_t)fsize);
		if (filebuf && fread(filebuf, 1, (size_t)fsize, f) == (size_t)fsize)
			ok = true;
	}
	fclose(f);
	if (!ok || memcmp(filebuf, "J3DT", 4) != 0 || rd32(filebuf + 4) != 1)
	{
		free(filebuf);
		char abuf[160]; snprintf(abuf, sizeof(abuf), "TEXPROBE failed: %s unreadable or not a J3DT v1 bundle\n", path); logLine(abuf);
		return;
	}
	u32 count = rd32(filebuf + 8);
	if (count == 0 || count > PROBE_MAX_TEX ||
	    24 + (size_t)count * 76 > (size_t)fsize)
	{
		free(filebuf);
		char abuf[160]; snprintf(abuf, sizeof(abuf), "TEXPROBE failed: %s record count out of range\n", path); logLine(abuf);
		return;
	}

	// Build 42: probeLoad() zeroes probe_count ONCE; each bundle
	// (ETC1 ship set, then the RGBA8 twins) appends past it.
	for (u32 i = 0; i < count && probe_count < PROBE_MAX_TEX; i++)
	{
		const u8* rec = filebuf + 24 + (size_t)i * 76;
		u32 pad_w = rd32(rec + 8), pad_h = rd32(rec + 12);
		u32 fmt = rd32(rec + 16);
		u32 mip_levels = rd32(rec + 24);
		u32 data_offset = rd32(rec + 28);
		u32 data_bytes = rd32(rec + 32);
		float rmse;
		memcpy(&rmse, rec + 36, 4);
		if (fmt > 4 || pad_w == 0 || pad_h == 0 || mip_levels == 0 ||
		    data_offset + data_bytes > (size_t)fsize)
			break;
		C3D_Tex* tex = &probe_tex[probe_count];
		bool tok;
		if (mip_levels > 1)
			tok = C3D_TexInitMipmap(tex, (u16)pad_w, (u16)pad_h,
				j3dt_gpu_fmt[fmt]);
		else
			tok = C3D_TexInit(tex, (u16)pad_w, (u16)pad_h,
				j3dt_gpu_fmt[fmt]);
		if (!tok)
			break;
		const u8* src = filebuf + data_offset;
		// Build 30 (SELFLOG layer a): the bundle bytes'
		// checksum, taken before the upload.
		u32 expect = probeFnv1a(src, data_bytes);
		u32 bundle_off = 0;
		// Build 30 (SELFLOG layer b): the same checksum
		// folded over the destination extents actually
		// copied, read back from the texture's own memory.
		u32 rb_hash = 2166136261u;
		u32 rb_bytes = 0;
		for (u32 lvl = 0; lvl < mip_levels; lvl++)
		{
			u32 w = pad_w >> lvl; if (w == 0) w = 1;
			u32 h = pad_h >> lvl; if (h == 0) h = 1;
			u32 sw = w < 8 ? 8 : ((w + 7) & ~7u);
			u32 sh = h < 8 ? 8 : ((h + 7) & ~7u);
			u32 bsz = j3dtLevelSize(fmt, sw, sh);
			if (bundle_off + bsz > data_bytes)
				break;
			if (lvl == 0)
			{
				memcpy(tex->data, src, bsz);
				rb_hash = probeFnv1aCont(rb_hash,
					(const u8*)tex->data, bsz);
				rb_bytes += bsz;
			}
			else
			{
				if ((int)lvl > tex->maxLevel)
					break;
				if (C3D_TexCalcLevelSize(tex->size, lvl) != bsz)
					break;
				void* dstp = C3D_TexGetImagePtr(tex, tex->data, lvl, NULL);
				memcpy(dstp, src + bundle_off, bsz);
				rb_hash = probeFnv1aCont(rb_hash,
					(const u8*)dstp, bsz);
				rb_bytes += bsz;
			}
			bundle_off += bsz;
		}
		C3D_TexSetWrap(tex, GPU_CLAMP_TO_EDGE, GPU_CLAMP_TO_EDGE);
		C3D_TexSetFilter(tex, GPU_NEAREST, GPU_NEAREST);
		C3D_TexFlush(tex); // Build 34/42: flush the probe upload
		// Build 31: the clamp bookkeeping (arms are applied
		// per visit by probeSetArm; the upload state stays
		// B30's NEAREST until the first visit begins).
		probe_maxlvl_orig[probe_count] = (u8)tex->maxLevel;
		probe_has_mips[probe_count] = mip_levels > 1;
		char* tname = probe_names[probe_count];
		memcpy(tname, rec + 44, 32);
		tname[32] = 0;
		char cbuf[224];
		snprintf(cbuf, sizeof(cbuf),
			"TEXPROBE i=%lu name=%s declared=%s passed=%s pad=%lux%lu mips=%lu rmse=%.2f\n",
			(unsigned long)probe_count, tname, j3dt_fmt_name(fmt),
			gpu_fmt_name(j3dt_gpu_fmt[fmt]),
			(unsigned long)pad_w, (unsigned long)pad_h,
			(unsigned long)mip_levels, (double)rmse);
		logLine(cbuf);
		// Build 30 (SELFLOG): the upload verdict for this
		// panel, in the log next to its census line.
		{
			char sbuf[256];
			snprintf(sbuf, sizeof(sbuf),
				"TEXPROBE-SELF i=%lu name=%s expect=%08lx readback=%08lx match=%d bytes=%lu copied=%lu\n",
				(unsigned long)probe_count, tname,
				(unsigned long)expect, (unsigned long)rb_hash,
				expect == rb_hash ? 1 : 0,
				(unsigned long)data_bytes,
				(unsigned long)rb_bytes);
			logLine(sbuf);
		}
		probe_count++;
	}
	{
		char abuf[160];
		snprintf(abuf, sizeof(abuf), "TEXPROBE bundle %s: %d panels (count now %d)\n",
			tag, (int)count, probe_count);
		logLine(abuf);
	}
}

static void probeLoad(void)
{
	probe_count = 0;
	probeLoadOne("sdmc:/jak3ds/probe.j3dt", "ship");
	probeLoadOne("sdmc:/jak3ds/probe-rgba8.j3dt", "rgba8");
	if (probe_count == 0)
	{
		logLine("TEXPROBE failed: no probe textures installed\n");
		return;
	}


	// Quads: backdrop (magenta, vertex colour), then the panels
	// at three scales -- grid A 1x (64x32 cells at (72,8)), grid
	// B 0.5x (32x16 cells at (72,144)), grid C 0.25x (16x8
	// cells at (216,144)) -- record order, 4 columns each. The
	// VBO is app-lifetime; the backdrop covers the union rect.
	probe_vbo = (vertex*)linearAlloc(sizeof(vertex) * 6 *
		(3 * PROBE_MAX_TEX + 1));
	probe_vc = 0;
	// Build 44: magenta backdrop, then SIDE-BY-SIDE ETC1|RGBA8 pairs
	// so format is not confounded with row (B43c top rows were clear
	// for BOTH formats). Content k=0..15: ETC1 left, RGBA8 twin right.
	probeQuad(probe_vbo, &probe_vc, 64.0f, 4.0f, 392.0f, 172.0f,
		1.0f, 0.0f, 1.0f, false);
	for (int i = 0; i < probe_count; i++)
	{
		int k = i & 15;
		int twin = (i >= 16) ? 1 : 0;
		float qx = 72.0f + (k % 4) * 80.0f + (twin ? 40.0f : 0.0f);
		float qy = 8.0f + (k / 4) * 40.0f;
		probeQuad(probe_vbo, &probe_vc, qx, qy, qx + 36.0f, qy + 32.0f,
			1.0f, 1.0f, 1.0f, true);
	}
	for (int i = 0; i < probe_count; i++)
	{
		int k = i & 15;
		int twin = (i >= 16) ? 1 : 0;
		float qx = 72.0f + (k % 4) * 40.0f + (twin ? 20.0f : 0.0f);
		float qy = 176.0f + (k / 4) * 14.0f;
		probeQuad(probe_vbo, &probe_vc, qx, qy, qx + 18.0f, qy + 12.0f,
			1.0f, 1.0f, 1.0f, true);
	}
	for (int i = 0; i < probe_count; i++)
	{
		int k = i & 15;
		int twin = (i >= 16) ? 1 : 0;
		float qx = 240.0f + (k % 4) * 20.0f + (twin ? 10.0f : 0.0f);
		float qy = 176.0f + (k / 4) * 14.0f;
		probeQuad(probe_vbo, &probe_vc, qx, qy, qx + 8.0f, qy + 10.0f,
			1.0f, 1.0f, 1.0f, true);
	}
	{
		char cbuf[256];
		snprintf(cbuf, sizeof(cbuf),
			"TEXPROBE armed count=%d grids=A(1x side-by-side ETC1|RGBA8 pairs) B(0.5x) C(0.25x); Build 44 -- PHOTO THE OVERLAY\n",
			probe_count);
		logLine(cbuf);
		logFlush();
	}
}

// Bottom-screen map: which cell is which texture. Printed at
// the overlay's first frame and re-printed after every
// printStats while the overlay is up (printStats owns the
// console from row 0 and would otherwise bury the map).
static void probePrintMap(void)
{
	consoleClear();
	printf("TEXPROBE -- test card over the scene (top screen).\n");
	printf("Photo it now; it runs both texmip arms (~8 s).\n\n");
	for (int i = 0; i < probe_count; i++)
		printf("[%2d] %s\n", i, probe_names[i]);
	printf("\nGrids: top = 1x, bottom-left = 0.5x, bottom-right = 0.25x\n");
}

// Draw the panels inside the flight's current frame (called
// by flightLoop between sceneRender and FrameEnd, while the
// overlay window is open). Same state recipe as B25's stage
// -- identity uniforms, depth/alpha test off, backdrop pass
// then textured pass with blending -- minus the stage's own
// FrameBegin/Clear/DrawOn, which the flight frame owns. The
// overlay is the frame's last draw; the two pieces of flight
// state it disturbs are re-armed on exit: bound_tex_id (the
// scene's bind tracker would otherwise believe its texture
// is still bound) and applied_state (applyDrawState's cache
// would otherwise skip re-applying the depth/blend state the
// overlay replaced).
static void probeDrawOverlay(void)
{
	C3D_Mtx identity;
	Mtx_Identity(&identity);
	C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uLoc_projection, &identity);
	C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uLoc_modelView, &identity);
	C3D_DepthTest(false, GPU_ALWAYS, GPU_WRITE_COLOR);
	C3D_AlphaTest(false, GPU_ALWAYS, 0);
	C3D_BufInfo* bufInfo = C3D_GetBufInfo();
	BufInfo_Init(bufInfo);
	BufInfo_Add(bufInfo, probe_vbo, sizeof(vertex), 3, 0x210);
	C3D_TexEnv* env = C3D_GetTexEnv(0);
	C3D_TexEnvInit(env);
	// Backdrop: flat magenta (the A4 alpha composite base).
	C3D_TexEnvSrc(env, C3D_Both, GPU_PRIMARY_COLOR, 0, 0);
	C3D_TexEnvFunc(env, C3D_Both, GPU_REPLACE);
	C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD,
		GPU_ONE, GPU_ZERO, GPU_ONE, GPU_ZERO);
	C3D_DrawArrays(GPU_TRIANGLES, 0, 6);
	// Textures: passthrough (texture x white), blend on so
	// the ETC1A4 alpha ramp composites over the magenta.
	C3D_TexEnvSrc(env, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
	C3D_TexEnvFunc(env, C3D_Both, GPU_MODULATE);
	C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD,
		GPU_SRC_ALPHA, GPU_ONE_MINUS_SRC_ALPHA,
		GPU_SRC_ALPHA, GPU_ONE_MINUS_SRC_ALPHA);
	// Build 44: three grids, all 32 panels (ETC1|RGBA8 pairs).
	for (int g = 0; g < 3; g++)
		for (int i = 0; i < probe_count; i++)
		{
			C3D_TexBind(0, &probe_tex[i]);
			C3D_DrawArrays(GPU_TRIANGLES,
				6 + (g * probe_count + i) * 6, 6);
		}
	probe_flight_frames++;
	probe_arm_frames[probe_arm]++;
	bound_tex_id = -2;         // next scene bind must re-bind
	applied_state = 0xFFFFFFFFu; // next applyDrawState must re-apply
}

// Build 30 (TEXPROBE-SELFLOG layer c): sample the PRESENTED
// framebuffer at each panel's centre plus four inset points
// and log the RGB values. Called once from flightLoop, right
// after the C3D_FrameEnd of a settled overlay frame (the
// framebuffer then holds the frame that carried the panels).
// The mapping is the FB canary's (main-loop section): the top
// framebuffer is GSP_BGR8_OES in the panel's rotated layout --
// screen pixel (sx, sy), sx in [0,400), sy in [0,240), lives
// at byte offset (sx*240 + (239-sy))*3, bytes B,G,R. Panels
// draw 1:1, so a sample at panel origin + (tx, ty) reads
// texel (tx, ty). Host-side reference values for the same
// five points per panel: phase1/texprobe-selflog-reference.md.
// Anchors that need no reference file (record order per the
// generator's map): panel 0 (red ETC1) centre ~FF0000,
// panel 3 (green ETC1A4) ~00FF00, panel 6 (magenta ETC1)
// ~FF00FF, panel 12 (checker ETC1) centre texel (32,16)
// black by construction ((32/8 + 16/8) is even).
static void probeSampleFramebuffer(void)
{
	u16 w = 0, h = 0;
	u8* fb = gfxGetFramebuffer(GFX_TOP, GFX_LEFT, &w, &h);
	char buf[384];
	// Build 32: accept BOTH reported geometries. The top
	// framebuffer is one portrait store (240 wide x 400 tall
	// in memory) whatever the caller-visible orientation:
	// the flight path reports 400x240, the walk path reports
	// 240x400 (B31's village visit was skipped on exactly
	// this). The byte mapping below is a property of the
	// store, not of the reported dims, so it is unchanged.
	if (!fb || !((w == 400 && h == 240) || (w == 240 && h == 400)))
	{
		snprintf(buf, sizeof(buf),
			"TEXPROBE-FB skipped fb=%p dims=%ux%u (expected 400x240 or 240x400 BGR8 rotated)\n",
			(void*)fb, (unsigned)w, (unsigned)h);
		logLine(buf);
		logFlush();
		return;
	}
	snprintf(buf, sizeof(buf),
		"TEXPROBE-FB arm=%s frame=%d panels=%d dims=%ux%u mapping=BGR8-rotated off=(sx*240+(239-sy))*3 bytes=B,G,R\n",
		probe_arm == 0 ? "ship" : "lvl0",
		probe_flight_frames, probe_count,
		(unsigned)w, (unsigned)h);
	logLine(buf);
	// Per-grid sample points (cell-local): centre + 4 insets,
	// the B30 five-point pattern scaled to each grid's cell.
	// Build 44: side-by-side pair layout. grids[] = pair origin +
	// strides; cell_wh / twin_dx place the sample inside the quad.
	static const int grids[3][4] = {
		{ 72, 8, 80, 40 },
		{ 72, 176, 40, 14 },
		{ 240, 176, 20, 14 },
	};
	static const int cell_wh[3][2] = {
		{ 36, 32 }, { 18, 12 }, { 8, 10 }
	};
	static const int twin_dx[3] = { 40, 20, 10 };
	static const char* gname[3] = { "1", "0.5", "0.25" };
	// Canaries: outside overlay (expect clear 203040) and a
	// backdrop-only gap between the first ETC1|RGBA8 pair (expect
	// magenta FF00FF). Gap=clear convicts FB sample / overlay draw
	// before any texture question.
	{
		int cans[2][2] = { { 10, 10 }, { 110, 24 } };
		const char* cnam[2] = { "outside", "backdrop-gap" };
		for (int c = 0; c < 2; c++)
		{
			int sx = cans[c][0], sy = cans[c][1];
			const u8* px = fb + ((size_t)sx * 240 + (239 - sy)) * 3;
			unsigned rgb = ((unsigned)px[2] << 16) |
				((unsigned)px[1] << 8) | (unsigned)px[0];
			snprintf(buf, sizeof(buf),
				"TEXPROBE-CANARY arm=%s where=%s sx=%d sy=%d rgb=%06X\n",
				probe_arm == 0 ? "ship" : "lvl0", cnam[c], sx, sy, rgb);
			logLine(buf);
		}
	}
	for (int g = 0; g < 3; g++)
	{
		int cw = cell_wh[g][0], chh = cell_wh[g][1];
		int pts[5][2] = {
			{ cw / 2, chh / 2 }, { cw / 4, chh / 4 },
			{ 3 * cw / 4, chh / 4 }, { cw / 4, 3 * chh / 4 },
			{ 3 * cw / 4, 3 * chh / 4 }
		};
		for (int i = 0; i < probe_count; i++)
		{
			int k = i & 15;
			int twin = (i >= 16) ? 1 : 0;
			int ox = grids[g][0] + (k % 4) * grids[g][2]
				+ (twin ? twin_dx[g] : 0);
			int oy = grids[g][1] + (k / 4) * grids[g][3];
			unsigned rgb[5];
			for (int p = 0; p < 5; p++)
			{
				int sx = ox + pts[p][0];
				int sy = oy + pts[p][1];
				const u8* px = fb + ((size_t)sx * 240 + (239 - sy)) * 3;
				rgb[p] = ((unsigned)px[2] << 16) |
					((unsigned)px[1] << 8) | (unsigned)px[0];
			}
			snprintf(buf, sizeof(buf),
				"TEXPROBE-FB arm=%s scale=%s i=%d name=%s c=%06X p1=%06X p2=%06X p3=%06X p4=%06X\n",
				probe_arm == 0 ? "ship" : "lvl0", gname[g],
				i, probe_names[i], rgb[0], rgb[1], rgb[2],
				rgb[3], rgb[4]);
			logLine(buf);
		}
	}
	logFlush();
}

// Post-FrameEnd probe step (both loops): once the current arm
// has presented 5 frames, sample the framebuffer for that arm.
static void probeFramePost(void)
{
	if (!probe_visit_live || probe_arm_fb_done[probe_arm])
		return;
	if (probe_arm_frames[probe_arm] >= 5)
	{
		probe_arm_fb_done[probe_arm] = true;
		probeSampleFramebuffer();
	}
}

// Build 22 (log retention, bug-class 67 --
// phase1/build22-logretention-spec.md): chunked scan of the
// previous run's log for the clean-exit marker. The marker is the
// last line of a clean run; a full scan of a <=1 MB log at boot is
// acceptable per the spec. The tail carry keeps a marker that
// straddles a chunk boundary findable.
static bool scanFileForMarker(FILE* f, const char* marker)
{
	size_t mlen = strlen(marker);
	char buf[4096 + 32];
	size_t tail = 0;
	size_t n;
	while ((n = fread(buf + tail, 1, 4096, f)) > 0)
	{
		size_t total = tail + n;
		buf[total] = 0;
		if (strstr(buf, marker))
			return true;
		tail = total > mlen - 1 ? mlen - 1 : total;
		memmove(buf, buf + total - tail, tail);
	}
	return false;
}


// ---- PROPER-1 proof section (Build 35) -----------------------------
// Rung 1 of the proper programme (phase1/proper-programme-scope.md),
// growing PROPER-0's proof rather than multiplying it: one selector
// entry runs the full ladder -- the load split that closes
// PROPER-0's census gap, the rung-1 kernel checks (free-list
// kmalloc, statics record fixups, the format service, gk-new type
// construction, catch frames, the pool free list), PROPER-0's math
// and process checks re-run as regression, and the level-resident
// census. Everything reads from the log: PROPER lines carry the
// verdicts, with the expected values stated in each line.
//
// The load split: PROPER-0's run failed village1's load AFTER the
// kernel proof, deterministically, with no reason logged (the
// loader's failure returns were silent -- Build 35 instruments
// them: LOADFAIL lines). The proof now loads village1 BEFORE
// gk_init and again after the checks, through the selector's own
// path (applyLevel + loadLevelData). The B33 proof called
// loadLevelData without applyLevel, so cfg_data still held its
// compile-time default "village1-full-geo0.bin" -- a file the
// shipped package does not contain (it ships
// village1-full-shrub-geo0.bin) -- and vsLoadScan's fopen failed
// silently. The kernel was never the suspect the log suggested:
// the EE block is a BSS array, resident from boot in both arms.
// Build 35's worklog carries the full evidence chain.

static uint32_t proper_ubits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }
static float proper_fbits(uint32_t u) { float f; memcpy(&f, &u, 4); return f; }

/* Build 35: capture sink for the format check -- forwards to the
 * log and records the lines the format service emits. */
static char proper_fmt_capture[512];
static int proper_fmt_armed = 0;
static void proper_capture_sink(const char* line)
{
	logLine(line);
	if (proper_fmt_armed)
		strncat(proper_fmt_capture, line,
			sizeof(proper_fmt_capture) - strlen(proper_fmt_capture) - 1);
}

/* Build 54–56 — real game boot (OpenGOAL DiskBoot ladder).
 *
 * Retail: InitMachine → link KERNEL → link GAME.CGO → play → title-start.
 * Disc CGO objects are PS2 MIPS GOAL binaries (link header usually
 * not at byte 0). Build 56 walks every object on device and classifies
 * the container; executing play still needs ARMv6-compiled objects
 * from goalc (same path as PROPER), not raw MIPS.
 */
static int bootProbeFile(const char* path, char* name_out, u32 name_cap,
	u32* obj_count_out, u32* size_out)
{
	FILE* f = fopen(path, "rb");
	if (!f)
		return 0;
	fseek(f, 0, SEEK_END);
	long sz = ftell(f);
	fseek(f, 0, SEEK_SET);
	u32 count = 0;
	char name[60];
	memset(name, 0, sizeof(name));
	if (sz >= 64 &&
	    fread(&count, 4, 1, f) == 1 &&
	    fread(name, 1, 60, f) == 60)
	{
		name[59] = 0;
		if (name_out && name_cap)
		{
			snprintf(name_out, name_cap, "%s", name);
			name_out[name_cap - 1] = 0;
		}
		if (obj_count_out)
			*obj_count_out = count;
		if (size_out)
			*size_out = (u32)sz;
		fclose(f);
		return 1;
	}
	fclose(f);
	return 0;
}

/* Build 56: walk every Object in a DGO/CGO. Logs name/size and the
 * first word (0xFFFFFFFF => OpenGOAL link header at start; 0 =>
 * PS2 code-first / link-at-end layout we saw on the retail ISO). */
static int bootWalkCgo(const char* path, const char* tag, int log_limit)
{
	FILE* f = fopen(path, "rb");
	char buf[320];
	if (!f)
	{
		snprintf(buf, sizeof(buf), "BOOTWALK %s OPEN-FAIL\n", tag);
		logLine(buf);
		return -1;
	}
	u32 nobj = 0;
	char dgoname[60];
	memset(dgoname, 0, sizeof(dgoname));
	if (fread(&nobj, 4, 1, f) != 1 || fread(dgoname, 1, 60, f) != 60)
	{
		fclose(f);
		snprintf(buf, sizeof(buf), "BOOTWALK %s HDR-FAIL\n", tag);
		logLine(buf);
		return -1;
	}
	dgoname[59] = 0;
	u32 v4 = 0, tag0 = 0, other = 0, bytes = 0;
	int have_play = 0, have_main = 0;
	snprintf(buf, sizeof(buf),
		"BOOTWALK %s name=%s objs=%lu\n", tag, dgoname, (unsigned long)nobj);
	logLine(buf);
	for (u32 i = 0; i < nobj; i++)
	{
		u32 size = 0;
		char oname[60];
		memset(oname, 0, sizeof(oname));
		if (fread(&size, 4, 1, f) != 1 || fread(oname, 1, 60, f) != 60)
		{
			snprintf(buf, sizeof(buf), "BOOTWALK %s TRUNC at %lu\n",
				tag, (unsigned long)i);
			logLine(buf);
			fclose(f);
			return -1;
		}
		oname[59] = 0;
		u32 first = 0;
		if (size >= 4)
		{
			if (fread(&first, 4, 1, f) != 1)
			{
				fclose(f);
				return -1;
			}
			if (size > 4)
				fseek(f, (long)(size - 4), SEEK_CUR);
		}
		else if (size)
			fseek(f, (long)size, SEEK_CUR);
		u32 pad = ((size + 15u) & ~15u) - size;
		if (pad)
			fseek(f, (long)pad, SEEK_CUR);
		bytes += size;
		if (first == 0xffffffffu)
			v4++;
		else if (first == 0)
			tag0++;
		else
			other++;
		if (strcmp(oname, "play") == 0 || strcmp(oname, "main") == 0)
		{
			if (oname[0] == 'p') have_play = 1;
			else have_main = 1;
		}
		/* "game-info" / "title-obs" are landmarks for title-start. */
		if ((int)i < log_limit ||
		    strcmp(oname, "play") == 0 ||
		    strcmp(oname, "title-obs") == 0 ||
		    strcmp(oname, "progress") == 0 ||
		    strcmp(oname, "gkernel") == 0 ||
		    strcmp(oname, "main") == 0)
		{
			snprintf(buf, sizeof(buf),
				"BOOTOBJ %s i=%lu size=%lu first=%08lx name=%s\n",
				tag, (unsigned long)i, (unsigned long)size,
				(unsigned long)first, oname);
			logLine(buf);
		}
	}
	fclose(f);
	snprintf(buf, sizeof(buf),
		"BOOTWALK %s done objs=%lu bytes=%lu hdr_ffffffff=%lu hdr_zero=%lu hdr_other=%lu play=%d main=%d\n",
		tag, (unsigned long)nobj, (unsigned long)bytes,
		(unsigned long)v4, (unsigned long)tag0, (unsigned long)other,
		have_play, have_main);
	logLine(buf);
	logFlush();
	return (int)nobj;
}

/* Build 84 attempt 9 REPAIR (pre-existing tree defect, not a gate
 * find): this tree's main.c lost its gameBoot + the Build 79 live
 * block (topBlitRgb/gameLiveLoop/liveLoadFont) in attempt 1's
 * gameStartAndShow rewrite -- the helpers (bootProbeFile/
 * bootWalkCgo) sat orphaned and the selector's gameBoot() call
 * dangled, so the device build has not compiled all through
 * B84 (no prior attempt ran it; the gate uses hostgate.c, not
 * main.c). Restored verbatim from spike2-b83/source/main.c
 * (the shipped, hardware-proven tree); gameBoot's tail calls
 * this tree's own gameStartAndShow, which carries the B84
 * (play #t #t) path. */
static void gameStartAndShow(void);
/* Keep the boot ladder in logs. The regular path waits for the
 * authored startup display instead of presenting loader internals. */
static void bootProgressDebug(float progress)
{
#if defined(JAK_SHOW_BOOT_DIAGNOSTICS) && JAK_SHOW_BOOT_DIAGNOSTICS
    bottomUiPresent();
    uiPresent(progress, 0.0f);
#else
    (void)progress;
#endif
}

static void gameBoot(void)
{
	char buf[320];
	char gname[64], kname[64], tname[64];
	u32 g_objs = 0, k_objs = 0, t_objs = 0;
	u32 g_sz = 0, k_sz = 0, t_sz = 0;
	const char* game_path = "sdmc:/jak3ds/GAME.CGO";
	const char* kern_path = "sdmc:/jak3ds/KERNEL.CGO";
	const char* title_path = "sdmc:/jak3ds/TITLE.DGO";

	bottomUiSetHeadline("BOOT", "Starting game", "OpenGOAL DiskBoot");
	bottomUiSetLoad(0.05f, "STEP", "probe", "", "", "", "");
	bottomUiSetStatus("Looking for GAME.CGO");
	bootProgressDebug(0.05f);

	/* Build 61: the B60 log showed the ladder twice in one launch. The
	 * first run is automatic at launch; any later run is the menu's
	 * "Start game" (A on the first entry). Say which, so a log reader
	 * can tell an intended re-run from a loop. */
	static int boot_runs = 0;
	boot_runs++;
	snprintf(buf, sizeof(buf), "BOOT run=%d trigger=%s\n", boot_runs,
		boot_runs == 1 ? "auto-launch" : "menu-start-game");
	logLine(buf);
	logLine("BOOT begin (DiskBoot ladder: KERNEL -> GAME.CGO -> play -> title-start)\n");
	logFlush();

	int have_k = bootProbeFile(kern_path, kname, sizeof(kname), &k_objs, &k_sz);
	int have_g = bootProbeFile(game_path, gname, sizeof(gname), &g_objs, &g_sz);
	int have_t = bootProbeFile(title_path, tname, sizeof(tname), &t_objs, &t_sz);

	snprintf(buf, sizeof(buf),
		"BOOT probe KERNEL.CGO=%s name=%s objs=%lu bytes=%lu\n",
		have_k ? "YES" : "MISSING", have_k ? kname : "-",
		(unsigned long)k_objs, (unsigned long)k_sz);
	logLine(buf);
	snprintf(buf, sizeof(buf),
		"BOOT probe GAME.CGO=%s name=%s objs=%lu bytes=%lu\n",
		have_g ? "YES" : "MISSING", have_g ? gname : "-",
		(unsigned long)g_objs, (unsigned long)g_sz);
	logLine(buf);
	snprintf(buf, sizeof(buf),
		"BOOT probe TITLE.DGO=%s name=%s objs=%lu bytes=%lu\n",
		have_t ? "YES" : "MISSING", have_t ? tname : "-",
		(unsigned long)t_objs, (unsigned long)t_sz);
	logLine(buf);
	logFlush();

	bottomUiSetLoad(0.25f, "KERNEL", have_k ? "ok" : "missing",
		"GAME", have_g ? "ok" : "missing",
		"TITLE", have_t ? "ok" : "missing");
	bootProgressDebug(0.25f);

	if (!have_k || !have_g)
	{
		logLine("BOOT stop: GAME.CGO/KERNEL.CGO missing on sdmc:/jak3ds/ (builder / iso_data staging)\n");
		logLine("BOOT verdict=NEED-ISO-EXTRACT\n");
		JakWitnessBootVerdict(JAK_VERDICT_NEED_ISO); // Build 69 (Witness K6)
		logFlush();
		bottomUiSetHeadline("BOOT", "Need game data", "Put GAME.CGO on the SD");
		bottomUiSetStatus("NEED-ISO-EXTRACT");
		bottomUiSetLoad(-1.0f, "", "", "", "", "", "");
		bottomUiPresent();
		uiPresent(-1.0f, 0.0f);
		return;
	}

	bottomUiSetHeadline("BOOT", "Walking CGO", "Object inventory");
	bottomUiSetLoad(0.40f, "STEP", "walk", "", "", "", "");
	bottomUiSetStatus("BOOTWALK");
	bootProgressDebug(0.40f);

	JakWitnessLoadBegin(JAK_LOAD_KERNEL_CGO); // Build 69 (Witness): CGO brackets
	JakWitnessLoadStage(JAK_LOAD_KERNEL_CGO, "walk");
	int wk = bootWalkCgo(kern_path, "KERNEL", 8);
	JakWitnessLoadEnd(JAK_LOAD_KERNEL_CGO);
	JakWitnessLoadBegin(JAK_LOAD_GAME_CGO);
	JakWitnessLoadStage(JAK_LOAD_GAME_CGO, "walk");
	int wg = bootWalkCgo(game_path, "GAME", 24);
	JakWitnessLoadEnd(JAK_LOAD_GAME_CGO);
	JakWitnessLoadBegin(JAK_LOAD_TITLE_DGO);
	JakWitnessLoadStage(JAK_LOAD_TITLE_DGO, "walk");
	int wt = have_t ? bootWalkCgo(title_path, "TITLE", 15) : 0;
	JakWitnessLoadEnd(JAK_LOAD_TITLE_DGO);
	(void)wt;

	bottomUiSetHeadline("BOOT", "Kernel online", "gk_init");
	bottomUiSetLoad(0.60f, "STEP", "gk_init", "", "", "", "");
	bottomUiSetStatus("gk_init");
	bootProgressDebug(0.60f);

	gk_log_sink = logLine;
	gk_init();
	if (!gk_ee_base)
	{
		logLine("BOOT stop: gk_init could not allocate the 64 MiB EE block\n");
		logLine("BOOT verdict=NO-EE\n");
		JakWitnessBootVerdict(JAK_VERDICT_NO_EE); // Build 69 (Witness K6)
		logFlush();
		bottomUiSetHeadline("BOOT", "No EE memory", "gk_init failed");
		bottomUiSetStatus("NO-EE");
		bottomUiPresent();
		return;
	}
	gk_run_top_level();
	gk_census("boot");

	/* Build 57: KERNEL.CGO sources are now ARMv6 GOAL objects in the
	 * slice (not the retail MIPS CGO). Prove the landmarks link, run a
	 * simple kernel defun, and report what is still missing for play. */
	bottomUiSetHeadline("BOOT", "ARM KERNEL", "goalc objects linked");
	bottomUiSetLoad(0.75f, "STEP", "arm-syms", "", "", "", "");
	bottomUiSetStatus("ARM-KERNEL");
	bootProgressDebug(0.75f);

	static const char* boot_syms[] = {
		"identity", "true-func", "false-func",
		"kernel-dispatcher", "execute-process-tree",
		"string=", "clear", "print",
		/* Build 58/59: GAME landmarks toward play */
		"transform-matrix-calc!", "trs-matrix-calc!",
		"timer-count", "vector-flatten!", "eul->matrix",
		"dma-sync-fast", "dma-initialize", "dma-buffer-length",
		/* Build 61: GAME.CGO ladder landmarks in load order. "main" is
		 * an object (main.gc), not a function: its entry points are
		 * display-loop (defbehavior) and on. title-start lives in
		 * TITLE.DGO (title-obs), outside GAME -- an expected miss. */
		"lookup-level-info", "level-update-after-load",
		"play", "display-loop", "on", "title-start",
		NULL
	};
	int have_n = 0, miss_n = 0;
	int have_kdisp = 0, have_play = 0;
	for (int i = 0; boot_syms[i]; i++)
	{
		uint32_t fv = gk_func_value(boot_syms[i]);
		int si = gk_sym_index(boot_syms[i]);
		/* Build 61: a symbol slot with a null function value is a
		 * declaration (define-extern), not a link -- B60 reported
		 * execute-process-tree func=0 as "have". Count it as a miss. */
		if (fv)
		{
			have_n++;
			if (strcmp(boot_syms[i], "kernel-dispatcher") == 0) have_kdisp = 1;
			if (strcmp(boot_syms[i], "play") == 0) have_play = 1;
			snprintf(buf, sizeof(buf),
				"BOOTARM have %s func=%lu sym=%d\n",
				boot_syms[i], (unsigned long)fv, si);
		}
		else if (si >= 0)
		{
			miss_n++;
			snprintf(buf, sizeof(buf), "BOOTARM miss %s (declared only, func=0 sym=%d)\n",
				boot_syms[i], si);
		}
		else
		{
			miss_n++;
			snprintf(buf, sizeof(buf), "BOOTARM miss %s\n", boot_syms[i]);
		}
		logLine(buf);
	}

	/* Call identity to prove KERNEL ARM code runs on device. */
	uint32_t id_fv = gk_func_value("identity");
	uint32_t id_r = 0;
	if (id_fv && gk_ee_base)
	{
		uint32_t ee = (uint32_t)(uintptr_t)gk_ee_base;
		uint32_t symtab = ee + GK_SYMTAB_OFF;
		id_r = gk_call1((const void*)(gk_ee_base + id_fv), gk_ee_base, 0, symtab, 42);
		snprintf(buf, sizeof(buf),
			"BOOTARM call identity(42)=%lu expect=42 %s\n",
			(unsigned long)id_r, id_r == 42 ? "OK" : "FAIL");
		logLine(buf);
	}
	else
		logLine("BOOTARM call identity SKIP (not linked)\n");

	snprintf(buf, sizeof(buf),
		"BOOT walk KERNEL=%d GAME=%d; ARM kernel objs linked have=%d miss=%d kdisp=%d play=%d\n",
		wk, wg, have_n, miss_n, have_kdisp, have_play);
	logLine(buf);

	if (!have_kdisp || id_r != 42)
	{
		logLine("BOOT verdict=NEED-ARM-OBJECTS\n");
		JakWitnessBootVerdict(JAK_VERDICT_NEED_ARM_OBJECTS); // Build 69 (Witness K6)
		logFlush();
		bottomUiSetHeadline("BOOT", "Need ARM objects", "kernel slice incomplete");
		bottomUiSetStatus("NEED-ARM-OBJECTS");
		bottomUiSetLoad(0.85f, "STEP", "goalc", "", "", "", "");
		bottomUiPresent();
		uiPresent(0.85f, 0.0f);
		return;
	}

	/* Build 62: the GAME ladder reaches main.o; play (level.gc) links.
	 * It is NOT called yet -- display-loop and the level/DGO loader are
	 * still missing, so calling play would jump into null functions. */
	/* Build 64: the unwrapped debug-segment block must have built
	 * *entity-debug-inspect* from the global heap at top level. */
	{
		uint32_t edi = gk_sym_value("*entity-debug-inspect*");
		snprintf(buf, sizeof(buf), "BOOTARM sym *entity-debug-inspect* val=0x%lx %s\n",
			(unsigned long)edi, (edi >= GK_GLOBAL_OFF && edi < GK_GLOBAL_OFF + GK_GLOBAL_SIZE) ? "OK (global heap)" : "UNSET");
		logLine(buf);
	}
	/* Build 69: first real DGO load. TITLE.DGO is the boot path's
 * own file (title-obs / title-start live there). The load runs
 * from C into the level arena; the GOAL bridge (dgo-load) is
 * registered for the day play calls it. No top-level of any
 * loaded object is executed: title-obs is MIPS. */
	bottomUiSetHeadline("BOOT", "Loading TITLE.DGO", "dgo-load + link");
	bottomUiSetLoad(0.95f, "STEP", "dgo", "", "", "", "");
	bottomUiSetStatus("DGO-LOAD");
	bootProgressDebug(0.95f);
	gk_dgo_arena_init();
#if !defined(JAK_ARENA_HEAP) || !JAK_ARENA_HEAP
	gk_dgo_result dgo_res;
	int dgo_rc = gk_dgo_load_c("TITLE.DGO",
		GK_DGO_FLAG_OUTPUT_LOAD | GK_DGO_FLAG_OUTPUT_LOAD_TRUE, &dgo_res);
	snprintf(buf, sizeof(buf),
		"BOOT dgo TITLE rc=%d linked=%lu partial=%lu code=%lu heap_cur=0x%lx\n",
		dgo_rc, (unsigned long)dgo_res.linked, (unsigned long)dgo_res.partial,
		(unsigned long)dgo_res.code_objs,
		(unsigned long)gk_dgo_arena_heap()->current);
	logLine(buf);
	logFlush();
#endif
	int have_dloop = gk_func_value("display-loop") != 0;
#if defined(JAK_ARENA_HEAP) && JAK_ARENA_HEAP
	/* The link tests below are the port's own and nothing reads what they
	 * leave; the game loads TITLE, VI1 and INT itself, into its level heaps.
	 * The C heap has the memory they filled. */
	logLine("BOOT dgo link tests left out: their memory is the C heap's (JAK_ARENA_HEAP)\n");
	logLine(have_play && have_dloop
		? "BOOT verdict=DISPLAY-LOOP-LINKED (play + display-loop linked; neither called)\n"
		: "BOOT verdict=NEED-PLAY\n");
	JakWitnessBootVerdict(have_play && have_dloop ? JAK_VERDICT_DISPLAY_LINKED : JAK_VERDICT_NEED_PLAY);
	logFlush();
#else
	if (dgo_rc == 0 && dgo_res.linked == 13 && dgo_res.partial == 0)
	{
		logLine("BOOT verdict=DGO-LINKED (TITLE.DGO loaded+linked; play + display-loop linked; neither called)\n");
		JakWitnessBootVerdict(JAK_VERDICT_DISPLAY_LINKED); // Build 69 (Witness K6): the frozen verdict enum has no DGO id; this line asserts the same linked-not-called facts
	}
	else
	{
		if (have_play && have_dloop)
		{
			logLine("BOOT verdict=DISPLAY-LOOP-LINKED (play + display-loop linked; neither called)\n");
			JakWitnessBootVerdict(JAK_VERDICT_DISPLAY_LINKED); // Build 69 (Witness K6)
		}
		else if (have_play)
		{
			logLine("BOOT verdict=PLAY-LINKED (not called; display-loop pending)\n");
			JakWitnessBootVerdict(JAK_VERDICT_PLAY_LINKED); // Build 69 (Witness K6)
		}
		else
		{
			logLine("BOOT verdict=NEED-PLAY\n");
			JakWitnessBootVerdict(JAK_VERDICT_NEED_PLAY); // Build 69 (Witness K6)
		}
		logLine("BOOT dgo-verdict=FAIL (see DGO lines above)\n");
	}
	logFlush();
	{ /* Build 71 stretch probe: link one real level DGO (VI1.DGO, the
	     linker's worst measured file) through the proven path and report
	     its verdict line (printed by gk_dgo_load_c itself). Runs after
	     the BOOT verdict is flushed; can only add log lines. */
		gk_dgo_result vi1_res;
		char vbuf[256];
		int vi1_rc = gk_dgo_load_c("VI1.DGO",
			GK_DGO_FLAG_OUTPUT_LOAD | GK_DGO_FLAG_OUTPUT_LOAD_TRUE, &vi1_res);
		snprintf(vbuf, sizeof(vbuf),
			"BOOT dgo VI1 layout=GOAL rc=%d objs=%lu typed=%lu linked=%lu partial=%lu code=%lu heap_cur=0x%lx\n",
			vi1_rc, (unsigned long)vi1_res.objs, (unsigned long)vi1_res.typed_tops, (unsigned long)vi1_res.linked, (unsigned long)vi1_res.partial,
			(unsigned long)vi1_res.code_objs,
			(unsigned long)gk_dgo_arena_heap()->current);
		logLine(vbuf);
		/* Build 78: the data objects now sit in the PS2 layout the game's
		 * compiled code reads (object = type word + 4); say it on screen. */
		{
			char hl[64];
			snprintf(hl, sizeof(hl), "VI1 %lu/%lu data linked", (unsigned long)vi1_res.linked,
				(unsigned long)(vi1_res.objs - vi1_res.code_objs));
			bottomUiSetHeadline("BOOT", vi1_rc == 0 ? hl : "VI1.DGO not found", "your disc files");
		}
		logFlush();
	}
	{ /* Build 72 stretch probe: one notch deeper on the game's own
	     load path -- after VI1 links, link a second level DGO (INT.DGO,
	     the intro level the game loads first on a new game) into the
	     same arena through the same proven path, and report its
	     verdict line. Runs after the VI1 verdict is flushed; can only
	     add log lines. */
		gk_dgo_result int_res;
		char ibuf[256];
		int int_rc = gk_dgo_load_c("INT.DGO",
			GK_DGO_FLAG_OUTPUT_LOAD | GK_DGO_FLAG_OUTPUT_LOAD_TRUE, &int_res);
		snprintf(ibuf, sizeof(ibuf),
			"BOOT dgo INT layout=GOAL rc=%d objs=%lu typed=%lu linked=%lu partial=%lu code=%lu heap_cur=0x%lx\n",
			int_rc, (unsigned long)int_res.objs, (unsigned long)int_res.typed_tops, (unsigned long)int_res.linked, (unsigned long)int_res.partial,
			(unsigned long)int_res.code_objs,
			(unsigned long)gk_dgo_arena_heap()->current);
		logLine(ibuf);
		logFlush();
	}
#endif
	/* Build 84 lane 7 B-2 (restored in attempt 12; the attempt-9
	 * B83 splice had reverted this paint): the boot ladder's tail
	 * is the title load, not the stale "Need play" stage. */
	bottomUiSetHeadline("LOADING", "Loading title", "TITLE.DGO");
	bottomUiSetStatus("Loading title");
	bottomUiSetLoad(0.95f, "STEP", "title", "PLAY", "ok", "KDISP", "ok");
	bootProgressDebug(0.95f);
	/* Build 80: the boot path now starts the game and shows it. B79's
	 * live loop sat in the PROPER entry only, which the boot never
	 * reaches, so the hardware run drew nothing. */
	gameStartAndShow();
}

// ---------------------------------------------------------------------------
// Build 79: the game's own frames on the top screen.
#include "gs_ps2.h"
#include "gs_raster.h"
static void topBlitRgb(const uint8_t* rgb)
{
	u16 w = 0, h = 0;
	u8* fb = gfxGetFramebuffer(GFX_TOP, GFX_LEFT, &w, &h);
	if (!fb)
		return;
	/* top framebuffer: BGR8, rotated; screen (sx, sy) at (sx*240 + 239-sy)*3 */
	for (int sx = 0; sx < GS_RASTER_W; sx++)
	{
		u8* col = fb + (size_t)sx * 240u * 3u;
		for (int sy = 0; sy < GS_RASTER_H; sy++)
		{
			const uint8_t* p = &rgb[((size_t)sy * GS_RASTER_W + (size_t)sx) * 3u];
			u8* o = col + (size_t)(239 - sy) * 3u;
			o[0] = p[2]; o[1] = p[1]; o[2] = p[0];
		}
	}
}

/* Private source-output smoke only: generated coordinates stay out of Git. */
#include "gk-native-boundaries.h"
#include "gk-native-cpad.h"
#include "gk-native-card-reader.h"
extern bool gk_bind_rope_foreground_cache(void);
extern bool gk_install_native_background(void);
extern bool gk_install_native_particle_frustum(void);
extern bool gk_install_native_moving_sphere(void);
extern bool gk_install_native_primitive_sweep(void);
extern bool gk_install_native_world_joints(void);
extern bool gk_install_restored_training_lift(void);
extern bool gk_install_native_background_y(void);
extern bool gk_source_field_journal(bool gpu_top);
static uint32_t source_boundary_cell(const char* name)
{
    const int i=gk_sym_index(name);
    return i < 0 ? 0 : GK_SYMTAB_OFF+(GK_SYM_RESERVED+(uint32_t)i)*GK_SYM_SLOT;
}
extern uint32_t gk_find_static_data_symbol(const char *name);
static uint32_t source_boundary_named(const char *name)
{
    if(!strcmp(name,"#f"))return GK_SYMTAB_OFF;
    const uint32_t c=source_boundary_cell(name);
    return c?c:gk_find_static_data_symbol(name);
}
#include "private-coast-authored.inc"
static int source_boundary_installed;
static bool source_card_installed;
bool gk_install_standard_ground_material(void);
static void source_preflight_boundary_install(void)
{
    (void)gk_install_standard_ground_material();
    if(gk_install_native_particle_frustum())
        logLine("SOURCE native particle frustum restored\n");
    logLine(gk_install_native_cpad()?"SOURCE replacement pad service installed\n": "SOURCE native pad service retained or unavailable\n");
    logLine(gk_install_native_background()?"SOURCE background decoder installed\n":"SOURCE background decoder unavailable\n");
    if(gk_install_native_moving_sphere())
        logLine("SOURCE native swept triangle service restored\n");
    if(gk_install_native_background_y())
        logLine("SOURCE native y-probe installed\n");
    if(gk_install_native_primitive_sweep())
        logLine("SOURCE native primitive sweep installed\n");
    (void)gk_install_native_world_joints();
    (void)gk_install_restored_training_lift();
    const bool rope=gk_bind_rope_foreground_cache();
    logLine(rope?"SOURCE bridge callbacks linked\n":"SOURCE bridge callbacks unavailable\n");
    source_boundary_installed=source_install_coast();
    logLine(source_boundary_installed?"SOURCE authored Beach boundary added by stock constructor\n":
                                     "SOURCE retained existing list or boundary setup refused\n");
}

#include "gk-cinema-voice.h"
#include "gk-native-gameplay-audio.h"
#if JAK_MUSIC
#include "gk-native-music.h"
#endif
/* Internal geometry loading must not replace authored PS2 visuals or
   the Field Journal with the old bring-up progress displays. */
static bool source_load_original_scene_data(void)
{
    const bool prev=source_hot_scene_load;
    source_hot_scene_load=true;
    const bool loaded=loadRealData();
    source_hot_scene_load=prev;
    return loaded;
}
#include "native-source-world.inc"
#include "native-source-bridge-birth.inc"
bool gk_source_opening_a_position(uint32_t *out);
void gk_source_opening_picture_submitted(unsigned part,unsigned artist);
bool gk_source_opening_bc_position(unsigned *part,uint32_t *out);
bool gk_source_intro_owns_level_boundaries(void);
#include "native-source-opening-target-post.inc"
#include "native-source-opening-c-release.inc"
#include "native-source-opening-camera.inc"
#include "native-source-opening-misty-sky.inc"
#include "native-source-training-draw-tail.inc"
#if JAK_MIPS2C
extern void gk_m2c_perf_report(unsigned n);
extern void gk_m2c_perf_clear(void);
#endif
#include "native-source-opening-bc-camera.inc"
#include "native-startup-picture.inc"
#include "native-source-opening-b-admission.inc"
#include "native-beach-vis-binding.inc"
extern bool gk_resume_native_training_wait(void);
static void liveLoadFont(const void* ee, uint32_t symtab);
static void gameLiveLoop(const void* kdisp, const void* ee, uint32_t symtab)
{
	static uint8_t img[GS_RASTER_W * GS_RASTER_H * 3];
	char buf[256];
	uint32_t hud = gk_func_value("gk-b79-hud");
	uint32_t titlechk = gk_func_value("gk-b84-titlechk");
	uint32_t atwait = gk_func_value("gk-b84-at-title-wait");
	/* Build 84 attempt 12: B84's device-loop semantics, restored on
	 * top of the attempt-9 B83 splice (which had reverted them to
	 * B83's): lane 7's LIVE Witness stamps + hold-START exit +
	 * BUI_TITLE states + gk-b79-hud gating on title-presented, and
	 * lane 3's R5 in-loop TITLECHK receipts (frame 300 + the
	 * title-presented sample). Sources: b84-lanes/lane7-ux-bottom.md
	 * sections 3.2/4 and the gk-b84-titlechk / gk-b84-at-title-wait
	 * docstrings in tools/rung3/b84-title-tests.gc ("The LIVE loop
	 * polls this at 1 Hz"). Attempt 11's r9 fix and the (play #t #t)
	 * flow are untouched. */
	logLine("LIVE begin (normal START controls and HOME handling)\n");
#if defined(JAK_SHOW_BOOT_DIAGNOSTICS) && JAK_SHOW_BOOT_DIAGNOSTICS
    bottomUiSetHeadline("LOADING", "Loading title", "TITLE.DGO");
    bottomUiSetStatus("Loading title");
    bottomUiPresent();
#endif
	if (logFile)
		fflush(logFile);
	uint32_t frames = 0;
	int font_done = 0;
	int title_presented = 0;
#if defined(JAK_SHOW_BOOT_DIAGNOSTICS) && JAK_SHOW_BOOT_DIAGNOSTICS
	int menu_input = 0;
#endif
    extern bool gk_source_journal_load_packaged_assets(void);
    gk_native_camera_input_init();
    gk_dgo_tail_set_core(aff_loader_core);
#if JAK_MUSIC
    gk_native_music_set_core(aff_loader_core);
#endif
    gk_dgo_startup_str_prime();
    (void)gk_source_journal_load_packaged_assets();
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
    u64 previous=0, cadence=0, worst=0, cpu=0, audio=0, render=0, wait=0;
    u64 blank=0, queue=0, tris=0, draws=0, words=0;
    unsigned n=0, over=0;
    bool was_training=false;
#endif
	while (aptMainLoop())
	{
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
        const u64 begin_tick=svcGetSystemTick();
        source_frame_acquire_ticks=source_frame_vblank_ticks=0;
        source_frame_queue_us=source_frame_cmd_words=0;
#endif
		hidScanInput(); /* START stays game input; normal HOME/exit stays intact. */
        gk_native_camera_input_scan();
        source_follow_orbit_tick(title_presented&&!gk_source_intro_owns_level_boundaries());
#if defined(JAK_SHOW_BOOT_DIAGNOSTICS) && JAK_SHOW_BOOT_DIAGNOSTICS
		if (title_presented && !menu_input && hidKeysDown())
		{
			menu_input = 1;
			bottomUiSetStatus("Main menu");
			bottomUiPresent();
		}
#endif
#if JAK_TITLE_GAME
		static bool title_drawn; /* the title's own picture is up: no boot text over it */
#else
		const bool title_drawn=false;
#endif
		if (hud && !title_presented && !title_drawn)
			gk_call1((const void*)(gk_ee_base + hud), ee, 0, symtab, 0);
        gk_native_options_frame();
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
        static unsigned watch_frame;
        char watch_when[40];
        snprintf(watch_when, sizeof watch_when, "frame %u's start", ++watch_frame);
        gk_engine_symbols_watch(watch_when);
#endif
        const u64 dispatch_tick=svcGetSystemTick();
		if(title_presented){
            uint32_t pid=0,old_post=0;
            const uint32_t scoped=source_open_scoped_target_post(&pid,&old_post);
            source_opening_check_c_release();
            const uint32_t native_draw_hook=source_training_begin_native_draw_tail();
            source_native_dispatch_allow_original_opening(kdisp,ee,symtab);
            source_training_end_native_draw_tail(native_draw_hook);
            source_opening_end_c_release();
            source_open_restore_target_post(scoped,pid,old_post);
        }
#if JAK_TITLE_GAME
		else{
            /* the draw hook from the title's first frame on */
            const uint32_t native_draw_hook=source_training_begin_native_draw_tail();
            gk_call1(kdisp, ee, 0, symtab, 0);
            source_training_end_native_draw_tail(native_draw_hook);
        }
#else
		else gk_call1(kdisp, ee, 0, symtab, 0);
#endif
#if defined(JAK_LEVEL_CODE) && JAK_LEVEL_CODE
        snprintf(watch_when, sizeof watch_when, "frame %u's processes", watch_frame);
        gk_engine_symbols_watch(watch_when);
#endif
        const u64 dispatch_elapsed=svcGetSystemTick()-dispatch_tick;
        source_training_dispatch_work=title_presented?dispatch_elapsed:0;
        if (!source_card_installed && title_presented && gk_install_native_card_reader())
        {
            source_card_installed=true;
            logLine("SOURCE native card reader installed in the original Load Game screen\n");
        }
        if (source_boundary_installed && title_presented)
        {
            source_follow_beach_vis_symbol();
            /* The original intro has explicit want-levels and display-level
               commands. Do not race them with the 3DS gameplay camera's
               extra invocation of the standard walk-boundary pass. */
            if(!gk_source_intro_owns_level_boundaries())source_boundary_rendered_eye_tick();
        }
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
        const u64 audio_tick=svcGetSystemTick();
#endif
        gk_cinema_voice_pump();
        gk_native_sfx_pump();
#if JAK_MUSIC
        gk_native_music_pump();
#endif
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
        const u64 audio_elapsed=svcGetSystemTick()-audio_tick;
#endif
        if(title_presented)source_bridge_birth_tick();
        if(title_presented)source_commit_native_level_event();
        gs_frame* f = gs_last_frame();
        extern bool gk_source_journal_prompt_active(void);
        const float film_time=(float)frames/60.0f;
        source_d2_async_reap(false);
    source_level_census();
#if JAK_OPENING_GAME
    /* Stand-in 4: the opening's shots from the game itself (its camera,
       its actors, the levels' own ground) through the general path, in
       place of the track-file cameras and baked stages; the B/C path's
       idle clean-up still runs. The opening's voice waits for a first
       picture of its part, which the general path's frame now is. */
#if JAK_TITLE_GAME
    const bool authored=false;
    source_title_game_tick(atwait,ee,symtab);
    (void)source_render_startup_picture;
#else
    const bool authored=source_render_startup_picture(atwait,ee,symtab);
#endif
    (void)source_render_opening_a;(void)source_render_opening_bc;
    if(!authored){
        source_d2_async_reap(!gk_source_intro_owns_level_boundaries());
        source_d2_ground_reap(!gk_source_intro_owns_level_boundaries());
        if(!gk_source_intro_owns_level_boundaries())source_opening_eyes_clear();
    }
#else
    const bool authored=source_render_startup_picture(atwait,ee,symtab)||source_render_opening_a(film_time)||source_render_opening_bc(film_time);
#endif
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
        const u64 render_tick=svcGetSystemTick();
        const u64 terrain_tris_before=cull_stat_tris, terrain_draws_before=cull_stat_draws;
#endif
        const bool gameplay=!authored&&source_render_world(film_time);
#if JAK_OPENING_GAME
        if(gameplay&&gk_source_intro_owns_level_boundaries())
            for(unsigned part=0;part<6u;++part)gk_source_opening_picture_submitted(part,0u);
#endif
#if JAK_TITLE_GAME
        title_drawn=gameplay;
        if(gameplay)source_title_game_drawn();
#endif
        if(!gameplay||source_world_id!=1){source_training_previous_work=0;guide_leave();}
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
        const u64 render_elapsed=svcGetSystemTick()-render_tick;
        const bool training=gameplay&&source_world_id==1&&source_world_frames>2;
        if(training&&was_training) {
            const u64 period=begin_tick-previous;
            cadence+=period; if(period>worst)worst=period;
            over+=(period>8937449ULL); /* 1/30 s at 268123480 ticks/s */
            cpu+=dispatch_elapsed;audio+=audio_elapsed;render+=render_elapsed;
            wait+=source_frame_acquire_ticks;blank+=source_frame_vblank_ticks;
            queue+=source_frame_queue_us;tris+=cull_stat_tris-terrain_tris_before;
            draws+=cull_stat_draws-terrain_draws_before;words+=source_frame_cmd_words;
            if(++n==120){
                /* Integer-only reporting to avoid ARM variadic floating point issues. */
                gk_logf("TRAINPERF frame=%lu n=%u over33=%u cadence_us=%llu worst_us=%llu goal_us=%llu audio_us=%llu world_us=%llu acquire_us=%llu",
                    (unsigned long)frames,n,over,
                    (unsigned long long)(cadence*1000000ULL/268123480ULL/n),
                    (unsigned long long)(worst*1000000ULL/268123480ULL),
                    (unsigned long long)(cpu*1000000ULL/268123480ULL/n),
                    (unsigned long long)(audio*1000000ULL/268123480ULL/n),
                    (unsigned long long)(render*1000000ULL/268123480ULL/n),
                    (unsigned long long)(wait*1000000ULL/268123480ULL/n));
                gk_logf("TRAINQUEUE frame=%lu n=%u vblank_us=%llu fence_us=%llu prev_queue_us=%llu terrain_tris=%llu terrain_draws=%llu cmd_words=%llu",
                    (unsigned long)frames,n,
                    (unsigned long long)(blank*1000000ULL/268123480ULL/n),
                    (unsigned long long)((wait-blank)*1000000ULL/268123480ULL/n),
                    (unsigned long long)(queue/n),(unsigned long long)(tris/n),
                    (unsigned long long)(draws/n),(unsigned long long)(words/n));
                source_tail_report(n);
#if JAK_MIPS2C
                gk_m2c_perf_report(n);
#endif
                {
                    extern uint64_t gs_submit_ticks;
                    unsigned long long oc[3]={0,0,0};
#if JAK_OCEAN
                    for(unsigned i=0;i<3u;++i){oc[i]=ocean_perf[i]*1000000ULL/268123480ULL/n;ocean_perf[i]=0;}
#endif
                    gk_logf("GSPERF us per frame: chain_walk=%llu ocean_texture=%llu ocean_mid=%llu ocean_near=%llu",
                            (unsigned long long)(gs_submit_ticks*1000000ULL/268123480ULL/n),oc[0],oc[1],oc[2]);
                    gs_submit_ticks=0;
                }
                n=over=0;cadence=worst=cpu=audio=render=wait=blank=queue=tris=draws=words=0;
            }
        }else{
            n=over=0;cadence=worst=cpu=audio=render=wait=blank=queue=tris=draws=words=0;
            memset(source_tail_ticks,0,sizeof source_tail_ticks);
            {extern uint64_t gs_submit_ticks;gs_submit_ticks=0;}
#if JAK_OCEAN
            memset(ocean_perf,0,sizeof ocean_perf);
#endif
#if JAK_MIPS2C
            gk_m2c_perf_clear();
#endif
        }
        previous=begin_tick;was_training=training;
#endif
        if(!authored&&(gameplay||title_presented)){
            const bool prompt=gk_source_journal_prompt_active();
            if(prompt||(gameplay&&(frames&7u)==0))
                (void)gk_source_field_journal(gameplay && source_world_id==1);
        }
        if(!authored&&!gameplay)
        {
          gs_raster_frame(f,img,0);
          topBlitRgb(img);
          gfxFlushBuffers();
          gfxScreenSwapBuffers(GFX_TOP,false);
          gspWaitForVBlank();
        }
        /* Check the stock waiter only after actual rendering and presentation. */
        if(title_presented&&!gk_source_intro_owns_level_boundaries())
            (void)gk_resume_native_training_wait();

		frames++;
		if ((frames % 60) == 0)
		{
			/* Lane 7 section 3.2: LIVE Witness heartbeat, after the
			 * frame is genuinely presented (vblank + swap return). */
			JakWitnessStamp(JAK_WP_SUBMIT);
			JakWitnessStamp(JAK_WP_SWAP_RET);
			/* Lane 7 B-3 + lane 3: poll the title-presented signal
			 * at 1 Hz; the frame it first reads true, the hud
			 * overlay retires, the bottom screen enters BUI_TITLE,
			 * and a full TITLECHK receipt lands in the log. */
			if (!title_presented && atwait &&
			    gk_call1((const void*)(gk_ee_base + atwait), ee, 0, symtab, 0))
			{
				title_presented = 1;
				logLine("LIVE title presented (target in target-title-wait)\n");
#if defined(JAK_SHOW_BOOT_DIAGNOSTICS) && JAK_SHOW_BOOT_DIAGNOSTICS
				bottomUiSetState(BUI_TITLE);
				bottomUiSetStatus("Title");
				bottomUiPresent();
#endif
				if (titlechk)
					gk_call1((const void*)(gk_ee_base + titlechk), ee, 0, symtab, 0);
				if (logFile)
					fflush(logFile);
			}
		}
		if (frames == 300 && titlechk)
		{
			/* Lane 3 R5: TITLECHK at LIVE frame 300 (device). */
			gk_call1((const void*)(gk_ee_base + titlechk), ee, 0, symtab, 0);
			if (logFile)
				fflush(logFile);
		}
		if (frames <= 3 || frames % 300 == 0)
		{
			snprintf(buf, sizeof(buf), "LIVE frame=%lu gs-frames=%lu prims=%lu verts=%lu draws=%lu\n",
			         (unsigned long)frames, (unsigned long)gs_frames_submitted(),
			         f ? (unsigned long)f->prims : 0ul, f ? (unsigned long)f->verts : 0ul,
			         f ? (unsigned long)f->draws : 0ul);
			logLine(buf);
			if (logFile)
				fflush(logFile);
		}
		if (frames == 120 && !font_done)
		{
			font_done = 1;
			liveLoadFont(ee, symtab); /* Build 82: font only, no GAME.CGO reload */
		}
	}
	gk_native_camera_input_exit();
	source_coast_prefetch_discard(true);
	gk_dgo_tail_shutdown();
	source_d2_async_reap(true); /* no active buffer is freed on cancellation */
	gk_dgo_startup_str_clear();
	snprintf(buf, sizeof(buf), "LIVE end frames=%lu\n", (unsigned long)frames);
	logLine(buf);
	if (logFile)
		fflush(logFile);
}

/* Your GAME.CGO: its texture pages (the font among them) link in the PS2
 * layout and run their own relocate method, which registers and uploads
 * them; then the game's font setup finds its font. Runs after the first
 * 120 live frames (logged and flushed first), so a crash here still
 * leaves the text visible as a bar for two seconds. The level arena is
 * reset first: VI1/INT were placed there only as the B78 link proof. */
static void liveLoadFont(const void* ee, uint32_t symtab)
{
	/* Build 82: the font page (tpage 1278, setup-font-texture!'s page
	 * #x4fe) comes in with ART.CGO, which the game's own play now loads
	 * and relocates. B81 reset the level arena and re-read all of
	 * GAME.CGO over it here: that overwrote every page and art group
	 * the game had just registered (and its code objects replaced ARM
	 * functions -> crash). Now: no reload, only the game's font setup. */
	char buf[256];
	uint32_t ft = gk_sym_value("*font-texture*");
	int have = ft != 0 && ft != GK_SYMTAB_OFF;
	uint32_t fr = have ? 1u : 0u;
	if (!have)
	{
		uint32_t fs = gk_func_value("gk-b79-font-setup");
		fr = fs ? gk_call1((const void*)(gk_ee_base + fs), ee, 0, symtab, 0) : 0;
	}
	snprintf(buf, sizeof(buf), "LIVE font %s (from ART.CGO, %s)\n",
	         fr == 1 ? "found (text uses your font)" : "missing (text draws as bars)",
	         have ? "game set it up" : "set up here");
	logLine(buf);
	if (logFile)
		fflush(logFile);
}


static void gameStartAndShow(void)
{
	char buf[160];
	const void* ee = (const void*)gk_ee_base;
	uint32_t symtab = GK_SYMTAB_OFF;
	uint32_t play_fv = gk_sym_value("play");
	uint32_t kd = gk_sym_value("kernel-dispatcher");
	if (!gk_ee_base || !play_fv || !kd)
	{
		logLine("LIVE skip (play or kernel-dispatcher not linked)\n");
		return;
	}
	gk_threads_late();
	/* Build 84 (lane 3 step 2): call play the retail way -- NO display
	 * pre-spawn (it made play skip its level-load block), (play #t #t)
	 * so init-game spawns the target at title-start. First make sure
	 * *kernel-boot-message* is 'play (else play's startup level is
	 * 'demo): TITLECHK in the log is the receipt (lane 3 step 0). */
	{
		int pi = gk_sym_index("play");
		uint32_t play_sym = pi >= 0 ? GK_SYMTAB_OFF + (GK_SYM_RESERVED + (uint32_t)pi) * GK_SYM_SLOT : 0;
		if (play_sym && gk_sym_value("*kernel-boot-message*") != play_sym)
		{
			gk_set_sym_value("*kernel-boot-message*", play_sym);
			logLine("LIVE bootmsg set to 'play\n");
		}
	}
	{
		{
			uint32_t fixstr = gk_func_value("gk-b84-fix-strings");
			if (fixstr)
				gk_call1((const void*)(gk_ee_base + fixstr), ee, 0, symtab, 0);
		}
		uint32_t fixlist = gk_func_value("gk-b84-fix-level-list");
		if (fixlist)
			gk_call1((const void*)(gk_ee_base + fixlist), ee, 0, symtab, 0);
		gk_b84_fix_infos(); /* Build 84 attempt 2: continues chains */
	}
	source_preflight_boundary_install();
	logLine("LIVE play call (play #t #t)\n");
	if (logFile)
		fflush(logFile);
	uint32_t tt = GK_SYMTAB_OFF + GK_SYM_SLOT; /* #t */
	uint32_t pr = gk_call2((const void*)(gk_ee_base + play_fv), ee, 0, symtab, tt, tt);
	snprintf(buf, sizeof(buf), "LIVE play returned 0x%lx\n", (unsigned long)pr);
	logLine(buf);
	{
		uint32_t titlechk = gk_func_value("gk-b84-titlechk");
		if (titlechk)
			gk_call1((const void*)(gk_ee_base + titlechk), ee, 0, symtab, 0);
	}
	if (logFile)
		fflush(logFile);
	gameLiveLoop((const void*)(gk_ee_base + kd), ee, symtab);
}

static void properProof(const bool* avail)
{
	char buf[320];
	int fails = 0;   /* rung-1 checks */
	int mfails = 0;  /* math regression */
	int pfails = 0;  /* process checks (B33 + rung 1) */
	int r2fails = 0; /* rung-2 checks (PROPER-2) */
	int r3fails = 0; /* rung-3 game-math checks (PROPER-3, Build 40) */
	bool pre_load = false, post_load = false;

	gk_log_sink = logLine;
	for (int i = 0; i < PROPER_EXPECT_N; i++)
		proper_expect[i].got = 0;
	proper_fail_lines = 0;
	proper_track = true;
	bool saved_lossless = log_lossless;
	log_lossless = true;
	u64 dropped0 = log_ring_dropped;
	log_lossless_waits = 0;
	logLine("PROPER begin (gk-lite kernel proof, Build 40 / PROPER-2 rung 2 + PROPER-3 rung 3 game math)\n");

	/* (0) the load split, pre-kernel: the selector's own path */
	if (avail[0])
	{
		applyLevel(&LEVELS[0]);
		visit_walk = false;
		log_flush_load = true;
		pre_load = loadLevelData(&LEVELS[0]);
		log_flush_load = false;
		snprintf(buf, sizeof(buf), "PROPER load-split pre-kernel village1=%s\n",
			pre_load ? "OK" : "FAILED (see LOADFAIL)");
		logLine(buf);
		if (pre_load)
			unloadLevel();
	}
	else
		logLine("PROPER load-split pre-kernel SKIPPED (village1 bundle absent)\n");

	gk_init();
	if (!gk_ee_base)
	{
		/* Build 40: the EE block now comes from the app heap; if it
		 * cannot be had, say so and stop the proof (no null calls). */
		proper_track = false;
		log_lossless = saved_lossless;
		logLine("PROPER summary ABORTED: GK init could not allocate the 32 MiB EE block from the app heap verdict=HAS-FAILS\n");
		if (logFile)
			fflush(logFile);
		return;
	}
	{
		struct mallinfo mi = mallinfo();
		snprintf(buf, sizeof(buf), "PROPER heap app-heap arena=%lu in-use=%lu free=%lu after EE block (Build 40: EE moved out of .bss)\n",
			(unsigned long)mi.arena, (unsigned long)mi.uordblks, (unsigned long)mi.fordblks);
		logLine(buf);
	}
	/* PROPER-2: run the compiler-emitted top-level once --
	 * the corpus' define/set! construction executes here
	 * (this is what lands the *proper-rec* records now that
	 * the slices are regenerated by goalc). */
	gk_run_top_level();
	gk_census("pre-level");

	const void* ee = (const void*)gk_ee_base;
	uint32_t symtab = GK_SYMTAB_OFF;
	#define PROPER_FN(name) (const void*)(gk_ee_base + gk_func_value(name))

	/* ---- rung 1: free-list kmalloc discipline (common heap) ---- */
	{
		const uint32_t C = GK_COMMON_OFF;
		uint32_t a = gk_kmalloc_common(256);
		uint32_t b = gk_kmalloc_common(256);
		uint32_t c = gk_kmalloc_common(256);
		int ok = (a == C + 8 && b == C + 272 && c == C + 536);
		if (!ok) fails++;
		snprintf(buf, sizeof(buf), "PROPER alloc first-fit A=0x%lx B=0x%lx C=0x%lx want 0x%lx/0x%lx/0x%lx verdict=%s\n",
			(unsigned long)a, (unsigned long)b, (unsigned long)c,
			(unsigned long)(C + 8), (unsigned long)(C + 272),
			(unsigned long)(C + 536), ok ? "PASS" : "FAIL");
		logLine(buf);
		gk_kfree_common(a);
		gk_kfree_common(b);
		uint32_t dd = gk_kmalloc_common(512);
		ok = (dd == C + 8);
		if (!ok) fails++;
		snprintf(buf, sizeof(buf), "PROPER alloc coalesce D=0x%lx want 0x%lx (coalesced 520-byte block, no split) verdict=%s\n",
			(unsigned long)dd, (unsigned long)(C + 8), ok ? "PASS" : "FAIL");
		logLine(buf);
		gk_kfree_common(c);
		gk_kfree_common(dd);
		uint32_t e = gk_kmalloc_common(512);
		ok = (e == C + 8);
		if (!ok) fails++;
		snprintf(buf, sizeof(buf), "PROPER alloc restore E=0x%lx want 0x%lx (heap coalesced back to one block) verdict=%s\n",
			(unsigned long)e, (unsigned long)(C + 8), ok ? "PASS" : "FAIL");
		logLine(buf);
		gk_kfree_common(e);
		int stable = 1;
		for (int i = 0; i < 200; i++)
		{
			uint32_t x = gk_kmalloc_common(96);
			uint32_t y = gk_kmalloc_common(48);
			if (!x || !y) { stable = 0; break; }
			gk_kfree_common(x);
			gk_kfree_common(y);
		}
		uint32_t oom = gk_kmalloc_common(2u * 1024u * 1024u);
		ok = (stable && oom == 0);
		if (!ok) fails++;
		snprintf(buf, sizeof(buf), "PROPER alloc churn+oom churn-stable=%d oom=0x%lx want oom=0 verdict=%s\n",
			stable, (unsigned long)oom, ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	/* ---- rung 1: statics record fixups + the format service ---- */
	{
		uint32_t rec = gk_sym_value("*proper-rec*");
		uint32_t dot_cell = GK_SYMTAB_OFF +
			(GK_SYM_RESERVED + (uint32_t)gk_sym_index("vector-dot")) * GK_SYM_SLOT;
		uint32_t w0 = *(uint32_t*)(gk_ee_base + rec - 4);
		uint32_t w1 = *(uint32_t*)(gk_ee_base + rec + GKF(4));
		uint32_t w2 = *(uint32_t*)(gk_ee_base + rec + GKF(8));
		uint32_t w3 = *(uint32_t*)(gk_ee_base + rec + GKF(12));
		uint32_t w4 = *(uint32_t*)(gk_ee_base + rec + GKF(16));
		int ok = (rec >= GK_STATIC_OFF && rec < GK_STATIC_OFF + GK_STATIC_REGION && /* placement is the compiler's (goalc-regenerated) */
			w0 == gk_type_offset("proper-rec") && w1 == dot_cell &&
			w2 == gk_func_value("vector-dot") &&
			w3 == gk_type_offset("proper-pair") && w4 == 1234);
		if (!ok) fails++;
		snprintf(buf, sizeof(buf), "PROPER statics fixup rec=0x%lx hdr=0x%lx sym=0x%lx fn=0x%lx ty=0x%lx num=%lu verdict=%s\n",
			(unsigned long)rec, (unsigned long)w0, (unsigned long)w1,
			(unsigned long)w2, (unsigned long)w3, (unsigned long)w4,
			ok ? "PASS" : "FAIL");
		logLine(buf);
		uint32_t r = gk_call1(PROPER_FN("gk-rec-num"), ee, 0, symtab, 0);
		ok = (r == 1234);
		if (!ok) fails++;
		snprintf(buf, sizeof(buf), "PROPER statics gk-rec-num = %lu want 1234 verdict=%s\n",
			(unsigned long)r, ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	{
		proper_fmt_capture[0] = 0;
		proper_fmt_armed = 1;
		gk_log_sink = proper_capture_sink;
		uint32_t flen = gk_call1(PROPER_FN("gk-fmt-test"), ee, 0, symtab, 0);
		proper_fmt_armed = 0;
		gk_log_sink = logLine;
		int ok = (flen == 43 &&
			strcmp(proper_fmt_capture, "PROPER-FMT val=4242 hex=abc str=jak-one end\n") == 0);
		if (!ok) fails++;
		snprintf(buf, sizeof(buf), "PROPER format gk-format len=%lu want 43 line=\"PROPER-FMT val=4242 hex=abc str=jak-one end\" verdict=%s\n",
			(unsigned long)flen, ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	/* ---- rung 1: gk-new type construction ---- */
	/* Build 73: object pointer = allocation base + 4; the type
	 * tag reads at p1 - 4, fields pointer-relative. */
	{
		uint32_t p1 = gk_call2(PROPER_FN("gk-make-pair"), ee, 0, symtab, 40, 2);
		uint32_t p2 = gk_call2(PROPER_FN("gk-make-pair"), ee, 0, symtab, 1, 1);
		uint32_t h1 = *(uint32_t*)(gk_ee_base + p1 - 4);
		uint32_t f1 = *(uint32_t*)(gk_ee_base + p1 + GKF(4));
		uint32_t f2 = *(uint32_t*)(gk_ee_base + p1 + GKF(8));
		uint32_t f3 = *(uint32_t*)(gk_ee_base + p2 + GKF(4));
		uint32_t f4 = *(uint32_t*)(gk_ee_base + p2 + GKF(8));
		int ok = (p1 == GK_COMMON_OFF + 12 && p2 == p1 + 24 &&
			h1 == gk_type_offset("proper-pair") &&
			f1 == 40 && f2 == 2 && f3 == 1 && f4 == 1);
		if (!ok) fails++;
		snprintf(buf, sizeof(buf), "PROPER new pair p1=0x%lx p2=0x%lx hdr=0x%lx f=(%lu,%lu)/(%lu,%lu) verdict=%s\n",
			(unsigned long)p1, (unsigned long)p2, (unsigned long)h1,
			(unsigned long)f1, (unsigned long)f2,
			(unsigned long)f3, (unsigned long)f4, ok ? "PASS" : "FAIL");
		logLine(buf);
		gk_kfree_common(p1);
		uint32_t p3 = gk_call2(PROPER_FN("gk-make-pair"), ee, 0, symtab, 7, 7);
		ok = (p3 == p1 && *(uint32_t*)(gk_ee_base + p3 + GKF(4)) == 7 &&
			*(uint32_t*)(gk_ee_base + p3 + GKF(8)) == 7);
		if (!ok) fails++;
		snprintf(buf, sizeof(buf), "PROPER new reuse p3=0x%lx want == p1 (0x%lx), fields=(7,7) verdict=%s\n",
			(unsigned long)p3, (unsigned long)p1, ok ? "PASS" : "FAIL");
		logLine(buf);
		gk_kfree_common(p2);
		gk_kfree_common(p3);
	}
	snprintf(buf, sizeof(buf), "PROPER rung1 summary fails=%d verdict=%s\n",
		fails, fails == 0 ? "ALL-PASS" : "HAS-FAILS");
	logLine(buf);

	/* ---- PROPER-0 math, re-run as regression ---- */
	/* scratch objects in the common heap, addressed by EE offset */
	uint32_t oA = gk_kmalloc_common(64);
	uint32_t oB = gk_kmalloc_common(64);
	uint32_t oO = gk_kmalloc_common(64);
	uint32_t oM = gk_kmalloc_common(256);
	uint32_t oQ = gk_kmalloc_common(64);
	float* A = (float*)(gk_ee_base + oA);
	float* B = (float*)(gk_ee_base + oB);
	float* O = (float*)(gk_ee_base + oO);
	float* M = (float*)(gk_ee_base + oM);
	float* Q = (float*)(gk_ee_base + oQ);

	/* vector-dot */
	{
		A[0] = 1; A[1] = 2; A[2] = 3; A[3] = 0;
		B[0] = 4; B[1] = 5; B[2] = 6; B[3] = 0;
		uint32_t r = gk_call2(PROPER_FN("vector-dot"), ee, 0, symtab, oA, oB);
		int ok = (r == proper_ubits(32.0f));
		if (!ok) mfails++;
		snprintf(buf, sizeof(buf), "PROPER math vector-dot (1,2,3).(4,5,6) = %g bits=0x%08lx verdict=%s\n",
		         proper_fbits(r), (unsigned long)r, ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	/* vector-length */
	{
		A[0] = 3; A[1] = 4; A[2] = 0; A[3] = 0;
		uint32_t r = gk_call1(PROPER_FN("vector-length"), ee, 0, symtab, oA);
		int ok = (r == proper_ubits(5.0f));
		if (!ok) mfails++;
		snprintf(buf, sizeof(buf), "PROPER math vector-length (3,4,0) = %g verdict=%s\n",
		         proper_fbits(r), ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	/* vector-cross! */
	{
		A[0] = 1; A[1] = 0; A[2] = 0; A[3] = 0;
		B[0] = 0; B[1] = 1; B[2] = 0; B[3] = 0;
		gk_call3(PROPER_FN("vector-cross!"), ee, 0, symtab, oO, oA, oB);
		int ok = (O[0] == 0 && O[1] == 0 && O[2] == 1);
		if (!ok) mfails++;
		snprintf(buf, sizeof(buf), "PROPER math vector-cross! x cross y = (%g %g %g) verdict=%s\n",
		         O[0], O[1], O[2], ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	/* vector+! and vector+*! */
	{
		A[0] = 1; A[1] = 2; A[2] = 3; A[3] = 4;
		B[0] = 10; B[1] = 20; B[2] = 30; B[3] = 40;
		gk_call3(PROPER_FN("vector+!"), ee, 0, symtab, oO, oA, oB);
		int ok = (O[0] == 11 && O[1] == 22 && O[2] == 33 && O[3] == 44);
		if (!ok) mfails++;
		snprintf(buf, sizeof(buf), "PROPER math vector+! = (%g %g %g %g) verdict=%s\n",
		         O[0], O[1], O[2], O[3], ok ? "PASS" : "FAIL");
		logLine(buf);
		gk_call4(PROPER_FN("vector+*!"), ee, 0, symtab, oO, oA, oB, proper_ubits(0.5f));
		ok = (O[0] == 6 && O[1] == 12 && O[2] == 18 && O[3] == 24);
		if (!ok) mfails++;
		snprintf(buf, sizeof(buf), "PROPER math vector+*! scale=0.5 = (%g %g %g %g) verdict=%s\n",
		         O[0], O[1], O[2], O[3], ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	/* vector-normalize! (incl. the zero-vector NaN case) */
	{
		A[0] = 3; A[1] = 4; A[2] = 0; A[3] = 0;
		gk_call2(PROPER_FN("vector-normalize!"), ee, 0, symtab, oA, proper_ubits(1.0f));
		float inv = 1.0f / 5.0f;
		int ok = (proper_ubits(A[0]) == proper_ubits(3.0f * inv) &&
		          proper_ubits(A[1]) == proper_ubits(4.0f * inv) && A[2] == 0);
		if (!ok) mfails++;
		snprintf(buf, sizeof(buf), "PROPER math vector-normalize! (3,4,0) = (%g %g %g) verdict=%s\n",
		         A[0], A[1], A[2], ok ? "PASS" : "FAIL");
		logLine(buf);
		A[0] = 0; A[1] = 0; A[2] = 0; A[3] = 0;
		gk_call2(PROPER_FN("vector-normalize!"), ee, 0, symtab, oA, proper_ubits(1.0f));
		/* goalc's `/` semantics: x/0 saturates to +-FLT_MAX, so
		 * the lanes are 0 * FLT_MAX = +0. (Build 7's standalone
		 * backend used the ARM default-NaN policy instead; the
		 * game's own semantics win -- build33-worklog.) */
		ok = (proper_ubits(A[0]) == 0);
		if (!ok) mfails++;
		snprintf(buf, sizeof(buf), "PROPER math vector-normalize! (zero) bits=0x%08lx verdict=%s (goalc div semantics: +0 expected)\n",
		         (unsigned long)proper_ubits(A[0]), ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	/* vector-matrix*! */
	{
		for (int i = 0; i < 16; i++) M[i] = (i % 5 == 0) ? 1.0f : 0.0f;
		A[0] = 7; A[1] = 8; A[2] = 9; A[3] = 10;
		gk_call3(PROPER_FN("vector-matrix*!"), ee, 0, symtab, oO, oA, oM);
		int ok = (O[0] == 7 && O[1] == 8 && O[2] == 9 && O[3] == 10);
		if (!ok) mfails++;
		snprintf(buf, sizeof(buf), "PROPER math vector-matrix*! identity = (%g %g %g %g) verdict=%s\n",
		         O[0], O[1], O[2], O[3], ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	/* quaternion*! */
	{
		Q[0] = 0.5f; Q[1] = 0.5f; Q[2] = 0.5f; Q[3] = 0.5f;
		A[0] = 0; A[1] = 0; A[2] = 0; A[3] = 1;
		gk_call3(PROPER_FN("quaternion*!"), ee, 0, symtab, oO, oA, oQ);
		int ok = (O[0] == 0.5f && O[1] == 0.5f && O[2] == 0.5f && O[3] == 0.5f);
		if (!ok) mfails++;
		snprintf(buf, sizeof(buf), "PROPER math quaternion*! identity*q = (%g %g %g %g) verdict=%s\n",
		         O[0], O[1], O[2], O[3], ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	/* matrix*! */
	{
		for (int i = 0; i < 16; i++) M[i] = (i % 5 == 0) ? 1.0f : 0.0f;
		float* B2 = B; // reuse B's 64 bytes as the second matrix
		for (int i = 0; i < 16; i++) B2[i] = (float)(i + 1);
		uint32_t oD = gk_kmalloc_common(256);
		float* D = (float*)(gk_ee_base + oD);
		gk_call3(PROPER_FN("matrix*!"), ee, 0, symtab, oD, oM, oB);
		int ok = 1;
		for (int i = 0; i < 16; i++) if (D[i] != (float)(i + 1)) ok = 0;
		if (!ok) mfails++;
		snprintf(buf, sizeof(buf), "PROPER math matrix*! identity*B = B verdict=%s\n",
		         ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	snprintf(buf, sizeof(buf), "PROPER math summary fails=%d verdict=%s\n",
	         mfails, mfails == 0 ? "ALL-PASS" : "HAS-FAILS");
	logLine(buf);
	/* ---- process-model checks: PROPER-0's three, then rung 1's ---- */
	uint32_t oCell = gk_kmalloc_common(32);
	int32_t* cell = (int32_t*)(gk_ee_base + oCell);
	uint32_t ps0, pt0, pe0, ph0 = gk_catch_hits();
	gk_stats(&ps0, &pt0, &pe0);
	(void)ps0;

	/* check 1: spawn / suspend / resume */
	{
		uint32_t s0, t0, e0, s1, t1, e1;
		gk_stats(&s0, &t0, &e0);
		*cell = 0;
		gk_proc* p = gk_spawn("suspend-test", "gk-proc-suspend-test", oCell);
		if (p) gk_run_all();
		gk_stats(&s1, &t1, &e1);
		int ok = p && p->state == GK_PROC_RETURNED && p->retval == 222 &&
		         *cell == 222 && (s1 - s0) == 1;
		if (!ok) pfails++;
		snprintf(buf, sizeof(buf), "PROPER proc suspend/resume state=%s retval=%lu cell=%ld suspends=%lu verdict=%s\n",
		         p ? gk_state_name(p->state) : "NOSPAWN",
		         p ? (unsigned long)p->retval : 0ul, (long)*cell,
		         (unsigned long)(s1 - s0), ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	/* check 2: throw caught across the process boundary */
	{
		*cell = 0;
		gk_proc* p = gk_spawn("throw-test", "gk-proc-throw-test", oCell);
		if (p) gk_run_all();
		int ok = p && p->state == GK_PROC_THREW && p->throw_code == 77 && *cell == 333;
		if (!ok) pfails++;
		snprintf(buf, sizeof(buf), "PROPER proc throw state=%s code=%lu cell=%ld verdict=%s\n",
		         p ? gk_state_name(p->state) : "NOSPAWN",
		         p ? (unsigned long)p->throw_code : 0ul, (long)*cell,
		         ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	/* check 3: pool alloc + exit through the primitive */
	{
		*cell = 0;
		gk_proc* p = gk_spawn("pool-test", "gk-proc-pool-test", oCell);
		if (p) gk_run_all();
		int ok = p && p->state == GK_PROC_EXITED && *cell > 0 &&
		         (uint32_t)*cell >= p->pool_base &&
		         (uint32_t)*cell < p->pool_base + GK_POOL_SIZE &&
		         p->pool_used >= 64;
		if (!ok) pfails++;
		snprintf(buf, sizeof(buf), "PROPER proc pool+exit state=%s cell=0x%lx pool_used=%lu verdict=%s\n",
		         p ? gk_state_name(p->state) : "NOSPAWN", (long)*cell,
		         p ? (unsigned long)p->pool_used : 0ul, ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	/* rung 1 check 4: catch frame on the process' own stack */
	{
		memset(cell, 0, 32);
		gk_proc* p = gk_spawn("catch-test", "gk-proc-catch-test", oCell);
		if (p) gk_run_all();
		int ok = p && p->state == GK_PROC_RETURNED && p->retval == 777 &&
			cell[0] == 777;
		if (!ok) pfails++;
		snprintf(buf, sizeof(buf), "PROPER proc catch-frame state=%s retval=%lu cell=%ld hits-delta=%lu verdict=%s\n",
			p ? gk_state_name(p->state) : "NOSPAWN",
			p ? (unsigned long)p->retval : 0ul, (long)cell[0],
			(unsigned long)(gk_catch_hits() - ph0), ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	/* rung 1 check 5: nested catch frames */
	{
		memset(cell, 0, 32);
		gk_proc* p = gk_spawn("catch-nested-test", "gk-proc-catch-nested-test", oCell);
		if (p) gk_run_all();
		int ok = p && p->state == GK_PROC_RETURNED && p->retval == 999 &&
			cell[0] == 555 && cell[1] == 666;
		if (!ok) pfails++;
		snprintf(buf, sizeof(buf), "PROPER proc catch-nested state=%s retval=%lu cells=(%ld,%ld) verdict=%s\n",
			p ? gk_state_name(p->state) : "NOSPAWN",
			p ? (unsigned long)p->retval : 0ul,
			(long)cell[0], (long)cell[1], ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	/* rung 1 check 6: a throw with no matching frame keeps
	 * PROPER-0 semantics (the process dies THREW) */
	{
		memset(cell, 0, 32);
		gk_proc* p = gk_spawn("catch-miss-test", "gk-proc-catch-miss-test", oCell);
		if (p) gk_run_all();
		int ok = p && p->state == GK_PROC_THREW && p->throw_code == 888 &&
			cell[0] == 0;
		if (!ok) pfails++;
		snprintf(buf, sizeof(buf), "PROPER proc catch-miss state=%s code=%lu cell=%ld verdict=%s\n",
			p ? gk_state_name(p->state) : "NOSPAWN",
			p ? (unsigned long)p->throw_code : 0ul, (long)cell[0],
			ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	/* rung 1 check 7: pool free list + catch depth, from GOAL */
	{
		memset(cell, 0, 32);
		gk_proc* p = gk_spawn("pool-fl-test", "gk-proc-pool-fl-test", oCell);
		if (p) gk_run_all();
		int ok = p && p->state == GK_PROC_RETURNED && p->retval == 4242 &&
			(uint32_t)cell[0] == p->pool_base + 8 &&
			(uint32_t)cell[1] == p->pool_base + 80 &&
			(uint32_t)cell[2] == p->pool_base + 8 &&
			cell[3] == 1 && cell[4] == 0;
		if (!ok) pfails++;
		snprintf(buf, sizeof(buf), "PROPER proc pool-freelist state=%s retval=%lu cells=(0x%lx,0x%lx,0x%lx,%ld,%ld) pool=0x%lx verdict=%s\n",
			p ? gk_state_name(p->state) : "NOSPAWN",
			p ? (unsigned long)p->retval : 0ul,
			(unsigned long)(uint32_t)cell[0], (unsigned long)(uint32_t)cell[1],
			(unsigned long)(uint32_t)cell[2], (long)cell[3], (long)cell[4],
			p ? (unsigned long)p->pool_base : 0ul, ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	/* accounting across the whole proc section: throws = the
	 * B33 throw + catch 1 + nested 2 + miss 1 = 5; hits = the
	 * three in-process catches; exits = the pool test's 1 */
	{
		uint32_t ps1, pt1, pe1;
		gk_stats(&ps1, &pt1, &pe1);
		int ok = (pt1 - pt0) == 5 && (gk_catch_hits() - ph0) == 3 &&
			(pe1 - pe0) == 1;
		if (!ok) pfails++;
		snprintf(buf, sizeof(buf), "PROPER proc catch-accounting throws=%lu hits=%lu exits=%lu verdict=%s\n",
			(unsigned long)(pt1 - pt0), (unsigned long)(gk_catch_hits() - ph0),
			(unsigned long)(pe1 - pe0), ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	snprintf(buf, sizeof(buf), "PROPER proc summary fails=%d verdict=%s\n",
		pfails, pfails == 0 ? "ALL-PASS" : "HAS-FAILS");
	logLine(buf);

	/* ---- PROPER-2 (rung 2): compiler-emitted record statics,
	 * second form (static construction) ---- */
	{
		uint32_t rec2 = gk_sym_value("*proper-rec2*");
		uint32_t dot_cell = GK_SYMTAB_OFF +
			(GK_SYM_RESERVED + (uint32_t)gk_sym_index("vector-dot")) * GK_SYM_SLOT;
		uint32_t w0 = rec2 ? *(uint32_t*)(gk_ee_base + rec2 - 4) : 0;
		uint32_t w1 = rec2 ? *(uint32_t*)(gk_ee_base + rec2 + GKF(4)) : 0;
		uint32_t w2 = rec2 ? *(uint32_t*)(gk_ee_base + rec2 + GKF(8)) : 0;
		uint32_t w3 = rec2 ? *(uint32_t*)(gk_ee_base + rec2 + GKF(12)) : 0;
		uint32_t w4 = rec2 ? *(uint32_t*)(gk_ee_base + rec2 + GKF(16)) : 0;
		uint32_t r = rec2 ? gk_call1(PROPER_FN("gk-rec2-num"), ee, 0, symtab, 0) : 0;
		int ok = (rec2 != 0 &&
			w0 == gk_type_offset("proper-rec") && w1 == dot_cell &&
			w2 == 0 && /* a function value is not a static constant in GOAL: unset */
			w3 == gk_type_offset("proper-pair") && w4 == 777 && r == 777);
		if (!ok) r2fails++;
		snprintf(buf, sizeof(buf), "PROPER2 statics rec2 rec=0x%lx hdr=0x%lx sym=0x%lx fn=0x%lx ty=0x%lx num=%lu gk-rec2-num=%lu verdict=%s\n",
			(unsigned long)rec2, (unsigned long)w0, (unsigned long)w1,
			(unsigned long)w2, (unsigned long)w3, (unsigned long)w4,
			(unsigned long)r, ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	/* ---- PROPER-2: format with the real ~ syntax ---- */
	{
		proper_fmt_capture[0] = 0;
		proper_fmt_armed = 1;
		gk_log_sink = proper_capture_sink;
		uint32_t flen = gk_call1(PROPER_FN("gk-fmt2-test"), ee, 0, symtab, 0);
		proper_fmt_armed = 0;
		gk_log_sink = logLine;
		int ok = (flen == 45 &&
			strcmp(proper_fmt_capture, "PROPER-FMT2 n=4242 hex=abc ch=A s=jak-two end\n") == 0);
		if (!ok) r2fails++;
		snprintf(buf, sizeof(buf), "PROPER2 format-tilde hash-t len=%lu want 45 line=\"PROPER-FMT2 n=4242 hex=abc ch=A s=jak-two end\" verdict=%s\n",
			(unsigned long)flen, ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	{
		uint32_t str2 = gk_sym_value("*proper-str2*");
		uint32_t sbuf = gk_kmalloc_common(64);
		memset(gk_ee_base + sbuf, 0, 64);
		*(uint32_t*)(gk_ee_base + sbuf) = str2 ? *(uint32_t*)(gk_ee_base + str2 - 4) : 0; /* B78: type at -4 */
		*(uint32_t*)(gk_ee_base + sbuf + 4) = 48; /* capacity */
		uint32_t r = gk_call1(PROPER_FN("gk-fmt2-dest"), ee, 0, symtab, sbuf + 4); /* B78: string ptr = type + 4 */
		const char* txt = (const char*)(gk_ee_base + sbuf + 8);
		uint32_t lenw = *(uint32_t*)(gk_ee_base + sbuf + 4);
		int ok = (str2 != 0 && r == 21 && lenw == 21 &&
			strcmp(txt, "FMT2D v=777 s=jak-two") == 0);
		if (!ok) r2fails++;
		snprintf(buf, sizeof(buf), "PROPER2 format-tilde string-dest ret=%lu len=%lu text=\"%s\" want 21 \"FMT2D v=777 s=jak-two\" verdict=%s\n",
			(unsigned long)r, (unsigned long)lenw, txt, ok ? "PASS" : "FAIL");
		logLine(buf);
		gk_kfree_common(sbuf);
	}
	/* ---- PROPER-2: catch frames created by GOAL's own
	 * construction (gk-new from the process pool + gk-catch-arm) ---- */
	{
		uint32_t h0 = gk_catch_hits();
		memset(cell, 0, 32);
		gk_proc* p = gk_spawn("catch-form-test", "gk-proc-catch-form-test", oCell);
		if (p) gk_run_all();
		int ok = p && p->state == GK_PROC_RETURNED && p->retval == 2025 &&
			cell[0] == 2025 && cell[1] == 2025 &&
			(uint32_t)cell[2] >= p->pool_base &&
			(uint32_t)cell[2] < p->pool_base + GK_POOL_SIZE &&
			(gk_catch_hits() - h0) == 1;
		if (!ok) r2fails++;
		snprintf(buf, sizeof(buf), "PROPER2 catch-form state=%s retval=%lu cells=(%ld,%ld) frame=0x%lx pool=0x%lx hits-delta=%lu verdict=%s\n",
			p ? gk_state_name(p->state) : "NOSPAWN",
			p ? (unsigned long)p->retval : 0ul,
			(long)cell[0], (long)cell[1],
			(unsigned long)(uint32_t)cell[2],
			p ? (unsigned long)p->pool_base : 0ul,
			(unsigned long)(gk_catch_hits() - h0), ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	{
		memset(cell, 0, 32);
		gk_proc* p = gk_spawn("catch-form-disarm-test", "gk-proc-catch-form-disarm-test", oCell);
		if (p) gk_run_all();
		int ok = p && p->state == GK_PROC_RETURNED && p->retval == 3131 &&
			cell[0] == 1 && cell[2] == 0 &&
			(uint32_t)cell[1] >= p->pool_base &&
			(uint32_t)cell[1] < p->pool_base + GK_POOL_SIZE;
		if (!ok) r2fails++;
		snprintf(buf, sizeof(buf), "PROPER2 catch-form-disarm state=%s retval=%lu cells=(%ld,%ld) frame-in-pool=%d verdict=%s\n",
			p ? gk_state_name(p->state) : "NOSPAWN",
			p ? (unsigned long)p->retval : 0ul,
			(long)cell[0], (long)cell[2],
			(p && (uint32_t)cell[1] >= p->pool_base &&
			 (uint32_t)cell[1] < p->pool_base + GK_POOL_SIZE) ? 1 : 0,
			ok ? "PASS" : "FAIL");
		logLine(buf);
	}
	/* ---- PROPER-2: the process-mix soak ----
	 * 3 waves x 8 workers x 24 rounds. Predictions (stated in
	 * advance, the design's numbers): per wave suspends +192,
	 * scheduler activations +200, throws +24, catch hits +24;
	 * slot recycles +7 on wave 1 (the ladder's earlier sections
	 * leave 7 dead slots and 1 EMPTY) [CORRECTED Build 39: the ladder
 *    spawns 9 processes before the soak -- the two catch-form tests
 *    were missed -- so the 9th already recycled one slot and the soak
 *    meets 8 dead slots: +8 on every wave], +8 on waves 2-3; a 9th
	 * spawn while all slots are live fails; every worker
	 * returns 5000+seed with a clean cell; after each wave
	 * every pool is used=0 with one 262136 free block (full
	 * coalescing after churn); the common heap ends the soak
	 * exactly as it began. The soak's wall time is the rung's
	 * frame-time price: activations are the mix cycles. */
	{
		const int ROUNDS = 24;
		uint32_t scells[GK_MAX_PROCS];
		uint32_t cu0, cb0, cl0;
		gk_common_stats(&cu0, &cb0, &cl0);
		for (int i = 0; i < GK_MAX_PROCS; i++)
		{
			scells[i] = gk_kmalloc_common(64);
			memset(gk_ee_base + scells[i], 0, 64);
		}
		uint32_t rec_base = gk_recycles();
		gk_quiet = 1; /* Build 40: per-op GK lines off for the soak */
		gk_quiet_count = 0;
		u64 soak_t0 = svcGetSystemTick();
		for (int wave = 0; wave < 3; wave++)
		{
			uint32_t s0, t0, e0, h0 = gk_catch_hits(), sw0 = gk_switches();
			gk_stats(&s0, &t0, &e0);
			gk_proc* ps[GK_MAX_PROCS];
			int spawned = 0;
			for (int i = 0; i < GK_MAX_PROCS; i++)
			{
				int32_t* cp = (int32_t*)(gk_ee_base + scells[i]);
				memset(cp, 0, 64);
				cp[3] = ROUNDS;
				cp[4] = wave * 8 + i + 1; /* seed 1..24 */
				char nm[32];
				snprintf(nm, sizeof(nm), "soak-w%d-%d", wave, i);
				ps[i] = gk_spawn(nm, "gk-soak-worker", scells[i]);
				if (ps[i]) spawned++;
			}
			gk_proc* ninth = NULL;
			if (wave == 0)
				ninth = gk_spawn("soak-overflow", "gk-soak-worker", scells[0]);
			gk_run_all();
			uint32_t s1, t1, e1;
			gk_stats(&s1, &t1, &e1);
			int cells_ok = 1;
			for (int i = 0; i < GK_MAX_PROCS; i++)
			{
				int32_t* cp = (int32_t*)(gk_ee_base + scells[i]);
				uint32_t seed = (uint32_t)(wave * 8 + i + 1);
				if (!ps[i] || ps[i]->state != GK_PROC_RETURNED ||
				    ps[i]->retval != 5000u + seed ||
				    cp[0] != ROUNDS || cp[1] != ROUNDS || cp[2] != 0 ||
				    cp[5] != (int32_t)(5000u + seed) || cp[6] != 3 ||
				    cp[7] != 0)
					cells_ok = 0;
			}
			uint32_t fb, lg, fs;
			int pools_ok = 1;
			for (int i = 0; i < GK_MAX_PROCS; i++)
			{
				if (!ps[i]) { pools_ok = 0; break; }
				gk_heap_stats(&ps[i]->heap, &fb, &lg, &fs);
				if (ps[i]->heap.used_span != 0 || fb != 1 ||
				    lg != GK_POOL_SIZE - 8u)
					pools_ok = 0;
			}
			uint32_t rec_delta = gk_recycles() - rec_base;
			int ok = (spawned == GK_MAX_PROCS &&
				(wave != 0 || ninth == NULL) &&
				(s1 - s0) == 192 && (gk_switches() - sw0) == 200 &&
				(t1 - t0) == 24 && (gk_catch_hits() - h0) == 24 &&
				rec_delta == 8u && /* corrected prediction, see below */
				cells_ok && pools_ok);
			if (!ok) r2fails++;
			snprintf(buf, sizeof(buf), "PROPER2 soak wave=%d spawned=%d ninth=%s suspends=%lu switches=%lu throws=%lu hits=%lu recycles-total=%lu cells_ok=%d pools_ok=%d verdict=%s\n",
				wave, spawned, ninth ? "SPAWNED" : "NULL",
				(unsigned long)(s1 - s0), (unsigned long)(gk_switches() - sw0),
				(unsigned long)(t1 - t0), (unsigned long)(gk_catch_hits() - h0),
				(unsigned long)rec_delta, cells_ok, pools_ok,
				ok ? "PASS" : "FAIL");
			logLine(buf);
			rec_base = gk_recycles();
		}
		u64 soak_t1 = svcGetSystemTick();
		gk_quiet = 0;
		snprintf(buf, sizeof(buf), "PROPER2 soak quiet suppressed=%lu GK per-op lines (failures always print)\n", (unsigned long)gk_quiet_count);
		logLine(buf);
		double soak_ms = (double)(soak_t1 - soak_t0) / 268123.480;
		for (int i = 0; i < GK_MAX_PROCS; i++)
			gk_kfree_common(scells[i]);
		uint32_t cu1, cb1, cl1;
		gk_common_stats(&cu1, &cb1, &cl1);
		int ok = (cu1 == cu0 && cb1 == cb0 && cl1 == cl0);
		if (!ok) r2fails++;
		snprintf(buf, sizeof(buf), "PROPER2 soak common-heap before used=%lu blocks=%lu largest=%lu after used=%lu blocks=%lu largest=%lu verdict=%s\n",
			(unsigned long)cu0, (unsigned long)cb0, (unsigned long)cl0,
			(unsigned long)cu1, (unsigned long)cb1, (unsigned long)cl1,
			ok ? "PASS" : "FAIL");
		logLine(buf);
		snprintf(buf, sizeof(buf), "PROPER2 soak timing total_ms=%.2f activations=600 per-activation-us=%.1f (8 procs x 24 rounds x 3 waves; per-process bookkeeping = one gk_switch + bridge dispatch per activation; GK per-op lines quiet) verdict=INFO\n",
			soak_ms, soak_ms * 1000.0 / 600.0);
		logLine(buf);
	}
	snprintf(buf, sizeof(buf), "PROPER2 rung2 summary fails=%d verdict=%s\n",
		r2fails, r2fails == 0 ? "ALL-PASS" : "HAS-FAILS");
	logLine(buf);

	/* ---- PROPER-3 rung 3 (Build 40/41): real engine/math, bit-exact ----
	 * 28 calls into functions goalc compiled from
	 * goal_src/jak1/engine/math (vector/matrix/quaternion/trig), each
	 * output word compared with the x86 reference (gmath_expect.h,
	 * generated by gmath/gmath_ref.c with PC OpenGOAL float semantics).
	 * Build 41 adds the three G1 gap functions (matrix-transpose!,
	 * vector-deg-diff, vector-rad<-vector-deg!). */
	for (int i = 0; i < PROPER3_GMATH_CHECKS; i++)
	{
		if (!gmath_check(i, buf, sizeof(buf)))
			r3fails++;
		logLine(buf);
	}
	snprintf(buf, sizeof(buf), "PROPER3 rung3 summary checks=%d fails=%d verdict=%s\n",
		PROPER3_GMATH_CHECKS, r3fails, r3fails == 0 ? "ALL-PASS" : "HAS-FAILS");
	logLine(buf);

	/* ---- Build 41 G5: type objects + global heap, on-device ----
	 * the corpus's own top-level built *random-generator* (seed
	 * 0x666edd1e via the kernel's global heap) and *identity-matrix*
	 * (through (new 'global 'matrix) + matrix-identity!); verify the
	 * EE memory. Missing lines FAIL via the evidence table. */
	{
		uint32_t seed_cell = gk_sym_value("*random-generator*");
		uint32_t seed_val = seed_cell ? *(uint32_t*)(gk_ee_base + seed_cell + GKF(4)) : 0; /* B78 */
		snprintf(buf, sizeof(buf), "PROPER5 g5 seed=0x%08lx want=0x666edd1e verdict=%s\n",
			(unsigned long)seed_val,
			seed_val == 0x666edd1eu ? "PASS" : "FAIL");
		if (seed_val != 0x666edd1eu) r3fails++;
		logLine(buf);
		uint32_t im = gk_sym_value("*identity-matrix*");
		int im_ok = 0;
		if (im)
		{
			float* m = (float*)(gk_ee_base + im);
			im_ok = (m[0] == 1.f && m[5] == 1.f && m[10] == 1.f && m[15] == 1.f &&
				m[1] == 0.f && m[2] == 0.f && m[4] == 0.f && m[8] == 0.f);
		}
		snprintf(buf, sizeof(buf), "PROPER5 g5 identity verdict=%s\n", im_ok ? "PASS" : "FAIL");
		if (!im_ok) r3fails++;
		logLine(buf);
	}

	/* ---- census with a level resident (post-kernel arm) ---- */
	if (avail[0])
	{
		applyLevel(&LEVELS[0]);
		visit_walk = false;
		log_flush_load = true;
		post_load = loadLevelData(&LEVELS[0]);
		log_flush_load = false;
		if (post_load)
		{
			gk_census("level-resident");
			snprintf(buf, sizeof(buf), "PROPER census level-resident heap lfree=%lu chunks=%d\n",
				(unsigned long)linearSpaceFree(), num_chunks);
			logLine(buf);
		}
		else
			logLine("PROPER census level-resident SKIPPED (village1 load failed -- see LOADFAIL)\n");
		unloadLevel();
	}
	else
		logLine("PROPER census level-resident SKIPPED (village1 bundle absent)\n");

	/* Build 40: missing evidence is a failure */
	int missing = 0;
	for (int i = 0; i < PROPER_EXPECT_N; i++)
		if (proper_expect[i].got != proper_expect[i].want)
		{
			missing++;
			snprintf(buf, sizeof(buf), "PROPER evidence MISSING prefix=\"%s\" reported=%d want=%d\n",
				proper_expect[i].prefix, proper_expect[i].got, proper_expect[i].want);
			logLine(buf);
		}
	u64 dropped = log_ring_dropped - dropped0;
	proper_track = false;
	log_lossless = saved_lossless;
	bool all_ok = (mfails == 0 && pfails == 0 && fails == 0 && r2fails == 0 &&
		r3fails == 0 && post_load && missing == 0 && proper_fail_lines == 0 && dropped == 0);
	snprintf(buf, sizeof(buf), "PROPER summary math_fails=%d proc_fails=%d rung1_fails=%d rung2_fails=%d rung3_fails=%d fail_lines=%d evidence_missing=%d log_dropped=%llu lossless_waits=%lu load_pre=%s load_post=%s verdict=%s\n",
		mfails, pfails, fails, r2fails, r3fails, proper_fail_lines, missing,
		(unsigned long long)dropped, (unsigned long)log_lossless_waits,
		pre_load ? "OK" : "FAIL", post_load ? "OK" : "FAIL",
		all_ok ? "ALL-PASS" : "HAS-FAILS");
	logLine(buf);
	if (logFile)
		fflush(logFile);

	/* Build 76: call the game's entry point, (play #f #f) -- what the
	 * GOAL kernel's boot runs after the engine loads. On qemu it now
	 * runs to the end: alloc-levels!, set-blackout-frames, the level
	 * request (no level loads yet: ART.CGO / level DGOs are not wired),
	 * (on #t), and returns 0. Logged and flushed on both sides so a
	 * hardware crash inside play shows where it stopped. */
	{
		uint32_t f_sym = symtab; /* #f */
		gk_threads_late(); /* Build 77: deactivate id + C-kernel stubs */
		logLine("PLAY call (play #f #f)\n");
		if (logFile)
			fflush(logFile);
		/* Build 77: the display process first, so play skips its
		 * level-wait loop (no level DGO loads yet); then the symbol's
		 * value, so the ARM override of play (guarded level activation)
		 * is the one called. */
		uint32_t dp = gk_spawn_display();
		snprintf(buf, sizeof(buf), "DISPLAY spawn proc=0x%lx verdict=%s\n", (unsigned long)dp, dp ? "PASS" : "FAIL");
		logLine(buf);
		if (logFile)
			fflush(logFile);
		uint32_t pr = gk_call2((const void*)(gk_ee_base + gk_sym_value("play")), ee, 0, symtab, f_sym, f_sym);
		snprintf(buf, sizeof(buf), "PLAY returned 0x%lx\n", (unsigned long)pr);
		logLine(buf);
		gk_census("post-play");
		if (logFile)
			fflush(logFile);
		/* Build 77: 60 kernel-dispatcher frames -- the GOAL processes
		 * (display-loop, camera, time of day...) run and suspend on the
		 * ARM thread bridges. Each frame is flushed before the next so a
		 * hardware crash shows the frame it died in. */
		const void* kdisp = (const void*)(gk_ee_base + gk_sym_value("kernel-dispatcher"));
		int idle_frames = 0;
		for (int frame = 0; frame < 60; frame++)
		{
			uint32_t r0 = gk_thread_resumes, p0 = gk_thread_suspends, s0 = gk_thread_starts;
			uint32_t kr = gk_call1(kdisp, ee, 0, symtab, 0);
			if (gk_thread_resumes == r0 || gk_thread_suspends == p0)
				idle_frames++;
			if (frame < 3 || frame == 59)
			{
				snprintf(buf, sizeof(buf), "DISPATCH frame=%d ret=0x%lx starts=%lu resumes=%lu suspends=%lu\n",
				         frame, (unsigned long)kr, (unsigned long)(gk_thread_starts - s0),
				         (unsigned long)(gk_thread_resumes - r0), (unsigned long)(gk_thread_suspends - p0));
				logLine(buf);
			}
			if (logFile)
				fflush(logFile);
		}
		snprintf(buf, sizeof(buf), "DISPATCH summary frames=60 idle=%d verdict=%s\n",
		         idle_frames, idle_frames ? "FAIL" : "PASS");
		logLine(buf);
		gk_census("post-dispatch");
		if (logFile)
			fflush(logFile);
		/* Build 79: keep the game running and show what it draws. Every
		 * frame: the game's font code adds the status line, the kernel
		 * dispatcher runs the game's processes (display-loop sends the
		 * frame through __send-gfx-dma-chain -> gs_ps2.c), and the frame
		 * is rasterized onto the top screen. START leaves. */
		gameLiveLoop(kdisp, ee, symtab);
	}
	#undef PROPER_FN
}


// ---------------------------------------------------------------------------
// Build 38.1: heap-sizing pin (toolchain drift fix).
//
// B38.0 crashed at launch on hardware inside
// __system_allocateHeaps (svcBreak, lr one past the app-heap
// svcControlMemory) -- before main(). Root cause: libctru 2.7.0
// (the pacman release this box links by default) sizes the
// application heap in auto mode as `remaining - 32 MiB` with NO
// clamp to the 96 MiB heap VMA window (0x08000000..0x0E000000);
// under this title's 178 MB grant that asks for 0x09089000 =
// 144.5 MiB (the Luma dump's r3), which the kernel refuses.
// Upstream fixed it after 2.7.0 (libctru 5290d64, 2026-10-23,
// "allocateHeaps: clamp app heap to heap VMA area size"); B36
// was built on a machine whose libctru carried that fix, so its
// auto split was heap = 96 MiB, linear = remaining - 96 MiB
// (~80 MiB; the B23 verdict's 82.7 MB level-entry free). The
// "48 MiB linear heap" crt0-word patch never applied to CIAs
// (bss is cleared; the words are not read) -- the real linear
// heap has always been the auto value.
//
// This wrapper (linked with -Wl,--wrap=__system_allocateHeaps)
// computes B36's exact split from the same resource-limit
// queries and pins __ctru_heap_size / __ctru_linear_heap_size
// BEFORE calling libctru's own routine, which then takes its
// explicit-size path (identical commits). Values are stashed
// for the HEAPGRANT log line. No libc, no logging here.
// ---------------------------------------------------------------------------
extern u32 __ctru_heap_size;
extern u32 __ctru_linear_heap_size;
extern void __real___system_allocateHeaps(void);
static u32 pin_remaining = 0, pin_heap = 0, pin_linear = 0;
#if defined(JAK_ARENA_HEAP) && JAK_ARENA_HEAP
/* The game's block lies at the start of the app heap, and malloc takes the
 * unused part of its DGO arena first and the span above it second
 * (gk-heap-spans.h); the app heap gives that much to the linear heap. */
extern u32 __ctru_heap;
extern char *fake_heap_start, *fake_heap_end;
struct _reent;
unsigned char* gk_ee_reserved = NULL;
static u32 c_heap_calls = 0;
void* __wrap__sbrk_r(struct _reent* r, ptrdiff_t incr);
void* __wrap__sbrk_r(struct _reent* r, ptrdiff_t incr)
{
	(void)r;
	++c_heap_calls;
	/* the main thread's stack and argv, which libctru put at fake_heap_start
	   after __system_allocateHeaps (gk-heap-spans.h) */
	gk_spans_keep_from(&c_heap_spans, (uintptr_t)fake_heap_start);
	return gk_spans_sbrk(&c_heap_spans, incr); /* malloc reads -1 as no memory */
}
/* The processes' stacks, from above the game's block (gk-heap-spans.h). */
void __malloc_lock(struct _reent*);
void __malloc_unlock(struct _reent*);
void* gk_host_stack_alloc(size_t bytes)
{
	__malloc_lock(_REENT);
	gk_spans_keep_from(&c_heap_spans, (uintptr_t)fake_heap_start);
	void* p = gk_spans_take_top(&c_heap_spans, bytes, 16u);
	__malloc_unlock(_REENT);
	return p;
}
#endif
void __wrap___system_allocateHeaps(void)
{
	Handle rl = 0;
	s64 maxc = 0, curc = 0;
	ResourceLimitType nm = RESLIMIT_COMMIT;
	if (R_SUCCEEDED(svcGetResourceLimit(&rl, CUR_PROCESS_HANDLE)))
	{
		svcGetResourceLimitLimitValues(&maxc, rl, &nm, 1);
		svcGetResourceLimitCurrentValues(&curc, rl, &nm, 1);
		svcCloseHandle(rl);
	}
	u32 rem = (u32)(maxc - curc) & ~0xFFFu;
	pin_remaining = rem;
	if (__ctru_heap_size == 0 && __ctru_linear_heap_size == 0 && rem != 0)
	{
		u32 lin = (rem / 2) & ~0xFFFu;
		u32 hp = rem - lin;
		if (hp > (24u << 20))
		{
			hp = 24u << 20;
			lin = rem - hp;
			if (lin > (32u << 20))
			{
				lin = 32u << 20;
				hp = rem - lin;
			}
		}
		if (hp > (96u << 20)) // heap VMA window: the missing clamp
		{
			lin += hp - (96u << 20);
			hp = 96u << 20;
		}
#if defined(JAK_LINEAR_EXTRA_MB) && JAK_LINEAR_EXTRA_MB > 0
		/* Move this many MiB from the app heap to the linear heap, for the
		 * game's own renderers' files (BG3 levels, merc models) when a run's
		 * "BG3 memory" lines show the heap with that much never used. The
		 * heap keeps at least the 64 MiB EE block plus 16 MiB. */
		if (hp >= (uint32_t)(JAK_LINEAR_EXTRA_MB << 20) + (80u << 20))
		{
			hp -= (uint32_t)JAK_LINEAR_EXTRA_MB << 20;
			lin += (uint32_t)JAK_LINEAR_EXTRA_MB << 20;
		}
#endif
#if defined(JAK_ARENA_HEAP) && JAK_ARENA_HEAP
		if (hp >= (80u << 20))
		{
			hp -= GK_ARENA_LINEAR_BYTES;
			lin += GK_ARENA_LINEAR_BYTES;
		}
#endif
		__ctru_heap_size = hp;
		__ctru_linear_heap_size = lin;
	}
	pin_heap = __ctru_heap_size;
	pin_linear = __ctru_linear_heap_size;
	__real___system_allocateHeaps();
#if defined(JAK_ARENA_HEAP) && JAK_ARENA_HEAP
	/* The span above the block is also what the library's own sbrk would use,
	 * so malloc cannot reach the game's block whichever of the two it calls. */
	gk_ee_reserved = (unsigned char*)(uintptr_t)__ctru_heap;
	fake_heap_start = (char*)(uintptr_t)(__ctru_heap + GK_EE_SIZE);
	fake_heap_end = (char*)(uintptr_t)(__ctru_heap + __ctru_heap_size);
	if (__ctru_heap_size < GK_EE_SIZE + (2u << 20)) svcBreak(USERBREAK_PANIC);
	gk_spans_init(&c_heap_spans, __ctru_heap + GK_ARENA_HOLE_OFF, __ctru_heap + GK_ARENA_HOLE_END,
	              __ctru_heap + GK_EE_SIZE, __ctru_heap + __ctru_heap_size);
#endif
}

int main()
{
	osSetSpeedupEnable(true); // New 3DS 804 MHz profile (scope ground rules)
	JakWitnessStamp(JAK_WP_BOOT); // Build 69 (Witness K1): first witness call in main()
	// Build 22 (Fix C, recovery completion): the pre-init baseline,
	// captured before any init step runs -- the drain spec asks for
	// linearSpaceFree() as the first statement of main() so the
	// series brackets gfxInitDefault itself.
	u32 initstep_pre = linearSpaceFree();
	gfxInitDefault();
    bottomUiInit(BUILD_NUM);
#if defined(JAK_SHOW_BOOT_DIAGNOSTICS) && JAK_SHOW_BOOT_DIAGNOSTICS
    bottomUiSetState(BUI_BOOT);
    bottomUiSetStatus("Starting...");
    bottomUiPresent();
#endif
	// Build 22 (Fix C): init-step linear-free captures -- the values
	// are taken HERE, at the actual steps; they are written to the
	// log after the header block (the banner stays line 1). The
	// question: the 48 MiB header leaves only ~31.66 MB free at
	// level entry and app source prices ~1.30 MB of the hold
	// (build22-village2-drain.md SS5) -- which step eats the rest?
	u32 initstep_gfx = linearSpaceFree();
	u16 fb_w = 0, fb_h = 0;
	u8* fb_bottom = gfxGetFramebuffer(GFX_BOTTOM, GFX_LEFT, &fb_w, &fb_h);
	C3D_Init(CMDBUF_BYTES); // Build 25: 4 MiB, see CMDBUF_BYTES
	u32 initstep_c3d = linearSpaceFree();

	loadConfig(); // defaults only in Build 17 (repeat/bench/draws);
	              // level choice belongs to the selector, below.

	// Scan the card: a level is offered iff its bundle is present.
	bool avail[NUM_LEVELS];
	int n_avail = 0;
	for (int i = 0; i < NUM_LEVELS; i++)
	{
		avail[i] = levelAvailable(&LEVELS[i]);
		if (avail[i])
			n_avail++;
	}

	u32 initstep_scan = linearSpaceFree(); // Build 22 (Fix C): after selector scan

	// Graphics (program, target, UI buffer) BEFORE any load, so the
	// loading bar can present from the first chunk read.
	bootGfxInit(n_avail > 0);
	u32 initstep_bootgfx = linearSpaceFree(); // Build 22 (Fix C): after bootGfxInit

	// Build 22 (log retention, class 67): BEFORE the truncating
	// fopen, classify the previous run. No "EXIT clean" marker =
	// it hung or was power-held; preserve its log under the crash
	// name (replacing any older preserved log) so this launch does
	// not destroy the evidence.
	bool preserved_prev = false;
	{
		FILE* prev = fopen("sdmc:/jak3ds/jakp0-s2-log.txt", "r");
		if (prev)
		{
			bool clean = scanFileForMarker(prev, "EXIT clean");
			fclose(prev);
			if (!clean &&
			    rename("sdmc:/jak3ds/jakp0-s2-log.txt",
				"sdmc:/jak3ds/jakp0-s2-log-crash.txt") == 0)
				preserved_prev = true;
		}
	}

	// Log header: build number on line 1 (scope 2.5). One log per
	// app launch; every level visit appends its own SELECT + config
	// + FINAL sections, so a two-village session is one file.
	// Build 28: the log locks exist before the first logLine.
	LightLock_Init(&log_ring_lock);
	LightLock_Init(&log_file_lock);
	logFile = fopen("sdmc:/jak3ds/jakp0-s2-log.txt", "w");
	if (logFile)
		setvbuf(logFile, NULL, _IOFBF, 32768); // all log writes stay in RAM until exit (hitch fix)
	{
		char buf[320];
		snprintf(buf, sizeof(buf), "Jak and Daxter 3DS private preview build %d\n", BUILD_NUM);
		logLine(buf);
		snprintf(buf, sizeof(buf),
			"HEAPGRANT remaining=%lu heap=%lu linear=%lu (pinned to B36's split; libctru 2.7.0's unclamped auto split would have been heap=%lu linear=%lu)\n",
			(unsigned long)pin_remaining, (unsigned long)pin_heap,
			(unsigned long)pin_linear,
			(unsigned long)(pin_remaining - (32u << 20)),
			(unsigned long)(32u << 20));
		logLine(buf);
#if defined(JAK_ARENA_HEAP) && JAK_ARENA_HEAP
		snprintf(buf, sizeof(buf),
			"HEAPSPANS game block=0x%lx malloc has 0x%lx..0x%lx then 0x%lx..0x%lx, asked %lu times, %lu bytes so far (JAK_ARENA_HEAP)\n",
			(unsigned long)(uintptr_t)gk_ee_reserved, (unsigned long)c_heap_spans.lo[0], (unsigned long)c_heap_spans.hi[0],
			(unsigned long)c_heap_spans.lo[1], (unsigned long)c_heap_spans.hi[1],
			(unsigned long)c_heap_calls, (unsigned long)gk_spans_used(&c_heap_spans));
		logLine(buf);
#endif
#if JAK_NATIVE_D24
		logLine(boot_target&&boot_target->frameBuf.depthFmt==GPU_RB_DEPTH24 ?
		    "PICA top target D24 (no stencil)\n" : "PICA top target stock depth fallback\n");
#endif
		snprintf(buf, sizeof(buf), "selector levels found=%d (", n_avail);
		logLine(buf);
		for (int i = 0; i < NUM_LEVELS; i++)
			if (avail[i])
			{
				snprintf(buf, sizeof(buf), "%s ", LEVELS[i].id);
				logLine(buf);
			}
		logLine(")\n");
		if (preserved_prev)
			logLine("preserved previous run as jakp0-s2-log-crash.txt (no clean exit)\n");
		// Build 22 (Fix C): the init-step series, values captured at
		// the steps themselves (the texcache step logs from inside
		// loadLevelData, where texcache_init actually runs).
		snprintf(buf, sizeof(buf), "INITSTEP pre lfree=%lu\n",
			(unsigned long)initstep_pre);
		logLine(buf);
		snprintf(buf, sizeof(buf), "INITSTEP gfx lfree=%lu\n",
			(unsigned long)initstep_gfx);
		logLine(buf);
		snprintf(buf, sizeof(buf), "INITSTEP c3d lfree=%lu\n",
			(unsigned long)initstep_c3d);
		logLine(buf);
		snprintf(buf, sizeof(buf), "INITSTEP scan lfree=%lu\n",
			(unsigned long)initstep_scan);
		logLine(buf);
		snprintf(buf, sizeof(buf), "INITSTEP bootgfx lfree=%lu\n",
			(unsigned long)initstep_bootgfx);
		logLine(buf);
		// Build 22 (I-3): bottom framebuffer base, for the FBCK
		// stage checksums (address change vs content change
		// separates a GSP/FB reconfiguration from an overwrite).
		snprintf(buf, sizeof(buf), "FB bottom=0x%08lx\n",
			(unsigned long)(uintptr_t)fb_bottom);
		logLine(buf);
		if (logFile)
			fflush(logFile); // Build 22 (flush spec SS4.4): banner on card before any load
	}
	JakWitnessInit(BUILD_NUM); // Build 69 (Witness): file channel exists here; gk_init is still far away (inside gameBoot)

	// Build 26: affinity probe -- granted mask + ideal
	// processor + per-core create Results, logged before
	// anything can create a thread, so every log carries the
	// evidence the loader's placement was decided from.
	affinityProbe();

	// Build 28: the log writer starts on the probe's core,
	// before any load or flight can log (see the logLine
	// section for the design and the flush policy).
	logWriterStart();

	// TEXPROBE load (texture-colour discriminator): parse +
	// census iff probe.j3dt is on the card. Build 25 presented
	// the panels on a boot-stage screen here; B26 only loads
	// them -- the panels themselves ride lavatube's opening
	// flight frames (see the TEXPROBE section).
#if TEXPROBE_ENABLE
	probeLoad();
#endif

	bool auto_done = false;
	bool boot_done = false;
	while (aptMainLoop())
	{
		int sel;
		source_d2_async_reap(true); /* retire a cancelled opening job if it has closed */
		/* Build 54: first launch tries the real game boot, not Walk. */
		if (!boot_done && !cfg_autoproper && !cfg_autowalk)
		{
			boot_done = true;
			sel = SEL_BOOT;
		}
		else if (cfg_autofirst)
		{
			if (auto_done)
				break;
			auto_done = true;
			sel = -1;
			if (cfg_autoproper)
				sel = SEL_PROPER; // Build 33: PROPER-0 proof (smoke hook)
			else if (cfg_autowalk && avail[0])
				sel = SEL_WALK_BASE + 0; // village1 WALK (test hook)
			else
				for (int i = 0; i < NUM_LEVELS; i++)
					if (avail[i]) { sel = i; break; }
			if (sel < 0)
				break;
		}
		else
			sel = runSelector(avail, n_avail);
		if (sel < 0)
			break;
		if (sel == SEL_BOOT)
		{
			gameBoot();
			continue;
		}
		if (sel == SEL_PROPER)
		{
			// Build 33 (PROPER-0): the gk-lite proof section. Runs
			// entirely from the log; returns to the selector after.
			properProof(avail);
			continue;
		}
		if (sel == SEL_SYNTHETIC)
		{
			// Dev fallback (Build 1's ribbons): never a black screen,
			// even with no data on the card.
			real_mode = false;
			cfg_texcache = 0;
			num_chars = 0;
			flight_level_id = ""; // Build 26: no level (probe keys on it)
			sceneInitFlight();
			bottomUiSetState(BUI_INGAME);
			bottomUiSetStatus("Synthetic");
			bottomUiPresent();
			flightLoop();
			continue;
		}
		// Walk branch: SEL_WALK_BASE + level index selects walk
		// mode for that level (v1: village1); anything else flies.
		bool walk_sel = sel >= SEL_WALK_BASE;
		const LevelDef* lv = &LEVELS[walk_sel ? sel - SEL_WALK_BASE : sel];
		applyLevel(lv);
		visit_walk = walk_sel; // Build 31: entry focus + grid hooks
		// Build 22 (flush spec SS4.2): the load window -- every
		// load-phase and failure-marker line falls inside this
		// call's dynamic extent and flushes per line. Flight
		// logging stays buffered (Build 4 hitch fix).
		log_flush_load = true;
		bool loaded = loadLevelData(lv);
		log_flush_load = false;
		if (!loaded)
		{
			unloadLevel();
			continue;
		}
		flight_level_id = lv->id; // Build 26: probe overlay keys on it
		sceneInitFlight();
		bottomUiSetState(BUI_INGAME);
		bottomUiSetStatus(cur_level_id[0] ? cur_level_id : lv->title);
		bottomUiPresent();
		if (walk_sel)
			walkLoop();
		else
			flightLoop();
		unloadLevel();
	}

	// Build 28: drain + join the log writer before the teardown
	// sequence writes its own direct lines (see logWriterStop).
	logWriterStop();

	// Build 23 (bug-class 44, programme-support/audit-class44.md
	// SS3.3): the teardown tail. Until now "EXIT clean" was written
	// BEFORE appExit()/C3D_Fini()/gfxExit() -- but each of those is
	// an unbounded gxCmdQueueWait(-1)/VBlank wait on GSP delivery,
	// so a teardown hang on a starved queue would still have been
	// classified clean by the Build 22 retention scan and its log
	// destroyed. The marker now comes AFTER gfxExit() returns, the
	// steps are bracketed with flushed lines so a hang names its
	// step in the preserved crash log, and a parked exit (the
	// outer loop ended because aptMainLoop() went false -- HOME /
	// APT, GSP already starved) skips the library teardown whole:
	// the OS reclaims the GPU state at process exit.
	JakWitnessShutdown(); // Build 69 (Witness): W31END precedes both EXIT clean writes
	bool parked = !aptMainLoop();
	if (parked)
	{
		if (logFile)
		{
			logLine("TEARDOWN SKIPPED appExit (parked)\n");
			fflush(logFile);
			logLine("TEARDOWN SKIPPED C3D_Fini (parked)\n");
			fflush(logFile);
			logLine("TEARDOWN SKIPPED gfxExit (parked)\n");
			fflush(logFile);
			// Build 22 (log retention, class 67): the clean-exit
			// marker -- the next launch preserves this log as a
			// crash log iff this line is absent.
			logLine("EXIT clean\n");
			fflush(logFile);
			fclose(logFile);
		}
		return 0;
	}
	if (logFile)
	{
		logLine("TEARDOWN begin\n");
		fflush(logFile);
	}
	appExit();
	if (logFile)
	{
		logLine("TEARDOWN appExit done\n");
		fflush(logFile);
	}
#if defined(JAK_GPU_HEROES) && JAK_GPU_HEROES
    hero_gpu_shutdown();
#endif
	C3D_Fini();
	if (logFile)
	{
		logLine("TEARDOWN C3D_Fini done\n");
		fflush(logFile);
	}
#if JAK_MUSIC
	gk_native_music_exit();
#endif
	gk_native_sfx_exit();
	guide_revoke();
	gk_cinema_voice_exit();
	gfxExit();
	if (logFile)
	{
		logLine("TEARDOWN gfxExit done\n");
		// Build 22 (log retention, class 67): the clean-exit
		// marker, written only now that the teardown it certifies
		// has actually completed -- the next launch preserves this
		// log as a crash log iff this line is absent.
		logLine("EXIT clean\n");
		fflush(logFile);
		fclose(logFile);
	}
	return 0;
}
