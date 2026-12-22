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
 * Eye draws use the eye textures the game's own update-eyes draws, which
 * the port captures for Jak and Daxter. Face blend shapes: when the game
 * sends blerc weights (pc-blerc, from its own pc-merc-blend-shape), the
 * effect is drawn as Merc2 does: fixed draws from the model's vertices,
 * mod draws from a copy of the effect's mod vertices with OpenGOAL's blerc
 * applied (bg3_merc_blerc). Not drawn yet, and counted in the log: other
 * models' eyes, animated-slot textures, envmap second passes, vertex
 * updates the game makes in its merc data (update-verts: texture scroll and
 * ripple; those effects draw their base vertices) and fog.
 * Included from main.c after native-bg3.inc.
 */
#if JAK_MERC
#include "bg3_merc_shbin.h"

static Bg3Level bg3_common;           /* GAME.bg3 */
static bool merc_common_tried;
static shaderProgram_s merc_program;
static DVLB_s *merc_dvlb;
static int merc_u_clip = -1, merc_u_lrow, merc_u_lcol, merc_u_amb, merc_u_st, merc_u_bones;
static bool merc_ready;
/* Per-frame copies of blerc'd mod vertices; two, so the GPU can still read
 * the last frame's while this one is written. */
#define MERC_BLERC_VERTS 16384u
static Bg3MercVertex *merc_blerc_vb[2];
static u32 merc_blerc_frame;
static struct {
    u32 frames, requests, drawn_models, batches, tris, missing_model, bad_request,
        skipped_anim, skipped_eye, skipped_envmap, base_vtx_update, blerc_effects,
        blerc_overflow, dropped_requests;
    char last_missing[64];
} merc_stats;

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
    merc_ready = merc_u_clip >= 0 && merc_u_lrow >= 0 && merc_u_lcol >= 0 && merc_u_amb >= 0 &&
                 merc_u_st >= 0 && merc_u_bones >= 0;
    gk_logf("MERC shader ready=%u", (unsigned)merc_ready);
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

/* The model the game names: current level first, then GAME. */
static bool merc_find(const char *name, const Bg3Level **lev, const Bg3MercModel **model)
{
    const Bg3Level *ls[2] = {&bg3_level, &bg3_common};
    for (int i = 0; i < 2; ++i) {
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
static bool merc_upload_bones(const Bg3MercBatch *b, const u32 *addr_by_slot)
{
    C3D_FVec *u = C3D_FVUnifWritePtr(GPU_VERTEX_SHADER, merc_u_bones, (int)b->num_bones * 6);
    for (u32 j = 0; j < b->num_bones; ++j) {
        const u32 a = addr_by_slot[b->bone[j]];
        if (!a || !source_vs_span(a, 112)) return false;
        float m[7][4];
        memcpy(m, gk_ee_base + a, sizeof m);
        for (int r = 0; r < 3; ++r) {
            C3D_FVec *x = &u[j * 6 + r], *n = &u[j * 6 + 3 + r];
            x->x = m[0][r]; x->y = m[1][r]; x->z = m[2][r]; x->w = m[3][r];
            n->x = m[4][r]; n->y = m[5][r]; n->z = m[6][r]; n->w = 0.f;
        }
    }
    return true;
}

/* Merc2's texture combine: colour = vertex * texture * 2, alpha * 4
 * (vertex * texture * 2, then * 2). Decal draws take the texture alone.
 * When the game fades the model (light w1 set), alpha is the fade. */
static void merc_texenv(bool decal, bool fade, float fade_a)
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
    C3D_TexEnvInit(C3D_GetTexEnv(1));
}

/* Which captured eye texture a model's eye draw uses: the port's eye path
 * captures Jak's and Daxter's pair. Other models' eyes are not captured
 * yet and are counted as skipped. */
static int merc_eye_texture(const char *model, u32 right)
{
    if (!source_hero_eye_active) return -1;
    const int actor = !strcmp(model, "eichar-lod0") ? 0 : !strcmp(model, "sidekick-lod0") ? 1 : -1;
    return actor < 0 ? -1 : 2 * actor + (int)right;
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
        /* Eyes: the texture the game's own update-eyes draws, which the
         * port captures for Jak and Daxter (source-hero-eyes.inc).
         * eye_id = slot * 2 + right. */
        const int eye = merc_eye_texture(req->name, d->eye_id & 1u);
        if (eye < 0) { merc_stats.skipped_eye++; return false; }
        source_hero_eye_draws |= 1u << eye;  /* keep the game generating it */
        if (!(source_hero_eye_valid & (1u << eye))) { merc_stats.skipped_eye++; return false; }
        C3D_TexBind(0, &source_hero_eye_tex[eye]);
    } else {
        if (d->tex < 0) { merc_stats.skipped_anim++; return false; }
        C3D_TexBind(0, &L->tex[(u32)d->tex * BG3_TEX_VIEWS + vw]);
    }
    bound_tex_id = -1;
    bg3_apply_mode(mode);
    /* merc2.frag discards alpha < 0.128 unless the game marks the effect
     * ignore-alpha; DrawMode's own test is unused. */
    if (ignore_alpha) C3D_AlphaTest(false, GPU_ALWAYS, 0);
    else C3D_AlphaTest(true, GPU_GEQUAL, 33);
    merc_texenv(!(mode & (1u << 28)), fade, fade_a);
    bool any = false;
    for (u32 bb = 0; bb < d->num_batches; ++bb) {
        const Bg3MercBatch *b = B + d->first_batch + bb;
        if (!merc_upload_bones(b, addr_by_slot)) { merc_stats.bad_request++; continue; }
        cmdbufGuard();
        C3D_DrawElements(GPU_TRIANGLES, (int)b->num_indices, C3D_UNSIGNED_SHORT, ix + b->first_index);
        merc_stats.batches++;
        merc_stats.tris += b->num_indices / 3u;
        any = true;
    }
    return any;
}

