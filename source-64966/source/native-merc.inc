/* Characters and objects with the game's own merc path (JAK_MERC).
 *
 * The game's draw-bones (bones.gc) asks for each merc model it draws with
 * pc-merc-draw-request: a pc-port DMA packet naming the model and pointing
 * at the bone matrices that bones-mtx-calc-execute fills in. gs_ps2.c keeps
 * those packets; this file draws them, as OpenGOAL's Merc2 does:
 *  - the model comes from the current level's BG3 file, or from GAME.bg3
 *    (GAME.CGO: Jak, Daxter and everything common), built by tools/bg3;
 *  - each batch's bone matrices go to the vertex shader (bg3_merc.v.pica),
 *    which skins and lights each vertex with the request's lights;
 *  - effects the game sends to mercneric (generic) are not in enable-mask
 *    and are not drawn here.
 * Eye draws use the eye textures the game's own update-eyes draws: for every
 * eye slot with JAK_TEX_UPLOAD (source_eyes_step, gs-hero-eyes.inc), else
 * Jak's and Daxter's from the port's eye pass. Face blend shapes: when the game
 * sends blerc weights (pc-blerc, from its own pc-merc-blend-shape), the
 * effect is drawn as Merc2 does: fixed draws from the model's vertices,
 * mod draws from a copy of the effect's mod vertices with OpenGOAL's blerc
 * applied (bg3_merc_blerc); when it asks for vertex updates (texture
 * scroll, ripple), the mod vertices come from the game's own merc fragments
 * as Merc2 unpacks them (bg3_merc_update_verts). The envmap pass is drawn
 * after every base draw, as Merc2's emerc. Fog comes with JAK_FOG. Counted
 * in the log: eyes with no texture this frame (a slot the game did not
 * draw, or, without JAK_TEX_UPLOAD, any model but Jak and Daxter).
 * Included from main.c after native-bg3.inc.
 */
#if JAK_MERC
#include "bg3_merc_shbin.h"
#include "bg3_emerc_shbin.h"

static Bg3Level bg3_common;           /* GAME.bg3 */
static bool merc_common_tried;
static shaderProgram_s merc_program;
static DVLB_s *merc_dvlb;
static int merc_u_clip = -1, merc_u_lrow, merc_u_lcol, merc_u_amb, merc_u_st, merc_u_bones;
#if JAK_FOG
static int merc_u_fog_row = -1, merc_u_fog_clamp = -1;
#endif
static bool merc_ready;
/* The envmap pass (bg3_emerc.v.pica). */
static shaderProgram_s emerc_program;
static DVLB_s *emerc_dvlb;
static int emerc_u_clip = -1, emerc_u_persp, emerc_u_unpersp, emerc_u_fade, emerc_u_bones;
static bool emerc_ready;
/* Envmap draws wait until every model's base pass is drawn, as Merc2 keeps
 * them in their own list and draws it after the normal draws. */
#define MERC_MAX_ENVMAP 256u
static struct { u16 req, effect; s32 blerc_at; } merc_envmap[MERC_MAX_ENVMAP];
static u32 merc_envmap_count;
/* Per-frame copies of blerc'd mod vertices; two, so the GPU can still read
 * the last frame's while this one is written. */
#define MERC_BLERC_VERTS 16384u
static Bg3MercVertex *merc_blerc_vb[2];
static u32 merc_blerc_frame;
static struct {
    u32 frames, requests, drawn_models, batches, tris, missing_model, bad_request,
        skipped_anim, skipped_eye, envmap_effects, envmap_skipped, vtx_update_effects,
        vtx_update_bad, blerc_effects, blerc_overflow, dropped_requests;
    /* frames drawn with no merc request at all (counted by the caller), and
       frames whose requests held Jak (eichar) / drew him: a gap between the
       three is the flicker the PC run saw at Sandover */
    u32 empty_frames, hero_req_frames, hero_drawn_frames;
    u32 chain_hero, chain_nohero, nohero_frames_same_chain;
    /* bad_request split: a request that does not parse, and a batch skipped
       for a bone with no matrix; the hero's request, one bit a frame
       (newest lowest), and the last parse failure with its request size */
    u32 bad_parse, bad_bones, hero_bits;
    char last_missing[64], last_bad[48];
} merc_stats;
static u32 source_vs_word(u32 p);
extern float gk_jak_anim_scale[3]; /* gk-native-world-joints.c */
extern unsigned gk_jak_anim_scale_joint;
static const char *merc_state_name(u32 at)  /* a process's state or next-state */
{
    const u32 st = source_vs_word(at);
    return source_vs_span(st, 4u) && st != GK_SYMTAB_OFF ? gk_symbol_name(source_vs_word(st)) : "none";
}
/* Frames with no request for Jak once he has been drawn (run 6, Beach: three
 * in 120): what the game's own test (dma-add-process-drawable) sees. status:
 * 2 hidden, 4 no animation, 8 drawn, 16 no skeleton, 32 skip bones; origin in
 * the game's camera space (z ahead of the camera). Every such frame is counted
 * by its cause: the game's own reasons are "hidden" (or no animation) and
 * "outside" (his sphere is outside the camera's view); "in view" is the one
 * that would be a fault. */
static u32 merc_no_hero_why[3];
static void merc_log_no_hero(void)
{
    static const char *const why_name[3] = {"hidden", "outside the view", "IN VIEW"};
    static u32 logged, seen, in_view_logged;
    const u32 a = gk_sym_value("*target*"), c = gk_sym_value("*math-camera*");
    if (!source_vs_span(a, 212u) || source_vs_word(a - 4u) != gk_type_offset("target") || !source_vs_span(c, 860u)) return;
    const u32 d = source_vs_word(a + 116u);
    if (!source_vs_span(d, 184u)) return;
    float o[4], b[4], m[4][4], t[4], v[3];
    memcpy(o, gk_ee_base + d + 108u, 16);
    memcpy(b, gk_ee_base + d + 124u, 16);
    memcpy(m, gk_ee_base + c + 364u, 64);
    memcpy(t, gk_ee_base + c + 844u, 16);
    for (int i = 0; i < 3; ++i)
        v[i] = (m[0][i] * (o[0] + b[0]) + m[1][i] * (o[1] + b[1]) + m[2][i] * (o[2] + b[2]) + m[3][i]) / 4096.f;
    float ratio[2]; /* math-camera x-ratio, y-ratio: the view's half width and height at depth 1 */
    memcpy(ratio, gk_ee_base + c + 12u, 8);
    const float rad = b[3] / 4096.f;
    unsigned why = 2u;
    if (gk_ee_base[d] & 6u) why = 0u;
    else if (v[2] + rad < 0.f || fabsf(v[0]) - v[2] * ratio[0] > rad * sqrtf(1.f + ratio[0] * ratio[0]) ||
             fabsf(v[1]) - v[2] * ratio[1] > rad * sqrtf(1.f + ratio[1] * ratio[1])) why = 1u;
    merc_no_hero_why[why]++;
    if (why == 2u ? in_view_logged >= 16u : logged >= 24u || (seen++ % 7u && logged >= 6u)) return;
    if (why == 2u) in_view_logged++; else logged++;
    gk_logf("MERC no Jak: %s frame=%lu requests=%lu status=%02x lod=%d/%d level-index=%u origin %.1f %.1f %.1f radius %.1f "
            "camera at %.1f %.1f %.1f sees him at %.1f %.1f %.1f state=%s next=%s",
            why_name[why], (unsigned long)merc_stats.frames, (unsigned long)gs_merc_req_count, (unsigned)gk_ee_base[d],
            (int)(s8)gk_ee_base[d + 58u], (int)(s8)gk_ee_base[d + 57u], (unsigned)gk_ee_base[d + 181u],
            o[0] / 4096.f, o[1] / 4096.f, o[2] / 4096.f, b[3] / 4096.f, t[0] / 4096.f, t[1] / 4096.f, t[2] / 4096.f,
            v[0], v[1], v[2], merc_state_name(a + 52u), merc_state_name(a + 72u));
}
/* Run 7 had Jak drawn on his side after a Power Cell and leaning over water.
 * The game sets him upright by itself (do-rotations1, at current-surface's
 * tiltv). His root's own up, his state and those rates say which it is: a
 * paused game, a scene still running, or a surface without rates. */
