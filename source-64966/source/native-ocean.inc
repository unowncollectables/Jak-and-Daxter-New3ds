/* The game's ocean (JAK_OCEAN): what the game's own draw-ocean sends to
 * the two ocean buckets.
 *
 * The draw tail runs the hook's ocean step (update-ocean, then draw-ocean,
 * with OpenGOAL's mips2c ocean helpers, JAK_MIPS2C_OCEAN). Its DMA fills
 * bucket 4 (ocean-mid-and-far: the ocean texture, the far ocean, the mid
 * ocean) and bucket 63 (ocean-near: the texture again, the near ocean).
 * gs_ps2.c unpacks it into the VU1 model and calls ocean_vu1_hook for each
 * MSCAL there.
 *
 * The ocean texture (VIF1 OFFSET 0xc0): the game's ocean texture VU1
 * program, OpenGOAL's translation built by tools/mips2c-gk, runs on that
 * memory (ocean_tex_gk.cpp drives it). On its last call, the strips it
 * kicks go through gs_gif_kick into the GS model, which draws them into
 * the ocean's page in VRAM, as the GS would, with the envmap texture the
 * game's adgif set. Then the GS state reset-display-gs-state sets is put
 * back, where the PS2 game puts it back (the PC-port game left that call
 * out of draw-ocean-texture with OpenGOAL's mipmap passes).
 *
 * The mid ocean (bucket 4, OFFSET 0x76) and the near ocean (bucket 63,
 * OFFSET 0x10): the game's own VU1 programs, OpenGOAL's translations built
 * by tools/mips2c-gk, run on that memory (ocean_vu1_gk.cpp); the GIF
 * packets they kick go to the GS model too. The far ocean is GIF packets
 * from render-ocean-quad in the DMA itself.
 *
 * On screen, gs_ps2.c keeps every triangle the two buckets draw, as the
 * GS gets it: window position, Z, S T Q, colour and the GS state. Here
 * each vertex is taken back to the world point it came from, with the
 * game's own matrices: the ocean's vertices reach the GS as
 * x = cx / (cw * hmge.w) + hvdf.x (and y and z the same), where
 * (cx, cy, cz, cw) is math-camera camera-temp applied to the point (as
 * init-ocean-far-regs and draw-large-polygon-ocean do, and as the mid and
 * near programs must, since all of them depth-test against the same
 * Z buffer), so the three window coordinates give three linear equations
 * for the point. Through the port's camera, each triangle then draws with
 * the GS state it had: the texture (the ocean's page as the texture batch
 * before it left it, or the envmap from the VRAM model), MODULATE, TCC,
 * ALPHA_1 blending into colour, the source alpha written into the
 * framebuffer's alpha (which the near ocean's envmap pass then reads as
 * its blend factor), FRAME_1's write mask, TEST_1's depth test and
 * ZBUF_1's depth write. Bucket 4 draws right after the sky and before the
 * world, bucket 63 after the world and the characters, before the shadows
 * and the sprites, their places in the game's bucket order. A vertex past
 * the port's far plane (the far ocean runs to the horizon) keeps its
 * place on screen and gets the far plane's depth.
 *
 * Fog comes with JAK_FOG; the texture's mipmaps with JAK_OCEAN_MIPS
 * (without it level 0 alone is drawn). Not done yet, and counted in the
 * log: alpha above 1.0 in blending.
 * While the game's ocean draws, the port's baked Beach and Sandover sea
 * (the 64-frame archive) steps aside.
 * Included from main.c after native-shadow.inc. */
#ifndef JAK_OCEAN_MIPS
#define JAK_OCEAN_MIPS 0
#endif
#if JAK_OCEAN
#if !(JAK_SPRITE && JAK_TIME_OF_DAY && JAK_MIPS2C && JAK_MIPS2C_OCEAN)
#error "JAK_OCEAN needs JAK_SPRITE, JAK_TIME_OF_DAY and JAK_MIPS2C_OCEAN (the ocean's mips2c helpers)"
#endif

