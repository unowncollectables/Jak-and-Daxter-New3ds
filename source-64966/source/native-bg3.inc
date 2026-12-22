/* 64966 general ground renderer (JAK_BG3).
 *
 * Draws a level's tfrag ground from sdmc:/jak3ds/bg3/<level>.bg3, built
 * from OpenGOAL's own extraction of that level (tools/bg3). One code path
 * for every level. Per frame it follows the game:
 *  - the game's tfrag detail rule (*tfrag-work* frag-dists) picks base,
 *    level0 or level1 geometry per visibility node;
 *  - the level's mood itimes blend the tfrag time-of-day palettes;
 *  - the view the port draws with culls the visibility nodes.
 * Placed scenery (tie) and grass and bushes (shrub) are drawn from their
 * world-space static draws at full detail. Swaying tie instances bend with
 * the game's own wind each frame (bg3_draw_wind). Not drawn yet, and
 * counted in the log: animated-slot textures, lowres trees and the shiny
 * second draw of envmapped tie. Included from main.c before sceneRenderNative.
 */
#if JAK_BG3
#include "bg3_runtime.h"
#include "bg3_ground_shbin.h"
#if JAK_BG3_ENVMAP
#include "bg3_etie_shbin.h"
#endif

enum { BG3_TEX_VIEWS = 4, BG3_MAX_TREES = 64 };

typedef struct {
    const Bg3Tree *t;
    u8 **seg_colors;        /* per segment: num_verts RGBA, PS2 scale */
    u8 *pal;                /* tod_colors RGBA, blended this frame */
    u8 *pal_drawn;          /* what seg_colors currently hold */
    bool colors_valid;
    int lod_owner;          /* tree whose nodes and choices this one uses */
    bool drawable;
} Bg3TreeRt;

typedef struct {
    u8 *file;
    size_t size;
    char name[32];
    C3D_Tex *tex;           /* num_textures * BG3_TEX_VIEWS */
    Bg3TreeRt tree[BG3_MAX_TREES];
    u32 num_trees;
    u8 *vis, *choice;       /* per node, sized for the largest tree */
    u32 max_nodes;
    bool loaded;
    /* tie wind trees (swaying scenery) */
    struct {
        const Bg3WindTree *t;
        u8 *colors, *pal, *pal_drawn;
        bool colors_valid;
        float *state;        /* 4 floats per wind index */
        u32 num_state;
    } wind[16];
    u32 num_wind;
    u32 wind_instances_drawn;
    /* stats since the last report */
    u32 frames, tris, calls, skipped_anim, skipped_lowres, skipped_envmap;
#if JAK_BG3_ENVMAP
    u32 envmap_trees;
#endif
} Bg3Level;

static Bg3Level bg3_level;
static shaderProgram_s bg3_program;
static DVLB_s *bg3_dvlb;
static int bg3_u_proj = -1, bg3_u_view, bg3_u_tex, bg3_u_clr;
#if JAK_FOG
static int bg3_u_fog_row = -1, bg3_u_fog_clamp = -1;
#endif
static bool bg3_ready;
#if JAK_BG3_ENVMAP
/* Tie3's envmap second draw (bg3_etie.v.pica). */
static shaderProgram_s bg3_etie_program;
static DVLB_s *bg3_etie_dvlb;
static int bg3_etie_u_proj = -1, bg3_etie_u_view, bg3_etie_u_cam, bg3_etie_u_camn, bg3_etie_u_env;
static bool bg3_etie_ready;
#endif

static void bg3_gfx_init(void)
{
    bg3_dvlb = DVLB_ParseFile((u32 *)bg3_ground_shbin, bg3_ground_shbin_size);
    if (!bg3_dvlb) return;
    shaderProgramInit(&bg3_program);
    shaderProgramSetVsh(&bg3_program, &bg3_dvlb->DVLE[0]);
    shaderInstance_s *vs = bg3_program.vertexShader;
    if (!vs) return;
    bg3_u_proj = shaderInstanceGetUniformLocation(vs, "projection");
    bg3_u_view = shaderInstanceGetUniformLocation(vs, "modelView");
    bg3_u_tex = shaderInstanceGetUniformLocation(vs, "texScale");
    bg3_u_clr = shaderInstanceGetUniformLocation(vs, "clrScale");
#if JAK_FOG
    bg3_u_fog_row = shaderInstanceGetUniformLocation(vs, "fogRow");
    bg3_u_fog_clamp = shaderInstanceGetUniformLocation(vs, "fogClamp");
#endif
    bg3_ready = bg3_u_proj >= 0 && bg3_u_view >= 0 && bg3_u_tex >= 0 && bg3_u_clr >= 0;
#if JAK_BG3_ENVMAP
    bg3_etie_dvlb = DVLB_ParseFile((u32 *)bg3_etie_shbin, bg3_etie_shbin_size);
    if (bg3_etie_dvlb) {
        shaderProgramInit(&bg3_etie_program);
        shaderProgramSetVsh(&bg3_etie_program, &bg3_etie_dvlb->DVLE[0]);
        shaderInstance_s *es = bg3_etie_program.vertexShader;
        if (es) {
            bg3_etie_u_proj = shaderInstanceGetUniformLocation(es, "projection");
            bg3_etie_u_view = shaderInstanceGetUniformLocation(es, "modelView");
            bg3_etie_u_cam = shaderInstanceGetUniformLocation(es, "cam");
            bg3_etie_u_camn = shaderInstanceGetUniformLocation(es, "camn");
            bg3_etie_u_env = shaderInstanceGetUniformLocation(es, "envColor");
            bg3_etie_ready = bg3_etie_u_proj >= 0 && bg3_etie_u_view >= 0 && bg3_etie_u_cam >= 0 &&
                             bg3_etie_u_camn >= 0 && bg3_etie_u_env >= 0;
        }
    }
    gk_logf("BG3 shader ready=%u envmap=%u", (unsigned)bg3_ready, (unsigned)bg3_etie_ready);
#else
    gk_logf("BG3 shader ready=%u", (unsigned)bg3_ready);
#endif
}