static void merc_note_jak_tilt(void)
{
    static u32 tilted, logged;
    const u32 a = gk_sym_value("*target*");
    if (logged >= 32u || !source_vs_span(a, 212u) || source_vs_word(a - 4u) != gk_type_offset("target")) return;
    const u32 c = source_vs_word(a + 108u);
    if (!source_vs_span(c, 664u)) return;
    float t[3], q[4], tiltv = -1.f, speed = -1.f;
    memcpy(t, gk_ee_base + c + 12u, 12);
    memcpy(q, gk_ee_base + c + 28u, 16);
    const float up = 1.f - 2.f * (q[0] * q[0] + q[2] * q[2]);
    if (up > 0.87f) {
        if (tilted > 1u) {
            logged++;
            gk_logf("MERC Jak upright again after %lu frames, state=%s", (unsigned long)tilted, merc_state_name(a + 52u));
        }
        tilted = 0;
        return;
    }
    if (tilted++ % 40u) return;
    const u32 s = source_vs_word(c + 660u), w = source_vs_word(a + 152u);
    if (source_vs_span(s, 28u)) { memcpy(&tiltv, gk_ee_base + s + 12u, 4); memcpy(&speed, gk_ee_base + s + 24u, 4); }
    logged++;
    gk_logf("MERC Jak tilted: frame=%lu for=%lu up=%.2f at %.1f %.1f %.1f state=%s next=%s mode=%s ground=%08lx "
            "tilt-rate=%.0f speed=%.0f water-flags=%08lx",
            (unsigned long)merc_stats.frames, (unsigned long)tilted, up, t[0] / 4096.f, t[1] / 4096.f, t[2] / 4096.f,
            merc_state_name(a + 52u), merc_state_name(a + 72u), gk_symbol_name(gk_sym_value("*master-mode*")),
            (unsigned long)source_vs_word(c + 436u), tiltv, speed,
            source_vs_span(w, 4u) ? (unsigned long)source_vs_word(w) : 0ul);
}
static void merc_note_no_hero(void)
{
    if (merc_stats.chain_hero) merc_log_no_hero();
    if (gs_last_chain == merc_stats.chain_hero) merc_stats.nohero_frames_same_chain++;
    merc_stats.chain_nohero = gs_last_chain;
}
static void merc_note_empty_frame(void) { merc_stats.empty_frames++; merc_stats.hero_bits <<= 1; merc_note_no_hero(); }

static void merc_gfx_init(void)
{
    merc_blerc_vb[0] = linearAlloc(sizeof(Bg3MercVertex) * MERC_BLERC_VERTS);
    merc_blerc_vb[1] = linearAlloc(sizeof(Bg3MercVertex) * MERC_BLERC_VERTS);
    if (!merc_blerc_vb[0] || !merc_blerc_vb[1]) return;
    merc_dvlb = DVLB_ParseFile((u32 *)bg3_merc_shbin, bg3_merc_shbin_size);
    if (!merc_dvlb) return;
    shaderProgramInit(&merc_program);
    shaderProgramSetVsh(&merc_program, &merc_dvlb->DVLE[0]);
    shaderInstance_s *vs = merc_program.vertexShader;
    if (!vs) return;
    merc_u_clip = shaderInstanceGetUniformLocation(vs, "clip");
    merc_u_lrow = shaderInstanceGetUniformLocation(vs, "lightRow");
    merc_u_lcol = shaderInstanceGetUniformLocation(vs, "lightCol");
    merc_u_amb = shaderInstanceGetUniformLocation(vs, "ambient");
    merc_u_st = shaderInstanceGetUniformLocation(vs, "stScale");
    merc_u_bones = shaderInstanceGetUniformLocation(vs, "bones");
#if JAK_FOG
    merc_u_fog_row = shaderInstanceGetUniformLocation(vs, "fogRow");
    merc_u_fog_clamp = shaderInstanceGetUniformLocation(vs, "fogClamp");
#endif
    merc_ready = merc_u_clip >= 0 && merc_u_lrow >= 0 && merc_u_lcol >= 0 && merc_u_amb >= 0 &&
                 merc_u_st >= 0 && merc_u_bones >= 0;
    emerc_dvlb = DVLB_ParseFile((u32 *)bg3_emerc_shbin, bg3_emerc_shbin_size);
    if (emerc_dvlb) {
        shaderProgramInit(&emerc_program);
        shaderProgramSetVsh(&emerc_program, &emerc_dvlb->DVLE[0]);
        shaderInstance_s *es = emerc_program.vertexShader;
        if (es) {
            emerc_u_clip = shaderInstanceGetUniformLocation(es, "clip");
            emerc_u_persp = shaderInstanceGetUniformLocation(es, "persp");
            emerc_u_unpersp = shaderInstanceGetUniformLocation(es, "unpersp");
            emerc_u_fade = shaderInstanceGetUniformLocation(es, "fade");
            emerc_u_bones = shaderInstanceGetUniformLocation(es, "bones");
            emerc_ready = emerc_u_clip >= 0 && emerc_u_persp >= 0 && emerc_u_unpersp >= 0 &&
                          emerc_u_fade >= 0 && emerc_u_bones >= 0;
        }
    }
    gk_logf("MERC shader ready=%u envmap=%u", (unsigned)merc_ready, (unsigned)emerc_ready);
}

/* Names of the models this frame's requests will draw, so the port's
 * older per-actor drawers step aside for them (merc_owns). */
static char merc_frame_names[GS_MAX_MERC_REQ][64];
static u32 merc_frame_name_count, merc_frame_seq = 0xffffffffu;

static bool merc_find(const char *name, const Bg3Level **lev, const Bg3MercModel **model);

static void merc_prepare_frame(void)
{
    const u32 seq = gs_frames_submitted();
    if (seq == merc_frame_seq) return;
    merc_frame_seq = seq;
    merc_frame_name_count = 0;
    if (!merc_ready) return;
    if (!merc_common_tried) {
        merc_common_tried = true;
        (void)bg3_load_into(&bg3_common, "GAME", 8u << 20);
    }
    static Bg3MercRequest req;
    for (u32 q = 0; q < gs_merc_req_count; ++q) {
        const Bg3Level *L;
        const Bg3MercModel *m;
        if (bg3_merc_parse(gk_ee_base, GK_EE_SIZE, gs_merc_reqs[q].data, gs_merc_reqs[q].qwc, &req) ||
            !merc_find(req.name, &L, &m) || !req.enable_mask)
            continue;
        snprintf(merc_frame_names[merc_frame_name_count++], 64, "%.63s", req.name);
    }
}

static bool merc_owns(const char *model)
{
    merc_prepare_frame();
    for (u32 i = 0; i < merc_frame_name_count; ++i)
        if (!strcmp(merc_frame_names[i], model)) return true;
    return false;
}