int gk_ocean_tex_mscal(void *vu_mem, uint32_t prog, uint32_t top);
uint32_t gk_ocean_tex_strip_gif(uint32_t strip, uint32_t (*out)[4]);
int gk_ocean_tex_grid_ok(void);
int gk_ocean_mid_mscal(void *vu_mem, uint32_t prog, uint32_t top);
int gk_ocean_near_mscal(void *vu_mem, uint32_t prog, uint32_t top);
extern uint32_t gk_ocean_vu1_kicks, gk_ocean_vu1_bad_kicks, gk_ocean_vu1_unknown_calls;
#include "sky_shbin.h"
#include "ocean_math.h"

static struct {
    u32 frames, tex_runs, tex_bad, tex_grid, mid_mscals, near_mscals, other_mscals;
    u32 tris, drawn, runs, bad_vertex, behind, no_camera, no_tex, snap_tex, blend_other, mask_other, test_other,
        tfx_other, fog, far_clamped;
} ocean_stats;

/* One MSCAL in an ocean bucket (called by gs_ps2.c in the chain walk). */
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
/* Ticks in the three ocean programs (texture, mid, near), for the frame
 * report; part of the chain walk's time. */
static u64 ocean_perf[3];
#endif
static int ocean_vu1_hook_run(int bucket, uint32_t ofst, void *vu_mem, uint32_t prog, uint32_t top);
static int ocean_vu1_hook(int bucket, uint32_t ofst, void *vu_mem, uint32_t prog, uint32_t top)
{
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
    const u64 t0 = svcGetSystemTick();
    const int r = ocean_vu1_hook_run(bucket, ofst, vu_mem, prog, top);
    ocean_perf[ofst == 0xC0u ? 0 : ofst == 0x76u ? 1 : 2] += svcGetSystemTick() - t0;
    return r;
#else
    return ocean_vu1_hook_run(bucket, ofst, vu_mem, prog, top);
#endif
}
static int ocean_vu1_hook_run(int bucket, uint32_t ofst, void *vu_mem, uint32_t prog, uint32_t top)
{
    if (ofst == 0xC0u) { /* the ocean texture program */
        const int r = gk_ocean_tex_mscal(vu_mem, prog, top);
        if (r < 0) ocean_stats.tex_bad++;
        if (prog == 4u) { /* DONE */
            if (r == 1) {
                static uint32_t pkt[199][4];
                gs_ocean_tex_begin();
                for (uint32_t s = 0; s < 32u; ++s) {
                    const uint32_t n = gk_ocean_tex_strip_gif(s, pkt);
                    if (!n) { ocean_stats.tex_grid++; break; }
                    gs_gif_kick((const uint32_t (*)[4])pkt, n);
                }
                gs_ocean_tex_end();
                ocean_stats.tex_runs++;
            }
            gs_display_reset();
        }
        return 1;
    }
    if (ofst == 0x76u && bucket == 4) {
        ocean_stats.mid_mscals++;
        return gk_ocean_mid_mscal(vu_mem, prog, top);
    }
    if (ofst == 0x10u && bucket == 63) {
        ocean_stats.near_mscals++;
        return gk_ocean_near_mscal(vu_mem, prog, top);
    }
    ocean_stats.other_mscals++;
    return 0;
}

typedef struct { float p[4]; float t[2]; u8 c[4]; float fog[2]; } OceanVtx;
#define OCEAN_MAX_TRIS GS_MAX_OCEAN_TRIS
static shaderProgram_s ocean_program;
static DVLB_s *ocean_dvlb;
static bool ocean_ready;
static OceanVtx *ocean_vb[2][2]; /* [frame parity][bucket 4, bucket 63] */
static u16 ocean_src[GS_MAX_OCEAN_TRIS]; /* the gs_ocean_tris entry of each built triangle */
static C3D_Tex ocean_snap_tex[2][4];
static bool ocean_snap_live[2][4];
static u32 ocean_snap_frame[2][4]; /* the frame each was last made in (0: never) */
static bool ocean_screen_drawn; /* this frame's bucket 4 drew: the baked sea steps aside */

static void ocean_gfx_init(void)
{
    gs_set_ocean_hook(ocean_vu1_hook);
    ocean_dvlb = DVLB_ParseFile((u32 *)sky_shbin, sky_shbin_size);
    if (!ocean_dvlb) return;
    shaderProgramInit(&ocean_program);
    shaderProgramSetVsh(&ocean_program, &ocean_dvlb->DVLE[0]);
    if (!ocean_program.vertexShader) return;
    for (int f = 0; f < 2; ++f)
        for (int b = 0; b < 2; ++b) {
            ocean_vb[f][b] = linearAlloc(sizeof(OceanVtx) * 3u * OCEAN_MAX_TRIS / 2u);
            if (!ocean_vb[f][b]) return;
        }
    ocean_ready = true;
    gk_logf("OCEAN hook ready=1 shader ready=1");
}

