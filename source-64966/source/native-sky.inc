/* The game's sky (JAK_SKY): the dome and clouds render-sky-tng draws, with
 * the sky textures make-sky-textures blends each frame.
 *
 * The draw tail runs the hook's sky step (render-sky-tng when the level has
 * a sky and its textures are made, otherwise the erase colour) and tells
 * gs_ps2.c which it chose. gs_ps2.c keeps every triangle of the sky-draw
 * bucket as the GS would get it (window position, S T Q, colour, state),
 * and draws the sky blends into its VRAM model, where the sky's 32x32 and
 * 64x64 textures live (TEX0 at *sky-base-block*).
 *
 * The GS draws those triangles in the PS2's 4:3 window. Here each vertex is
 * taken back to the direction it came from, with the game's own matrices:
 * render-sky-tri/quad put a vertex at x = cx * Q + hvdf.x, y = cy * Q +
 * hvdf.y with Q = 1 / (cw * hmge.w), where (cx, cy, cw) are the x, y and w
 * rows of math-camera camera-temp applied to a direction (the sky's points
 * have w = 0). cx and cy are (x - hvdf.x) / Q and (y - hvdf.y) / Q, and cw is
 * 1 / (Q * hmge.w): hmge.w is 1 / fog-slope, far from one and below zero, as
 * cw is in front of the camera. The inverse of those three rows gives the
 * point itself (tools/sky/check.sh). Through the port's camera, the
 * dome then fills the 3DS's wider view, and the texture coordinates keep
 * the game's own perspective. The guard band the game clips the sky to
 * (1024 pixels each side of the centre) is wider than the port's view, so
 * no part of the dome the port shows is missing.
 *
 * The sky is drawn before the world, with no depth test or write, as the
 * sky-draw bucket draws first on the PS2. Colours and blending follow the
 * GS (MODULATE, TCC, ALPHA_1) through the sprite renderer's helpers.
 * Included from main.c after native-sprite.inc. */
#if JAK_SKY
#if !JAK_SPRITE
#error "JAK_SKY needs JAK_SPRITE (it shares its texture cache and GS blending)"
#endif
#include "sky_shbin.h"

typedef struct { float p[4]; float t[2]; u8 c[4]; } SkyVtx;
static shaderProgram_s sky_program;
static DVLB_s *sky_dvlb;
static bool sky_ready;
static SkyVtx *sky_vb[2];
static u16 sky_src[GS_MAX_SKY_TRIS]; /* the gs_sky_tris entry of each built triangle */
static struct {
    u32 frames, dome, fill, tris, drawn, bad_vertex, behind, no_tex, blend_other, dropped, ops, ops_unsupported,
        no_camera, empty;
} sky_stats;

static void sky_gfx_init(void)
{
    sky_dvlb = DVLB_ParseFile((u32 *)sky_shbin, sky_shbin_size);
    if (!sky_dvlb) return;
    shaderProgramInit(&sky_program);
    shaderProgramSetVsh(&sky_program, &sky_dvlb->DVLE[0]);
    if (!sky_program.vertexShader) return;
    sky_vb[0] = linearAlloc(sizeof(SkyVtx) * 3u * GS_MAX_SKY_TRIS);
    sky_vb[1] = linearAlloc(sizeof(SkyVtx) * 3u * GS_MAX_SKY_TRIS);
    if (!sky_vb[0] || !sky_vb[1]) return;
    sky_ready = true;
    gk_logf("SKY shader ready=1");
}

/* math-camera: camera-temp (layout 576), hmge-scale (704), hvdf-off (736), trans (848); a
 * basic's fields sit 4 bytes before their layout offset. */
