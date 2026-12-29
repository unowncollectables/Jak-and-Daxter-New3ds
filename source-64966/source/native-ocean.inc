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

__attribute__((unused)) static bool ocean_unproject(const OceanCamera *c, const gs_ocean_vert *v, double out[3])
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
            const u32 my = hi - 1u - y;
            const u32 at = 4u * (64u * ((my >> 3) * (wi >> 3) + (x >> 3)) + sprite_morton(x, my));
            const float a = (float)sum[3] * 0.25f * ai + 0.5f;
            d[at] = (u8)(a >= 255.f ? 255u : (u32)a);
            d[at + 1] = (u8)((sum[2] + 2u) >> 2);
            d[at + 2] = (u8)((sum[1] + 2u) >> 2);
            d[at + 3] = (u8)((sum[0] + 2u) >> 2);
        }
}
#endif

#ifndef JAK_OCEAN_TEX_GPU
#define JAK_OCEAN_TEX_GPU 0
#endif
#if JAK_OCEAN_TEX_GPU
#if !JAK_OCEAN || !JAK_SPRITE
#error JAK_OCEAN_TEX_GPU needs JAK_OCEAN and JAK_SPRITE
#endif
/* JAK_OCEAN_TEX_GPU: the ocean texture (the game's ocean texture program,
 * 2048 triangles into a 128x128 page) drawn by the GPU into a texture, as
 * OpenGOAL's own OceanTexture renderer draws it, in place of the VRAM
 * model's pixel by pixel drawing on the CPU (run 4: 61 ms a frame). The
 * GS state is the batch's own: MODULATE (vertex * texel / 128) or DECAL,
 * TCC, TEX1 filter, CLAMP wrap, no blending, no depth. Positions are the
 * window's 12.4 pixels less XYOFFSET; texture coordinates S/Q, T/Q with
 * the clip w at 1/Q, so the GPU's perspective-correct interpolation gives
 * the GS's per-pixel S/Q exactly (UV / 16 under FST). */
#include "otex_corner.h"
typedef struct { float p[4]; float t[2]; u8 c[4]; } OtexVtx;
static void ocean_texenv(bool tme, unsigned tfx, bool tcc);
static C3D_Tex otex_rt[2][4];
static C3D_RenderTarget *otex_target[2][4];
static C3D_Tex otex_src[2][4];
static bool otex_src_live[2][4];
static u32 otex_rt_frame[2][4];
static OtexVtx *otex_vb[2];
static u32 otex_vb_cap[2];
static bool ocean_snap_is_gpu[2][4]; /* what ocean_snapshot_tex last gave for that slot */
#if JAK_OCEAN_MIPS
#define OTEX_MAX_LEVELS 5 /* 128 down to 8 */
static int otex_levels[2][4];
static C3D_RenderTarget *otex_mip_target[2][4][OTEX_MAX_LEVELS];
static OtexVtx *otex_quad;
#endif
static struct { u32 drawn, refused, checks; } otex_stats;
/* the check: the CPU model's picture of a batch, compared with the GPU's
 * two frames later (when that frame's GPU work is surely done) */
static uint32_t otex_check_px[128 * 128];
static int otex_check_par = -1, otex_check_snap = -1;
static u32 otex_check_w, otex_check_h, otex_check_frame;