/* The model the game names: the levels the port holds, then GAME. */
static bool merc_find(const char *name, const Bg3Level **lev, const Bg3MercModel **model)
{
    const Bg3Level *ls[] = {BG3_GROUND_LEVELS, &bg3_common};
    for (u32 i = 0; i < sizeof ls / sizeof *ls; ++i) {
        if (!ls[i]->loaded) continue;
        const int k = bg3_merc_find(ls[i]->file, name);
        if (k >= 0) {
            *lev = ls[i];
            *model = bg3_merc_models(ls[i]->file) + k;
            return true;
        }
    }
    return false;
}

/* clip = proj * view * (meters per game unit) * inverse(camera-rot): maps
 * the game's camera space (where the bone matrices put vertices) to the
 * port's clip space. camera-rot is four quadwords c0..c3 with
 * camera = c0*x + c1*y + c2*z + c3. */
static bool merc_clip_matrix(const C3D_Mtx *proj, const C3D_Mtx *view, const float cr[4][4],
                             C3D_Mtx *out)
{
    const float a00 = cr[0][0], a10 = cr[0][1], a20 = cr[0][2];
    const float a01 = cr[1][0], a11 = cr[1][1], a21 = cr[1][2];
    const float a02 = cr[2][0], a12 = cr[2][1], a22 = cr[2][2];
    const float det = a00 * (a11 * a22 - a12 * a21) - a01 * (a10 * a22 - a12 * a20) +
                      a02 * (a10 * a21 - a11 * a20);
    if (!(fabsf(det) > 1e-12f) || !isfinite(det)) return false;
    const float id = 1.f / det;
    float inv[3][3] = {
        {(a11 * a22 - a12 * a21) * id, (a02 * a21 - a01 * a22) * id, (a01 * a12 - a02 * a11) * id},
        {(a12 * a20 - a10 * a22) * id, (a00 * a22 - a02 * a20) * id, (a02 * a10 - a00 * a12) * id},
        {(a10 * a21 - a11 * a20) * id, (a01 * a20 - a00 * a21) * id, (a00 * a11 - a01 * a10) * id}};
    C3D_Mtx w;  /* camera -> world meters */
    Mtx_Zeros(&w);
    for (int i = 0; i < 3; ++i) {
        float t = 0.f;
        for (int j = 0; j < 3; ++j) {
            w.r[i].c[3 - j] = inv[i][j] / 4096.f;
            t += inv[i][j] * cr[3][j];
        }
        w.r[i].c[0] = -t / 4096.f;  /* citro3d C3D_FVec stores w, z, y, x */
    }
    w.r[3].w = 1.f;
    C3D_Mtx pv;
    Mtx_Multiply(&pv, proj, view);
    Mtx_Multiply(out, &pv, &w);
    return true;
}

/* One batch's six rows per bone: X rows 0..2 and R rows 0..2. A pris-mtx
 * is t-mtx (4 quadwords, vector k = column k) then n-mtx (3 quadwords). */
static bool merc_upload_bones(const Bg3MercBatch *b, const u32 *addr_by_slot, int loc)
{
    C3D_FVec *u = C3D_FVUnifWritePtr(GPU_VERTEX_SHADER, loc, (int)b->num_bones * 6);
    for (u32 j = 0; j < b->num_bones; ++j) {
        const u32 a = addr_by_slot[b->bone[j]];
        if (!a || !source_vs_span(a, 112)) return false;
        float m[7][4];
        memcpy(m, gk_ee_base + a, sizeof m);
        for (int r = 0; r < 3; ++r) {
            C3D_FVec *x = &u[j * 6 + r], *n = &u[j * 6 + 3 + r];
            x->x = m[0][r]; x->y = m[1][r]; x->z = m[2][r]; x->w = m[3][r];
            /* a bone scaled to nothing has no inverse: the PS2's largest
             * number times zero is a zero normal (ambient light only), where
             * 1/0 here made NaN, and a NaN colour drops the whole triangle */
            n->x = isfinite(m[4][r]) ? m[4][r] : 0.f;
            n->y = isfinite(m[5][r]) ? m[5][r] : 0.f;
            n->z = isfinite(m[6][r]) ? m[6][r] : 0.f;
            n->w = 0.f;
        }
    }
    return true;
}

/* Merc2's texture combine: colour = vertex * texture * 2, alpha * 4
 * (vertex * texture * 2, then * 2). Decal draws take the texture alone.
 * With fade set, alpha is the fade (Merc2's jak 2/3 path; jak 1 never sets it). */
