/* The game's generic renderer for mercneric's output (JAK_GENERIC).
 *
 * The PC game sends some merc models to generic instead of merc: a dying
 * enemy's dissolve (death-timer) and models with a ripple that something
 * queries. The draw tail runs the game's own generic-init-buffers and
 * generic-merc-execute-all (OpenGOAL's mips2c mercneric, JAK_MIPS2C_GENERIC),
 * gs_ps2.c keeps each generic bucket fragment by fragment (header, adgifs,
 * camera-space vertices), and this file draws them as the generic VU1
 * program and the GS would, following OpenGOAL's Generic2 as the model:
 *  - the GS state carries from adgif to adgif through a bucket, starting
 *    from generic-init-buf's (alpha test GEQUAL 0x26, z test, zbuf mask);
 *    an adgif changes texture (TEX0, only when it differs), filtering,
 *    clamping and blending, and the header's extra A+D quadwords set ALPHA
 *    and TEST (with Generic2's two ways of turning off z writes);
 *  - each adgif's vertices are one strip (a vertex whose s has bit 0 clear
 *    ends a triangle), so triangle k uses vertices k-2, k-1, k;
 *  - positions are in the game's camera space, the same space merc's bone
 *    matrices give, so the merc clip matrix maps them;
 *  - colours follow the GS's texture functions (MODULATE, DECAL, with and
 *    without TCC) in its 0x80 = 1 scale; fog (JAK_FOG) uses the bucket's
 *    own constants; blending follows the GIF tag's PRIM ABE and ALPHA_1.
 * Textures: the VRAM block an adgif names (TBP0) is looked up in the
 * frame's texture uploads (JAK_TEX_UPLOAD) as they stood at that fragment's
 * place in the chain, then in that texture-page; its texture's OpenGOAL id
 * finds the same texture in the level's BG3 file or GAME.bg3.
 * Fragments with a HUD projection (mat 3,3 non-zero; with JAK_SPRITE) are
 * projected as the GS would place them (bg3_generic_hud.v.pica) and drawn
 * on the top screen as the port maps HUD sprites, in front of the world.
 * A block no upload of the frame covers is found in the page the game's
 * *texture-page-dir* says holds a texture there (pages uploaded once at
 * load). Not drawn, and counted in the log: textures neither finds, a
 * block two loaded pages claim, and HUD fragments without JAK_SPRITE.
 * Included from main.c after native-merc.inc.
 */
#ifndef JAK_GENERIC
#define JAK_GENERIC 0
#endif
#if JAK_GENERIC
#if !JAK_MERC || !JAK_TEX_UPLOAD || !JAK_MIPS2C || !JAK_MIPS2C_GENERIC
#error JAK_GENERIC needs JAK_MERC, JAK_TEX_UPLOAD, JAK_MIPS2C and JAK_MIPS2C_GENERIC
#endif
#include "bg3_generic_shbin.h"
#if defined(JAK_SPRITE) && JAK_SPRITE
#define GEN_HUD 1
#else
#define GEN_HUD 0
#endif
#if GEN_HUD
#include "bg3_generic_hud_shbin.h"
#endif

typedef struct { float p[3]; u8 rgba[4]; s16 st[2]; } GenVtx; /* as gs_gen_vtx, s without ADC */
#define GEN_MAX_INDICES (GS_GEN_MAX_VERTS * 3u)
#define GEN_MAX_RUNS 1024u
static GenVtx *gen_vb[2];
static u16 *gen_ib[2];
static u32 gen_frame;
static shaderProgram_s gen_program;
static DVLB_s *gen_dvlb;
static int gen_u_clip = -1, gen_u_fog_row = -1, gen_u_fog_clamp = -1;
static bool gen_ready;
#if GEN_HUD
static shaderProgram_s gen_hud_program;
static DVLB_s *gen_hud_dvlb;
static int gen_hu_s = -1, gen_hu_w = -1, gen_hu_hvdf = -1, gen_hu_map = -1, gen_hu_pix = -1, gen_hu_fog = -1;
static bool gen_hud_ready;
#endif
static struct {
    u32 frames, frags, adgifs, tris, runs, hud_frags, hud_tris, no_tex, dir_pages, dir_ambiguous, bad_adgif, blend_unknown, test_unknown,
        tfx_unknown, captured_bad, dropped, incomplete;
} gen_stats;

typedef struct {
    u32 first, count, mode;
    const C3D_Tex *tex;
    u8 tcc, decal, fog, fix, gbucket, hud;
    u16 frag; /* for a HUD run: the fragment whose projection it uses */
} GenRun;
static GenRun gen_runs[GEN_MAX_RUNS];
static u32 gen_run_count;