static void otex_compare(void)
{
    if (otex_check_par < 0 || ocean_stats.frames < otex_check_frame + 2u) return;
    const C3D_Tex *t = &otex_rt[otex_check_par][otex_check_snap];
    GSPGPU_InvalidateDataCache(t->data, t->size);
    const u8 *d = t->data;
    const u32 w = otex_check_w, h = otex_check_h;
    unsigned long long same = 0, flip = 0, chan[4] = {0, 0, 0, 0};
    int worst = 0;
    for (u32 y = 0; y < h; ++y)
        for (u32 x = 0; x < w; ++x) {
            const u32 my = h - 1u - y; /* the PICA's row 0 is the picture's last */
            const u32 at = 4u * (64u * ((my >> 3) * (w >> 3) + (x >> 3)) + sprite_morton(x, my));
            const u32 g = (u32)d[at + 3] | ((u32)d[at + 2] << 8) | ((u32)d[at + 1] << 16) | ((u32)d[at] << 24);
            const u32 a = otex_check_px[y * w + x], f = otex_check_px[(h - 1u - y) * w + x];
            for (u32 k = 0; k < 32u; k += 8u) {
                const int ga = (int)((g >> k) & 0xFFu);
                const int da = abs(ga - (int)((a >> k) & 0xFFu));
                same += (unsigned long long)da;
                chan[k >> 3] += (unsigned long long)da;
                if (da > worst) worst = da;
                flip += (unsigned long long)abs(ga - (int)((f >> k) & 0xFFu));
            }
        }
    otex_stats.checks++;
    gk_logf("OCEANGPU check %lux%lu mean channel difference against the CPU model: %.3f (upside down: %.3f)"
            " r=%.3f g=%.3f b=%.3f a=%.3f worst=%d",
            (unsigned long)w, (unsigned long)h, (double)same / (4.0 * w * h), (double)flip / (4.0 * w * h),
            (double)chan[0] / (1.0 * w * h), (double)chan[1] / (1.0 * w * h), (double)chan[2] / (1.0 * w * h),
            (double)chan[3] / (1.0 * w * h), worst);
    otex_check_par = -1;
}

#if JAK_OCEAN_MIPS
/* A level's frame is taller than the level: it reaches past the end of the
 * whole texture, and only the level's own rows, the first in memory, are
 * drawn into. The PICA does not mind, but Azahar takes a frame that lies
 * inside a texture it knows for a part of that texture, and works out the
 * rows drawn in a smaller level from level 0's height
 * (SurfaceParams::GetSubRectInterval): past the texture's end, which stops
 * it (run 7, rasterizer_cache.h:1460). A frame that reaches further is its
 * own. The most this passes the end by is one row of tiles of level 1. */