static void bg3_unload_level(Bg3Level *L)
{
    for (u32 i = 0; i < L->num_trees; ++i) {
        Bg3TreeRt *r = &L->tree[i];
        if (r->seg_colors) {
            for (u32 s = 0; s < r->t->num_segments; ++s) linearFree(r->seg_colors[s]);
            free(r->seg_colors);
        }
        free(r->pal);
        free(r->pal_drawn);
    }
    for (u32 i = 0; i < L->num_wind; ++i) {
        if (L->wind[i].colors) linearFree(L->wind[i].colors);
        free(L->wind[i].pal);
        free(L->wind[i].pal_drawn);
        free(L->wind[i].state);
    }
    free(L->tex);
    free(L->vis);
    free(L->choice);
    if (L->file) linearFree(L->file);
    memset(L, 0, sizeof *L);
}

/* A C3D_Tex over texture data that lives inside the loaded file. The file
 * owns the memory, so these are never passed to C3D_TexDelete. */
static void bg3_tex_view(C3D_Tex *t, const Bg3Texture *bt, u8 *data, u32 view)
{
    memset(t, 0, sizeof *t);
    t->data = data;
    t->fmt = GPU_RGBA8;
    t->size = (size_t)bt->w * bt->h * 4u;
    t->width = bt->w;
    t->height = bt->h;
    t->param = GPU_TEXTURE_MODE(GPU_TEX_2D);
    t->maxLevel = bt->levels;
    t->minLevel = 0;
    C3D_TexSetFilter(t, GPU_LINEAR, GPU_NEAREST);
    if (bt->levels) C3D_TexSetFilterMipmap(t, GPU_LINEAR);
    C3D_TexSetWrap(t, (view & 1u) ? GPU_CLAMP_TO_EDGE : GPU_REPEAT,
                      (view & 2u) ? GPU_CLAMP_TO_EDGE : GPU_REPEAT);
}

static bool bg3_same_nodes(const u8 *f, const Bg3Tree *a, const Bg3Tree *b)
{
    if (a->num_nodes != b->num_nodes) return false;
    return !memcmp(f + a->nodes, f + b->nodes, (size_t)a->num_nodes * sizeof(Bg3Node));
}

static void bg3_unload(void) { bg3_unload_level(&bg3_level); }

/* Loads sdmc:/jak3ds/bg3/<level>.bg3 into L, keeping reserve bytes of
 * linear memory free for everything that loads after it. */
static bool bg3_load_into(Bg3Level *L, const char *level, u32 reserve)
{
    if (L->loaded && !strcmp(L->name, level)) return true;
    bg3_unload_level(L);
    if (!bg3_ready) return false;
    char path[96];
    snprintf(path, sizeof path, "sdmc:/jak3ds/bg3/%s.bg3", level);
    FILE *f = fopen(path, "rb");
    if (!f) return false;
    long n = -1;
    if (!fseek(f, 0, SEEK_END)) n = ftell(f);
    if (n <= 0 || fseek(f, 0, SEEK_SET)) { fclose(f); return false; }
    /* Keep a reserve for everything that loads after the ground. */
    if (linearSpaceFree() < (u32)n + reserve) {
        fclose(f);
        gk_logf("BG3 %s skipped: %ld bytes would leave less than %lu KiB linear", level, n,
                (unsigned long)(reserve >> 10));
        return false;
    }
    L->file = linearMemAlign((size_t)n, 128);
    if (!L->file) { fclose(f); return false; }
    const bool read_ok = fread(L->file, 1, (size_t)n, f) == (size_t)n;
    fclose(f);
    L->size = (size_t)n;
    const char *why = read_ok ? bg3_validate(L->file, L->size) : "read failed";
    if (why || strcmp(bg3_header(L->file)->level, level)) {
        gk_logf("BG3 %s rejected: %s", level, why ? why : "level name differs");
        bg3_unload_level(L);
        return false;
    }
    const Bg3Header *h = bg3_header(L->file);
    if (h->num_trees > BG3_MAX_TREES) { bg3_unload_level(L); return false; }
    L->tex = calloc((size_t)h->num_textures * BG3_TEX_VIEWS, sizeof(C3D_Tex));
    if (h->num_textures && !L->tex) { bg3_unload_level(L); return false; }
    const Bg3Texture *bt = bg3_textures(L->file);
    for (u32 i = 0; i < h->num_textures; ++i)
        for (u32 v = 0; v < BG3_TEX_VIEWS; ++v)
            bg3_tex_view(&L->tex[i * BG3_TEX_VIEWS + v], bt + i, L->file + bt[i].data, v);
    const Bg3Tree *tr = bg3_trees(L->file);
    L->num_trees = h->num_trees;
    u32 color_bytes = 0;
    for (u32 i = 0; i < h->num_trees; ++i) {
        Bg3TreeRt *r = &L->tree[i];
        r->t = tr + i;
        if (tr[i].num_nodes > L->max_nodes) L->max_nodes = tr[i].num_nodes;
        r->seg_colors = calloc(tr[i].num_segments ? tr[i].num_segments : 1, sizeof(u8 *));
        r->pal = malloc(tr[i].tod_colors * 4u + 4u);
        r->pal_drawn = malloc(tr[i].tod_colors * 4u + 4u);
        if (!r->seg_colors || !r->pal || !r->pal_drawn) { bg3_unload_level(L); return false; }
        const Bg3Segment *sg = BG3_AT(L->file, Bg3Segment, tr[i].segments);
        for (u32 s = 0; s < tr[i].num_segments; ++s) {
            r->seg_colors[s] = linearAlloc(sg[s].num_verts * 4u);
            if (!r->seg_colors[s]) { bg3_unload_level(L); return false; }
            color_bytes += sg[s].num_verts * 4u;
        }
        /* Detail levels share the most detailed tree's nodes. If the node
           tables differ, that level is not used and level1 draws instead. */
        r->lod_owner = (int)i;
        r->drawable = true;
        if (tr[i].geo > 0) {
            r->drawable = false;
            for (u32 j = 0; j < i; ++j)
                if (tr[j].geo == 0 && tr[j].kind == tr[i].kind &&
                    bg3_same_nodes(L->file, tr + j, tr + i)) {
                    r->lod_owner = (int)j;
                    r->drawable = true;
                    break;
                }
        }
    }
    if (h->wind_table) {
        const Bg3WindSet *ws = BG3_AT(L->file, Bg3WindSet, h->wind_table);
        const Bg3WindTree *wt = BG3_AT(L->file, Bg3WindTree, ws->trees);
        for (u32 i = 0; i < ws->num_trees && i < 16u; ++i) {
            const Bg3WindTree *t = wt + i;
            const Bg3WindInstance *wi = BG3_AT(L->file, Bg3WindInstance, t->instances);
            u32 maxw = 0;
            for (u32 k = 0; k < t->num_instances; ++k) if (wi[k].wind_idx >= maxw) maxw = wi[k].wind_idx + 1u;
            L->wind[i].t = t;
            L->wind[i].colors = linearAlloc(t->num_verts * 4u);
            L->wind[i].pal = malloc(t->tod_colors * 4u + 4u);
            L->wind[i].pal_drawn = malloc(t->tod_colors * 4u + 4u);
            L->wind[i].num_state = maxw;
            L->wind[i].state = calloc(maxw ? 4u * maxw : 4u, sizeof(float));
            L->num_wind = i + 1u;
            if (!L->wind[i].colors || !L->wind[i].pal || !L->wind[i].pal_drawn || !L->wind[i].state) {
                bg3_unload_level(L);
                return false;
            }
        }
    }
    L->vis = malloc(L->max_nodes ? L->max_nodes : 1);
    L->choice = malloc((size_t)(L->max_nodes ? L->max_nodes : 1) * h->num_trees);
    if (!L->vis || !L->choice) { bg3_unload_level(L); return false; }
    snprintf(L->name, sizeof L->name, "%s", level);
    /* fread wrote the file through the CPU cache; the GPU reads vertices,
       indices and textures straight from it, so write it back first. */
    GSPGPU_FlushDataCache(L->file, (u32)L->size);
    L->loaded = true;
    unsigned unlinked = 0;
    for (u32 i = 0; i < L->num_trees; ++i) unlinked += !L->tree[i].drawable;
    gk_logf("BG3 %s loaded bytes=%lu textures=%lu trees=%lu colour_bytes=%lu unlinked_detail_trees=%u linear_free=%lu",
            level, (unsigned long)L->size, (unsigned long)h->num_textures,
            (unsigned long)h->num_trees, (unsigned long)color_bytes, unlinked,
            (unsigned long)linearSpaceFree());
    return true;
}