/* The game's camera: camera-temp (layout 576), hmge (704), inv-hmge (720),
 * hvdf-off (736); the unprojection itself is ocean_math.h's. */
static bool ocean_camera(OceanCamera *c)
{
    static u32 cam_t;
    if (!cam_t) cam_t = gk_type_offset("math-camera");
    const u32 cam = gk_sym_value("*math-camera*");
    if (!cam_t || !source_vs_span(cam, 760u) || source_vs_word(cam - 4u) != cam_t) return false;
    float v[4][4], hmge[4], ihmge[4], hvdf[4];
    memcpy(v, gk_ee_base + cam + 572u, sizeof v);
    memcpy(hmge, gk_ee_base + cam + 700u, sizeof hmge);
    memcpy(ihmge, gk_ee_base + cam + 716u, sizeof ihmge);
    memcpy(hvdf, gk_ee_base + cam + 732u, sizeof hvdf);
    return ocean_camera_from(c, v, hmge, ihmge, hvdf);
}

static bool ocean_unproject(const OceanCamera *c, const gs_ocean_vert *v, double out[3])
{
    return ocean_unproject_window(c, v->x / 16.0, v->y / 16.0, (double)(v->z >> 8) + 0.5, out);
}

#if JAK_OCEAN_MIPS
static int ocean_snap_levels[2][4];
/* OpenGOAL's make_texture_with_mipmaps for the ocean texture: level i
 * (w >> i by h >> i) samples level 0 bilinearly at each texel's centre,
 * which for i >= 1 falls exactly between four level-0 texels, at
 * (x * 2^i + 2^(i-1) - 1 .. + 1, the same for y), so it is their average;
 * and it scales alpha by max(0, 1 - 0.51 i), so the ocean fades out with
 * distance through texture filtering. The PICA's smallest level is 8x8;
 * OpenGOAL's three smaller ones (alpha already 0) are left out. */
static void ocean_mip_level(u8 *d, u32 w, u32 h, const uint32_t *px, u32 i)
{
    const u32 wi = w >> i, hi = h >> i, off = (1u << (i - 1u)) - 1u;
    float ai = 1.f - 0.51f * (float)i;
    if (ai < 0.f) ai = 0.f;
    for (u32 y = 0; y < hi; ++y)
        for (u32 x = 0; x < wi; ++x) {
            const u32 x0 = (x << i) + off, y0 = (y << i) + off;
            const u32 p[4] = {px[y0 * w + x0], px[y0 * w + x0 + 1], px[(y0 + 1) * w + x0],
                              px[(y0 + 1) * w + x0 + 1]};
            u32 sum[4] = {0, 0, 0, 0};
            for (u32 k = 0; k < 4u; ++k)
                for (u32 c = 0; c < 4u; ++c) sum[c] += (p[k] >> (8u * c)) & 0xFFu;
            const u32 at = 4u * (64u * ((y >> 3) * (wi >> 3) + (x >> 3)) + sprite_morton(x, y));
            const float a = (float)sum[3] * 0.25f * ai + 0.5f;
            d[at] = (u8)(a >= 255.f ? 255u : (u32)a);
            d[at + 1] = (u8)((sum[2] + 2u) >> 2);
            d[at + 2] = (u8)((sum[1] + 2u) >> 2);
            d[at + 3] = (u8)((sum[0] + 2u) >> 2);
        }
}
#endif