static u32 otex_level_slack(u32 w) { return (w >> 1) * 8u * 4u; }
static u32 otex_level_rows(const C3D_Tex *t, int levels, int i)
{
    const u32 row = (u32)(t->width >> i) * 8u * 4u;
    const u32 left = C3D_TexCalcTotalSize(t->size, levels) - C3D_TexCalcTotalSize(t->size, i - 1);
    return 8u * (left / row + 1u);
}
#endif
static C3D_Tex *ocean_tex_gpu(int snap, u32 tbp_want)
{
    gs_otex_gpu g;
    if (!gs_ocean_tex_gpu((uint32_t)snap, &g) || g.tbp != tbp_want) return NULL;
    const unsigned par = ocean_stats.frames & 1u;
    otex_compare();
    if (otex_rt_frame[par][snap] == ocean_stats.frames && otex_target[par][snap]) return &otex_rt[par][snap];
    /* the target: VRAM, the page's size; remade when the size changes */
    C3D_Tex *rt = &otex_rt[par][snap];
    if (otex_target[par][snap] && (rt->width != g.w || rt->height != g.h)) {
        C3D_RenderTargetDelete(otex_target[par][snap]);
#if JAK_OCEAN_MIPS
        for (int i = 0; i < OTEX_MAX_LEVELS; ++i)
            if (otex_mip_target[par][snap][i]) {
                C3D_RenderTargetDelete(otex_mip_target[par][snap][i]);
                otex_mip_target[par][snap][i] = NULL;
            }
#endif
        C3D_TexDelete(rt);
        otex_target[par][snap] = NULL;
    }
    if (!otex_target[par][snap]) {
#if JAK_OCEAN_MIPS
        /* with its levels down to 8x8, as ocean_snapshot_tex's */
        int levels = 0;
        while (levels + 1 < OTEX_MAX_LEVELS && (g.w >> (levels + 1)) >= 8u && (g.h >> (levels + 1)) >= 8u) ++levels;
        const C3D_TexInitParams ip = {(u16)g.w, (u16)g.h, (u8)levels, GPU_RGBA8, GPU_TEX_2D, true};
        if (!C3D_TexInitWithParams(rt, NULL, ip)) { otex_stats.refused++; return NULL; }
        /* room past the last level for the levels' frames (below) */
        vramFree(rt->data);
        rt->data = vramAlloc(C3D_TexCalcTotalSize(rt->size, levels) + otex_level_slack(g.w));
        if (!rt->data) { otex_stats.refused++; return NULL; }
        otex_levels[par][snap] = levels;
#else
        if (!C3D_TexInitVRAM(rt, (u16)g.w, (u16)g.h, GPU_RGBA8)) { otex_stats.refused++; return NULL; }
#endif
        otex_target[par][snap] = C3D_RenderTargetCreateFromTex(rt, GPU_TEXFACE_2D, 0, -1);
        if (!otex_target[par][snap]) { C3D_TexDelete(rt); otex_stats.refused++; return NULL; }
    }
    /* the source, decoded when the batch's turn came in the chain */
    C3D_Tex *src = &otex_src[par][snap];
    bool fresh = false;
    if (otex_src_live[par][snap] && (src->width != g.tw || src->height != g.th)) {
        C3D_TexDelete(src);
        otex_src_live[par][snap] = false;
    }
    if (!otex_src_live[par][snap]) {
        if (!C3D_TexInit(src, (u16)g.tw, (u16)g.th, GPU_RGBA8)) { otex_stats.refused++; return NULL; }
        otex_src_live[par][snap] = fresh = true;
    }
#if defined(JAK_VRAM_KEEP) && JAK_VRAM_KEEP
    static u32 have[2][4]; /* the source texels each holds */
    if (fresh || have[par][snap] != g.src_id)
#endif
    {
#if defined(JAK_VRAM_KEEP) && JAK_VRAM_KEEP
        have[par][snap] = g.src_id;
#endif
        u8 *d = src->data;
        for (u32 y = 0; y < g.th; ++y)
            for (u32 x = 0; x < g.tw; ++x) {
                const u32 v = g.src[(g.th - 1u - y) * g.tw + x]; /* bottom row first (sprite_texture) */
                const u32 at = 4u * (64u * ((y >> 3) * (g.tw >> 3) + (x >> 3)) + sprite_morton(x, y));
                d[at] = (u8)(v >> 24); d[at + 1] = (u8)(v >> 16); d[at + 2] = (u8)(v >> 8); d[at + 3] = (u8)v;
            }
        C3D_TexFlush(src);
    }
    (void)fresh;
    /* the triangles */
    if (otex_vb_cap[par] < 3u * g.count) {
        if (otex_vb[par]) linearFree(otex_vb[par]);
        otex_vb[par] = linearAlloc(sizeof(OtexVtx) * 3u * g.count);
        otex_vb_cap[par] = otex_vb[par] ? 3u * g.count : 0u;
        if (!otex_vb[par]) { otex_stats.refused++; return NULL; }
    }
    OtexVtx *vb = otex_vb[par];
    const float ox = (float)(g.xyoffset & 0xFFFFu), oy = (float)((g.xyoffset >> 32) & 0xFFFFu);
    const bool fst = (g.prim >> 8) & 1u;
    u32 out = 0;
    for (u32 i = 0; i < g.count; ++i) {
        const gs_otex_tri *t = &g.tris[i];
        OtexVtx *o = vb + 3u * out;
        bool ok = true;
        float vx[3], vy[3], vs[3], vt[3], vq[3];
        for (int k = 0; k < 3; ++k) {
            const gs_otex_vert *v = &t->v[k];
            vx[k] = ((float)v->x - ox) / 16.f; vy[k] = ((float)v->y - oy) / 16.f;
            if (fst) { vs[k] = (float)v->u / 16.f / (float)g.tw; vt[k] = (float)v->v / 16.f / (float)g.th; vq[k] = 1.f; }
            else { vs[k] = v->s; vt[k] = v->t; vq[k] = v->q; }
        }
        otex_corner(vx, vy, vs, vt, vq); /* the GS's pixel corner, the PICA's pixel middle */
        for (int k = 0; k < 3; ++k) {
            const gs_otex_vert *v = &t->v[k];
            const float px = vx[k] + OTEX_SHIFT, py = vy[k] + OTEX_SHIFT;
            if (!(vq[k] > 0.f)) { ok = false; break; }
            const float w = 1.f / vq[k], s = vs[k] * w, tt = vt[k] * w;
            o[k].p[0] = (2.f * px / (float)g.w - 1.f) * w;
            o[k].p[1] = (2.f * py / (float)g.h - 1.f) * w;
            o[k].p[2] = -0.5f * w; /* the PICA keeps -w <= z <= 0 */
            o[k].p[3] = w;
            o[k].t[0] = s; o[k].t[1] = tt;
            /* flat shading takes the last vertex's colour (otex_record
               stored it so already) */
            o[k].c[0] = v->r; o[k].c[1] = v->g; o[k].c[2] = v->b; o[k].c[3] = v->a;
        }
        if (ok) ++out;
    }
    if (!out) { otex_stats.refused++; return NULL; }
    GSPGPU_FlushDataCache(vb, sizeof(OtexVtx) * 3u * out);

    const C3D_AttrInfo saved_attrs = *C3D_GetAttrInfo();
    const C3D_BufInfo saved_bufs = *C3D_GetBufInfo();
    C3D_FrameDrawOn(otex_target[par][snap]);
    C3D_BindProgram(&ocean_program);
    C3D_AttrInfo *ai = C3D_GetAttrInfo();
    AttrInfo_Init(ai);
    AttrInfo_AddLoader(ai, 0, GPU_FLOAT, 4);
    AttrInfo_AddLoader(ai, 1, GPU_FLOAT, 2);
    AttrInfo_AddLoader(ai, 2, GPU_UNSIGNED_BYTE, 4);
    AttrInfo_AddFixed(ai, 3);
    C3D_FixedAttribSet(3, 1.f, 0.5f, 0.f, 0.f); /* no fog */
    C3D_BufInfo *bi = C3D_GetBufInfo();
    BufInfo_Init(bi);
    BufInfo_Add(bi, vb, sizeof(OtexVtx), 3, 0x210);
    const bool linear = (g.tex1 >> 5) & 1u;
    C3D_TexSetFilter(src, linear ? GPU_LINEAR : GPU_NEAREST, linear ? GPU_LINEAR : GPU_NEAREST);
    C3D_TexSetWrap(src, (g.clamp & 3u) ? GPU_CLAMP_TO_EDGE : GPU_REPEAT,
                   ((g.clamp >> 2) & 3u) ? GPU_CLAMP_TO_EDGE : GPU_REPEAT);
    C3D_TexBind(0, src);
    ocean_texenv(true, (unsigned)((g.tex0 >> 35) & 3u), (g.tex0 >> 34) & 1u);
    /* the page is read back with the GS's alpha 0x80 as 1.0
       (as gs_ocean_snapshot gives it): twice what it holds */
    const bool modulate_alpha = ((g.tex0 >> 35) & 3u) == 0u && ((g.tex0 >> 34) & 1u);
    C3D_TexEnvScale(C3D_GetTexEnv(0), C3D_Alpha, modulate_alpha ? GPU_TEVSCALE_4 : GPU_TEVSCALE_2);
    C3D_CullFace(GPU_CULL_NONE);
    C3D_AlphaTest(false, GPU_ALWAYS, 0);
    C3D_DepthTest(false, GPU_ALWAYS, GPU_WRITE_COLOR);
    C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ZERO, GPU_ONE, GPU_ZERO);
    C3D_DrawArrays(GPU_TRIANGLES, 0, (int)(3u * out));