static bool bg3_load(const char *level) { return bg3_load_into(&bg3_level, level, 12u << 20); }

/* One draw's state, from OpenGOAL's DrawMode bits (common/dma/gs.h). */
static void bg3_apply_mode(u32 mode)
{
    const bool zwrite = mode & 1u;
    const bool ab = mode & (1u << 20);
    const u32 blend = (mode >> 24) & 7u;
    const bool at = mode & (1u << 18);
    const u32 atest = (mode >> 16) & 3u;
    const u32 aref = (mode >> 8) & 0xffu;
    /* OpenGOAL's setup_opengl_from_draw_mode (background_common.cpp), which
     * tfrag3, tie3, shrub and merc2 all use. The alpha channel keeps the
     * source alpha (ONE, ZERO) except in SRC_0_DST_DST, as there: later
     * draws that blend with destination alpha (envmap, ocean, sprites)
     * read it. */
    if (!ab || blend == 0 || blend == 6) /* off, or (S - S) * a + S = S */
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ZERO, GPU_ONE, GPU_ZERO);
    else if (blend == 1) /* SRC_DST_SRC_DST: (S - D) * As + D */
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_SRC_ALPHA, GPU_ONE_MINUS_SRC_ALPHA,
                       GPU_ONE, GPU_ZERO);
    else if (blend == 2) /* SRC_0_SRC_DST: S * As + D */
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_SRC_ALPHA, GPU_ONE, GPU_ONE, GPU_ZERO);
    else if (blend == 3) /* SRC_0_FIX_DST: S + D */
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ONE, GPU_ONE, GPU_ZERO);
    else if (blend == 4) { /* SRC_DST_FIX_DST: (S - D) * 0.5 + D, OpenGOAL's 0.5 constant */
        C3D_BlendingColor(0x80808080u);
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_CONSTANT_COLOR, GPU_CONSTANT_COLOR,
                       GPU_ONE, GPU_ZERO);
    } else if (blend == 5) /* ZERO_SRC_SRC_DST: D - S * As */
        C3D_AlphaBlend(GPU_BLEND_REVERSE_SUBTRACT, GPU_BLEND_REVERSE_SUBTRACT, GPU_SRC_ALPHA, GPU_ONE,
                       GPU_ONE, GPU_ZERO);
    else /* SRC_0_DST_DST: S * Ad + D, both channels */
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_DST_ALPHA, GPU_ONE, GPU_DST_ALPHA, GPU_ONE);
    C3D_DepthTest(true, GPU_GREATER, zwrite ? GPU_WRITE_ALL : GPU_WRITE_COLOR);
    if (at && atest == 2u) {
        /* PS2 alpha 0x80 is opaque; the combiner maps it to 255. */
        int ref = (int)aref * 2 - 1;
        C3D_AlphaTest(true, GPU_GREATER, ref < 0 ? 0 : ref > 255 ? 255 : ref);
    } else if (at && atest == 0u) {
        C3D_AlphaTest(true, GPU_NEVER, 0);
    } else {
        C3D_AlphaTest(false, GPU_ALWAYS, 0);
    }
}