/* The ocean's page as texture batch `snap` left it, as a PICA texture. */
static C3D_Tex *ocean_snapshot_tex(int snap, u32 tbp_want)
{
    if (snap < 0 || snap >= 4) return NULL;
    u32 tbp = 0, w = 0, h = 0;
    const uint32_t *px = gs_ocean_snapshot((uint32_t)snap, &tbp, &w, &h);
    if (!px || tbp != tbp_want || w < 8u || h < 8u) return NULL;
    const unsigned par = ocean_stats.frames & 1u;
    C3D_Tex *t = &ocean_snap_tex[par][snap];
    if (ocean_snap_live[par][snap] && (t->width != w || t->height != h)) {
        C3D_TexDelete(t);
        ocean_snap_live[par][snap] = false;
    }
    if (!ocean_snap_live[par][snap]) {
#if JAK_OCEAN_MIPS
        if (!C3D_TexInitMipmap(t, (u16)w, (u16)h, GPU_RGBA8)) return NULL;
        ocean_snap_levels[par][snap] = t->maxLevel;
#else
        if (!C3D_TexInit(t, (u16)w, (u16)h, GPU_RGBA8)) return NULL;
#endif
        ocean_snap_live[par][snap] = true;
        ocean_snap_frame[par][snap] = 0;
    }
    if (ocean_snap_frame[par][snap] == ocean_stats.frames) return t; /* made already this frame */
    ocean_snap_frame[par][snap] = ocean_stats.frames;
    u8 *d = t->data;
    for (u32 y = 0; y < h; ++y)
        for (u32 x = 0; x < w; ++x) {
            const u32 v = px[y * w + x];
            const u32 at = 4u * (64u * ((y >> 3) * (w >> 3) + (x >> 3)) + sprite_morton(x, y));
            d[at] = (u8)(v >> 24); d[at + 1] = (u8)(v >> 16); d[at + 2] = (u8)(v >> 8); d[at + 3] = (u8)v;
        }
#if JAK_OCEAN_MIPS
    for (int i = 1; i <= ocean_snap_levels[par][snap]; ++i)
        ocean_mip_level(C3D_Tex2DGetImagePtr(t, i, NULL), w, h, px, (u32)i);
#endif
    C3D_TexFlush(t);
    ocean_stats.snap_tex++;
    return t;
}

/* ALPHA_1 (A - B) * C + D into colour; the framebuffer's alpha gets the
 * source alpha, as the GS writes it (it blends colour only). */
static bool ocean_blend(bool abe, u64 alpha)
{
    if (!abe) {
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ZERO, GPU_ONE, GPU_ZERO);
        return true;
    }
    const unsigned A = alpha & 3u, B = (alpha >> 2) & 3u, C = (alpha >> 4) & 3u, D = (alpha >> 6) & 3u;
    const unsigned fix = (unsigned)((alpha >> 32) & 0xFFu);
    if (C == 2u) C3D_BlendingColor((fix >= 128u ? 255u : fix * 2u) << 24);
    const GPU_BLENDFACTOR cf = C == 0u ? GPU_SRC_ALPHA : C == 1u ? GPU_DST_ALPHA : GPU_CONSTANT_ALPHA;
    const GPU_BLENDFACTOR cfi = C == 0u ? GPU_ONE_MINUS_SRC_ALPHA : C == 1u ? GPU_ONE_MINUS_DST_ALPHA
                                                                     : GPU_ONE_MINUS_CONSTANT_ALPHA;
    if (A == 0u && B == 1u && D == 1u)       /* (Cs - Cd) * C + Cd */
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, cf, cfi, GPU_ONE, GPU_ZERO);
    else if (A == 0u && B == 2u && D == 1u)  /* Cs * C + Cd */
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, cf, GPU_ONE, GPU_ONE, GPU_ZERO);
    else if (A == 0u && B == 2u && D == 2u)  /* Cs * C */
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, cf, GPU_ZERO, GPU_ONE, GPU_ZERO);
    else if (A == 2u && B == 0u && D == 1u)  /* Cd - Cs * C */
        C3D_AlphaBlend(GPU_BLEND_REVERSE_SUBTRACT, GPU_BLEND_ADD, cf, GPU_ONE, GPU_ONE, GPU_ZERO);
    else if (A == 1u && B == 2u && D == 0u)  /* Cd * C + Cs */
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, cf, GPU_ONE, GPU_ZERO);
    else if (A == 1u && B == 0u && D == 0u)  /* (Cd - Cs) * C + Cs */
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, cfi, cf, GPU_ONE, GPU_ZERO);
    else {
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_SRC_ALPHA, GPU_ONE_MINUS_SRC_ALPHA, GPU_ONE, GPU_ZERO);
        return false;
    }
    return true;
}

