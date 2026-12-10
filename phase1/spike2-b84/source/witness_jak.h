/* witness_jak.h -- Jak and Daxter New 3DS: THE WITNESS client (C side).
 *
 * Design: phase1/witness-adoption-design.md (this header implements
 * its section 11 step 2). Reference: ~/workspace/the-witness/client/
 * (Witness_CTR.h + gfx_ctr_witness_block.inc.cpp, Serious Sam B31),
 * re-derived for Jak per the design's fence list:
 *
 *   - TAG: "JAK/<build>", sourced from the BUILD STAMP passed to
 *     JakWitnessInit() -- main.c's BUILD_NUM, the same value that
 *     names the build's log file, status entry and test card.
 *     NEVER from the CIA version field: from B64 the CIA major
 *     caps at 63 (B68 ships as 63.5.0), so the field no longer
 *     equals the build number (design 2.2, HARD).
 *   - CLOCK: svcGetSystemTick() only -- Jak's own instrument clock
 *     (268123480 Hz; ms = ticks / 268123.480, the tree's
 *     TICKS_PER_MS). The cell stores tick-derived ms from this
 *     clock only, so witness times cross-reference the Jak log
 *     exactly (design 2.3, HARD). NOT Sam's osGetTime().
 *   - CORE: probed at Init, 2 -> 1 -> 0, by raw svcCreateThread
 *     with every refusal Result recorded (the tree's own affinity
 *     probe shape, main.c Build 26ff). The probe stays raw --
 *     its Results are the product. The SAMPLER is created with
 *     libctru threadCreate on the probed core (B70 amendment:
 *     B69's raw-created sampler had no per-thread reent and
 *     svcBreak'd on its first snprintf/fopen; threadCreate
 *     installs the reent, as in the Sam/JK clients).
 *   - COUNTERS: GK fields arrive via the K2 stamp call (below);
 *     live kernel counters are read by the sampler through
 *     gklite.h's exported accessors (gk_switches / gk_recycles /
 *     gk_stats / gk_common_stats). The witness allocates NOTHING
 *     from the GOAL heaps, the statics region or the types region
 *     (design 7): every witness byte is a C-host allocation taken
 *     at witness start.
 *
 * PLACEMENT (design 1): this module lives in the host process,
 * beside main.c / gklite.c (source/witness_jak.c in the build
 * tree; the Makefile wildcards the source dir's C files, so no
 * build-file edit is needed). It is never GOAL code and no part of it is
 * generated. Stamps are plain volatile stores + a sequence bump:
 * no locks, no formatting, no I/O on any stamped path.
 *
 * GATING (design 7, kit A4): JAK_WITNESS / JAK_WITNESS_NET are
 * compile-time gates, default ON in dev builds. Gates-off leaves
 * empty entry points and nothing else -- every call site below
 * still links. No runtime cvars, no menus.
 */
#ifndef JAK_WITNESS_JAK_H
#define JAK_WITNESS_JAK_H

#ifndef JAK_WITNESS
  #define JAK_WITNESS 1
#endif
#ifndef JAK_WITNESS_NET
  #define JAK_WITNESS_NET 1
#endif

/* ---- waypoint ids -------------------------------------------------
 * Engine layer (harness frame loop, kit standard map, sec 3.2):
 *   1..5 FRAME_BEGIN -> RENDER_START -> RENDER_END -> SWAP_CALL
 *        -> SWAP_RET.
 * Backend layer (harness choke points that actually exist, sec 3.2):
 *   6 BEGINFRAME (C3D_FrameBegin in the flight/walk loop)
 *   7 SUBMIT     (sceneRender entry -- the frame's draw batch)
 *   8 UPLOAD     (texcache texture-image submit)
 *   9 REWIND     (cmdbufFrameDone -- per-frame cmdbuf fold)
 *  10 FENCE_IN   (entering the SYNCDRAW begin wait)
 *  11 FENCE_OUT  (leaving it)
 *  12 ENDFRAME   (C3D_FrameEnd)
 * Kernel population (proper line, sec 3.1 -- backend-layer ids,
 * appended; existing ids never change meaning):
 *  20 BOOT            (K1: host main entry)
 *  21 GK_INIT         (K2: the gk_logf "GK init ..." site)
 *  22 STATICS_VERDICT (K3: statics_build outcome)
 *  23 LOAD_BEGIN      (K4/K5 + harness loads: bracket open)
 *  24 LOAD_END        (bracket close)
 *  25 BOOT_VERDICT    (K6: gameBoot's verdict token)
 *  26 DISPLAY_CALL    (K7: RESERVED -- placed when the display-loop
 *                      call lands; never stamped by this build)
 */