/* Recompute a tree's palette and, only when it changed, its vertex colours.
 * Called after FrameBegin, so the previous frame's reads have finished. */
static void bg3_update_colors(Bg3TreeRt *r, const int32_t itimes[4][4])
{
    const Bg3Tree *t = r->t;
    if (!t->tod_colors) return;
    bg3_tod_blend(bg3_level.file + t->tod, t->tod_colors, itimes, r->pal);  /* trees: current level only */
    if (r->colors_valid && !memcmp(r->pal, r->pal_drawn, t->tod_colors * 4u)) return;
    const Bg3Segment *sg = BG3_AT(bg3_level.file, Bg3Segment, t->segments);
    for (u32 s = 0; s < t->num_segments; ++s) {
        bg3_expand_colors(bg3_level.file, sg + s, r->pal, r->seg_colors[s]);
        GSPGPU_FlushDataCache(r->seg_colors[s], sg[s].num_verts * 4u);
    }
    memcpy(r->pal_drawn, r->pal, t->tod_colors * 4u);
    r->colors_valid = true;
}

static void bg3_mtx_rows(const C3D_Mtx *m, float out[4][4])
{
    for (int i = 0; i < 4; ++i) {
        out[i][0] = m->r[i].x;
        out[i][1] = m->r[i].y;
        out[i][2] = m->r[i].z;
        out[i][3] = m->r[i].w;
    }
}

#if JAK_FOG
/* The game's fog, as OpenGOAL's renderers apply it: per vertex
 * D = -w + hvdf.w (w the game's own perspective w of the point),
 * fogginess = 255 - clamp(D, fog-min, fog-max), and the colour becomes
 * mix(colour, *fog-color*, fogginess / 255). The vertex shaders pass
 * fogginess / 255 as texture coordinate 1, which reads it back from a
 * ramp texture (value = coordinate) on unit 1; combiner stage 1 mixes. */
static C3D_Tex fog_ramp;
static bool fog_ramp_ready;
static struct {
    bool valid;
    float world_row[4];   /* D from a world position in meters */
    float cam_row[4];     /* D from a game camera-space point */
    float min, max;
    u32 color;            /* *fog-color* rgba */
} fog_now;

static void fog_ramp_init(void)
{
    if (fog_ramp_ready || !C3D_TexInit(&fog_ramp, 256, 8, GPU_L8)) return;
    /* 8x8 tiles, Morton order inside each: texel (x, y) of a tile is at
     * the interleave of x and y bits, x lowest. Value = x of the texel. */
    u8 *d = fog_ramp.data;
    for (u32 y = 0; y < 8; ++y)
        for (u32 x = 0; x < 256; ++x) {
            const u32 tx = x & 7u, ty = y & 7u;
            u32 m = 0;
            for (int b = 0; b < 3; ++b) m |= ((tx >> b) & 1u) << (2 * b) | ((ty >> b) & 1u) << (2 * b + 1);
            d[(x >> 3) * 64u + m] = (u8)x;
        }
    C3D_TexFlush(&fog_ramp);
    C3D_TexSetFilter(&fog_ramp, GPU_LINEAR, GPU_LINEAR);
    C3D_TexSetWrap(&fog_ramp, GPU_CLAMP_TO_EDGE, GPU_CLAMP_TO_EDGE);
    fog_ramp_ready = true;
}

/* This frame's fog from *math-camera* (camera-rot, trans, perspective,
 * hvdf-off, fog-min, fog-max) and *fog-color*, the values
 * add-pc-tfrag3-data sends OpenGOAL's renderers. */
static void fog_frame(void)
{
    fog_now.valid = false;
    fog_ramp_init();
    const u32 c = gk_sym_value("*math-camera*");
    if (!fog_ramp_ready || !source_vs_span(c + 124u, 8) || !source_vs_span(c + 156u, 64) ||
        !source_vs_span(c + 364u, 64) || !source_vs_span(c + 732u, 16) || !source_vs_span(c + 844u, 16))
        return;
    float persp[4][4], cr[4][4], hvdf[4], tr[4], fmax, fmin;
    memcpy(&fmax, gk_ee_base + c + 124u, 4);
    memcpy(&fmin, gk_ee_base + c + 128u, 4);
    memcpy(persp, gk_ee_base + c + 156u, sizeof persp);
    memcpy(cr, gk_ee_base + c + 364u, sizeof cr);
    memcpy(hvdf, gk_ee_base + c + 732u, sizeof hvdf);
    memcpy(tr, gk_ee_base + c + 844u, sizeof tr);
    if (!isfinite(fmin) || !isfinite(fmax) || !isfinite(persp[2][3])) return;
    /* background (tfrag3.vert): w = -pzw * z, z = camera-rot z of
     * (position - trans) in game units; D = pzw * z + hvdf.w */
    const float pzw = persp[2][3];
    fog_now.world_row[0] = pzw * cr[0][2] * 4096.f;
    fog_now.world_row[1] = pzw * cr[1][2] * 4096.f;
    fog_now.world_row[2] = pzw * cr[2][2] * 4096.f;
    fog_now.world_row[3] = -pzw * (cr[0][2] * tr[0] + cr[1][2] * tr[1] + cr[2][2] * tr[2]) + hvdf[3];
    /* merc (merc2.vert): transformed = perspective * (-p, -1), so
     * D = perspective's w row . (p, 1) + hvdf.w */
    fog_now.cam_row[0] = persp[0][3];
    fog_now.cam_row[1] = persp[1][3];
    fog_now.cam_row[2] = persp[2][3];
    fog_now.cam_row[3] = persp[3][3] + hvdf[3];
    fog_now.min = fmin;
    fog_now.max = fmax;
    fog_now.color = gk_sym_value("*fog-color*");
    fog_now.valid = bg3_u_fog_row >= 0 && bg3_u_fog_clamp >= 0;
}