static void ocean_texenv(bool tme, unsigned tfx, bool tcc)
{
    C3D_TexEnv *e = C3D_GetTexEnv(0);
    C3D_TexEnvInit(e);
    if (!tme) {
        /* the GS takes an untextured colour as it is, and 128 as alpha 1.0 */
        C3D_TexEnvSrc(e, C3D_Both, GPU_PRIMARY_COLOR, 0, 0);
        C3D_TexEnvFunc(e, C3D_Both, GPU_REPLACE);
        C3D_TexEnvScale(e, C3D_Alpha, GPU_TEVSCALE_2);
    } else if (tfx == 1u) { /* DECAL: the texel's colour (and alpha with TCC) */
        C3D_TexEnvSrc(e, C3D_RGB, GPU_TEXTURE0, 0, 0);
        C3D_TexEnvFunc(e, C3D_RGB, GPU_REPLACE);
        if (tcc) { C3D_TexEnvSrc(e, C3D_Alpha, GPU_TEXTURE0, 0, 0); C3D_TexEnvFunc(e, C3D_Alpha, GPU_REPLACE); }
        else {
            C3D_TexEnvSrc(e, C3D_Alpha, GPU_PRIMARY_COLOR, 0, 0);
            C3D_TexEnvFunc(e, C3D_Alpha, GPU_REPLACE);
            C3D_TexEnvScale(e, C3D_Alpha, GPU_TEVSCALE_2);
        }
    } else {
        /* MODULATE (the ocean's): (vertex * texel) / 128 */
        C3D_TexEnvSrc(e, C3D_RGB, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
        C3D_TexEnvFunc(e, C3D_RGB, GPU_MODULATE);
        C3D_TexEnvScale(e, C3D_RGB, GPU_TEVSCALE_2);
        if (tcc) {
            C3D_TexEnvSrc(e, C3D_Alpha, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
            C3D_TexEnvFunc(e, C3D_Alpha, GPU_MODULATE);
        } else {
            C3D_TexEnvSrc(e, C3D_Alpha, GPU_PRIMARY_COLOR, 0, 0);
            C3D_TexEnvFunc(e, C3D_Alpha, GPU_REPLACE);
        }
        C3D_TexEnvScale(e, C3D_Alpha, GPU_TEVSCALE_2);
    }
    C3D_TexEnvInit(C3D_GetTexEnv(1));
}

/* Draw the kept triangles of one ocean bucket (4 or 63), in the game's
 * order. Returns how many were drawn. */
static u32 ocean_draw_bucket(const C3D_Mtx *proj, const C3D_Mtx *view, int bucket)
{
    if (!ocean_ready || !gs_ocean_tri_count) return 0;
    OceanCamera cam;
    if (!ocean_camera(&cam)) { ocean_stats.no_camera++; return 0; }
    OceanVtx *vb = ocean_vb[ocean_stats.frames & 1u][bucket == 63 ? 1 : 0];
    const u32 cap = OCEAN_MAX_TRIS / 2u;

    C3D_Mtx s, pv, clip;
    Mtx_Identity(&s);
    Mtx_Scale(&s, 1.f / 4096.f, 1.f / 4096.f, 1.f / 4096.f);
    Mtx_Multiply(&pv, proj, view);
    Mtx_Multiply(&clip, &pv, &s);
    /* the depth (clip z / w) just inside the far plane, and which way is
       farther: from a point 880 m ahead and one 1 m ahead */
    float zfar = 0.f, znear = 0.f;
    for (int sgn = -1; sgn <= 1; sgn += 2) {
        const float d1 = 880.f * (float)sgn, d2 = 1.f * (float)sgn;
        const float w1 = proj->r[3].z * d1 + proj->r[3].w, w2 = proj->r[3].z * d2 + proj->r[3].w;
        if (w1 > 0.f && w2 > 0.f) {
            zfar = (proj->r[2].z * d1 + proj->r[2].w) / w1;
            znear = (proj->r[2].z * d2 + proj->r[2].w) / w2;
        }
    }
    const bool far_is_less = zfar < znear;

    u32 out = 0;
    for (u32 i = 0; i < gs_ocean_tri_count && out < cap; ++i) {
        const gs_ocean_tri *t = &gs_ocean_tris[i];
        const gs_ocean_state *st = &gs_ocean_states[t->state];
        if (st->bucket != (u8)bucket) continue;
        ocean_stats.tris++;
        OceanVtx *o = vb + 3u * out;
        bool ok = true;
        for (int k = 0; k < 3 && ok; ++k) {
            double p[3];
            if (!ocean_unproject(&cam, &t->v[k], p)) { ok = false; ocean_stats.bad_vertex++; break; }
            const float x = (float)p[0], y = (float)p[1], z = (float)p[2];
            float c4[4];
            for (int r = 0; r < 4; ++r)
                c4[r] = clip.r[r].x * x + clip.r[r].y * y + clip.r[r].z * z + clip.r[r].w;
            if (!(c4[3] > 0.f)) { ok = false; ocean_stats.behind++; break; }
            const float zw = c4[2] / c4[3];
            if (far_is_less ? zw < zfar : zw > zfar) { c4[2] = zfar * c4[3]; ocean_stats.far_clamped++; }
            memcpy(o[k].p, c4, sizeof c4);
            const gs_ocean_vert *v = &t->v[k];
            const float q = v->q != 0.f ? v->q : 1.f;
            o[k].t[0] = v->s / q;
            o[k].t[1] = v->t / q;
            o[k].c[0] = v->r; o[k].c[1] = v->g; o[k].c[2] = v->b; o[k].c[3] = v->a;
            /* the GS mixes in FOGCOL by (255 - F) / 255 when PRIM FGE is set,
               as OpenGOAL's direct renderer does (fog = 255 - F) */
            o[k].fog[0] = (float)(255u - v->f) / 255.f;
            o[k].fog[1] = 0.5f;
        }
        if (!ok) continue;
        ocean_src[out++] = (u16)i;
    }
    if (!out) return 0;
    GSPGPU_FlushDataCache(vb, sizeof(OceanVtx) * 3u * out);

    const C3D_AttrInfo saved_attrs = *C3D_GetAttrInfo();
    C3D_BindProgram(&ocean_program);
    C3D_AttrInfo *ai = C3D_GetAttrInfo();
    AttrInfo_Init(ai);
    AttrInfo_AddLoader(ai, 0, GPU_FLOAT, 4);
    AttrInfo_AddLoader(ai, 1, GPU_FLOAT, 2);
    AttrInfo_AddLoader(ai, 2, GPU_UNSIGNED_BYTE, 4);
    AttrInfo_AddLoader(ai, 3, GPU_FLOAT, 2);
    C3D_BufInfo *bi = C3D_GetBufInfo();
    BufInfo_Init(bi);
    BufInfo_Add(bi, vb, sizeof(OceanVtx), 4, 0x3210);
#if JAK_FOG
    fog_frame();
#endif
    C3D_CullFace(GPU_CULL_NONE);
    C3D_AlphaTest(false, GPU_ALWAYS, 0);

    u32 drawn = 0;
    for (u32 first = 0; first < out;) {
        const u16 sid = gs_ocean_tris[ocean_src[first]].state;
        u32 n = 1;
        while (first + n < out && gs_ocean_tris[ocean_src[first + n]].state == sid) n++;
        const gs_ocean_state *st = &gs_ocean_states[sid];
        const bool tme = (st->prim >> 4) & 1u, abe = (st->prim >> 6) & 1u;
        if ((st->prim >> 5) & 1u) ocean_stats.fog += n;
        bool draw = true;
        const unsigned tfx = (unsigned)((st->tex0 >> 35) & 3u);
        if (tme) {
            const u32 tbp = (u32)(st->tex0 & 0x3FFF);
            C3D_Tex *tx = ocean_snapshot_tex(st->snap, tbp);
#if JAK_OCEAN_MIPS
            const bool snap_tx = tx != NULL;
#endif
            if (!tx) tx = (C3D_Tex *)sprite_texture(st->tex0);
            if (!tx) { ocean_stats.no_tex += n; draw = false; }
            else {
                const bool linear = (st->tex1 >> 5) & 1u;
                C3D_TexSetFilter(tx, linear ? GPU_LINEAR : GPU_NEAREST, linear ? GPU_LINEAR : GPU_NEAREST);
#if JAK_OCEAN_MIPS
                if (snap_tx) {
                    /* filtered: LINEAR_MIPMAP_LINEAR over the levels, as
                     * OpenGOAL samples its ocean texture; unfiltered:
                     * level 0 only, as its GL_NEAREST */
                    const unsigned par = ocean_stats.frames & 1u;
                    tx->maxLevel = linear ? (u8)ocean_snap_levels[par][st->snap] : 0;
                    C3D_TexSetFilterMipmap(tx, GPU_LINEAR);
                }
#endif
                C3D_TexSetWrap(tx, (st->clamp & 3u) ? GPU_CLAMP_TO_EDGE : GPU_REPEAT,
                               ((st->clamp >> 2) & 3u) ? GPU_CLAMP_TO_EDGE : GPU_REPEAT);
                C3D_TexBind(0, tx);
            }
            if (tfx > 1u) ocean_stats.tfx_other += n;
        }
        if (draw) {
            ocean_texenv(tme, tfx, (st->tex0 >> 34) & 1u);
#if JAK_FOG
            fog_stage((st->prim >> 5) & 1u);
#endif
            if (!ocean_blend(abe, st->alpha)) ocean_stats.blend_other += n;
            /* FRAME_1 FBMSK: whole channels only */
            const u32 fbmsk = (u32)(st->frame >> 32);
            int wmask = 0;
            if ((fbmsk & 0x00FFFFFFu) == 0u) wmask |= GPU_WRITE_COLOR;
            else if ((fbmsk & 0x00FFFFFFu) != 0x00FFFFFFu) { wmask |= GPU_WRITE_COLOR; ocean_stats.mask_other += n; }
            if ((fbmsk >> 24) == 0u) wmask |= GPU_WRITE_ALPHA;
            else if ((fbmsk >> 24) != 0xFFu) { wmask |= GPU_WRITE_ALPHA; ocean_stats.mask_other += n; }
            /* TEST_1 depth test (GS: larger Z is nearer, as the port's
               depth), ZBUF_1 ZMSK */
            const bool zte = (st->test >> 16) & 1u;
            const unsigned ztst = (unsigned)((st->test >> 17) & 3u);
            if (!((st->zbuf >> 32) & 1u)) wmask |= GPU_WRITE_DEPTH;
            if (!zte || ztst == 1u) C3D_DepthTest(true, GPU_ALWAYS, (GPU_WRITEMASK)wmask);
            else if (ztst == 2u) C3D_DepthTest(true, GPU_GEQUAL, (GPU_WRITEMASK)wmask);
            else if (ztst == 3u) C3D_DepthTest(true, GPU_GREATER, (GPU_WRITEMASK)wmask);
            else C3D_DepthTest(true, GPU_NEVER, (GPU_WRITEMASK)wmask);
            /* TEST_1 alpha test, where failing pixels are dropped (AFAIL
               KEEP); the other fail modes are counted and drawn as passed */
            if (st->test & 1u) {
                const unsigned atst = (unsigned)((st->test >> 1) & 7u), afail = (unsigned)((st->test >> 12) & 3u);
                const int ref = (int)(((st->test >> 4) & 0xFFu) * 255u / 128u);
                static const GPU_TESTFUNC fn[8] = {GPU_NEVER, GPU_ALWAYS, GPU_LESS, GPU_LEQUAL,
                                                   GPU_EQUAL, GPU_GEQUAL, GPU_GREATER, GPU_NOTEQUAL};
                if (afail == 0u) C3D_AlphaTest(true, fn[atst], ref > 255 ? 255 : ref);
                else { C3D_AlphaTest(false, GPU_ALWAYS, 0); ocean_stats.test_other += n; }
            } else
                C3D_AlphaTest(false, GPU_ALWAYS, 0);
            C3D_DrawArrays(GPU_TRIANGLES, (int)(3u * first), (int)(3u * n));
            drawn += n;
            ocean_stats.runs++;
        }
        first += n;
    }
    ocean_stats.drawn += drawn;

    /* back to the port's stock program and state */
    *C3D_GetAttrInfo() = saved_attrs;
    C3D_BindProgram(&program);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uLoc_projection, proj);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, uLoc_modelView, view);
    C3D_TexEnv *env = C3D_GetTexEnv(0);
    C3D_TexEnvInit(env);
    C3D_TexEnvSrc(env, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
    C3D_TexEnvFunc(env, C3D_Both, GPU_MODULATE);
    C3D_TexEnvInit(C3D_GetTexEnv(1));
    /* (unit 1 keeps the fog ramp bound: stage 1 is a pass-through now,
       and citro3d's C3D_TexBind reads the texture's type before storing
       it, so binding NULL to unit 1 reads address 0xC; the PC run showed
       that fault with JAK_FOG) */
    source_original_rgb_active = false;
    source_lake_color_active = false;
    applied_state = 0xFFFFFFFFu;
    bound_tex_id = -2;
    C3D_AlphaTest(false, GPU_ALWAYS, 0);
    C3D_DepthTest(true, GPU_GREATER, GPU_WRITE_ALL);
    C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ZERO, GPU_ONE, GPU_ZERO);
    return drawn;
}