static void generic_gfx_init(void)
{
    gen_vb[0] = linearAlloc(sizeof(GenVtx) * GS_GEN_MAX_VERTS);
    gen_vb[1] = linearAlloc(sizeof(GenVtx) * GS_GEN_MAX_VERTS);
    gen_ib[0] = linearAlloc(sizeof(u16) * GEN_MAX_INDICES);
    gen_ib[1] = linearAlloc(sizeof(u16) * GEN_MAX_INDICES);
    if (!gen_vb[0] || !gen_vb[1] || !gen_ib[0] || !gen_ib[1]) return;
    gen_dvlb = DVLB_ParseFile((u32 *)bg3_generic_shbin, bg3_generic_shbin_size);
    if (!gen_dvlb) return;
    shaderProgramInit(&gen_program);
    shaderProgramSetVsh(&gen_program, &gen_dvlb->DVLE[0]);
    shaderInstance_s *vs = gen_program.vertexShader;
    if (!vs) return;
    gen_u_clip = shaderInstanceGetUniformLocation(vs, "clip");
    gen_u_fog_row = shaderInstanceGetUniformLocation(vs, "fogRow");
    gen_u_fog_clamp = shaderInstanceGetUniformLocation(vs, "fogClamp");
    gen_ready = gen_u_clip >= 0 && gen_u_fog_row >= 0 && gen_u_fog_clamp >= 0;
#if GEN_HUD
    gen_hud_dvlb = DVLB_ParseFile((u32 *)bg3_generic_hud_shbin, bg3_generic_hud_shbin_size);
    if (gen_hud_dvlb) {
        shaderProgramInit(&gen_hud_program);
        shaderProgramSetVsh(&gen_hud_program, &gen_hud_dvlb->DVLE[0]);
        shaderInstance_s *hs = gen_hud_program.vertexShader;
        if (hs) {
            gen_hu_s = shaderInstanceGetUniformLocation(hs, "hudS");
            gen_hu_w = shaderInstanceGetUniformLocation(hs, "hudW");
            gen_hu_hvdf = shaderInstanceGetUniformLocation(hs, "hvdf");
            gen_hu_map = shaderInstanceGetUniformLocation(hs, "hmap");
            gen_hu_pix = shaderInstanceGetUniformLocation(hs, "pix");
            gen_hu_fog = shaderInstanceGetUniformLocation(hs, "fogClamp");
            gen_hud_ready = gen_hu_s >= 0 && gen_hu_w >= 0 && gen_hu_hvdf >= 0 && gen_hu_map >= 0 && gen_hu_pix >= 0 &&
                            gen_hu_fog >= 0;
        }
    }
    gk_logf("GENERIC shader ready=%u hud=%u", (unsigned)gen_ready, (unsigned)gen_hud_ready);
#else
    gk_logf("GENERIC shader ready=%u", (unsigned)gen_ready);
#endif
}

/* ---- textures ---------------------------------------------------- */

static gs_tex_up_rec gen_ups[64];
static u32 gen_ups_n;
static struct { u32 tbp, after; const C3D_Tex *tex; u8 view; } gen_tex_cache[32];
static u32 gen_tex_cache_n;

/* The texture-page whose upload put VRAM block tbp where it stands at
 * upload position `after` of the chain: the last upload before it that
 * covers the block; if none, the VRAM as the previous frame left it, which
 * the end of this frame's (same) list stands for. */
static u32 gen_page_for(u32 tbp, u32 after)
{
    const u32 byte = tbp * 256u;
    if (after > gen_ups_n) after = gen_ups_n;
    for (u32 k = after; k-- > 0;)
        if (gen_ups[k].lo <= byte && byte < gen_ups[k].hi) return gen_ups[k].page;
    for (u32 k = gen_ups_n; k-- > after;)
        if (gen_ups[k].lo <= byte && byte < gen_ups[k].hi) return gen_ups[k].page;
    return 0;
}

/* The BG3 texture with OpenGOAL id combo, as a view with the clamping. */
static const C3D_Tex *gen_bg3_tex(u32 combo, u32 view)
{
    const Bg3Level *ls[] = {BG3_GROUND_LEVELS, &bg3_common};
    for (u32 l = 0; l < sizeof ls / sizeof *ls; ++l) {
        const Bg3Level *L = ls[l];
        if (!L->loaded || !L->tex) continue;
        const Bg3Header *h = bg3_header(L->file);
        const Bg3Texture *bt = bg3_textures(L->file);
        for (u32 i = 0; i < h->num_textures; ++i)
            if (bt[i].combo_id == combo) return &L->tex[i * BG3_TEX_VIEWS + view];
    }
    return NULL;
}