/* Combiner stage 1: fog mixed over stage 0's colour, or a plain pass. */
static void fog_stage(bool on)
{
    C3D_TexEnv *e = C3D_GetTexEnv(1);
    C3D_TexEnvInit(e);
    if (!on || !fog_now.valid) return;
    C3D_TexBind(1, &fog_ramp);
    const u32 fc = fog_now.color;
    C3D_TexEnvColor(e, (fc & 0x00ffffffu) | 0xff000000u);
    C3D_TexEnvSrc(e, C3D_RGB, GPU_CONSTANT, GPU_PREVIOUS, GPU_TEXTURE1);
    C3D_TexEnvOpRgb(e, GPU_TEVOP_RGB_SRC_COLOR, GPU_TEVOP_RGB_SRC_COLOR, GPU_TEVOP_RGB_SRC_R);
    C3D_TexEnvFunc(e, C3D_RGB, GPU_INTERPOLATE);
    C3D_TexEnvSrc(e, C3D_Alpha, GPU_PREVIOUS, 0, 0);
    C3D_TexEnvFunc(e, C3D_Alpha, GPU_REPLACE);
}
#endif

/* Swaying scenery: each instance's matrix bent by the game's *wind-work*
 * this frame (bg3_wind_math, checked against OpenGOAL's Tie3), its groups
 * drawn with modelView = view * instance. Called inside bg3_draw with the
 * ground program, attributes and combiner already set. */
static void bg3_draw_wind(Bg3Level *L, const C3D_Mtx *view, const float planes[4][4],
                          const int32_t itimes[4][4])
{
    if (!L->num_wind) return;
    const u32 ww = gk_sym_value("*wind-work*");
    if (!ww || ww == GK_SYMTAB_OFF || ww < 0x10004u || ww - 4u > GK_EE_SIZE - sizeof(Bg3WindWork) ||
        (ww - 4u) % 16u)
        return;
    Bg3WindWork w;
    memcpy(&w, gk_ee_base + ww - 4u, sizeof w);
    for (u32 i = 0; i < L->num_wind; ++i) {
        const Bg3WindTree *t = L->wind[i].t;
        /* colours: palette entry per vertex, PS2 scale, as static tie */
        bg3_tod_blend(L->file + t->tod, t->tod_colors, itimes, L->wind[i].pal);
        if (!L->wind[i].colors_valid ||
            memcmp(L->wind[i].pal, L->wind[i].pal_drawn, t->tod_colors * 4u)) {
            const u16 *ci = BG3_AT(L->file, u16, t->color_index);
            for (u32 v = 0; v < t->num_verts; ++v)
                memcpy(L->wind[i].colors + 4u * v, L->wind[i].pal + 4u * ci[v], 4);
            GSPGPU_FlushDataCache(L->wind[i].colors, t->num_verts * 4u);
            memcpy(L->wind[i].pal_drawn, L->wind[i].pal, t->tod_colors * 4u);
            L->wind[i].colors_valid = true;
        }
        const float st = 1.f / (float)(1u << t->st_shift);
        C3D_FVUnifSet(GPU_VERTEX_SHADER, bg3_u_tex, st, st, 0.f, 0.f);
        C3D_BufInfo *bi = C3D_GetBufInfo();
        BufInfo_Init(bi);
        BufInfo_Add(bi, L->file + t->verts, sizeof(Bg3Vertex), 2, 0x10);
        BufInfo_Add(bi, L->wind[i].colors, 4, 1, 0x2);
        const Bg3WindDraw *d = BG3_AT(L->file, Bg3WindDraw, t->draws);
        const Bg3WindGroup *g = BG3_AT(L->file, Bg3WindGroup, t->groups);
        const Bg3WindInstance *wi = BG3_AT(L->file, Bg3WindInstance, t->instances);
        const Bg3Node *n = BG3_AT(L->file, Bg3Node, t->nodes);
        const u16 *ix = BG3_AT(L->file, u16, t->indices);
        /* every instance's wind state advances once a frame, drawn or not,
           as the game's own wind would */
        static float bent[1024][4][4];
        const u32 ninst = t->num_instances < 1024u ? t->num_instances : 1024u;
        for (u32 k = 0; k < ninst; ++k) {
            memcpy(bent[k], wi[k].m, sizeof bent[k]);
            if (wi[k].wind_idx < L->wind[i].num_state)
                bg3_wind_math(wi[k].wind_idx, L->wind[i].state, &w, wi[k].stiffness, bent[k]);
        }
        for (u32 k = 0; k < t->num_draws; ++k) {
            const u32 mode = d[k].mode;
            if (d[k].tex < 0) { L->skipped_anim++; continue; }
            const u32 vw = ((mode >> 5) & 1u) | (((mode >> 23) & 1u) << 1);
            C3D_TexBind(0, &L->tex[(u32)d[k].tex * BG3_TEX_VIEWS + vw]);
            bg3_apply_mode(mode);
            for (u32 j = 0; j < d[k].num_groups; ++j) {
                const Bg3WindGroup *gg = g + d[k].first_group + j;
                if (gg->instance >= ninst || !gg->num_indices) continue;
                if (gg->vis_idx != 0xffffu && !bg3_sphere_in_planes(n[gg->vis_idx].sphere, planes)) continue;
                const float (*m)[4] = bent[gg->instance];
                C3D_Mtx inst, mv;
                for (int r = 0; r < 4; ++r) {
                    inst.r[r].x = m[0][r]; inst.r[r].y = m[1][r];
                    inst.r[r].z = m[2][r]; inst.r[r].w = m[3][r];
                }
                Mtx_Multiply(&mv, view, &inst);
                C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, bg3_u_view, &mv);
#if JAK_FOG
                if (fog_now.valid) {  /* the fog row through this instance's matrix */
                    const float *w = fog_now.world_row;
                    float fr[4];
                    for (int c = 0; c < 3; ++c)
                        fr[c] = w[0] * m[c][0] + w[1] * m[c][1] + w[2] * m[c][2];
                    fr[3] = w[0] * m[3][0] + w[1] * m[3][1] + w[2] * m[3][2] + w[3];
                    C3D_FVUnifSet(GPU_VERTEX_SHADER, bg3_u_fog_row, fr[0], fr[1], fr[2], fr[3]);
                }
#endif
                cmdbufGuard();
                C3D_DrawElements(GPU_TRIANGLES, (int)gg->num_indices, C3D_UNSIGNED_SHORT,
                                 ix + gg->first_index);
                L->tris += gg->num_indices / 3u;
                L->calls++;
                L->wind_instances_drawn++;
            }
        }
    }
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, bg3_u_view, view);
#if JAK_FOG
    if (fog_now.valid)
        C3D_FVUnifSet(GPU_VERTEX_SHADER, bg3_u_fog_row, fog_now.world_row[0], fog_now.world_row[1],
                      fog_now.world_row[2], fog_now.world_row[3]);
