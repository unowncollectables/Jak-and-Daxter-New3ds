/* The game's shadows (JAK_SHADOW): the shadow volumes the game's own
 * shadow-execute builds and its shadow VU1 program draws.
 *
 * The draw tail runs the hook's shadow-execute-all (OpenGOAL's mips2c
 * shadow-execute, JAK_MIPS2C_SHADOW). Its DMA fills the shadow bucket;
 * gs_ps2.c unpacks it into the VU1 model and, for each MSCAL there, runs
 * the game's shadow VU1 program (OpenGOAL's translation, built by
 * tools/mips2c-gk) on that memory. The program kicks triangle fans in PS2
 * screen space; tools/mips2c-gk/shadow_vu1_gk.cpp turns each vertex back
 * into the point it came from with the program's own matrix and constants,
 * and keeps whether the program marked the fan as a back face. Those points
 * are in the game's camera space, as merc's are: shadow-execute works on
 * vertices the characters' bone matrices (camera-rot included) placed, and
 * the program's matrix is *math-camera* perspective alone. They go to the
 * screen through merc_clip_matrix.
 *
 * On the PS2 the volumes count in the framebuffer's alpha and a last pass
 * darkens where the count is set. Here the count is the stencil buffer:
 * front faces add one and back faces take one away where they are in
 * front of what is already drawn (the GS test, z greater or equal), with
 * no colour or depth written; then the screen is darkened where the stencil
 * is not zero, as shadow-dma-end's pass over the framebuffer does (see
 * shadow_dark). Drawn after the world's buckets and before the characters'
 * (pris and water), the shadow bucket's place.
 * Included from main.c after native-merc.inc (it uses the sprite
 * program, which takes world points and one clip matrix). */
#if JAK_SHADOW
#if !(JAK_SPRITE && JAK_MIPS2C && JAK_MIPS2C_SHADOW && JAK_MERC)
#error "JAK_SHADOW needs JAK_SPRITE, JAK_MIPS2C_SHADOW and JAK_MERC (the shadows are queued by draw-bones)"
#endif

typedef struct { float p[3][3]; uint32_t back; } gk_shadow_tri;
extern gk_shadow_tri gk_shadow_tris[];
extern uint32_t gk_shadow_tri_count, gk_shadow_tri_dropped, gk_shadow_bad_vertex, gk_shadow_kicks, gk_shadow_runs;
void gk_shadow_vu1_mscal(void *vu_mem, uint32_t imm);

#define SHADOW_MAX_TRIS 4096u
static SpriteVtx *shadow_vb[2];
static bool shadow_ready;
static struct { u32 frames, front, back, dropped, bad_vertex, kicks, drawn; } shadow_stats;

static void shadow_gfx_init(void)
{
    /* +6: the darkening quad */
    shadow_vb[0] = linearAlloc(sizeof(SpriteVtx) * (3u * SHADOW_MAX_TRIS + 6u));
    shadow_vb[1] = linearAlloc(sizeof(SpriteVtx) * (3u * SHADOW_MAX_TRIS + 6u));
    if (!shadow_vb[0] || !shadow_vb[1]) return;
    gs_set_shadow_hook(gk_shadow_vu1_mscal);
    shadow_ready = true;
    gk_logf("SHADOW ready=1");
}

/* One channel of shadow-dma-end's pass: the framebuffer textured onto
 * itself, MODULATE with colour c (128 = 1.0), blended (Cs - Cd) * As + Cd.
 * As is the framebuffer's alpha times 0x80, and that alpha is the count:
 * shadow-dma-init clears it to 0x60, and a front face, the one a shadowed
 * pixel is covered by (tools/mips2c-gk/shadow_frame_test.cpp), multiplies it
 * by 0x7f / 0x80 (*shadow-data* clrs), which makes it 0x5F where one volume
 * covers a pixel (each further one takes one more in 128, not kept apart
 * here). So a pixel keeps 1 - As + As * c of its colour; as 128 = 1.0, as c
 * is. */
#define SHADOW_AS 0x5Fu
static u8 shadow_dark(u32 c)
{
    const u32 v = ((128u - SHADOW_AS) * 128u + SHADOW_AS * c + 64u) / 128u;
    return (u8)(v > 255u ? 255u : v);
}