/* Bucket 4: the ocean texture's first batch, the far ocean and the mid
 * ocean, right after the sky. */
static void ocean_draw_mid_far(const C3D_Mtx *proj, const C3D_Mtx *view)
{
    ocean_stats.frames++;
    ocean_screen_drawn = ocean_draw_bucket(proj, view, 4) != 0u;
}
/* Bucket 63: the near ocean, after the world and the characters. */
static void ocean_draw_near(const C3D_Mtx *proj, const C3D_Mtx *view)
{
    if (ocean_draw_bucket(proj, view, 63)) ocean_screen_drawn = true;
}

/* The port's baked Beach/Sandover sea (draw 2 of the archive chunk) while
 * the game's own ocean draws. */
static bool source_waves;
static unsigned source_wave_chunk;
static bool ocean_skip_draw(int chunk, u32 draw)
{
    return ocean_screen_drawn && source_waves && (unsigned)chunk == source_wave_chunk && draw == 2u;
}

/* The log line every 120 frames. */
static void ocean_frame_log(void)
{
    if (ocean_stats.frames % 120u != 1u) return;
    gk_logf("OCEAN frames=%lu tex_runs=%lu tex_bad=%lu tex_grid=%lu batches=%lu tex_tris=%lu tex_px=%lu "
            "tex_unsupported=%lu tex_dropped=%lu screen_tris=%lu screen_dropped=%lu mscals=%lu mid=%lu near=%lu "
            "other=%lu kicks=%lu bad_kicks=%lu unknown_calls=%lu tris=%lu drawn=%lu runs=%lu bad_vertex=%lu "
            "behind=%lu no_camera=%lu no_tex=%lu snap_tex=%lu blend_other=%lu mask_other=%lu test_other=%lu "
            "tfx_other=%lu fog_not_drawn=%lu far_clamped=%lu (mipmaps: JAK_OCEAN_MIPS)",
            (unsigned long)ocean_stats.frames, (unsigned long)ocean_stats.tex_runs, (unsigned long)ocean_stats.tex_bad,
            (unsigned long)ocean_stats.tex_grid, (unsigned long)gs_ocean_tex_batches,
            (unsigned long)gs_ocean_tex_tris, (unsigned long)gs_ocean_tex_pixels,
            (unsigned long)gs_ocean_tex_unsupported, (unsigned long)gs_ocean_tex_dropped,
            (unsigned long)gs_ocean_tri_count, (unsigned long)gs_ocean_dropped, (unsigned long)gs_ocean_mscals,
            (unsigned long)ocean_stats.mid_mscals, (unsigned long)ocean_stats.near_mscals,
            (unsigned long)ocean_stats.other_mscals, (unsigned long)gk_ocean_vu1_kicks,
            (unsigned long)gk_ocean_vu1_bad_kicks, (unsigned long)gk_ocean_vu1_unknown_calls,
            (unsigned long)ocean_stats.tris, (unsigned long)ocean_stats.drawn, (unsigned long)ocean_stats.runs,
            (unsigned long)ocean_stats.bad_vertex, (unsigned long)ocean_stats.behind,
            (unsigned long)ocean_stats.no_camera, (unsigned long)ocean_stats.no_tex,
            (unsigned long)ocean_stats.snap_tex, (unsigned long)ocean_stats.blend_other,
            (unsigned long)ocean_stats.mask_other, (unsigned long)ocean_stats.test_other,
            (unsigned long)ocean_stats.tfx_other, (unsigned long)ocean_stats.fog,
            (unsigned long)ocean_stats.far_clamped);
}
#endif