#endif
}

/* Hand the stock renderer its state back after a BG3 or merc pass. */
static void bg3_restore_stock(const C3D_Mtx *proj, const C3D_Mtx *view, const C3D_AttrInfo *saved_attrs)
{
    *C3D_GetAttrInfo() = *saved_attrs;
    C3D_BindProgram(&program);
    /* Vertex uniforms are shared between programs: restore the stock ones. */
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uLoc_projection, proj);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uLoc_modelView, view);
    C3D_TexEnv *env = C3D_GetTexEnv(0);
    C3D_TexEnvInit(env);
    C3D_TexEnvSrc(env, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
    C3D_TexEnvFunc(env, C3D_Both, GPU_MODULATE);
    C3D_TexEnvInit(C3D_GetTexEnv(1));
#if JAK_FOG
    C3D_TexBind(1, NULL);
#endif
    source_original_rgb_active = false;
    source_lake_color_active = false;
    applied_state = 0xFFFFFFFFu;
    bound_tex_id = -2;
}

/* One tree's draws: the index runs whose groups belong to the detail level
 * this tree is (choice per node). env: a tie envmap second-draw tree, with
 * its Bg3EnvVertex buffer in place of the colours. */
static void bg3_draw_tree_runs(Bg3Level *L, Bg3TreeRt *r, const u8 *choice, bool env)
{
    const Bg3Tree *t = r->t;
    const Bg3Segment *sg = BG3_AT(L->file, Bg3Segment, t->segments);
    const Bg3Draw *d = BG3_AT(L->file, Bg3Draw, t->draws);
    const Bg3Group *g = BG3_AT(L->file, Bg3Group, t->groups);
    u32 bound_seg = 0xffffffffu;
    for (u32 k = 0; k < t->num_draws; ++k) {
        if (d[k].tex < 0) { L->skipped_anim++; continue; }
        /* Which index ranges of this draw belong to this detail level. */
        u32 at = d[k].first_index, run = 0, run_start = 0;
        bool any = false;
        for (u32 j = 0; j <= d[k].num_groups; ++j) {
            bool on = false;
            u32 len = 0;
            if (j < d[k].num_groups) {
                const Bg3Group *gg = g + d[k].first_group + j;
                len = gg->num_inds;
                on = gg->vis_idx == 0xffffu ? t->geo == 0
                                            : choice[gg->vis_idx] == t->geo;
            }
            if (on) {
                if (!run) run_start = at;
                run += len;
            } else if (run) {
                if (!any) {
                    if (bound_seg != d[k].segment) {
                        C3D_BufInfo *bi = C3D_GetBufInfo();
                        BufInfo_Init(bi);
                        BufInfo_Add(bi, L->file + sg[d[k].segment].verts, sizeof(Bg3Vertex), 2, 0x10);
                        if (env)
                            BufInfo_Add(bi, L->file + sg[d[k].segment].envmap,
                                        sizeof(Bg3EnvVertex), 2, 0x32);
                        else
                            BufInfo_Add(bi, r->seg_colors[d[k].segment], 4, 1, 0x2);
                        bound_seg = d[k].segment;
                    }
                    const u32 mode = d[k].mode;
                    const u32 vw = ((mode >> 5) & 1u) | (((mode >> 23) & 1u) << 1);
                    C3D_Tex *tx = &L->tex[(u32)d[k].tex * BG3_TEX_VIEWS + vw];
                    C3D_TexSetFilter(tx, (mode & (1u << 6)) ? GPU_LINEAR : GPU_NEAREST, GPU_NEAREST);
                    C3D_TexBind(0, tx);
                    bg3_apply_mode(mode);
                    any = true;
                }
                cmdbufGuard();
                const u16 *ix = BG3_AT(L->file, u16, sg[d[k].segment].indices);
                C3D_DrawElements(GPU_TRIANGLES, (int)run, C3D_UNSIGNED_SHORT, ix + run_start);
                L->tris += run / 3u;
                L->calls++;
                run = 0;
            }
            at += len;
        }
    }
}

#if JAK_BG3_ENVMAP
/* Tie3's envmap second draw for the trees of one kind: etie.vert's texture
 * coordinates from the camera-space point and normal (*math-camera*
 * camera-rot), colour = the prototype's tint * the game's envmap colour
 * (*time-of-day-context* current-sun env-color, / 128, * 2 for jak 1), as
 * pc-add-tie-envmap-info sends it. Returns whether it changed the program. */