#if JAK_OCEAN_MIPS
    /* the levels as ocean_mip_level makes them: level i samples level 0
       bilinearly at each of its texel centres (between four level-0
       texels), alpha times max(0, 1 - 0.51 i) */
    if (!otex_quad) {
        otex_quad = linearAlloc(sizeof(OtexVtx) * 6u);
        if (otex_quad) {
            static const float cx[6] = {-1.f, 1.f, -1.f, 1.f, 1.f, -1.f}, cy[6] = {-1.f, -1.f, 1.f, -1.f, 1.f, 1.f};
            for (int i = 0; i < 6; ++i) {
                otex_quad[i].p[0] = cx[i]; otex_quad[i].p[1] = cy[i]; otex_quad[i].p[2] = -0.5f; otex_quad[i].p[3] = 1.f;
                otex_quad[i].t[0] = (cx[i] + 1.f) * 0.5f; otex_quad[i].t[1] = (cy[i] + 1.f) * 0.5f;
                otex_quad[i].c[0] = otex_quad[i].c[1] = otex_quad[i].c[2] = otex_quad[i].c[3] = 255;
            }
            GSPGPU_FlushDataCache(otex_quad, sizeof(OtexVtx) * 6u);
        }
    }
    if (otex_quad && otex_levels[par][snap]) {
        C3D_Tex level0 = *rt; /* a view of level 0 alone */
        level0.maxLevel = 0;
        C3D_TexSetFilter(&level0, GPU_LINEAR, GPU_LINEAR);
        C3D_TexSetWrap(&level0, GPU_CLAMP_TO_EDGE, GPU_CLAMP_TO_EDGE);
        bi = C3D_GetBufInfo(); /* again: citro3d sends it only after a fresh get */
        BufInfo_Init(bi);
        BufInfo_Add(bi, otex_quad, sizeof(OtexVtx), 3, 0x210);
        for (int i = 1; i <= otex_levels[par][snap]; ++i) {
            if (!otex_mip_target[par][snap][i])
                otex_mip_target[par][snap][i] = C3D_RenderTargetCreateFromTex(rt, GPU_TEXFACE_2D, i, -1);
            if (!otex_mip_target[par][snap][i]) { otex_stats.refused++; break; }
            /* citro3d gives a level's target the size of level 0 */
            const u32 rows = otex_level_rows(rt, otex_levels[par][snap], i);
            C3D_FrameBufAttrib(&otex_mip_target[par][snap][i]->frameBuf, (u16)(g.w >> i), (u16)rows, false);
            C3D_FrameDrawOn(otex_mip_target[par][snap][i]);
            C3D_SetViewport(0, rows - (g.h >> i), g.w >> i, g.h >> i); /* the first rows in memory are the top */
            C3D_TexBind(0, &level0);
            float ai = 1.f - 0.51f * (float)i;
            if (ai < 0.f) ai = 0.f;
            C3D_TexEnv *e = C3D_GetTexEnv(0);
            C3D_TexEnvInit(e);
            C3D_TexEnvSrc(e, C3D_RGB, GPU_TEXTURE0, 0, 0);
            C3D_TexEnvFunc(e, C3D_RGB, GPU_REPLACE);
            C3D_TexEnvSrc(e, C3D_Alpha, GPU_TEXTURE0, GPU_CONSTANT, 0);
            C3D_TexEnvFunc(e, C3D_Alpha, GPU_MODULATE);
            C3D_TexEnvColor(e, (u32)(ai * 255.f + 0.5f) << 24);
            C3D_TexEnvInit(C3D_GetTexEnv(1));
            C3D_DrawArrays(GPU_TRIANGLES, 0, 6);
        }
    }