/* texture-page (basic): id +8, length +12, texture pointers from +124;
 * texture (basic): dest[0] (mip 0's block) at +10. */
static bool gen_page_ok(u32 page, u32 page_t)
{
    return page && source_vs_span(page - 4u, 132) && source_vs_word(page - 4u) == page_t;
}

/* The index in `page` of the texture whose mip 0 sits at VRAM block tbp. */
static int gen_page_index(u32 page, u32 tex_t, u32 tbp)
{
    const u32 n = source_vs_word(page + 12u);
    if (n >= 4096u || !source_vs_span(page + 124u, 4u * n)) return -1;
    for (u32 idx = 0; idx < n; ++idx) {
        const u32 t = source_vs_word(page + 124u + 4u * idx);
        if (!t || !source_vs_span(t - 4u, 16) || source_vs_word(t - 4u) != tex_t) continue;
        u16 dest0;
        memcpy(&dest0, gk_ee_base + t + 10u, 2);
        if (dest0 == tbp) return (int)idx;
    }
    return -1;
}

/* A block that no upload of this frame covers was put there when its page
 * was loaded (pages the game uploads once, outside the frame's chain): the
 * game's *texture-page-dir* (length +0, 12-byte entries from +4, page at
 * entry +4) names every loaded page; the one page with a texture at tbp. */
/* What the directory gave, kept across frames (the walk reads every
 * loaded page) and checked again on use: still that type, still a
 * texture at tbp at that index. */
static struct { u32 tbp, page; int idx; } gen_dir_cache[64];
static u32 gen_dir_cache_next;

static u32 gen_dir_page(u32 tbp, u32 page_t, u32 tex_t, int *index)
{
    for (u32 i = 0; i < 64u; ++i) {
        const u32 pg = gen_dir_cache[i].page;
        if (pg && gen_dir_cache[i].tbp == tbp && gen_page_ok(pg, page_t)) {
            const u32 n = source_vs_word(pg + 12u);
            const int ix = gen_dir_cache[i].idx;
            if ((u32)ix < n && source_vs_span(pg + 124u + 4u * (u32)ix, 4)) {
                const u32 t = source_vs_word(pg + 124u + 4u * (u32)ix);
                u16 dest0 = 0;
                if (t && source_vs_span(t - 4u, 16) && source_vs_word(t - 4u) == tex_t) memcpy(&dest0, gk_ee_base + t + 10u, 2);
                if (dest0 == tbp) { *index = ix; return pg; }
            }
            gen_dir_cache[i].page = 0;
        }
    }
    const u32 dir = gk_sym_value("*texture-page-dir*");
    if (!dir || !source_vs_span(dir, 8)) return 0;
    const u32 n = source_vs_word(dir);
    if (n > 2048u || !source_vs_span(dir + 4u, 12u * n)) return 0;
    u32 found = 0;
    for (u32 i = 0; i < n; ++i) {
        const u32 page = source_vs_word(dir + 4u + 12u * i + 4u);
        if (!gen_page_ok(page, page_t)) continue;
        const int idx = gen_page_index(page, tex_t, tbp);
        if (idx < 0) continue;
        if (found && found != page) { gen_stats.dir_ambiguous++; return 0; }
        found = page;
        *index = idx;
    }
    if (found) {
        const u32 k = gen_dir_cache_next++ % 64u;
        gen_dir_cache[k].tbp = tbp;
        gen_dir_cache[k].page = found;
        gen_dir_cache[k].idx = *index;
    }
    return found;
}

static const C3D_Tex *gen_texture(u32 tbp, u32 after, u32 view)
{
    for (u32 i = 0; i < gen_tex_cache_n; ++i)
        if (gen_tex_cache[i].tbp == tbp && gen_tex_cache[i].after == after && gen_tex_cache[i].view == view)
            return gen_tex_cache[i].tex;
    const C3D_Tex *found = NULL;
    static u32 page_t, tex_t;
    if (!page_t) { page_t = gk_type_offset("texture-page"); tex_t = gk_type_offset("texture"); }
    u32 page = gen_page_for(tbp, after);
    int idx = -1;
    if (page_t && tex_t) {
        if (gen_page_ok(page, page_t)) idx = gen_page_index(page, tex_t, tbp);
        else if (!page && (page = gen_dir_page(tbp, page_t, tex_t, &idx)) != 0) gen_stats.dir_pages++;
        if (idx >= 0) found = gen_bg3_tex((source_vs_word(page + 8u) << 16) | (u32)idx, view);
    }
    if (gen_tex_cache_n < sizeof gen_tex_cache / sizeof gen_tex_cache[0]) {
        gen_tex_cache[gen_tex_cache_n].tbp = tbp;
        gen_tex_cache[gen_tex_cache_n].after = after;
        gen_tex_cache[gen_tex_cache_n].view = (u8)view;
        gen_tex_cache[gen_tex_cache_n].tex = found;
        gen_tex_cache_n++;
    }
    return found;
}