#define JAK_WP_FRAME_BEGIN   1
#define JAK_WP_RENDER_START  2
#define JAK_WP_RENDER_END    3
#define JAK_WP_SWAP_CALL     4
#define JAK_WP_SWAP_RET      5
#define JAK_WP_BEGINFRAME    6
#define JAK_WP_SUBMIT        7
#define JAK_WP_UPLOAD        8
#define JAK_WP_REWIND        9
#define JAK_WP_FENCE_IN     10
#define JAK_WP_FENCE_OUT    11
#define JAK_WP_ENDFRAME     12
#define JAK_WP_BOOT         20
#define JAK_WP_GK_INIT      21
#define JAK_WP_STATICS      22
#define JAK_WP_LOAD_BEGIN   23
#define JAK_WP_LOAD_END     24
#define JAK_WP_BOOT_VERDICT 25
#define JAK_WP_DISPLAY_CALL 26 /* reserved, sec 3.1 K7 */
/* Build 84 (lane 6 foundation item 7): ids 27-32 RESERVED for the
 * translator phase -- names reserved only, no stamp sites yet. */
#define JAK_WP_PARSE_BEGIN   27 /* reserved: translator parse bracket open */
#define JAK_WP_PARSE_END     28 /* reserved: translator parse bracket close */
#define JAK_WP_BACKEND_BEGIN 29 /* reserved: translator backend bracket open */
#define JAK_WP_BACKEND_END   30 /* reserved: translator backend bracket close */
#define JAK_WP_READBACK      31 /* reserved: translator readback point */
#define JAK_WP_GOVERNOR_STEP 32 /* reserved: translator governor step */

/* Load ids for the bracket pair (sec 5.2). Stage text rides the
 * bracket via JakWitnessLoadStage / JakWitnessLoadProgress. */
#define JAK_LOAD_NONE        0
#define JAK_LOAD_KERNEL_CGO  1
#define JAK_LOAD_GAME_CGO    2
#define JAK_LOAD_TITLE_DGO   3
#define JAK_LOAD_HARNESS     4 /* harness level load; stage names it */

/* Boot verdict ids (K6) -- one per token gameBoot can print. */
#define JAK_VERDICT_NONE             0
#define JAK_VERDICT_DISPLAY_LINKED   1 /* DISPLAY-LOOP-LINKED */
#define JAK_VERDICT_PLAY_LINKED      2 /* PLAY-LINKED */
#define JAK_VERDICT_NEED_PLAY        3 /* NEED-PLAY */
#define JAK_VERDICT_NEED_ARM_OBJECTS 4 /* NEED-ARM-OBJECTS */
#define JAK_VERDICT_NO_EE            5 /* NO-EE */
#define JAK_VERDICT_NEED_ISO         6 /* NEED-ISO-EXTRACT */

/* ---- lifecycle ----------------------------------------------------
 * JakWitnessInit: called ONCE from main(), immediately after the
 * harness log file is open (the SD/file channel exists) and before
 * any GK init can run (gk_init lives inside gameBoot, reached only
 * through the selector / auto-launch after main's init block).
 * Starts the sampler thread; idempotent. build_num is the build
 * stamp (main.c's BUILD_NUM).
 * JakWitnessShutdown: voluntary-exit teardown ONLY -- called at
 * the head of main's teardown block, before the "EXIT clean"
 * lines, so W31END is the witness file's last line. Joins the
 * sampler (bounded); never called from any other path. */
void JakWitnessInit(int build_num);
void JakWitnessShutdown(void);

/* ---- stamps (plain stores; safe at every named site) ------------- */
void JakWitnessStamp(int wp);

/* K2 payload: called once from gklite.c at the "GK init ..." log
 * site with the line's own values; stores them into the cell for
 * the heartbeat and stamps JAK_WP_GK_INIT. */
void JakWitnessGKInit(int syms, int funcs, int types,
                      unsigned long statics_bytes, int fixups);

/* K3 payload: called from statics_build() on both outcomes
 * (ok=1 + bytes on success; ok=0 on the GK BAD statics image
 * path). Stamps JAK_WP_STATICS. */
void JakWitnessStaticsVerdict(int ok, unsigned long bytes);

/* K6 payload: called beside each logLine("BOOT verdict=...") in
 * gameBoot with the matching JAK_VERDICT_* id. Stamps
 * JAK_WP_BOOT_VERDICT. */
void JakWitnessBootVerdict(int verdict_id);

/* ---- load brackets + progress (sec 5.2) ---------------------------
 * Bracket pair around every synchronous load: the three CGO walks
 * in gameBoot (KERNEL/GAME/TITLE) and the harness level loader's
 * entry points. Stage lines ride through the single helper the
 * loader already reports through: loadProgress() calls
 * JakWitnessLoadProgress() with its own (stage, done, total), so
 * every stage the bar shows is a stage the witness carries. */
void JakWitnessLoadBegin(int load_id);
void JakWitnessLoadStage(int load_id, const char* stage);
void JakWitnessLoadEnd(int load_id);
void JakWitnessLoadProgress(const char* stage,
                            unsigned done, unsigned total);

#endif /* JAK_WITNESS_JAK_H */