static void shadow_draw_frame(const C3D_Mtx *proj, const C3D_Mtx *view)
{
    if (!shadow_ready || !sprite_ready || !gs_shadow_mscals || !gk_shadow_tri_count) return;
    const u32 cam = gk_sym_value("*math-camera*");
    float cr[4][4];
    C3D_Mtx clip;
    if (!source_vs_span(cam + 364u, 64) || (cam + 364u) % 16u) return;
    memcpy(cr, gk_ee_base + cam + 364u, sizeof cr);
    if (!merc_clip_matrix(proj, view, cr, &clip)) return;
    shadow_stats.frames++;
    shadow_stats.dropped += gk_shadow_tri_dropped;
    shadow_stats.bad_vertex += gk_shadow_bad_vertex;
    shadow_stats.kicks += gk_shadow_kicks;
    SpriteVtx *vb = shadow_vb[shadow_stats.frames & 1u];
    /* front faces first, then back faces */
    const u32 n = gk_shadow_tri_count < SHADOW_MAX_TRIS ? gk_shadow_tri_count : SHADOW_MAX_TRIS;
    u32 nf = 0, nb = 0;
    for (int pass = 0; pass < 2; ++pass)
        for (u32 i = 0; i < n; ++i) {
            const gk_shadow_tri *t = &gk_shadow_tris[i];
            if ((int)t->back != pass) continue;
            SpriteVtx *o = vb + 3u * (nf + nb);
            for (int k = 0; k < 3; ++k) {
                memcpy(o[k].p, t->p[k], sizeof o[k].p);
                o[k].t[0] = o[k].t[1] = 0.f;
                o[k].c[0] = o[k].c[1] = o[k].c[2] = o[k].c[3] = 0;
            }
            if (pass) nb++; else nf++;
        }
    shadow_stats.front += nf;
    shadow_stats.back += nb;
    /* the darkening quad over the whole screen, at a depth between the
       near and far planes (it is drawn with no depth test) */
    float zmid = 0.f;
    for (int sgn = -1; sgn <= 1; sgn += 2) {
        const float d = 50.f * (float)sgn;
        const float zc = proj->r[2].z * d + proj->r[2].w, wc = proj->r[3].z * d + proj->r[3].w;
        if (wc > 0.f) zmid = zc / wc;
    }
    const u32 rgba = gs_shadow_rgba;
    SpriteVtx *q = vb + 3u * (nf + nb);
    static const float corner[6][2] = {{-1.f, -1.f}, {1.f, -1.f}, {-1.f, 1.f}, {1.f, -1.f}, {1.f, 1.f}, {-1.f, 1.f}};
    for (int i = 0; i < 6; ++i) {
        q[i].p[0] = corner[i][0]; q[i].p[1] = corner[i][1]; q[i].p[2] = zmid;
        q[i].t[0] = q[i].t[1] = 0.f;
        q[i].c[0] = shadow_dark(rgba & 0xFFu);
        q[i].c[1] = shadow_dark((rgba >> 8) & 0xFFu);
        q[i].c[2] = shadow_dark((rgba >> 16) & 0xFFu);
        q[i].c[3] = 0xFF;
    }
    GSPGPU_FlushDataCache(vb, sizeof(SpriteVtx) * (3u * (nf + nb) + 6u));

    const C3D_AttrInfo saved_attrs = *C3D_GetAttrInfo();
    C3D_BindProgram(&sprite_program);
    C3D_AttrInfo *ai = C3D_GetAttrInfo();
    AttrInfo_Init(ai);
    AttrInfo_AddLoader(ai, 0, GPU_FLOAT, 3);
    AttrInfo_AddLoader(ai, 1, GPU_FLOAT, 2);
    AttrInfo_AddLoader(ai, 2, GPU_UNSIGNED_BYTE, 4);
    C3D_BufInfo *bi = C3D_GetBufInfo();
    BufInfo_Init(bi);
    BufInfo_Add(bi, vb, sizeof(SpriteVtx), 3, 0x210);
    C3D_CullFace(GPU_CULL_NONE);
    C3D_AlphaTest(false, GPU_ALWAYS, 0);
    C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ZERO, GPU_ONE, GPU_ZERO);
    C3D_TexEnv *e = C3D_GetTexEnv(0);
    C3D_TexEnvInit(e);
    C3D_TexEnvSrc(e, C3D_Both, GPU_PRIMARY_COLOR, 0, 0);
    C3D_TexEnvFunc(e, C3D_Both, GPU_REPLACE);
    /* the GS takes 128 as 1.0 in MODULATE */
    C3D_TexEnvScale(e, C3D_RGB, GPU_TEVSCALE_2);
    C3D_TexEnvInit(C3D_GetTexEnv(1));

    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, sprite_u_clip, &clip);
    /* the volumes: stencil only, where they are in front of the scene */
    C3D_DepthTest(true, GPU_GEQUAL, 0);
    if (nf) {
        C3D_StencilTest(true, GPU_ALWAYS, 0, 0xFF, 0xFF);
        C3D_StencilOp(GPU_STENCIL_KEEP, GPU_STENCIL_KEEP, GPU_STENCIL_INCR_WRAP);
        C3D_DrawArrays(GPU_TRIANGLES, 0, (int)(3u * nf));
    }
    if (nb) {
        C3D_StencilTest(true, GPU_ALWAYS, 0, 0xFF, 0xFF);
        C3D_StencilOp(GPU_STENCIL_KEEP, GPU_STENCIL_KEEP, GPU_STENCIL_DECR_WRAP);
        C3D_DrawArrays(GPU_TRIANGLES, (int)(3u * nf), (int)(3u * nb));
    }
    /* the darkening: dst * shadow colour where the count is not zero */
    C3D_Mtx ident;
    Mtx_Identity(&ident);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, sprite_u_clip, &ident);
    C3D_DepthTest(false, GPU_ALWAYS, GPU_WRITE_COLOR);
    C3D_StencilTest(true, GPU_NOTEQUAL, 0, 0xFF, 0x00);
    C3D_StencilOp(GPU_STENCIL_KEEP, GPU_STENCIL_KEEP, GPU_STENCIL_KEEP);
    C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_DST_COLOR, GPU_ZERO, GPU_ZERO, GPU_ONE);
    C3D_DrawArrays(GPU_TRIANGLES, (int)(3u * (nf + nb)), 6);
    shadow_stats.drawn++;
    C3D_StencilTest(false, GPU_ALWAYS, 0, 0xFF, 0x00);

    /* back to the port's stock program and state */
    *C3D_GetAttrInfo() = saved_attrs;
    C3D_BindProgram(&program);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uLoc_projection, proj);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uLoc_modelView, view);
    e = C3D_GetTexEnv(0); /* again: citro3d sends it only after a fresh get */
    C3D_TexEnvInit(e);
    C3D_TexEnvSrc(e, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
    C3D_TexEnvFunc(e, C3D_Both, GPU_MODULATE);
    C3D_TexEnvInit(C3D_GetTexEnv(1));
    source_original_rgb_active = false;
    source_lake_color_active = false;
    applied_state = 0xFFFFFFFFu;
    bound_tex_id = -2;
    C3D_DepthTest(true, GPU_GREATER, GPU_WRITE_ALL);
    C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ZERO, GPU_ONE, GPU_ZERO);
    if (shadow_stats.frames % 120u == 1u) {
        /* where the volumes are on the port's screen (x, y each -1..1), next
           to MERC hero matrices' own range: run 6 could not say whether the
           Geyser Rock shadow was missing or below the picture. The far ends,
           under the ground, are the back faces' */
        float lo[2][2] = {{1e30f, 1e30f}, {1e30f, 1e30f}}, hi[2][2] = {{-1e30f, -1e30f}, {-1e30f, -1e30f}};
        for (u32 i = 0; i < n; ++i)
            for (int k = 0; k < 3; ++k) {
                const float *p = gk_shadow_tris[i].p[k];
                const int f = gk_shadow_tris[i].back != 0;
                const float w = clip.r[3].x * p[0] + clip.r[3].y * p[1] + clip.r[3].z * p[2] + clip.r[3].w;
                if (!(w > 0.f)) continue;
                for (int r = 0; r < 2; ++r) {
                    const float s = (clip.r[r].x * p[0] + clip.r[r].y * p[1] + clip.r[r].z * p[2] + clip.r[r].w) / w;
                    lo[f][r] = fminf(lo[f][r], s); hi[f][r] = fmaxf(hi[f][r], s);
                }
            }
        gk_logf("SHADOW screen front x %.2f..%.2f y %.2f..%.2f back x %.2f..%.2f y %.2f..%.2f", lo[0][0], hi[0][0],
                lo[0][1], hi[0][1], lo[1][0], hi[1][0], lo[1][1], hi[1][1]);
        gk_logf("SHADOW frames=%lu front=%lu back=%lu dropped=%lu bad_vertex=%lu kicks=%lu runs=%lu",
                (unsigned long)shadow_stats.frames, (unsigned long)shadow_stats.front,
                (unsigned long)shadow_stats.back, (unsigned long)shadow_stats.dropped,
                (unsigned long)shadow_stats.bad_vertex, (unsigned long)shadow_stats.kicks,
                (unsigned long)gk_shadow_runs);
    }
}
#endif