/* ---- GS state, adgif by adgif (Generic2's determine_draw_modes) ---- */

typedef struct {
    u32 mode;          /* OpenGOAL DrawMode bits, as bg3_apply_mode reads them */
    u64 tex0, alpha;
    u32 tbp;
    u8 tcc, decal, fog, clamp_s, clamp_t, fix, alpha_seen;
} GenGs;

static void gen_gs_reset(GenGs *g, bool zmsk)
{
    memset(g, 0, sizeof *g);
    g->mode = (1u << 18)           /* alpha test on */
            | (2u << 16)           /* GEQUAL */
            | (0x26u << 8)         /* aref */
            | (1u << 21)           /* afail FB_ONLY */
            | (1u << 19)           /* z test on */
            | (2u << 1)            /* GEQUAL */
            | (zmsk ? 0u : 1u)     /* z write */
            | (6u << 24);          /* SRC_SRC_SRC_SRC */
    g->tex0 = ~0ull;
    g->fog = 1;
}

static u64 gen_u64(const uint32_t *w) { return (u64)w[0] | ((u64)w[1] << 32); }

/* ALPHA_1 (A, B, C, D) as OpenGOAL's AlphaBlend, or -1. */
static int gen_blend_of(u64 alpha)
{
    const u32 a = alpha & 3u, b = (alpha >> 2) & 3u, c = (alpha >> 4) & 3u, d = (alpha >> 6) & 3u;
    if (a == 0 && b == 1 && c == 0 && d == 1) return 1; /* SRC_DST_SRC_DST */
    if (a == 0 && b == 2 && c == 0 && d == 1) return 2; /* SRC_0_SRC_DST */
    if (a == 2 && b == 0 && c == 0 && d == 1) return 5; /* ZERO_SRC_SRC_DST */
    if (a == 0 && b == 1 && c == 2 && d == 1) return 4; /* SRC_DST_FIX_DST */
    if (a == 0 && b == 0 && c == 0 && d == 0) return 6; /* SRC_SRC_SRC_SRC */
    if (a == 0 && b == 2 && c == 1 && d == 1) return 7; /* SRC_0_DST_DST */
    if (a == 0 && b == 2 && c == 2 && d == 1) return 3; /* SRC_0_FIX_DST */
    return -1;
}

static void gen_gs_alpha(GenGs *g, u64 alpha)
{
    if (g->alpha_seen && g->alpha == alpha) return;
    g->alpha_seen = 1;
    g->alpha = alpha;
    g->fix = (u8)(alpha >> 32);
    const int b = gen_blend_of(alpha);
    if (b < 0) { gen_stats.blend_unknown++; return; }
    g->mode = (g->mode & ~(7u << 24)) | ((u32)b << 24);
}

static void gen_gs_test(GenGs *g, u64 test)
{
    const u32 ate = test & 1u, atst = (test >> 1) & 7u, aref = (test >> 4) & 0xffu;
    const u32 afail = (test >> 12) & 3u, zte = (test >> 16) & 1u, ztst = (test >> 17) & 3u;
    u32 m = g->mode;
    m = ate ? (m | (1u << 18)) : (m & ~(1u << 18));
    if (ate) {
        u32 at;
        if (atst == 0u) at = 0u;        /* NEVER */
        else if (atst == 1u) at = 1u;   /* ALWAYS */
        else if (atst == 5u) at = 2u;   /* GEQUAL */
        else { at = 1u; gen_stats.test_unknown++; }
        m = (m & ~(3u << 16)) | (at << 16);
    }
    m = (m & ~(0xffu << 8)) | (aref << 8);
    m = (m & ~(3u << 21)) | (afail << 21);
    m = zte ? (m | (1u << 19)) : (m & ~(1u << 19));
    m = (m & ~(3u << 1)) | (ztst << 1);
    /* light-trail's way to stop z writes, and the other one */
    const u32 at_now = (m >> 16) & 3u, aref_now = (m >> 8) & 0xffu, afail_now = (m >> 21) & 3u;
    if ((afail_now == 1u && aref_now == 0x80u && at_now == 2u) || (at_now == 0u && afail_now == 1u)) {
        m = (m & ~(3u << 16)) | (1u << 16);
        m &= ~1u;
    }
    g->mode = m;
}