static void merc_texenv(bool decal, bool fade, float fade_a, bool fog)
{
    C3D_TexEnv *e = C3D_GetTexEnv(0);
    C3D_TexEnvInit(e);
    if (decal) {
        C3D_TexEnvSrc(e, C3D_Both, GPU_TEXTURE0, 0, 0);
        C3D_TexEnvFunc(e, C3D_Both, GPU_REPLACE);
    } else {
        C3D_TexEnvSrc(e, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
        C3D_TexEnvFunc(e, C3D_Both, GPU_MODULATE);
        C3D_TexEnvScale(e, C3D_RGB, GPU_TEVSCALE_2);
        C3D_TexEnvScale(e, C3D_Alpha, GPU_TEVSCALE_4);
    }
    if (fade) {
        int a = (int)(fade_a * 255.f + 0.5f);
        a = a < 0 ? 0 : a > 255 ? 255 : a;
        C3D_TexEnvColor(e, (u32)a << 24);
        C3D_TexEnvSrc(e, C3D_Alpha, GPU_CONSTANT, 0, 0);
        C3D_TexEnvFunc(e, C3D_Alpha, GPU_REPLACE);
        C3D_TexEnvScale(e, C3D_Alpha, GPU_TEVSCALE_1);
    }
#if JAK_FOG
    fog_stage(fog);  /* Merc2 fogs a draw only when its mode enables fog */
#else
    (void)fog;
    C3D_TexEnvInit(C3D_GetTexEnv(1));
#endif
}

#if JAK_ALL_EYES
/* Eye textures: the rows the game's own update-eyes drew this frame
 * (source_eyes_step), kept by gs_ps2.c, one 32x32 texture per eye.
 * A merc eye draw's eye_id is slot * 2 + right, as Merc2 looks it up. */
#define MERC_EYE_TEX 22u
static C3D_Tex merc_eye_tex[MERC_EYE_TEX];
static u32 merc_eye_seq[MERC_EYE_TEX], merc_eye_valid;
static bool merc_eye_alloc[MERC_EYE_TEX];

static void merc_eyes_update(void)
{
    merc_eye_valid = 0;
    for (u32 i = 0; i < MERC_EYE_TEX; ++i) {
        uint32_t seq = 0;
        const uint32_t *p = gs_hero_eye_pixels(i >> 1, i & 1u, &seq);
        if (!p) continue;
        if (!merc_eye_alloc[i]) {
            if (!C3D_TexInit(&merc_eye_tex[i], 32, 32, GPU_RGBA8)) continue;
            C3D_TexSetWrap(&merc_eye_tex[i], GPU_CLAMP_TO_EDGE, GPU_CLAMP_TO_EDGE);
            C3D_TexSetFilter(&merc_eye_tex[i], GPU_LINEAR, GPU_LINEAR);
            merc_eye_alloc[i] = true;
            merc_eye_seq[i] = 0;
        }
        if (merc_eye_seq[i] != seq) {
            /* PS2 alpha (0x80 = 1) to 0..255,
               8x8 Morton tiles */
            u8 *d = merc_eye_tex[i].data;
            for (u32 y = 0; y < 32; ++y)
                for (u32 x = 0; x < 32; ++x) {
                    const uint32_t v = p[32 * (31 - y) + x]; /* bottom row first (sprite_texture) */
                    const u32 a = v >> 24;
                    const u32 at = 4u * (64u * ((y >> 3) * 4u + (x >> 3)) + source_hero_eye_morton(x, y));
                    d[at] = (u8)(a >= 128 ? 255 : 2 * a);
                    d[at + 1] = (u8)(v >> 16);
                    d[at + 2] = (u8)(v >> 8);
                    d[at + 3] = (u8)v;
                }
            C3D_TexFlush(&merc_eye_tex[i]);
            merc_eye_seq[i] = seq;
        }
        merc_eye_valid |= 1u << i;
    }
}
#else
/* Which captured eye texture a model's eye draw uses: the port's eye path
 * captures Jak's and Daxter's pair. Other models' eyes are not captured
 * yet and are counted as skipped. */
static int merc_eye_texture(const char *model, u32 right)
{
    if (!source_hero_eye_active) return -1;
    const int actor = !strcmp(model, "eichar-lod0") ? 0 : !strcmp(model, "sidekick-lod0") ? 1 : -1;
    return actor < 0 ? -1 : 2 * actor + (int)right;
}

#endif

/* Vertices for the next draws. citro3d sends the buffer setup to the GPU
 * only after a fresh C3D_GetBufInfo: a kept pointer written after a draw
 * changes nothing, and the next draw reads the previous vertices (runs 5 and
 * 6: Daxter's shine drawn with Jak's vertices was the pale wedge, and
 * blend-shape draws read the wrong part of the model). */
static void merc_bind_verts(const void *verts)
{
    C3D_BufInfo *bi = C3D_GetBufInfo();
    BufInfo_Init(bi);
    BufInfo_Add(bi, verts, sizeof(Bg3MercVertex), 6, 0x543210);
}

/* One draw's batches with the vertex buffer that is bound. */
static bool merc_draw_one(const Bg3Level *L, const Bg3MercModel *m, const Bg3MercDraw *d,
                          const Bg3MercRequest *req, const u32 *addr_by_slot, bool ignore_alpha,
                          bool fade, float fade_a)
{
    const Bg3MercBatch *B = BG3_AT(L->file, Bg3MercBatch, m->batches);
    const u16 *ix = BG3_AT(L->file, u16, m->indices);
    const u32 mode = d->mode;
    const u32 vw = ((mode >> 5) & 1u) | (((mode >> 23) & 1u) << 1);
    if (d->eye_id != 0xff) {
#if JAK_ALL_EYES
        /* Eyes: the texture the game's own update-eyes drew for this eye
         * slot this frame (merc_eyes_update). eye_id = slot * 2 + right. */
        const u32 eye = d->eye_id;
        if (eye >= MERC_EYE_TEX || !(merc_eye_valid & (1u << eye))) { merc_stats.skipped_eye++; return false; }
        C3D_TexBind(0, &merc_eye_tex[eye]);
#else
        /* Eyes: the texture the game's own update-eyes draws, which the
         * port captures for Jak and Daxter (source-hero-eyes.inc).
         * eye_id = slot * 2 + right. */
        const int eye = merc_eye_texture(req->name, d->eye_id & 1u);
        if (eye < 0) { merc_stats.skipped_eye++; return false; }
        source_hero_eye_draws |= 1u << eye;  /* keep the game generating it */
        if (!(source_hero_eye_valid & (1u << eye))) { merc_stats.skipped_eye++; return false; }
        C3D_TexBind(0, &source_hero_eye_tex[eye]);
#endif
    } else {
        if (d->tex < 0) { merc_stats.skipped_anim++; return false; }
        C3D_TexBind(0, &L->tex[(u32)d->tex * BG3_TEX_VIEWS + vw]);
    }
    bound_tex_id = -1;
    /* Merc2's jak 1 water mode: models in a level's water bucket blend and
     * do not write depth. */
    bg3_apply_mode(req->uses_water ? (mode | (1u << 20)) & ~1u : mode);
    /* merc2.frag discards alpha < 0.128 unless the game marks the effect
     * ignore-alpha; DrawMode's own test is unused. */
    if (ignore_alpha) C3D_AlphaTest(false, GPU_ALWAYS, 0);
    else C3D_AlphaTest(true, GPU_GEQUAL, 33);
#if JAK_FOG
    merc_texenv(!(mode & (1u << 28)), fade, fade_a, (mode >> 29) & 1u);
#else
    merc_texenv(!(mode & (1u << 28)), fade, fade_a, false);
#endif
    bool any = false;
    for (u32 bb = 0; bb < d->num_batches; ++bb) {
        const Bg3MercBatch *b = B + d->first_batch + bb;
        if (!merc_upload_bones(b, addr_by_slot, merc_u_bones)) { merc_stats.bad_request++; merc_stats.bad_bones++; continue; }
        cmdbufGuard();
        C3D_DrawElements(GPU_TRIANGLES, (int)b->num_indices, C3D_UNSIGNED_SHORT, ix + b->first_index);
        merc_stats.batches++;
        merc_stats.tris += b->num_indices / 3u;
        any = true;
    }
    return any;
}

static void merc_queue_envmap(u32 req, u32 effect, s32 blerc_at)
{
    if (merc_envmap_count >= MERC_MAX_ENVMAP) { merc_stats.envmap_skipped++; return; }
    merc_envmap[merc_envmap_count].req = (u16)req;
    merc_envmap[merc_envmap_count].effect = (u16)effect;
    merc_envmap[merc_envmap_count].blerc_at = blerc_at;
    merc_envmap_count++;
}

/* One envmap draw: the draw's triangles again with the effect's envmap
 * mode and texture (Merc2 try_alloc_envmap_draw). */
static void emerc_draw_one(const Bg3Level *L, const Bg3MercModel *m, const Bg3MercDraw *d,
                           u32 mode, int32_t tex, const u32 *addr_by_slot)
{
    const Bg3MercBatch *B = BG3_AT(L->file, Bg3MercBatch, m->batches);
    const u16 *ix = BG3_AT(L->file, u16, m->indices);
    const u32 vw = ((mode >> 5) & 1u) | (((mode >> 23) & 1u) << 1);
    C3D_TexBind(0, &L->tex[(u32)tex * BG3_TEX_VIEWS + vw]);
    for (u32 bb = 0; bb < d->num_batches; ++bb) {
        const Bg3MercBatch *b = B + d->first_batch + bb;
        if (!merc_upload_bones(b, addr_by_slot, emerc_u_bones)) { merc_stats.bad_request++; merc_stats.bad_bones++; continue; }
        cmdbufGuard();
        C3D_DrawElements(GPU_TRIANGLES, (int)b->num_indices, C3D_UNSIGNED_SHORT, ix + b->first_index);
        merc_stats.batches++;
        merc_stats.tris += b->num_indices / 3u;
    }
}

/* The envmap pass for every effect queued this frame, after all base
 * draws. emerc.frag: colour = texture * fade * 2, alpha = texture alpha * 2,
 * no alpha test; the envmap mode blends with destination alpha
 * (SRC_0_DST_DST). */
static void emerc_draw_queued(const C3D_Mtx *clip, const float persp[4][4])
{
    if (!merc_envmap_count) return;
    if (!emerc_ready) { merc_stats.envmap_skipped += merc_envmap_count; return; }
    C3D_BindProgram(&emerc_program);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, emerc_u_clip, clip);
    /* rows of -perspective: GOAL's matrix vectors are emerc.vert's columns */
    C3D_FVec *pr = C3D_FVUnifWritePtr(GPU_VERTEX_SHADER, emerc_u_persp, 4);
    for (int r = 0; r < 4; ++r) {
        pr[r].x = -persp[0][r]; pr[r].y = -persp[1][r];
        pr[r].z = -persp[2][r]; pr[r].w = -persp[3][r];
    }
    C3D_FVUnifSet(GPU_VERTEX_SHADER, emerc_u_unpersp, 1.f / persp[0][0], 1.f / persp[1][1], 0.5f,
                  1.f / persp[2][3]);
    C3D_TexEnv *te = C3D_GetTexEnv(0);
    C3D_TexEnvInit(te);
    C3D_TexEnvSrc(te, C3D_RGB, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
    C3D_TexEnvFunc(te, C3D_RGB, GPU_MODULATE);
    C3D_TexEnvScale(te, C3D_RGB, GPU_TEVSCALE_2);
    C3D_TexEnvSrc(te, C3D_Alpha, GPU_TEXTURE0, 0, 0);
    C3D_TexEnvFunc(te, C3D_Alpha, GPU_REPLACE);
    C3D_TexEnvScale(te, C3D_Alpha, GPU_TEVSCALE_2);
    C3D_TexEnvInit(C3D_GetTexEnv(1));
    bound_tex_id = -1;
    static Bg3MercRequest req;
    u32 addr_by_slot[128];
    for (u32 i = 0; i < merc_envmap_count; ++i) {
        const u32 q = merc_envmap[i].req, e = merc_envmap[i].effect;
        const Bg3Level *L;
        const Bg3MercModel *m;
        if (bg3_merc_parse(gk_ee_base, GK_EE_SIZE, gs_merc_reqs[q].data, gs_merc_reqs[q].qwc, &req) ||
            !merc_find(req.name, &L, &m)) {
            merc_stats.envmap_skipped++;
            continue;
        }
        const Bg3MercEffect *ef = BG3_AT(L->file, Bg3MercEffect, m->effects) + e;
        if (ef->envmap_tex < 0) { merc_stats.envmap_skipped++; continue; }  /* animated slot */
        memset(addr_by_slot, 0, sizeof addr_by_slot);
        for (u32 j = 0; j < req.num_mats; ++j) addr_by_slot[req.slot[j]] = req.mat_addr[j];
        const u32 f = req.fade[e];
        C3D_FVUnifSet(GPU_VERTEX_SHADER, emerc_u_fade, (float)(f & 0xffu) / 255.f,
                      (float)((f >> 8) & 0xffu) / 255.f, (float)((f >> 16) & 0xffu) / 255.f,
                      (float)(f >> 24) / 255.f);
        u32 mode = ef->envmap_mode;
        if (req.uses_water) mode = (mode | (1u << 20)) & ~1u;  /* Merc2 water mode */
        bg3_apply_mode(mode);
        C3D_AlphaTest(false, GPU_ALWAYS, 0);
        const Bg3MercDraw *D = BG3_AT(L->file, Bg3MercDraw, m->draws);
        merc_bind_verts(BG3_AT(L->file, u8, m->verts));
        if (merc_envmap[i].blerc_at < 0) {
            for (u32 k = 0; k < ef->num_draws; ++k)
                emerc_draw_one(L, m, D + ef->first_draw + k, mode, ef->envmap_tex, addr_by_slot);
        } else {
            const u32 fix0 = ef->first_draw + ef->num_draws;
            for (u32 k = 0; k < ef->num_fix_draws; ++k)
                emerc_draw_one(L, m, D + fix0 + k, mode, ef->envmap_tex, addr_by_slot);
            merc_bind_verts(merc_blerc_vb[merc_blerc_frame & 1u] + merc_envmap[i].blerc_at);
            for (u32 k = 0; k < ef->num_mod_draws; ++k)
                emerc_draw_one(L, m, D + fix0 + ef->num_fix_draws + k, mode, ef->envmap_tex,
                               addr_by_slot);
        }
        merc_stats.envmap_effects++;
    }
}

/* The weights of a face's shapes, as the game sent them: (byte - 64) * 64, or
 * between two of those, so -4096 to 12224. Beyond that a face is stretched
 * (until the rounding repair in tools/opengoal/repair_lanes.py they grew with
 * the picture's number). Looked at every 16th frame. */
static struct { u32 right, wrong; float lo, hi; } merc_faces;
static void merc_note_face(const Bg3Level *L, const Bg3MercEffect *ef, const Bg3MercRequest *req)
{
    if (merc_stats.frames % 16u) return;
    const u32 *bi = BG3_AT(L->file, u32, ef->blerc_int);
    float lo = 0.f, hi = 0.f;
    for (u32 i = 0; i < ef->num_blerc_int; ++i) {
        if (bi[i] == 0xffffffffu) { ++i; continue; }  /* the vertex follows */
        const float w = req->blerc[bi[i]];
        lo = fminf(lo, w);
        hi = fmaxf(hi, w);
    }
    merc_faces.lo = fminf(merc_faces.lo, lo);
    merc_faces.hi = fmaxf(merc_faces.hi, hi);
    if (lo >= -4097.f && hi <= 12225.f) { merc_faces.right++; return; }
    if (merc_faces.wrong++ < 8u)
        gk_logf("MERC face STRETCHED: %s shape weights %.0f to %.0f (-4096 to 12224 is right)", req->name, lo, hi);
}

/* Every model the game asks for, once: a name no loaded level file holds, at
 * its first request; the others at their tenth (the first may come before the
 * actor's joints have run), with where its matrices put it and what was not
 * drawn. A villager or enemy that is alive but unseen shows here which step
 * lost it. */
static bool merc_first_sight(const char *name, bool missing)
{
    static struct { u32 hash; u8 seen; } known[384];
    static u32 count;
    u32 h = missing ? 0x9e3779b9u : 2166136261u, i;
    for (const char *p = name; *p; ++p) h = (h ^ (u8)*p) * 16777619u;
    for (i = 0; i < count && known[i].hash != h; ++i) {}
    if (i == count) {
        if (count == sizeof known / sizeof *known) return false;
        known[count++].hash = h;
    }
    const u8 when = missing ? 1u : 10u;
    if (known[i].seen >= when) return false;
    return ++known[i].seen == when;
}
static void merc_log_model(const Bg3MercRequest *req, const Bg3Level *L, const Bg3MercModel *m,
                           const C3D_Mtx *clip, u32 bucket, u32 tris, u32 no_tex, u32 no_eye, u32 bad_bones)
{
    u32 bad = 0, zero = 0, ahead = 0, inside = 0;
    float axis = 0.f, near_z = 1e30f;
    for (u32 i = 0; i < req->num_mats; ++i) {
        const u32 a = req->mat_addr[i];
        float mm[4][4], cl[4], sum = 0.f;
        if (!a || !source_vs_span(a, 112)) { bad++; continue; }
        memcpy(mm, gk_ee_base + a, sizeof mm);
        for (int k = 0; k < 16; ++k) sum += fabsf(mm[k >> 2][k & 3]);
        if (!isfinite(sum)) { bad++; continue; }
        if (sum == 0.f) { zero++; continue; }
        for (int v = 0; v < 3; ++v)
            axis = fmaxf(axis, sqrtf(mm[v][0] * mm[v][0] + mm[v][1] * mm[v][1] + mm[v][2] * mm[v][2]));
        near_z = fminf(near_z, mm[3][2] / 4096.f);
        for (int v = 0; v < 4; ++v)
            cl[v] = clip->r[v].x * mm[3][0] + clip->r[v].y * mm[3][1] + clip->r[v].z * mm[3][2] + clip->r[v].w;
        if (!(cl[3] > 0.f)) continue;
        ahead++;
        inside += fabsf(cl[0]) <= cl[3] && fabsf(cl[1]) <= cl[3];
    }
    gk_logf("MERC model %s from %s bucket=%lu mats=%lu bad=%lu zero=%lu ahead=%lu on_screen=%lu nearest %.1f m "
            "largest axis %.2f effects=%lu/%u tris=%lu no_texture=%lu no_eye=%lu bad_bones=%lu%s",
            req->name, L == &bg3_common ? "GAME" : "its level", (unsigned long)bucket, (unsigned long)req->num_mats,
            (unsigned long)bad, (unsigned long)zero, (unsigned long)ahead, (unsigned long)inside, near_z, axis,
            (unsigned long)m->num_effects, (unsigned)req->effect_count, (unsigned long)tris, (unsigned long)no_tex,
            (unsigned long)no_eye, (unsigned long)bad_bones,
            !req->enable_mask ? " all its effects go to the generic renderer" : tris ? "" : " NOTHING DRAWN");
}

/* Draw the merc requests of the last submitted frame that are in buckets
 * lo..hi. With JAK_SHADOW the frame is drawn in two parts, the shadow
 * bucket (47) between them, as the chain has it: the characters' own
 * buckets (pris, water) come after the shadows, so a character is never
 * darkened by them. lo 0 is the frame's first part, hi 255 its last. */
#define MERC_SHADOW_BUCKET 47u
static void merc_draw_frame(const C3D_Mtx *proj, const C3D_Mtx *view, u32 lo, u32 hi)
{
    if (!merc_ready) return;
    static u32 blerc_used;
    static bool hero_req, hero_drawn;
    if (!lo) {
        merc_prepare_frame();
#if JAK_ALL_EYES
        merc_eyes_update();
#endif
        merc_stats.frames++;
        merc_stats.dropped_requests += gs_merc_req_dropped;
        gs_merc_req_dropped = 0;
        blerc_used = 0;
        merc_blerc_frame++;
        hero_req = hero_drawn = false;
    }
    if (lo || hi < 255u) { /* nothing in this part: leave the GPU state alone */
        u32 q = 0;
        while (q < gs_merc_req_count && (gs_merc_reqs[q].bucket < lo || gs_merc_reqs[q].bucket > hi)) ++q;
        if (q == gs_merc_req_count) goto part_done;
    }
    const u32 c = gk_sym_value("*math-camera*");
    float cr[4][4];
    C3D_Mtx clip;
    if (!gs_merc_req_count || !source_vs_span(c + 364u, 64) || (c + 364u) % 16u) goto part_done;
    memcpy(cr, gk_ee_base + c + 364u, sizeof cr);
    if (!merc_clip_matrix(proj, view, cr, &clip)) goto part_done;

    C3D_BindProgram(&merc_program);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, merc_u_clip, &clip);
#if JAK_FOG
    fog_frame();
    if (fog_now.valid && merc_u_fog_row >= 0 && merc_u_fog_clamp >= 0) {
        C3D_FVUnifSet(GPU_VERTEX_SHADER, merc_u_fog_row, fog_now.cam_row[0], fog_now.cam_row[1],
                      fog_now.cam_row[2], fog_now.cam_row[3]);
        C3D_FVUnifSet(GPU_VERTEX_SHADER, merc_u_fog_clamp, fog_now.min, fog_now.max, -1.f / 255.f, 0.f);
    } else {
        fog_now.valid = false;
    }
#endif
    C3D_AttrInfo *ai = C3D_GetAttrInfo();
    AttrInfo_Init(ai);
    AttrInfo_AddLoader(ai, 0, GPU_FLOAT, 3);          /* position */
    AttrInfo_AddLoader(ai, 1, GPU_SHORT, 2);          /* st */
    AttrInfo_AddLoader(ai, 2, GPU_UNSIGNED_BYTE, 4);  /* rgba */
    AttrInfo_AddLoader(ai, 3, GPU_BYTE, 4);           /* normal */
    AttrInfo_AddLoader(ai, 4, GPU_UNSIGNED_BYTE, 4);  /* weights */
    AttrInfo_AddLoader(ai, 5, GPU_UNSIGNED_BYTE, 4);  /* bone slots */

    static Bg3MercRequest req;
    u32 addr_by_slot[128];
    merc_envmap_count = 0;
    static u32 listed_frames;
    bool list = merc_stats.frames <= 6u && listed_frames < 12u;
    listed_frames += list;
#if JAK_BG3_BOTH
    /* the title and the opening: who asks to be drawn, every 240 frames */
    static u32 movie_lists;
    if (merc_stats.frames % 240u == 200u && movie_lists < 32u &&
        ((bg3_level.loaded && !strcmp(bg3_level.name, "title")) ||
         (bg3_second.loaded && !strcmp(bg3_second.name, "title")) || gk_source_intro_owns_level_boundaries())) {
        movie_lists += hi == 255u;
        list = true;
    }
#endif
    for (u32 q = 0; q < gs_merc_req_count; ++q) {
        if (gs_merc_reqs[q].bucket < lo || gs_merc_reqs[q].bucket > hi) continue;
        merc_stats.requests++;
        if (list) {
            const char *w = bg3_merc_parse(gk_ee_base, GK_EE_SIZE, gs_merc_reqs[q].data, gs_merc_reqs[q].qwc, &req);
            const Bg3Level *in = NULL;
            const Bg3MercModel *md = NULL;
            const bool found = !w && merc_find(req.name, &in, &md);
            gk_logf("MERC request frame=%lu %lu/%lu at=%08lx qwc=%lu bucket=%lu %s in=%s effects=%lu merc=%08lx", (unsigned long)merc_stats.frames,
                    (unsigned long)q, (unsigned long)gs_merc_req_count, (unsigned long)gs_merc_reqs[q].data,
                    (unsigned long)gs_merc_reqs[q].qwc, (unsigned long)gs_merc_reqs[q].bucket, w ? w : req.name,
                    found ? in->name[0] ? in->name : "GAME" : "nowhere", w ? 0ul : (unsigned long)req.effect_count,
                    w ? 0ul : (unsigned long)(u32)req.enable_mask);
        }
        const char *why = bg3_merc_parse(gk_ee_base, GK_EE_SIZE, gs_merc_reqs[q].data, gs_merc_reqs[q].qwc, &req);
        if (why) {
            merc_stats.bad_request++;
            merc_stats.bad_parse++;
            snprintf(merc_stats.last_bad, sizeof merc_stats.last_bad, "%.30s qwc=%lu", why,
                     (unsigned long)gs_merc_reqs[q].qwc);
            continue;
        }
        const bool is_hero = !strncmp(req.name, "eichar", 6);
        const bool is_daxter = !strncmp(req.name, "sidekick", 8);
        hero_req |= is_hero;
        const Bg3Level *L;
        const Bg3MercModel *m;
        if (!merc_find(req.name, &L, &m)) {
            merc_stats.missing_model++;
            snprintf(merc_stats.last_missing, sizeof merc_stats.last_missing, "%.63s", req.name);
            if (merc_first_sight(req.name, true))
                gk_logf("MERC model %s is in no loaded level file: its actor cannot be seen", req.name);
            continue;
        }
        memset(addr_by_slot, 0, sizeof addr_by_slot);
        for (u32 i = 0; i < req.num_mats; ++i) addr_by_slot[req.slot[i]] = req.mat_addr[i];
        if (is_hero) {
            /* Jak looked long in some jump pictures of run 6. The largest
             * scale the animation itself gives a joint (gk_do_joint_math
             * keeps it as it comes out of the game's decompressor) next to
             * what his matrices have: alike, it is the animators' squash and
             * stretch; a matrix far beyond it is a fault in the joint step.
             * (The volume is the determinant: the rows lean where a parent's
             * scale is undone.) */
            merc_note_jak_tilt();
            static u32 stretch_logged, stretch_wait;
            float most = 1.35f, ax[3] = {0.f, 0.f, 0.f}, vol = 0.f;
            u32 bone = 0;
            for (u32 i = 0; stretch_logged < 16u && !stretch_wait && i < req.num_mats && i < 128u; ++i) {
                const u32 a = req.mat_addr[i];
                if (!a || !source_vs_span(a, 112)) continue;
                float mm[3][4], l[3];
                memcpy(mm, gk_ee_base + a, sizeof mm);
                for (int r = 0; r < 3; ++r) l[r] = sqrtf(mm[r][0] * mm[r][0] + mm[r][1] * mm[r][1] + mm[r][2] * mm[r][2]);
                const float big = fmaxf(l[0], fmaxf(l[1], l[2]));
                if (big > most) { most = big; bone = req.slot[i]; memcpy(ax, l, sizeof ax);
                    vol = mm[0][0] * (mm[1][1] * mm[2][2] - mm[1][2] * mm[2][1])
                        - mm[0][1] * (mm[1][0] * mm[2][2] - mm[1][2] * mm[2][0])
                        + mm[0][2] * (mm[1][0] * mm[2][1] - mm[1][1] * mm[2][0]); }
            }
            if (ax[0] + ax[1] + ax[2] > 0.f) {
                stretch_logged++;
                stretch_wait = 5u;
                const u32 a = gk_sym_value("*target*");
                gk_logf("MERC Jak stretched: frame=%lu bone=%lu axes %.2f %.2f %.2f volume %.2f animation joint=%u scale %.2f %.2f %.2f state=%s",
                        (unsigned long)merc_stats.frames, (unsigned long)bone, ax[0], ax[1], ax[2], fabsf(vol),
                        gk_jak_anim_scale_joint, gk_jak_anim_scale[0], gk_jak_anim_scale[1], gk_jak_anim_scale[2],
                        source_vs_span(a, 76u) ? merc_state_name(a + 52u) : "?");
            } else if (stretch_wait) stretch_wait--;
        }
        if (is_hero || is_daxter) {
            /* (Daxter's too: run 5's bones-on test had him in pieces.)
             * Run 4 (O-fix): with Jak requested every frame he was not seen at
             * Geyser Rock, though his batches were drawn. Where his skinning
             * matrices put him: each matrix's t-mtx column 3 is a bone's origin
             * in camera space (bones-mtx-calc-execute multiplies by
             * camera-rot), so clip * origin is where that bone lands on the
             * port's screen. A zero or wildly large matrix, or every origin
             * outside -1..1, says which part is wrong. */
            static u32 hero_logged[2];
            if (hero_logged[is_daxter]++ % 120u == 0u) {
                u32 zero = 0, bad = 0, flat = 0, inside = 0, behind = 0, n = 0;
                float lo[3] = {1e30f, 1e30f, 1e30f}, hi[3] = {-1e30f, -1e30f, -1e30f}, scale_max = 0.f;
                for (u32 i = 0; i < req.num_mats && i < 128u; ++i) {
                    const u32 a = req.mat_addr[i];
                    if (!a || !source_vs_span(a, 112)) { bad++; continue; }
                    float mm[4][4];
                    memcpy(mm, gk_ee_base + a, sizeof mm);
                    float sum = 0.f, sc = 0.f;
                    bool fin = true;
                    for (int r = 0; r < 4; ++r)
                        for (int k = 0; k < 4; ++k) { fin &= isfinite(mm[r][k]); sum += fabsf(mm[r][k]); }
                    if (!fin) { bad++; continue; }
                    if (sum == 0.f) { zero++; continue; }
                    float nn[3][4];
                    memcpy(nn, gk_ee_base + a + 64u, sizeof nn);
                    for (int r = 0; r < 3; ++r)
                        if (!isfinite(nn[r][0] + nn[r][1] + nn[r][2])) { flat++; break; }
                    for (int r = 0; r < 3; ++r) sc = fmaxf(sc, sqrtf(mm[r][0] * mm[r][0] + mm[r][1] * mm[r][1] + mm[r][2] * mm[r][2]));
                    scale_max = fmaxf(scale_max, sc);
                    /* citro3d rows store w, z, y, x */
                    float cl[4];
                    for (int r = 0; r < 4; ++r)
                        cl[r] = clip.r[r].x * mm[3][0] + clip.r[r].y * mm[3][1] + clip.r[r].z * mm[3][2] + clip.r[r].w;
                    n++;
                    if (!(cl[3] > 0.f)) { behind++; continue; }
                    float nd[3];
                    for (int k = 0; k < 3; ++k) { nd[k] = cl[k] / cl[3]; lo[k] = fminf(lo[k], nd[k]); hi[k] = fmaxf(hi[k], nd[k]); }
                    inside += fabsf(nd[0]) <= 1.f && fabsf(nd[1]) <= 1.f;
                }
                gk_logf("MERC hero matrices frame=%lu %s mats=%lu zero=%lu bad=%lu flat=%lu behind=%lu on_screen=%lu of %lu "
                        "screen x %.2f..%.2f y %.2f..%.2f depth %.3f..%.3f largest axis %.3f",
                        (unsigned long)merc_stats.frames, req.name, (unsigned long)req.num_mats, (unsigned long)zero,
                        (unsigned long)bad, (unsigned long)flat, (unsigned long)behind, (unsigned long)inside, (unsigned long)n,
                        lo[0], hi[0], lo[1], hi[1], lo[2], hi[2], scale_max);
            }
        }
        /* lights: rows for the shader's dot products, as merc2.vert sums
         * dir0 * n.x + dir1 * n.y + dir2 * n.z */
        C3D_FVec *lr = C3D_FVUnifWritePtr(GPU_VERTEX_SHADER, merc_u_lrow, 3);
        for (int j = 0; j < 3; ++j) {
            lr[j].x = req.lights[0][j]; lr[j].y = req.lights[1][j];
            lr[j].z = req.lights[2][j]; lr[j].w = 0.f;
        }
        C3D_FVec *lc = C3D_FVUnifWritePtr(GPU_VERTEX_SHADER, merc_u_lcol, 3);
        for (int j = 0; j < 3; ++j) {
            lc[j].x = req.lights[3 + j][0]; lc[j].y = req.lights[3 + j][1];
            lc[j].z = req.lights[3 + j][2]; lc[j].w = req.lights[3 + j][3];
        }
        C3D_FVUnifSet(GPU_VERTEX_SHADER, merc_u_amb, req.lights[6][0], req.lights[6][1],
                      req.lights[6][2], req.lights[6][3]);
        const float st = 1.f / (float)(1u << m->st_shift);
        C3D_FVUnifSet(GPU_VERTEX_SHADER, merc_u_st, st, st, 0.f, 0.f);
        /* Merc2 clears the light fade (w1) for jak 1 ("a bunch of stuff
         * uses this"), so models never fade out by it on PC */
        const bool fade = false;
        const float fade_a = 1.f;

        const Bg3MercEffect *E = BG3_AT(L->file, Bg3MercEffect, m->effects);
        const Bg3MercDraw *D = BG3_AT(L->file, Bg3MercDraw, m->draws);
        merc_bind_verts(BG3_AT(L->file, u8, m->verts));
        bool any = false;
        const u32 had[4] = {merc_stats.tris, merc_stats.skipped_anim, merc_stats.skipped_eye, merc_stats.bad_bones};
        for (u32 e = 0; e < m->num_effects && e < req.effect_count && e < 64; ++e) {
            if (!(req.enable_mask & (1ull << e))) continue;  /* mercneric draws it */
            const Bg3MercEffect *ef = E + e;
            /* Merc2 draws the envmap pass only with a nonzero fade */
            const bool want_envmap = ef->has_envmap && req.fade[e] != 0u;
            s32 blerc_at = -1;
            const bool ignore_alpha = (req.ignore_alpha_mask >> e) & 1u;
            const bool blerc = (req.bit_flags & 4u) && ef->has_mod_draw;
            const bool upd = !blerc && (req.bit_flags & 1u) && ef->has_mod_draw;
            if (!blerc && !upd) {
                /* Merc2 draws all_draws unless the game updates vertices */
                for (u32 k = 0; k < ef->num_draws; ++k)
                    any |= merc_draw_one(L, m, D + ef->first_draw + k, &req, addr_by_slot,
                                         ignore_alpha, fade, fade_a);
                if (want_envmap) merc_queue_envmap(q, e, -1);
                continue;
            }
            /* blerc or update-verts: fixed draws from the model's vertices ... */
            const u32 fix0 = ef->first_draw + ef->num_draws;
            Bg3MercVertex *vb = merc_blerc_vb[merc_blerc_frame & 1u];
            if (blerc_used + ef->mod_num_verts > MERC_BLERC_VERTS) {
                merc_stats.blerc_overflow++;
                for (u32 k = 0; k < ef->num_draws; ++k)
                    any |= merc_draw_one(L, m, D + ef->first_draw + k, &req, addr_by_slot,
                                         ignore_alpha, fade, fade_a);
                if (want_envmap) merc_queue_envmap(q, e, -1);
                continue;
            }
            for (u32 k = 0; k < ef->num_fix_draws; ++k)
                any |= merc_draw_one(L, m, D + fix0 + k, &req, addr_by_slot, ignore_alpha, fade,
                                     fade_a);
            /* ... mod draws from this frame's copy of the mod vertices, with
             * the game's blerc weights applied, or as the game left them in
             * its own merc data (texture scroll, ripple) */
            Bg3MercVertex *region = vb + blerc_used;
            memcpy(region, BG3_AT(L->file, Bg3MercVertex, m->verts) + ef->mod_first_vert,
                   sizeof(Bg3MercVertex) * ef->mod_num_verts);
            if (blerc) {
                merc_note_face(L, ef, &req);
                bg3_merc_blerc(L->file, ef, req.blerc, region);
                merc_stats.blerc_effects++;
            } else if (bg3_merc_update_verts(L->file, m, ef, gk_ee_base, GK_EE_SIZE,
                                             req.effect_addr[e], region)) {
                merc_stats.vtx_update_bad++;  /* drawn with the model's own vertices */
            } else {
                merc_stats.vtx_update_effects++;
            }
            GSPGPU_FlushDataCache(region, sizeof(Bg3MercVertex) * ef->mod_num_verts);
            blerc_at = (s32)blerc_used;
            blerc_used += ef->mod_num_verts;
            merc_bind_verts(region);
            for (u32 k = 0; k < ef->num_mod_draws; ++k)
                any |= merc_draw_one(L, m, D + fix0 + ef->num_fix_draws + k, &req, addr_by_slot,
                                     ignore_alpha, fade, fade_a);
            merc_bind_verts(BG3_AT(L->file, u8, m->verts));
            if (want_envmap) merc_queue_envmap(q, e, blerc_at);
        }
        merc_stats.drawn_models += any;
        if (merc_first_sight(req.name, false))
            merc_log_model(&req, L, m, &clip, gs_merc_reqs[q].bucket, merc_stats.tris - had[0],
                           merc_stats.skipped_anim - had[1], merc_stats.skipped_eye - had[2],
                           merc_stats.bad_bones - had[3]);
        hero_drawn |= is_hero && any;
    }
    /* *math-camera* perspective (four quadwords, 208 bytes before camera-rot),
     * which the game copies into merc's low memory for the envmap math */
    float persp[4][4];
    if (merc_envmap_count && source_vs_span(c + 156u, 64)) {
        memcpy(persp, gk_ee_base + c + 156u, sizeof persp);
        if (persp[0][0] != 0.f && persp[1][1] != 0.f && persp[2][3] != 0.f)
            emerc_draw_queued(&clip, persp);
        else
            merc_stats.envmap_skipped += merc_envmap_count;
    }
part_done:
    if (hi < 255u) return;
    merc_stats.hero_req_frames += hero_req;
    if (hero_req) merc_stats.chain_hero = gs_last_chain;
    else merc_note_no_hero();
    merc_stats.hero_bits = (merc_stats.hero_bits << 1) | (hero_req ? 1u : 0u);
    merc_stats.hero_drawn_frames += hero_drawn;
    if (merc_stats.frames % 120u == 0u) {
        if (merc_no_hero_why[0] + merc_no_hero_why[1] + merc_no_hero_why[2])
            gk_logf("MERC frames without Jak so far: hidden=%lu outside the view=%lu IN VIEW=%lu",
                    (unsigned long)merc_no_hero_why[0], (unsigned long)merc_no_hero_why[1], (unsigned long)merc_no_hero_why[2]);
        gk_logf("MERC frames=%lu requests=%lu drawn=%lu batches=%lu tris=%lu missing=%lu (%s) bad=%lu "
                "anim=%lu eye=%lu envmap=%lu envmap_skipped=%lu blerc=%lu blerc_full=%lu "
                "vtx_update=%lu vtx_update_bad=%lu "
                "dropped=%lu common=%u empty_frames=%lu hero_requested=%lu hero_drawn=%lu "
                "bad_parse=%lu (%s) bad_bones=%lu hero_bits=%08lx submits=%lu chain_hero=%08lx "
                "chain_nohero=%08lx nohero_same_chain=%lu pcport_other=%lu",
                (unsigned long)merc_stats.frames, (unsigned long)merc_stats.requests,
                (unsigned long)merc_stats.drawn_models, (unsigned long)merc_stats.batches,
                (unsigned long)merc_stats.tris, (unsigned long)merc_stats.missing_model,
                merc_stats.last_missing, (unsigned long)merc_stats.bad_request,
                (unsigned long)merc_stats.skipped_anim, (unsigned long)merc_stats.skipped_eye,
                (unsigned long)merc_stats.envmap_effects, (unsigned long)merc_stats.envmap_skipped,
                (unsigned long)merc_stats.blerc_effects,
                (unsigned long)merc_stats.blerc_overflow, (unsigned long)merc_stats.vtx_update_effects,
                (unsigned long)merc_stats.vtx_update_bad,
                (unsigned long)merc_stats.dropped_requests, (unsigned)bg3_common.loaded,
                (unsigned long)merc_stats.empty_frames, (unsigned long)merc_stats.hero_req_frames,
                (unsigned long)merc_stats.hero_drawn_frames, (unsigned long)merc_stats.bad_parse,
                merc_stats.last_bad, (unsigned long)merc_stats.bad_bones,
                (unsigned long)merc_stats.hero_bits, (unsigned long)gs_chain_sends,
                (unsigned long)merc_stats.chain_hero, (unsigned long)merc_stats.chain_nohero,
                (unsigned long)merc_stats.nohero_frames_same_chain, (unsigned long)gs_pcport_other);
        if (merc_faces.right + merc_faces.wrong)
            gk_logf("MERC faces so far: right=%lu STRETCHED=%lu shape weights %.0f to %.0f",
                    (unsigned long)merc_faces.right, (unsigned long)merc_faces.wrong, merc_faces.lo, merc_faces.hi);
        u32 frames = merc_stats.frames;
        memset(&merc_stats, 0, sizeof merc_stats);
        merc_stats.frames = frames;
    }
}
#endif