static bool bg3_draw_envmap_second(Bg3Level *L, u8 kind, const C3D_Mtx *proj, const C3D_Mtx *view)
{
    bool any_tree = false;
    for (u32 i = 0; i < L->num_trees; ++i) any_tree |= L->tree[i].t->kind == kind && L->tree[i].drawable;
    if (!any_tree) return false;
    static u32 tod_t;
    if (!tod_t) tod_t = gk_type_offset("time-of-day-context");
    const u32 c = gk_sym_value("*math-camera*"), ctx = gk_sym_value("*time-of-day-context*");
    /* camera-rot at 364 (as merc reads it); env-color at layout 96 */
    if (!bg3_etie_ready || !tod_t || !source_vs_span(c + 364u, 64) || (c + 364u) % 16u ||
        !source_vs_span(ctx, 112u) || source_vs_word(ctx - 4) != tod_t) {
        for (u32 i = 0; i < L->num_trees; ++i) L->skipped_envmap += L->tree[i].t->kind == kind;
        return false;
    }
    float cr[4][4], envc[4];
    memcpy(cr, gk_ee_base + c + 364u, sizeof cr);
    memcpy(envc, gk_ee_base + ctx + 92u, sizeof envc);
    C3D_BindProgram(&bg3_etie_program);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, bg3_etie_u_proj, proj);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, bg3_etie_u_view, view);
    /* camera = c0 * x + c1 * y + c2 * z + c3, x in game units = meters * 4096 */
    C3D_FVec *cu = C3D_FVUnifWritePtr(GPU_VERTEX_SHADER, bg3_etie_u_cam, 3);
    C3D_FVec *nu = C3D_FVUnifWritePtr(GPU_VERTEX_SHADER, bg3_etie_u_camn, 3);
    for (int r = 0; r < 3; ++r) {
        cu[r].x = cr[0][r] * 4096.f; cu[r].y = cr[1][r] * 4096.f;
        cu[r].z = cr[2][r] * 4096.f; cu[r].w = cr[3][r];
        nu[r].x = cr[0][r]; nu[r].y = cr[1][r]; nu[r].z = cr[2][r]; nu[r].w = 0.f;
    }
    /* Tie3: env-color / 128 * 2; halved here, the combiner doubles back */
    C3D_FVUnifSet(GPU_VERTEX_SHADER, bg3_etie_u_env, envc[0] / 128.f, envc[1] / 128.f,
                  envc[2] / 128.f, envc[3] / 128.f);
    C3D_AttrInfo *ai = C3D_GetAttrInfo();
    AttrInfo_Init(ai);
    AttrInfo_AddLoader(ai, 0, GPU_FLOAT, 3);          /* position */
    AttrInfo_AddLoader(ai, 1, GPU_SHORT, 2);          /* st, unused */
    AttrInfo_AddLoader(ai, 2, GPU_SHORT, 4);          /* packed normal */
    AttrInfo_AddLoader(ai, 3, GPU_UNSIGNED_BYTE, 4);  /* tint */
    /* etie.frag: colour = vertex colour * texture */
    C3D_TexEnv *te = C3D_GetTexEnv(0);
    C3D_TexEnvInit(te);
    C3D_TexEnvSrc(te, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
    C3D_TexEnvFunc(te, C3D_Both, GPU_MODULATE);
    C3D_TexEnvScale(te, C3D_Both, GPU_TEVSCALE_2);
    C3D_TexEnvInit(C3D_GetTexEnv(1));
    bound_tex_id = -2;
    for (u32 i = 0; i < L->num_trees; ++i) {
        Bg3TreeRt *r = &L->tree[i];
        if (r->t->kind != kind || !r->drawable) continue;
        bg3_draw_tree_runs(L, r, L->choice + (size_t)r->lod_owner * L->max_nodes, true);
        L->envmap_trees++;
    }
    return true;
}
#endif

/* Draw the loaded level's ground. dists: *tfrag-work* frag-dists in game
 * units (game's own values); itimes: the level's mood itimes. */