/* One adgif's GS settings. Returns false for one that is not an adgif. */
static bool gen_gs_adgif(GenGs *g, const gs_gen_frag *f, const gs_gen_adgif *ad)
{
    if ((ad->q[0][2] & 0xffu) != 0x06u || (ad->q[1][2] & 0xffu) != 0x14u || (ad->q[3][2] & 0xffu) != 0x08u)
        return false;
    /* the header's GIF tag: with PRE, its PRIM sets fog */
    const u32 tag_hi = f->header[4][1];
    if ((tag_hi >> 14) & 1u) g->fog = (u8)(((tag_hi >> 15) >> 5) & 1u);
    const u64 tex0 = gen_u64(ad->q[0]);
    if (tex0 != g->tex0) {
        g->tex0 = tex0;
        g->tbp = (u32)(tex0 & 0x3fffu);
        g->tcc = (u8)((tex0 >> 34) & 1u);
        const u32 tfx = (u32)((tex0 >> 35) & 3u);
        if (tfx != 0u && tfx != 1u) gen_stats.tfx_unknown++;
        g->decal = (u8)(tfx == 1u);
    }
    const u64 clamp = gen_u64(ad->q[3]);
    g->clamp_s = (u8)(clamp & 1u);
    g->clamp_t = (u8)((clamp >> 2) & 1u);
    bool have_alpha = false, have_test = false;
    u64 alpha = 0, test = 0;
    if ((ad->q[4][2] & 0xffu) == 0x42u) { alpha = gen_u64(ad->q[4]); have_alpha = true; }
    /* the header's two extra A+D quadwords */
    const u64 b0 = gen_u64(f->header[5]), b1 = gen_u64(&f->header[5][2]);
    const u64 b2 = gen_u64(f->header[6]), b3 = gen_u64(&f->header[6][2]);
    if ((u8)b1 == 0x42u) {
        alpha = b0; have_alpha = true;
        if ((u8)b3 == 0x47u) { test = b2; have_test = true; }
    } else {
        if ((u8)b1 == 0x47u) { test = b0; have_test = true; }
        if ((u8)b3 == 0x42u) { alpha = b2; have_alpha = true; }
        else if ((u8)b3 == 0x47u) { test = b2; have_test = true; }
    }
    if (have_alpha) gen_gs_alpha(g, alpha);
    if (have_test) gen_gs_test(g, test);
    return true;
}

/* Combiner stage 0 for the GS texture functions, PICA alpha 1 = GS 0x80:
 * MODULATE: rgb = Ct * Cv * 2, a = At * Av * 4 (TCC) or Av * 2;
 * DECAL: rgb = Ct, a = At * 2 (TCC) or Av * 2. */