#endif
    /* back to the picture, with the caller's buffers */
    C3D_FrameDrawOn(boot_target);
    *C3D_GetAttrInfo() = saved_attrs;
    *C3D_GetBufInfo() = saved_bufs;
    otex_rt_frame[par][snap] = ocean_stats.frames;
    otex_stats.drawn++;
    if (g.check && otex_check_par < 0 && g.w * g.h <= 128u * 128u) {
        memcpy(otex_check_px, g.check, 4u * g.w * g.h);
        gs_ocean_tex_checked();
        otex_check_par = (int)par; otex_check_snap = snap;
        otex_check_w = g.w; otex_check_h = g.h; otex_check_frame = ocean_stats.frames;
    }
    return rt;
}
#endif

/* The ocean's page as texture batch `snap` left it, as a PICA texture. */
static C3D_Tex *ocean_snapshot_tex(int snap, u32 tbp_want)
{
    if (snap < 0 || snap >= 4) return NULL;
#if JAK_OCEAN_TEX_GPU
    {
        C3D_Tex *g = ocean_tex_gpu(snap, tbp_want);
        ocean_snap_is_gpu[ocean_stats.frames & 1u][snap] = g != NULL;
        if (g) return g;
    }
#endif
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
            const u32 v = px[(h - 1u - y) * w + x]; /* bottom row first (sprite_texture) */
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
#if defined(JAK_FAST_CHAIN) && JAK_FAST_CHAIN
    /* the last vertices worked out, by window position: a strip's or fan's
       next triangle shares two of them, so most need no second solve */
    struct { u32 xy, z; float c4[4]; bool live, clamped; } seen[4] = {0};
    u32 seen_at = 0;
    /* one matrix from the game's window to this view's clip space */
    float to_clip[4][4];
    for (int r = 0; r < 4; ++r) {
        to_clip[r][0] = clip.r[r].x; to_clip[r][1] = clip.r[r].y;
        to_clip[r][2] = clip.r[r].z; to_clip[r][3] = clip.r[r].w;
    }
    OceanProject project;
    if (!ocean_project_from(&project, &cam, to_clip)) { ocean_stats.no_camera++; return 0; }
    static float fog_of[256]; /* the fog's share for each F */
    if (fog_of[0] == 0.f)
        for (u32 f = 0; f < 256u; ++f) fog_of[f] = (float)(255u - f) / 255.f;
#endif
    for (u32 i = 0; i < gs_ocean_tri_count && out < cap; ++i) {
        const gs_ocean_tri *t = &gs_ocean_tris[i];
        const gs_ocean_state *st = &gs_ocean_states[t->state];
        if (st->bucket != (u8)bucket) continue;
        ocean_stats.tris++;
        OceanVtx *o = vb + 3u * out;
        bool ok = true;
        for (int k = 0; k < 3 && ok; ++k) {
#if defined(JAK_FAST_CHAIN) && JAK_FAST_CHAIN
            const u32 vxy = (u32)t->v[k].x | ((u32)t->v[k].y << 16), vz = t->v[k].z;
            int hit = -1;
            for (int c = 0; c < 4; ++c)
                if (seen[c].live && seen[c].xy == vxy && seen[c].z == vz) { hit = c; break; }
            if (hit >= 0) {
                memcpy(o[k].p, seen[hit].c4, sizeof o[k].p);
                if (seen[hit].clamped) ocean_stats.far_clamped++;
            } else
#endif
            {
            float c4[4];
#if defined(JAK_FAST_CHAIN) && JAK_FAST_CHAIN
            if (!ocean_project(&project, t->v[k].x, t->v[k].y, vz >> 8, c4)) {
                ok = false; ocean_stats.bad_vertex++; break;
            }
#else
            double p[3];
            if (!ocean_unproject(&cam, &t->v[k], p)) { ok = false; ocean_stats.bad_vertex++; break; }
            const float x = (float)p[0], y = (float)p[1], z = (float)p[2];
            for (int r = 0; r < 4; ++r)
                c4[r] = clip.r[r].x * x + clip.r[r].y * y + clip.r[r].z * z + clip.r[r].w;
#endif
            if (!(c4[3] > 0.f)) { ok = false; ocean_stats.behind++; break; }
            const float zw = c4[2] / c4[3];
            const bool clamped = far_is_less ? zw < zfar : zw > zfar;
            if (clamped) { c4[2] = zfar * c4[3]; ocean_stats.far_clamped++; }
            memcpy(o[k].p, c4, sizeof c4);
#if defined(JAK_FAST_CHAIN) && JAK_FAST_CHAIN
            const u32 c = seen_at++ & 3u;
            seen[c].xy = vxy; seen[c].z = vz; seen[c].live = true; seen[c].clamped = clamped;
            memcpy(seen[c].c4, c4, sizeof c4);
#endif
            }
            const gs_ocean_vert *v = &t->v[k];
            const float q = v->q != 0.f ? v->q : 1.f;
            o[k].t[0] = v->s / q;
            o[k].t[1] = v->t / q;
            o[k].c[0] = v->r; o[k].c[1] = v->g; o[k].c[2] = v->b; o[k].c[3] = v->a;
            /* the GS mixes in FOGCOL by (255 - F) / 255 when PRIM FGE is set,
               as OpenGOAL's direct renderer does (fog = 255 - F) */
#if defined(JAK_FAST_CHAIN) && JAK_FAST_CHAIN
            o[k].fog[0] = fog_of[v->f];
#else
            o[k].fog[0] = (float)(255u - v->f) / 255.f;
#endif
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
#if JAK_OCEAN_TEX_GPU
                    const int lv = ocean_snap_is_gpu[par][st->snap] ? otex_levels[par][st->snap]
                                                                   : ocean_snap_levels[par][st->snap];
#else
                    const int lv = ocean_snap_levels[par][st->snap];
#endif
                    tx->maxLevel = linear ? (u8)lv : 0;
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
#if JAK_OCEAN_TEX_GPU
    gk_logf("OCEANGPU batches gpu=%lu cpu=%lu drawn=%lu refused=%lu checks=%lu",
            (unsigned long)gs_ocean_tex_gpu_batches, (unsigned long)gs_ocean_tex_cpu_batches,
            (unsigned long)otex_stats.drawn, (unsigned long)otex_stats.refused, (unsigned long)otex_stats.checks);
#endif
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