typedef struct { double inv[3][3]; float hvx, hvy, hw; } SkyCamera;
static bool sky_camera(SkyCamera *c)
{
    static u32 cam_t;
    if (!cam_t) cam_t = gk_type_offset("math-camera");
    const u32 cam = gk_sym_value("*math-camera*");
    if (!cam_t || !source_vs_span(cam, 860u) || source_vs_word(cam - 4u) != cam_t) return false;
    float v[4][4], hmge[4], hvdf[4], trans[4];
    memcpy(v, gk_ee_base + cam + 572u, sizeof v);
    memcpy(hmge, gk_ee_base + cam + 700u, sizeof hmge);
    memcpy(hvdf, gk_ee_base + cam + 732u, sizeof hvdf);
    memcpy(trans, gk_ee_base + cam + 844u, sizeof trans);
    /* rows x, y, w of camera-temp as a 3x3 matrix on (x, y, z) */
    const double m[3][3] = {{v[0][0], v[1][0], v[2][0]}, {v[0][1], v[1][1], v[2][1]}, {v[0][3], v[1][3], v[2][3]}};
    const double det = m[0][0] * (m[1][1] * m[2][2] - m[1][2] * m[2][1]) -
                       m[0][1] * (m[1][0] * m[2][2] - m[1][2] * m[2][0]) +
                       m[0][2] * (m[1][0] * m[2][1] - m[1][1] * m[2][0]);
    if (!isfinite(det) || fabs(det) < 1e-30) return false;
    const double id = 1.0 / det;
    c->inv[0][0] = (m[1][1] * m[2][2] - m[1][2] * m[2][1]) * id;
    c->inv[0][1] = (m[0][2] * m[2][1] - m[0][1] * m[2][2]) * id;
    c->inv[0][2] = (m[0][1] * m[1][2] - m[0][2] * m[1][1]) * id;
    c->inv[1][0] = (m[1][2] * m[2][0] - m[1][0] * m[2][2]) * id;
    c->inv[1][1] = (m[0][0] * m[2][2] - m[0][2] * m[2][0]) * id;
    c->inv[1][2] = (m[0][2] * m[1][0] - m[0][0] * m[1][2]) * id;
    c->inv[2][0] = (m[1][0] * m[2][1] - m[1][1] * m[2][0]) * id;
    c->inv[2][1] = (m[0][1] * m[2][0] - m[0][0] * m[2][1]) * id;
    c->inv[2][2] = (m[0][0] * m[1][1] - m[0][1] * m[1][0]) * id;
    if (!isfinite(hvdf[0]) || !isfinite(hvdf[1]) || !isfinite(trans[1])) return false;
    /* init-sky-regs: hvdf-off, with y 2049 above the ground plane and 2047
       below it */
    if (!isfinite(hmge[3]) || hmge[3] == 0.f) return false;
    c->hw = hmge[3];
    c->hvx = hvdf[0];
    c->hvy = trans[1] > 0.f ? 2049.f : 2047.f;
    return true;
}

/* A GS vertex of the sky back to its direction (game axes), with the
 * length its Q gives. The one-colour polygons below the horizon have no
 * texture and Q 0: their direction is all they need. */
static bool sky_unproject(const SkyCamera *c, const gs_sky_vert *v, bool tme, double out[3])
{
    const float q = tme || v->q != 0.f ? v->q : 1.f;
    if (!(q > 0.f) || !isfinite(q) || !isfinite(v->x) || !isfinite(v->y)) return false;
    const double iq = 1.0 / q, cw = iq / c->hw, cx = (v->x - c->hvx) * iq, cy = (v->y - c->hvy) * iq;
    for (int i = 0; i < 3; ++i) out[i] = c->inv[i][0] * cx + c->inv[i][1] * cy + c->inv[i][2] * cw;
    return isfinite(out[0]) && isfinite(out[1]) && isfinite(out[2]);
}

static void sky_texenv_untextured(void)
{
    /* the GS takes an untextured colour as it is, and 128 as alpha 1.0 */
    C3D_TexEnv *e = C3D_GetTexEnv(0);
    C3D_TexEnvInit(e);
    C3D_TexEnvSrc(e, C3D_Both, GPU_PRIMARY_COLOR, 0, 0);
    C3D_TexEnvFunc(e, C3D_Both, GPU_REPLACE);
    C3D_TexEnvScale(e, C3D_Alpha, GPU_TEVSCALE_2);
    C3D_TexEnvInit(C3D_GetTexEnv(1));
}

static void sky_restore(const C3D_Mtx *proj, const C3D_Mtx *view, const C3D_AttrInfo *saved)
{
    *C3D_GetAttrInfo() = *saved;
    C3D_BindProgram(&program);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uLoc_projection, proj);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uLoc_modelView, view);
    C3D_TexEnv *env = C3D_GetTexEnv(0);
    C3D_TexEnvInit(env);
    C3D_TexEnvSrc(env, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
    C3D_TexEnvFunc(env, C3D_Both, GPU_MODULATE);
    C3D_TexEnvInit(C3D_GetTexEnv(1));
    source_original_rgb_active = false;
    source_lake_color_active = false;
    applied_state = 0xFFFFFFFFu;
    bound_tex_id = -2;
    C3D_AlphaTest(false, GPU_ALWAYS, 0);
    C3D_DepthTest(true, GPU_GREATER, GPU_WRITE_ALL);
    C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ZERO, GPU_ONE, GPU_ZERO);
}