/* Draw every merc request of the last submitted frame. */
static void merc_draw_frame(const C3D_Mtx *proj, const C3D_Mtx *view)
{
    if (!merc_ready) return;
    merc_prepare_frame();
    merc_stats.frames++;
    merc_stats.dropped_requests += gs_merc_req_dropped;
    gs_merc_req_dropped = 0;
    const u32 c = gk_sym_value("*math-camera*");
    float cr[4][4];
    C3D_Mtx clip;
    if (!gs_merc_req_count || !source_vs_span(c + 364u, 64) || (c + 364u) % 16u) return;
    memcpy(cr, gk_ee_base + c + 364u, sizeof cr);
    if (!merc_clip_matrix(proj, view, cr, &clip)) return;

    C3D_BindProgram(&merc_program);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, merc_u_clip, &clip);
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
    u32 blerc_used = 0;
    merc_blerc_frame++;
    for (u32 q = 0; q < gs_merc_req_count; ++q) {
        merc_stats.requests++;
        if (bg3_merc_parse(gk_ee_base, GK_EE_SIZE, gs_merc_reqs[q].data, gs_merc_reqs[q].qwc, &req)) {
            merc_stats.bad_request++;
            continue;
        }
        const Bg3Level *L;
        const Bg3MercModel *m;
        if (!merc_find(req.name, &L, &m)) {
            merc_stats.missing_model++;
            snprintf(merc_stats.last_missing, sizeof merc_stats.last_missing, "%.63s", req.name);
            continue;
        }
        memset(addr_by_slot, 0, sizeof addr_by_slot);
        for (u32 i = 0; i < req.num_mats; ++i) addr_by_slot[req.slot[i]] = req.mat_addr[i];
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
        u32 w1, w2;
        memcpy(&w1, &req.lights[1][3], 4);
        memcpy(&w2, &req.lights[2][3], 4);
        const bool fade = w1 != 0;
        const float fade_a = (float)w2 / 128.f;

        const Bg3MercEffect *E = BG3_AT(L->file, Bg3MercEffect, m->effects);
        const Bg3MercDraw *D = BG3_AT(L->file, Bg3MercDraw, m->draws);
        C3D_BufInfo *bi = C3D_GetBufInfo();
        BufInfo_Init(bi);
        BufInfo_Add(bi, L->file + m->verts, sizeof(Bg3MercVertex), 6, 0x543210);
        bool any = false;
        for (u32 e = 0; e < m->num_effects && e < req.effect_count && e < 64; ++e) {
            if (!(req.enable_mask & (1ull << e))) continue;  /* mercneric draws it */
            const Bg3MercEffect *ef = E + e;
            if (ef->has_envmap) merc_stats.skipped_envmap++;  /* base pass still drawn */
            const bool ignore_alpha = (req.ignore_alpha_mask >> e) & 1u;
            const bool blerc = (req.bit_flags & 4u) && ef->has_mod_draw;
            if (!blerc) {
                /* Merc2 draws all_draws unless the game updates vertices;
                 * update-verts (texture scroll, ripple) from the game's merc
                 * data is not read yet, so those draw their base vertices */
                if ((req.bit_flags & 1u) && ef->has_mod_draw) merc_stats.base_vtx_update++;
                for (u32 k = 0; k < ef->num_draws; ++k)
                    any |= merc_draw_one(L, m, D + ef->first_draw + k, &req, addr_by_slot,
                                         ignore_alpha, fade, fade_a);
                continue;
            }
            /* blerc: fixed draws from the model's vertices ... */
            const u32 fix0 = ef->first_draw + ef->num_draws;
            Bg3MercVertex *vb = merc_blerc_vb[merc_blerc_frame & 1u];
            if (blerc_used + ef->mod_num_verts > MERC_BLERC_VERTS) {
                merc_stats.blerc_overflow++;
                for (u32 k = 0; k < ef->num_draws; ++k)
                    any |= merc_draw_one(L, m, D + ef->first_draw + k, &req, addr_by_slot,
                                         ignore_alpha, fade, fade_a);
                continue;
            }
            for (u32 k = 0; k < ef->num_fix_draws; ++k)
                any |= merc_draw_one(L, m, D + fix0 + k, &req, addr_by_slot, ignore_alpha, fade,
                                     fade_a);
            /* ... mod draws from this frame's copy of the mod vertices with
             * the game's blerc weights applied */
            Bg3MercVertex *region = vb + blerc_used;
            memcpy(region, BG3_AT(L->file, Bg3MercVertex, m->verts) + ef->mod_first_vert,
                   sizeof(Bg3MercVertex) * ef->mod_num_verts);
            bg3_merc_blerc(L->file, ef, req.blerc, region);
            GSPGPU_FlushDataCache(region, sizeof(Bg3MercVertex) * ef->mod_num_verts);
            blerc_used += ef->mod_num_verts;
            merc_stats.blerc_effects++;
            BufInfo_Init(bi);
            BufInfo_Add(bi, region, sizeof(Bg3MercVertex), 6, 0x543210);
            for (u32 k = 0; k < ef->num_mod_draws; ++k)
                any |= merc_draw_one(L, m, D + fix0 + ef->num_fix_draws + k, &req, addr_by_slot,
                                     ignore_alpha, fade, fade_a);
            BufInfo_Init(bi);
            BufInfo_Add(bi, L->file + m->verts, sizeof(Bg3MercVertex), 6, 0x543210);
        }
        merc_stats.drawn_models += any;
    }
    if (merc_stats.frames % 120u == 0u) {
        gk_logf("MERC frames=%lu requests=%lu drawn=%lu batches=%lu tris=%lu missing=%lu (%s) bad=%lu "
                "anim=%lu eye=%lu envmap=%lu blerc=%lu blerc_full=%lu base_vtx_update=%lu "
                "dropped=%lu common=%u",
                (unsigned long)merc_stats.frames, (unsigned long)merc_stats.requests,
                (unsigned long)merc_stats.drawn_models, (unsigned long)merc_stats.batches,
                (unsigned long)merc_stats.tris, (unsigned long)merc_stats.missing_model,
                merc_stats.last_missing, (unsigned long)merc_stats.bad_request,
                (unsigned long)merc_stats.skipped_anim, (unsigned long)merc_stats.skipped_eye,
                (unsigned long)merc_stats.skipped_envmap, (unsigned long)merc_stats.blerc_effects,
                (unsigned long)merc_stats.blerc_overflow, (unsigned long)merc_stats.base_vtx_update,
                (unsigned long)merc_stats.dropped_requests, (unsigned)bg3_common.loaded);
        u32 frames = merc_stats.frames;
        memset(&merc_stats, 0, sizeof merc_stats);
        merc_stats.frames = frames;
    }
}
#endif