static bool bg3_draw(const C3D_Mtx *proj, const C3D_Mtx *view, const float dists_game[4],
                     const int32_t itimes[4][4], const u8 *occlusion)
{
    Bg3Level *L = &bg3_level;
    if (!L->loaded || !bg3_ready) return false;
    C3D_Mtx clip;
    Mtx_Multiply(&clip, proj, view);
    float clip_rows[4][4], view_rows[4][4], planes[4][4], dists_m[4];
    bg3_mtx_rows(&clip, clip_rows);
    bg3_mtx_rows(view, view_rows);
    bg3_planes_from_clip(clip_rows, planes);
    for (int i = 0; i < 4; ++i) dists_m[i] = dists_game[i] / 4096.f;

    /* Per most-detailed tree: node visibility and detail choice. */
    for (u32 i = 0; i < L->num_trees; ++i) {
        Bg3TreeRt *r = &L->tree[i];
        if (r->t->geo != 0) continue;
        u8 *choice = L->choice + (size_t)i * L->max_nodes;
        bg3_cull_nodes_planes(L->file, r->t, planes, occlusion, L->vis);
        const Bg3Node *n = BG3_AT(L->file, Bg3Node, r->t->nodes);
        const bool tie = r->t->kind >= BG3_KIND_TIE_NORMAL; /* tie and shrub */
        for (u32 k = 0; k < r->t->num_nodes; ++k) {
            /* 3 = not visible. tfrag follows the game's detail rule; tie is
               drawn at its most detailed level until its own rule is in. */
            if (!L->vis[k]) choice[k] = 3u;
            else if (tie) choice[k] = 0u;
            else choice[k] = (u8)bg3_pick_geo(bg3_view_dist(view_rows[2], n[k].sphere),
                                              n[k].sphere[3] / 4096.f, dists_m);
        }
    }

    const C3D_AttrInfo saved_attrs = *C3D_GetAttrInfo();
    C3D_BindProgram(&bg3_program);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, bg3_u_proj, proj);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, bg3_u_view, view);
    C3D_FVUnifSet(GPU_VERTEX_SHADER, bg3_u_clr, 1.f / 255.f, 1.f / 255.f, 1.f / 255.f, 1.f / 255.f);
    C3D_AttrInfo *ai = C3D_GetAttrInfo();
    AttrInfo_Init(ai);
    AttrInfo_AddLoader(ai, 0, GPU_FLOAT, 3);
    AttrInfo_AddLoader(ai, 1, GPU_SHORT, 2);
    AttrInfo_AddLoader(ai, 2, GPU_UNSIGNED_BYTE, 4);
    /* texture x vertex colour; PS2 modulate doubles colour, and alpha twice
       more because both factors use 0x80 as one. */
    C3D_TexEnv *env = C3D_GetTexEnv(0);
    C3D_TexEnvInit(env);
    C3D_TexEnvSrc(env, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
    C3D_TexEnvFunc(env, C3D_Both, GPU_MODULATE);
    C3D_TexEnvScale(env, C3D_RGB, GPU_TEVSCALE_2);
    C3D_TexEnvScale(env, C3D_Alpha, GPU_TEVSCALE_4);
    C3D_TexEnvInit(C3D_GetTexEnv(1));
#if JAK_FOG
    /* tfrag3, tie3 and shrub apply fog to every draw */
    fog_frame();
    if (fog_now.valid) {
        C3D_FVUnifSet(GPU_VERTEX_SHADER, bg3_u_fog_row, fog_now.world_row[0], fog_now.world_row[1],
                      fog_now.world_row[2], fog_now.world_row[3]);
        C3D_FVUnifSet(GPU_VERTEX_SHADER, bg3_u_fog_clamp, fog_now.min, fog_now.max, -1.f / 255.f, 0.f);
    }
    fog_stage(true);
#endif

    static const u8 order[] = {BG3_KIND_NORMAL, BG3_KIND_DIRT, BG3_KIND_ICE, BG3_KIND_TIE_NORMAL,
                               BG3_KIND_SHRUB, BG3_KIND_TRANS, BG3_KIND_TIE_TRANS,
                               BG3_KIND_WATER, BG3_KIND_TIE_WATER};
    for (u32 pass = 0; pass < sizeof order; ++pass) {
        for (u32 i = 0; i < L->num_trees; ++i) {
            Bg3TreeRt *r = &L->tree[i];
            const Bg3Tree *t = r->t;
            if (t->kind != order[pass] || !r->drawable) continue;
            const u8 *choice = L->choice + (size_t)r->lod_owner * L->max_nodes;
            bg3_update_colors(r, itimes);
            const float st = 1.f / (float)(1u << t->st_shift);
            C3D_FVUnifSet(GPU_VERTEX_SHADER, bg3_u_tex, st, st, 0.f, 0.f);
            bg3_draw_tree_runs(L, r, choice, false);
        }
        if (order[pass] == BG3_KIND_TIE_NORMAL) bg3_draw_wind(L, view, planes, itimes);
        /* Tie3 draws each envmap category's second draw right after its
         * first draw; the first draws are in the tie passes above. */
        const u8 second = order[pass] == BG3_KIND_TIE_NORMAL ? BG3_KIND_TIE_ENVMAP_SECOND
                        : order[pass] == BG3_KIND_TIE_TRANS ? BG3_KIND_TIE_ENVMAP_SECOND_TRANS
                        : order[pass] == BG3_KIND_TIE_WATER ? BG3_KIND_TIE_ENVMAP_SECOND_WATER : 0;
#if JAK_BG3_ENVMAP
        if (second && bg3_draw_envmap_second(L, second, proj, view)) {
            /* back to the ground program and its state */
            C3D_BindProgram(&bg3_program);
            C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, bg3_u_proj, proj);
            C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, bg3_u_view, view);
            C3D_FVUnifSet(GPU_VERTEX_SHADER, bg3_u_clr, 1.f / 255.f, 1.f / 255.f, 1.f / 255.f, 1.f / 255.f);
            AttrInfo_Init(ai);
            AttrInfo_AddLoader(ai, 0, GPU_FLOAT, 3);
            AttrInfo_AddLoader(ai, 1, GPU_SHORT, 2);
            AttrInfo_AddLoader(ai, 2, GPU_UNSIGNED_BYTE, 4);
            C3D_TexEnvInit(env);
            C3D_TexEnvSrc(env, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
            C3D_TexEnvFunc(env, C3D_Both, GPU_MODULATE);
            C3D_TexEnvScale(env, C3D_RGB, GPU_TEVSCALE_2);
            C3D_TexEnvScale(env, C3D_Alpha, GPU_TEVSCALE_4);
            C3D_TexEnvInit(C3D_GetTexEnv(1));
#if JAK_FOG
            if (fog_now.valid) {
                C3D_FVUnifSet(GPU_VERTEX_SHADER, bg3_u_fog_row, fog_now.world_row[0], fog_now.world_row[1],
                              fog_now.world_row[2], fog_now.world_row[3]);
                C3D_FVUnifSet(GPU_VERTEX_SHADER, bg3_u_fog_clamp, fog_now.min, fog_now.max, -1.f / 255.f, 0.f);
            }
            fog_stage(true);
#endif
        }
#else
        if (second)
            for (u32 i = 0; i < L->num_trees; ++i)
                L->skipped_envmap += L->tree[i].t->kind == second;
#endif
    }
    for (u32 i = 0; i < L->num_trees; ++i) {
        const u8 k = L->tree[i].t->kind;
        if (k == BG3_KIND_LOWRES || k == BG3_KIND_LOWRES_TRANS) L->skipped_lowres++;
    }

    bg3_restore_stock(proj, view, &saved_attrs);
    (void)env;
    if (++L->frames == 120u) {
#if JAK_BG3_ENVMAP
        gk_logf("BG3 %s envmap_trees_drawn=%lu", L->name, (unsigned long)(L->envmap_trees / 120u));
        L->envmap_trees = 0;
#endif
        gk_logf("BG3 %s frames=120 tris_per_frame=%lu calls_per_frame=%lu anim_draws_skipped=%lu lowres_trees_skipped=%lu envmap_trees_skipped=%lu",
                L->name, (unsigned long)(L->tris / 120u), (unsigned long)(L->calls / 120u),
                (unsigned long)(L->skipped_anim / 120u), (unsigned long)(L->skipped_lowres / 120u),
                (unsigned long)(L->skipped_envmap / 120u));
        L->frames = L->tris = L->calls = L->skipped_anim = L->skipped_lowres = L->skipped_envmap = 0;
    }
    return true;
}
#endif