static void sky_log(void)
{
    if (sky_stats.frames % 120u != 1u) return;
    gk_logf("SKY frames=%lu dome=%lu fill=%lu tris=%lu drawn=%lu bad_vertex=%lu behind=%lu no_tex=%lu "
            "blend_other=%lu dropped=%lu blends=%lu blends_unsupported=%lu no_camera=%lu empty=%lu",
            (unsigned long)sky_stats.frames, (unsigned long)sky_stats.dome, (unsigned long)sky_stats.fill,
            (unsigned long)sky_stats.tris, (unsigned long)sky_stats.drawn, (unsigned long)sky_stats.bad_vertex,
            (unsigned long)sky_stats.behind, (unsigned long)sky_stats.no_tex, (unsigned long)sky_stats.blend_other,
            (unsigned long)sky_stats.dropped, (unsigned long)sky_stats.ops, (unsigned long)sky_stats.ops_unsupported,
            (unsigned long)sky_stats.no_camera, (unsigned long)sky_stats.empty);
}

/* Draw the sky the game chose for this frame. Returns true when it drew
 * (the port's own baked sky roofs then stay off). */
static bool sky_draw_frame(const C3D_Mtx *proj, const C3D_Mtx *view)
{
    if (!sky_ready) return false;
    uint32_t rgba = 0;
    const uint32_t mode = gs_sky_choice(&rgba);
    if (!mode) return false;
    sky_stats.frames++;
    sky_stats.ops += gs_sky_ops_run;
    sky_stats.ops_unsupported += gs_sky_ops_unsupported + gs_sky_ops_dropped;
    sky_stats.dropped += gs_sky_tri_dropped;
    SkyVtx *vb = sky_vb[sky_stats.frames & 1u];

    /* the port's camera without its position: the sky is at infinity */
    C3D_Mtx rot = *view, clip;
    for (unsigned i = 0; i < 3; ++i) rot.r[i].w = 0.f;
    Mtx_Multiply(&clip, proj, &rot);
    /* a depth between the near and far planes for every sky vertex: the
       clip z / w of a point 50 m straight ahead */
    float zmid = 0.f;
    for (int sgn = -1; sgn <= 1; sgn += 2) {
        const float d = 50.f * (float)sgn;
        const float zc = proj->r[2].z * d + proj->r[2].w, wc = proj->r[3].z * d + proj->r[3].w;
        if (wc > 0.f) zmid = zc / wc;
    }

    if (mode == 2u) {
        /* the hook's screen-gradient with four equal colours: a fill of
           the whole screen, (Cs - Cd) * As + Cd over the cleared target */
        sky_stats.fill++;
        static const float corner[4][2] = {{-1.f, -1.f}, {1.f, -1.f}, {-1.f, 1.f}, {1.f, 1.f}};
        static const int order[6] = {0, 1, 2, 1, 3, 2};
        for (int i = 0; i < 6; ++i) {
            SkyVtx *o = vb + i;
            o->p[0] = corner[order[i]][0]; o->p[1] = corner[order[i]][1]; o->p[2] = zmid; o->p[3] = 1.f;
            o->t[0] = o->t[1] = 0.f;
            o->c[0] = (u8)rgba; o->c[1] = (u8)(rgba >> 8); o->c[2] = (u8)(rgba >> 16); o->c[3] = (u8)(rgba >> 24);
        }
        GSPGPU_FlushDataCache(vb, sizeof(SkyVtx) * 6u);
    } else {
        sky_stats.dome++;
        sky_stats.tris += gs_sky_tri_count;
        if (!gs_sky_tri_count) { sky_stats.empty++; sky_log(); return false; }
    }
    SkyCamera cam = {{{0}}, 0.f, 0.f, 0.f};
    if (mode == 1u && !sky_camera(&cam)) { sky_stats.no_camera++; sky_log(); return false; }

    const C3D_AttrInfo saved_attrs = *C3D_GetAttrInfo();
    C3D_BindProgram(&sky_program);
    C3D_AttrInfo *ai = C3D_GetAttrInfo();
    AttrInfo_Init(ai);
    AttrInfo_AddLoader(ai, 0, GPU_FLOAT, 4);
    AttrInfo_AddLoader(ai, 1, GPU_FLOAT, 2);
    AttrInfo_AddLoader(ai, 2, GPU_UNSIGNED_BYTE, 4);
    C3D_BufInfo *bi = C3D_GetBufInfo();
    BufInfo_Init(bi);
    BufInfo_Add(bi, vb, sizeof(SkyVtx), 3, 0x210);
    C3D_CullFace(GPU_CULL_NONE);
    C3D_DepthTest(false, GPU_ALWAYS, GPU_WRITE_COLOR);
    C3D_AlphaTest(false, GPU_ALWAYS, 0);

    if (mode == 2u) {
        sky_texenv_untextured();
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_SRC_ALPHA, GPU_ONE_MINUS_SRC_ALPHA, GPU_ZERO, GPU_ONE);
        C3D_DrawArrays(GPU_TRIANGLES, 0, 6);
        sky_restore(proj, view, &saved_attrs);
        sky_log();
        return true;
    }

    /* build every triangle, then draw runs of the same state in order */
    u32 out = 0;
    for (u32 i = 0; i < gs_sky_tri_count; ++i) {
        const gs_sky_tri *t = &gs_sky_tris[i];
        double p[3][3];
        bool ok = true;
        double len = 0.0;
        for (int k = 0; k < 3 && ok; ++k) {
            ok = sky_unproject(&cam, &t->v[k], t->tme, p[k]);
            const double l = sqrt(p[k][0] * p[k][0] + p[k][1] * p[k][1] + p[k][2] * p[k][2]);
            if (l > len) len = l;
        }
        if (!ok || !(len > 0.0)) { sky_stats.bad_vertex++; continue; }
        /* one factor for the triangle: its farthest vertex 100 m out */
        const double scale = 100.0 / len;
        SkyVtx *o = vb + 3u * out;
        bool front = true;
        for (int k = 0; k < 3; ++k) {
            const float x = (float)(p[k][0] * scale), y = (float)(p[k][1] * scale), z = (float)(p[k][2] * scale);
            float c4[4];
            for (int r = 0; r < 4; ++r) c4[r] = clip.r[r].x * x + clip.r[r].y * y + clip.r[r].z * z;
            if (!(c4[3] > 0.f)) front = false;
            o[k].p[0] = c4[0]; o[k].p[1] = c4[1]; o[k].p[2] = zmid * c4[3]; o[k].p[3] = c4[3];
            const gs_sky_vert *v = &t->v[k];
            if (!t->tme) o[k].t[0] = o[k].t[1] = 0.f;
            else if (t->fst) {
                const float tw = (float)(1u << ((t->tex0 >> 26) & 0xF)), th = (float)(1u << ((t->tex0 >> 30) & 0xF));
                o[k].t[0] = ((float)v->u / 16.f) / tw;
                o[k].t[1] = ((float)v->v / 16.f) / th;
            } else {
                o[k].t[0] = v->s / v->q;
                o[k].t[1] = v->t / v->q;
            }
            o[k].c[0] = v->r; o[k].c[1] = v->g; o[k].c[2] = v->b; o[k].c[3] = v->a;
        }
        if (!front) { sky_stats.behind++; continue; }
        sky_src[out++] = (u16)i;
    }
    GSPGPU_FlushDataCache(vb, sizeof(SkyVtx) * 3u * (out ? out : 1u));

    /* draw the kept triangles in the game's order, in runs of one state */
    for (u32 first = 0; first < out;) {
        const gs_sky_tri *t = &gs_sky_tris[sky_src[first]];
        u32 n = 1;
        while (first + n < out) {
            const gs_sky_tri *u = &gs_sky_tris[sky_src[first + n]];
            if (u->tme != t->tme || u->abe != t->abe || u->tex0 != t->tex0 || u->alpha != t->alpha ||
                u->clamp != t->clamp || u->tex1 != t->tex1)
                break;
            n++;
        }
        bool draw = true;
        if (t->tme) {
            C3D_Tex *tx = (C3D_Tex *)sprite_texture(t->tex0);
            if (!tx) { sky_stats.no_tex += n; draw = false; }
            else {
                sprite_texenv((t->tex0 >> 34) & 1u);
                const bool linear = (t->tex1 >> 5) & 1u;
                C3D_TexSetFilter(tx, linear ? GPU_LINEAR : GPU_NEAREST, linear ? GPU_LINEAR : GPU_NEAREST);
                C3D_TexSetWrap(tx, (t->clamp & 3u) ? GPU_CLAMP_TO_EDGE : GPU_REPEAT,
                               ((t->clamp >> 2) & 3u) ? GPU_CLAMP_TO_EDGE : GPU_REPEAT);
                C3D_TexBind(0, tx);
            }
        } else
            sky_texenv_untextured();
        if (draw) {
            if (t->abe) { if (!sprite_blend(t->alpha)) sky_stats.blend_other++; }
            else C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ZERO, GPU_ONE, GPU_ZERO);
            C3D_DrawArrays(GPU_TRIANGLES, (int)(3u * first), (int)(3u * n));
            sky_stats.drawn += n;
        }
        first += n;
    }
    sky_restore(proj, view, &saved_attrs);
    sky_log();
    return true;
}
#endif