static void gen_texenv(bool tcc, bool decal, bool fog)
{
    C3D_TexEnv *e = C3D_GetTexEnv(0);
    C3D_TexEnvInit(e);
    if (decal) {
        C3D_TexEnvSrc(e, C3D_RGB, GPU_TEXTURE0, 0, 0);
        C3D_TexEnvFunc(e, C3D_RGB, GPU_REPLACE);
    } else {
        C3D_TexEnvSrc(e, C3D_RGB, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
        C3D_TexEnvFunc(e, C3D_RGB, GPU_MODULATE);
        C3D_TexEnvScale(e, C3D_RGB, GPU_TEVSCALE_2);
    }
    if (tcc && !decal) {
        C3D_TexEnvSrc(e, C3D_Alpha, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
        C3D_TexEnvFunc(e, C3D_Alpha, GPU_MODULATE);
        C3D_TexEnvScale(e, C3D_Alpha, GPU_TEVSCALE_4);
    } else {
        C3D_TexEnvSrc(e, C3D_Alpha, tcc ? GPU_TEXTURE0 : GPU_PRIMARY_COLOR, 0, 0);
        C3D_TexEnvFunc(e, C3D_Alpha, GPU_REPLACE);
        C3D_TexEnvScale(e, C3D_Alpha, GPU_TEVSCALE_2);
    }
#if JAK_FOG
    fog_stage(fog);
#else
    (void)fog;
    C3D_TexEnvInit(C3D_GetTexEnv(1));
#endif
}

/* ---- the frame ----------------------------------------------------- */

static float gen_header_f(const gs_gen_frag *f, u32 i)
{
    float v;
    memcpy(&v, &f->header[i >> 2][i & 3u], 4);
    return v;
}

/* The runs built for this frame, and what drawing them needs. */
static C3D_Mtx gen_clip;
static GenVtx *gen_vb_now;
static u16 *gen_ib_now;
static float gen_m23[GS_GEN_MAX_BUCKETS], gen_m33[GS_GEN_MAX_BUCKETS];

/* The last submitted frame's generic fragments, as runs of triangles. */
static void generic_build_frame(const C3D_Mtx *proj, const C3D_Mtx *view)
{
    gen_run_count = 0;
    const u32 nf = gs_gen_frag_count;
    const u32 c = gk_sym_value("*math-camera*");
    float cr[4][4];
    if (nf && source_vs_span(c + 364u, 64) && (c + 364u) % 16u == 0u) {
        memcpy(cr, gk_ee_base + c + 364u, sizeof cr);
        if (merc_clip_matrix(proj, view, cr, &gen_clip)) {
            gen_ups_n = gs_frame_tex_uploads(gen_ups, sizeof gen_ups / sizeof gen_ups[0]);
            gen_tex_cache_n = 0;
            const u32 buf = gen_frame++ & 1u;
            GenVtx *vb = gen_vb_now = gen_vb[buf];
            u16 *ib = gen_ib_now = gen_ib[buf];
            /* vertices as captured, with s's ADC bit cleared */
            const u32 nv = gs_gen_vert_count;
            memcpy(vb, gs_gen_verts, nv * sizeof(GenVtx));
            for (u32 i = 0; i < nv; ++i) vb[i].st[0] = (s16)(vb[i].st[0] & ~1);
            /* per bucket: its GS state, and the first projection fragment's
             * m23 and m33 for fog */
            bool have_proj[GS_GEN_MAX_BUCKETS];
            memset(have_proj, 0, sizeof have_proj);
            GenGs gs_state;
            int state_bucket = -1;
            u32 ni = 0;
            for (u32 fi = 0; fi < nf; ++fi) {
                const gs_gen_frag *f = &gs_gen_frags[fi];
                const gs_gen_bucket *b = &gs_gen_buckets[f->gbucket];
                if ((int)f->gbucket != state_bucket) {
                    gen_gs_reset(&gs_state, b->zmsk);
                    state_bucket = f->gbucket;
                }
                const bool hud = gen_header_f(f, 15) != 0.f;
                if (!hud && !have_proj[f->gbucket]) {
                    gen_m23[f->gbucket] = gen_header_f(f, 11);
                    gen_m33[f->gbucket] = gen_header_f(f, 15);
                    have_proj[f->gbucket] = true;
                }
                if (hud) gen_stats.hud_frags++;
                else gen_stats.frags++;
#if GEN_HUD
                const bool draw_frag = !hud || gen_hud_ready;
#else
                const bool draw_frag = !hud;
#endif
                const bool ab = ((f->header[4][1] >> 14) & 1u) && ((f->header[4][1] >> 15 >> 6) & 1u);
                for (u32 ai = 0; ai < f->adgif_count; ++ai) {
                    const gs_gen_adgif *ad = &gs_gen_adgifs[f->adgif_first + ai];
                    if (!gen_gs_adgif(&gs_state, f, ad)) { gen_stats.bad_adgif++; continue; }
                    gen_stats.adgifs++;
                    if (!draw_frag) continue; /* state still carries on */
                    const u32 first = f->vtx_first + (ad->q[0][3] & 0xffffu) / 3u;
                    const u32 count = ad->q[1][3] & 0xfffu;
                    if (count < 3u) continue;
                    const u32 viewi = (gs_state.clamp_s ? 1u : 0u) | (gs_state.clamp_t ? 2u : 0u);
                    const C3D_Tex *tex = gen_texture(gs_state.tbp, f->tex_after, viewi);
                    if (!tex) { gen_stats.no_tex++; continue; }
                    const u32 mode = gs_state.mode | (ab ? (1u << 20) : 0u);
                    const u32 run_first = ni;
                    for (u32 k = first + 2u; k < first + count; ++k) {
                        if (gs_gen_verts[k].s & 1) continue; /* ADC set: no triangle */
                        if (ni + 3u > GEN_MAX_INDICES) break;
                        ib[ni++] = (u16)(k - 2u);
                        ib[ni++] = (u16)(k - 1u);
                        ib[ni++] = (u16)k;
                        if (hud) gen_stats.hud_tris++;
                        else gen_stats.tris++;
                    }
                    if (ni == run_first) continue;
                    GenRun *r = gen_run_count ? &gen_runs[gen_run_count - 1u] : NULL;
                    if (r && r->tex == tex && r->mode == mode && r->tcc == gs_state.tcc &&
                        r->decal == gs_state.decal && r->fog == gs_state.fog && r->fix == gs_state.fix &&
                        r->gbucket == f->gbucket && r->hud == hud &&
                        (!hud || !memcmp(gs_gen_frags[r->frag].header, f->header, 64)) &&
                        r->first + r->count == run_first) {
                        r->count += ni - run_first;
                    } else if (gen_run_count < GEN_MAX_RUNS) {
                        r = &gen_runs[gen_run_count++];
                        r->first = run_first;
                        r->count = ni - run_first;
                        r->mode = mode;
                        r->tex = tex;
                        r->tcc = gs_state.tcc;
                        r->decal = gs_state.decal;
                        r->fog = gs_state.fog;
                        r->fix = gs_state.fix;
                        r->gbucket = f->gbucket;
                        r->hud = hud;
                        r->frag = (u16)fi;
                    } else {
                        ni = run_first; /* no room for another run */
                    }
                }
            }
            if (gen_run_count) {
                GSPGPU_FlushDataCache(vb, nv * sizeof(GenVtx));
                GSPGPU_FlushDataCache(ib, ni * sizeof(u16));
            }
        }
    }
}

/* Draw the frame's generic fragments that are in buckets lo..hi: in two
 * parts with JAK_SHADOW, as merc_draw_frame. The first (lo 0) builds the
 * runs for both. */
static void generic_draw_frame(const C3D_Mtx *proj, const C3D_Mtx *view, u32 lo, u32 hi)
{
    if (!gen_ready) return;
    if (!lo) {
        gen_stats.frames++;
        gen_stats.captured_bad += gs_gen_bad;
        gen_stats.dropped += gs_gen_dropped;
        gen_stats.incomplete += gs_gen_incomplete;
        generic_build_frame(proj, view);
    }
    u32 in_part = 0;
    for (u32 ri = 0; ri < gen_run_count; ++ri) {
        const u32 bk = gs_gen_buckets[gen_runs[ri].gbucket].bucket;
        in_part += bk >= lo && bk <= hi;
    }
    if (in_part) {
        C3D_BindProgram(&gen_program);
        C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, gen_u_clip, &gen_clip);
        C3D_AttrInfo *ai = C3D_GetAttrInfo();
        AttrInfo_Init(ai);
        AttrInfo_AddLoader(ai, 0, GPU_FLOAT, 3);          /* position */
        AttrInfo_AddLoader(ai, 1, GPU_UNSIGNED_BYTE, 4);  /* rgba */
        AttrInfo_AddLoader(ai, 2, GPU_SHORT, 2);          /* st */
        C3D_BufInfo *bi = C3D_GetBufInfo();
        BufInfo_Init(bi);
        BufInfo_Add(bi, gen_vb_now, sizeof(GenVtx), 3, 0x210);
        C3D_CullFace(GPU_CULL_NONE);
#if JAK_FOG
        fog_frame();
#endif
        int fog_bucket = -1;
#if GEN_HUD
        bool hud_bound = false;
        int hud_frag = -1;
        float hox = 0.f, hoy = 0.f, hsx = 1.f, hsy = 1.f;
        {
            gs_screen_offset(&hox, &hoy);
            const gs_frame *gf = gs_last_frame();
            const float fw = gf && gf->frame_w ? (float)gf->frame_w : 512.f;
            const float fh = gf && gf->frame_h ? (float)gf->frame_h : 224.f;
            float hud_left, hud_width; /* the PS2 window's place on the screen */
            gk_hud_window(&hud_left, &hud_width);
            hsx = hud_width / fw;
            hox -= (hud_left - 40.f) / hsx;
            hsy = 240.f / fh;
        }
#endif
        for (u32 ri = 0; ri < gen_run_count; ++ri) {
            const GenRun *r = &gen_runs[ri];
            const u32 bk = gs_gen_buckets[r->gbucket].bucket;
            if (bk < lo || bk > hi) continue;
#if GEN_HUD
            if (r->hud != hud_bound) {
                hud_bound = r->hud;
                C3D_BindProgram(hud_bound ? &gen_hud_program : &gen_program);
                if (hud_bound) {
                    C3D_Mtx pixel;
                    Mtx_OrthoTilt(&pixel, 0.f, 400.f, 240.f, 0.f, 0.f, 1.f, true);
                    C3D_FVUnifMtxNx4(GPU_VERTEX_SHADER, gen_hu_pix, &pixel, 2);
                    C3D_FVUnifSet(GPU_VERTEX_SHADER, gen_hu_map, hox, hoy, hsx, hsy);
                } else {
                    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, gen_u_clip, &gen_clip);
                }
                hud_frag = -1;
                fog_bucket = -1;
            }
            if (r->hud) {
                if ((int)r->frag != hud_frag) {
                    const gs_gen_frag *hf = &gs_gen_frags[r->frag];
                    const gs_gen_bucket *b = &gs_gen_buckets[hf->gbucket];
                    C3D_FVUnifSet(GPU_VERTEX_SHADER, gen_hu_s, gen_header_f(hf, 0), gen_header_f(hf, 5),
                                  gen_header_f(hf, 10), gen_header_f(hf, 14));
                    C3D_FVUnifSet(GPU_VERTEX_SHADER, gen_hu_w, gen_header_f(hf, 11), gen_header_f(hf, 15),
                                  b->pfog0, 0.f);
                    C3D_FVUnifSet(GPU_VERTEX_SHADER, gen_hu_hvdf, b->hvdf[0], b->hvdf[1], b->hvdf[2], b->hvdf[3]);
                    C3D_FVUnifSet(GPU_VERTEX_SHADER, gen_hu_fog, b->fog_min, b->fog_max, -1.f / 255.f, 0.f);
                    hud_frag = r->frag;
                }
            } else
#endif
            if ((int)r->gbucket != fog_bucket) {
                const gs_gen_bucket *b = &gs_gen_buckets[r->gbucket];
                C3D_FVUnifSet(GPU_VERTEX_SHADER, gen_u_fog_row, 0.f, 0.f, gen_m23[r->gbucket],
                              gen_m33[r->gbucket] + b->hvdf[3]);
                C3D_FVUnifSet(GPU_VERTEX_SHADER, gen_u_fog_clamp, b->fog_min, b->fog_max,
                              -1.f / 255.f, 0.f);
                fog_bucket = r->gbucket;
            }
            bg3_apply_mode(r->mode);
            if (((r->mode >> 20) & 1u) && ((r->mode >> 24) & 7u) == 4u) {
                /* SRC_DST_FIX_DST with the ALPHA_1 FIX the game set */
                const u32 fx = r->fix >= 128u ? 255u : r->fix * 2u;
                C3D_BlendingColor(fx * 0x01010101u);
            }
            gen_texenv(r->tcc, r->decal, r->fog);
            C3D_TexBind(0, (C3D_Tex *)r->tex);
            C3D_DrawElements(GPU_TRIANGLES, (int)r->count, C3D_UNSIGNED_SHORT, gen_ib_now + r->first);
            gen_stats.runs++;
        }
    }
    if (hi == 255u && gen_stats.frames % 120u == 0u) {
        gk_logf("GENERIC frames=%lu frags=%lu adgifs=%lu tris=%lu runs=%lu hud=%lu hud_tris=%lu no_tex=%lu dir_pages=%lu dir_ambiguous=%lu "
                "bad_adgif=%lu blend?=%lu test?=%lu tfx?=%lu capture_bad=%lu dropped=%lu incomplete=%lu",
                (unsigned long)gen_stats.frames, (unsigned long)gen_stats.frags,
                (unsigned long)gen_stats.adgifs, (unsigned long)gen_stats.tris,
                (unsigned long)gen_stats.runs, (unsigned long)gen_stats.hud_frags, (unsigned long)gen_stats.hud_tris,
                (unsigned long)gen_stats.no_tex, (unsigned long)gen_stats.dir_pages,
                (unsigned long)gen_stats.dir_ambiguous, (unsigned long)gen_stats.bad_adgif,
                (unsigned long)gen_stats.blend_unknown, (unsigned long)gen_stats.test_unknown,
                (unsigned long)gen_stats.tfx_unknown, (unsigned long)gen_stats.captured_bad,
                (unsigned long)gen_stats.dropped, (unsigned long)gen_stats.incomplete);
        const u32 frames = gen_stats.frames;
        memset(&gen_stats, 0, sizeof gen_stats);
        gen_stats.frames = frames;
    }
}
#endif
