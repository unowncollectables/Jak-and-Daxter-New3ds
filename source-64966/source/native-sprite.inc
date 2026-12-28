/* The game's sprites (JAK_SPRITE): particles, 3d sprites, fake shadows and
 * HUD sprites, drawn from the chunks the game's own sprite-draw sends.
 *
 * gs_ps2.c keeps each chunk as VU1 held it when its MSCAL started the sprite
 * program (gs_sprite_chunks). This file does that program's work:
 *  - sprite_math.h turns each sprite into four corners (world points for
 *    programs 3 and 211, PS2 window pixels for the HUD's 109);
 *  - each sprite's adgif sets the GS registers it would set: TEX0 (texture,
 *    TCC), TEX1 (filter), CLAMP_1 or ZBUF_1, ALPHA_1; like the GS, they
 *    persist from one sprite to the next;
 *  - textures come from the port's GS VRAM model (gs_decode_tex0), decoded
 *    once and decoded again only when an upload rewrites their pages;
 *  - colour is the GS MODULATE function, (vertex * texel) / 128, alpha the
 *    vertex alpha alone when TCC is 0; blending follows ALPHA_1's
 *    (A - B) * C + D; the TEST register sprite-draw sets (alpha >= 38,
 *    failed pixels keep colour but not depth) is honoured when a sprite
 *    writes depth.
 * Sprites draw in the game's order, in runs of sprites that share state.
 * World sprites test against the port's depth buffer; HUD sprites draw on
 * top, in the same 4:3 window the port's GS raster path uses for the
 * game's 2D. Mipmaps with JAK_SPRITE_MIPS. Not done yet, and counted in
 * the log: fog on world sprites (OpenGOAL applies none either), the
 * distortion (heat haze) sprites without JAK_SPRITE_DISTORT, and alpha above 1.0 in
 * blending (the PICA clamps where the GS goes up to 2.0).
 * Included from main.c after native-merc.inc (or native-bg3.inc).
 */
#ifndef JAK_SPRITE_DISTORT
#define JAK_SPRITE_DISTORT 0
#endif
#ifndef JAK_SPRITE_MIPS
#define JAK_SPRITE_MIPS 0
#endif
#if JAK_SPRITE
#ifndef JAK_TEX_UPLOAD
#define JAK_TEX_UPLOAD 0
#endif
#include "sprite3_shbin.h"
#include "sprite_math.h"

typedef struct { float p[3]; float t[2]; u8 c[4]; } SpriteVtx;
typedef struct {
    u32 first, count;         /* sprites */
    u64 tex_key;
    const C3D_Tex *tex;
    u8 tcc, zwrite, hud, linear, clamp_s, clamp_t;
    u64 alpha;
} SpriteRun;

#define SPRITE_MAX_RUNS 1024
static shaderProgram_s sprite_program;
static DVLB_s *sprite_dvlb;
static int sprite_u_clip = -1;
static bool sprite_ready;
static SpriteVtx *sprite_vb[2];
static u16 *sprite_ib;
static SpriteRun sprite_runs[SPRITE_MAX_RUNS];
static u32 sprite_run_count, sprite_hud_drawn_seq = 0xffffffffu;
static struct {
    u32 frames, chunks, sprites, drawn, hud, runs, behind, bad_flag, bad_matrix, bad_number,
        no_tex, bad_tex, tex_full, untextured, shared_vram, blend_other, decoded, run_overflow, dropped, bad_header, masked;
} sprite_stats;

static void sprite_gfx_init(void)
{
    sprite_dvlb = DVLB_ParseFile((u32 *)sprite3_shbin, sprite3_shbin_size);
    if (!sprite_dvlb) return;
    shaderProgramInit(&sprite_program);
    shaderProgramSetVsh(&sprite_program, &sprite_dvlb->DVLE[0]);
    if (!sprite_program.vertexShader) return;
    sprite_u_clip = shaderInstanceGetUniformLocation(sprite_program.vertexShader, "clip");
    sprite_vb[0] = linearAlloc(sizeof(SpriteVtx) * 4u * GS_MAX_SPRITES);
    sprite_vb[1] = linearAlloc(sizeof(SpriteVtx) * 4u * GS_MAX_SPRITES);
    sprite_ib = linearAlloc(sizeof(u16) * 6u * GS_MAX_SPRITES);
    if (!sprite_vb[0] || !sprite_vb[1] || !sprite_ib || sprite_u_clip < 0) return;
    for (u32 i = 0; i < GS_MAX_SPRITES; ++i) {
        const u16 b = (u16)(4u * i);
        /* OpenGOAL's strip order 0, 1, 3, 2 as two triangles */
        u16 *x = sprite_ib + 6u * i;
        x[0] = b; x[1] = b + 1; x[2] = b + 3; x[3] = b + 1; x[4] = b + 2; x[5] = b + 3;
    }
    GSPGPU_FlushDataCache(sprite_ib, sizeof(u16) * 6u * GS_MAX_SPRITES);
    sprite_ready = true;
    gk_logf("SPRITE shader ready=1");
}

/* ---- textures from the GS VRAM model ---- */
#define SPRITE_TEX_N 64
#if JAK_SPRITE_MIPS
typedef struct { u64 key; u32 stamp, used; u16 w, h; bool live; u8 levels; C3D_Tex tex; } SpriteTex;
#else
typedef struct { u64 key; u32 stamp, used; u16 w, h; bool live; C3D_Tex tex; } SpriteTex;
#endif
static SpriteTex sprite_tex[SPRITE_TEX_N];
/* used counts lookups; now and prev are its value when this frame and the
 * previous frame started building. A texture the GPU may still read (this
 * frame's or the previous frame's) is never overwritten. */
static u32 sprite_tex_clock, sprite_tex_now, sprite_tex_prev;
static u32 *sprite_rgba;
static u32 sprite_rgba_px;

/* Frees the textures neither this frame nor the previous one used (the
 * same test as for reusing a slot, so none the GPU may still read), for a
 * caller short of linear memory: a level's ground file. Returns the bytes
 * given back. The cache refills itself from the GS VRAM model on next use. */
static size_t sprite_tex_release_idle(void)
{
    size_t freed = 0;
    for (u32 i = 0; i < SPRITE_TEX_N; ++i) {
        SpriteTex *t = &sprite_tex[i];
        if (!t->live || t->used > sprite_tex_prev) continue;
        freed += t->tex.size;
        C3D_TexDelete(&t->tex);
        t->live = false;
    }
    return freed;
}

/* Once at the start of each render frame (main.c), before the sky and the
 * sprites look textures up. */
static void sprite_tex_begin_frame(void)
{
    sprite_tex_prev = sprite_tex_now;
    sprite_tex_now = sprite_tex_clock;
}

static unsigned sprite_morton(unsigned x, unsigned y)
{
    x &= 7u; y &= 7u;
    return (x & 1u) | ((y & 1u) << 1) | ((x & 2u) << 1) | ((y & 2u) << 2) | ((x & 4u) << 2) | ((y & 4u) << 3);
}

/* The last upload that wrote any page the texture (and its CLUT) reads. */
static u32 sprite_tex_stamp(u64 tex0)
{
    const u32 tbp = (u32)(tex0 & 0x3FFF), tbw = (u32)((tex0 >> 14) & 0x3F), psm = (u32)((tex0 >> 20) & 0x3F);
    const u32 tw = 1u << ((tex0 >> 26) & 0xF), th = 1u << ((tex0 >> 30) & 0xF);
    const u32 cbp = (u32)((tex0 >> 37) & 0x3FFF);
#if defined(JAK_LAZY_UPLOAD) && JAK_LAZY_UPLOAD
    /* what the pages hold, not when they were written: the uploads that
       take turns in the shared pages each frame bring the same texels */
    (void)tbp; (void)tbw; (void)tw; (void)th; (void)cbp; (void)psm;
    return gs_tex0_stamp(tex0);
#endif
    if (psm == 0x24 || psm == 0x2C) { /* relocated (font) textures */
        const u32 kept = gs_tex0_kept(tex0);
        return kept ? kept : gs_vram_gen;
    }
    u32 pw = 64, ph = 32;                                 /* 32-bit page */
    if (psm == 0x02 || psm == 0x0A) { pw = 64; ph = 64; }
    else if (psm == 0x13) { pw = 128; ph = 64; }
    else if (psm == 0x14) { pw = 128; ph = 128; }
    u32 width = tbw * 64u;
    if (width < tw) width = tw;
    u32 s = gs_vram_range_stamp(tbp * 256u, ((width + pw - 1u) / pw) * ((th + ph - 1u) / ph) * 8192u);
    if (psm == 0x13 || psm == 0x14) {
        const u32 c = gs_vram_range_stamp(cbp * 256u, 8192u);
        if (c > s) s = c;
    }
    return s;
}

#if JAK_SPRITE_MIPS
/* Level lv of a sprite texture as OpenGOAL's texture pool makes its levels
 * (glGenerateMipmap: each texel the average of the 2x2 below it), read
 * from level lv-1 in the PICA's tiled order. */
static void sprite_mip_level(C3D_Tex *t, u32 lv, u32 w0, u32 h0)
{
    const u8 *src = C3D_Tex2DGetImagePtr(t, (int)lv - 1, NULL);
    u8 *dst = C3D_Tex2DGetImagePtr(t, (int)lv, NULL);
    const u32 sw = w0 >> (lv - 1u), dw = w0 >> lv, dh = h0 >> lv;
    for (u32 y = 0; y < dh; ++y)
        for (u32 x = 0; x < dw; ++x) {
            u32 sum[4] = {0, 0, 0, 0};
            for (u32 k = 0; k < 4u; ++k) {
                const u32 sx = 2u * x + (k & 1u), sy = 2u * y + (k >> 1);
                const u8 *sp = src + 4u * (64u * ((sy >> 3) * (sw >> 3) + (sx >> 3)) + sprite_morton(sx, sy));
                for (u32 c = 0; c < 4u; ++c) sum[c] += sp[c];
            }
            u8 *dp = dst + 4u * (64u * ((y >> 3) * (dw >> 3) + (x >> 3)) + sprite_morton(x, y));
            for (u32 c = 0; c < 4u; ++c) dp[c] = (u8)((sum[c] + 2u) >> 2);
        }
}
#endif

static const C3D_Tex *sprite_texture(u64 tex0)
{
    /* TCC, TFX and CLD do not change the texels */
    const u64 key = tex0 & ~((7ull << 34) | (7ull << 61));
    if (!gs_tex0_available(tex0)) { sprite_stats.no_tex++; return NULL; }
    const u32 stamp = sprite_tex_stamp(tex0);
    SpriteTex *e = NULL, *slot = NULL, *old = NULL;
    for (u32 i = 0; i < SPRITE_TEX_N; ++i) {
        SpriteTex *t = &sprite_tex[i];
        if (t->live && t->key == key && t->stamp == stamp) { e = t; break; }
        /* this texture as it was before its VRAM changed: no use any more, so
           its slot goes first. Taking a fresh slot each time instead, a
           texture that changes every frame filled all 64 with copies of
           itself (run 7: the title's text, over 30 MB of linear memory in 44
           frames, and then no room for any texture). */
        if (t->live && t->key == key && t->used <= sprite_tex_prev) old = t;
        if (!t->live) { if (!slot || slot->live) slot = t; }
        else if (t->used <= sprite_tex_prev && (!slot || (slot->live && t->used < slot->used))) slot = t;
    }
    if (!e) {
        if (old) slot = old;
        /* a new texture, or new texels for one: never into a slot the GPU
           may still be reading */
        if (!slot) { sprite_stats.tex_full++; return NULL; }
        const u32 tw = 1u << ((tex0 >> 26) & 0xF), th = 1u << ((tex0 >> 30) & 0xF);
        if (tw > 512u || th > 512u) { sprite_stats.bad_tex++; return NULL; }
        if (sprite_rgba_px < tw * th) {
            free(sprite_rgba);
            sprite_rgba = malloc(4u * tw * th);
            sprite_rgba_px = sprite_rgba ? tw * th : 0;
            if (!sprite_rgba) { sprite_stats.bad_tex++; return NULL; }
        }
        u32 w = 0, h = 0;
        if (!gs_decode_tex0(tex0, sprite_rgba, &w, &h) || w != tw || h != th) { sprite_stats.bad_tex++; return NULL; }
        /* PICA textures are 8..1024 texels a side */
        const u32 pw = w < 8u ? 8u : w, ph = h < 8u ? 8u : h;
        e = slot;
        if (e->live && (e->w != pw || e->h != ph)) { C3D_TexDelete(&e->tex); e->live = false; }
        if (!e->live) {
#if JAK_SPRITE_MIPS
            if (!C3D_TexInitMipmap(&e->tex, (u16)pw, (u16)ph, GPU_RGBA8)) { sprite_stats.bad_tex++; return NULL; }
            e->levels = e->tex.maxLevel;
#else
            if (!C3D_TexInit(&e->tex, (u16)pw, (u16)ph, GPU_RGBA8)) { sprite_stats.bad_tex++; return NULL; }
#endif
            e->live = true; e->w = (u16)pw; e->h = (u16)ph;
        }
        u8 *d = e->tex.data;
        /* The PICA takes its first row in memory as the one at t = 1, the
           GS its first at t = 0: stored bottom row first, the game's own t
           is right as it is (as tools/bg3 stores the level textures, and as
           run 5's OCEANGPU check measured: the other way up, every sprite,
           sky and ocean texture was upside down). */
        if (pw == w && ph == h) { /* every texture but the ones under 8 texels a side */
            u32 *t = (u32 *)d;
            for (u32 ty = 0; ty < h; ty += 8u)
                for (u32 tx = 0; tx < w; tx += 8u) {
                    const u32 *s = sprite_rgba + (h - 1u - ty) * w + tx;
                    for (u32 k = 0; k < 64u; ++k) /* k: x and y bits interleaved, x first */
                        *t++ = __builtin_bswap32(*(s + ((k & 1u) | ((k >> 1) & 2u) | ((k >> 2) & 4u)) -
                                                   w * (((k >> 1) & 1u) | ((k >> 2) & 2u) | ((k >> 3) & 4u))));
                }
        } else
        for (u32 y = 0; y < ph; ++y)
            for (u32 x = 0; x < pw; ++x) {
                const u32 v = sprite_rgba[((ph - 1u - y) * h / ph) * w + x * w / pw];
                const u32 at = 4u * (64u * ((y >> 3) * (pw >> 3) + (x >> 3)) + sprite_morton(x, y));
                d[at] = (u8)(v >> 24); d[at + 1] = (u8)(v >> 16); d[at + 2] = (u8)(v >> 8); d[at + 3] = (u8)v;
            }
#if JAK_SPRITE_MIPS
        for (u32 lv = 1; lv <= e->levels; ++lv)
            sprite_mip_level(&e->tex, lv, pw, ph);
#endif
        C3D_TexFlush(&e->tex);
        e->key = key;
        e->stamp = stamp;
        sprite_stats.decoded++;
    }
    e->used = ++sprite_tex_clock;
    return &e->tex;
}

/* The texture pool's near and common segments (in 256-byte blocks). The
 * game re-uploads them all through the frame (level pages, the start-menu
 * HUD page) from the draw hook. Without JAK_TEX_UPLOAD the port does not
 * run those uploads, so its VRAM model does not hold what the PS2 would
 * have there when the sprite bucket draws: sprites textured from them are
 * skipped and counted rather than drawn with whatever page was there last.
 * With it, the VRAM model holds the frame's last uploads, which is what the
 * PS2 holds at the sprite bucket (the common-page bucket comes just before
 * it). Permanent pages (effects, the gameplay HUD) live outside both. */
static u32 sprite_shared_lo[2], sprite_shared_hi[2];
static void sprite_read_pool(void)
{
    sprite_shared_lo[0] = sprite_shared_hi[0] = sprite_shared_lo[1] = sprite_shared_hi[1] = 0;
    static u32 pool_t;
    if (!pool_t) pool_t = gk_type_offset("texture-pool");
    const u32 pool = gk_sym_value("*texture-pool*");
    if (!pool_t || !source_vs_span(pool, 32) || source_vs_word(pool - 4) != pool_t) {
        /* unknown layout: treat all of VRAM as shared, draw nothing wrong */
        sprite_shared_lo[0] = 0; sprite_shared_hi[0] = 0x4000u;
        return;
    }
    for (unsigned i = 0; i < 2; ++i) {
        const u32 dest = source_vs_word(pool + 16u + 8u * i), size = source_vs_word(pool + 20u + 8u * i);
        sprite_shared_lo[i] = dest / 64u;
        sprite_shared_hi[i] = (dest + size + 63u) / 64u;
    }
}
static bool sprite_in_shared(u32 block)
{
    for (unsigned i = 0; i < 2; ++i)
        if (block >= sprite_shared_lo[i] && block < sprite_shared_hi[i]) return true;
    return false;
}

/* GS registers as the sprite program leaves them, sprite to sprite. */
static struct { u64 tex0, alpha; u8 linear, wms, wmt, zwrite; } sprite_gs;

static void sprite_apply_adgif(const uint32_t a[5][4])
{
    for (unsigned q = 0; q < 5u; ++q) {
        const u64 d = (u64)a[q][0] | ((u64)a[q][1] << 32);
        switch (a[q][2] & 0xFFu) {
        case 0x06: sprite_gs.tex0 = d; break;                       /* TEX0_1 */
        case 0x14: sprite_gs.linear = (u8)((d >> 5) & 1u); break;  /* TEX1_1 MMAG */
        case 0x08: sprite_gs.wms = (u8)(d & 3u); sprite_gs.wmt = (u8)((d >> 2) & 3u); break; /* CLAMP_1 */
        case 0x4E: sprite_gs.zwrite = (u8)!((d >> 32) & 1u); break; /* ZBUF_1 ZMSK */
        case 0x42: sprite_gs.alpha = d; break;                      /* ALPHA_1 */
        default: break;                                             /* MIPTBP1 and the rest */
        }
    }
}

/* ALPHA_1 (A - B) * C + D as PICA blending. Returns false for forms the
 * PICA cannot do, which then draw as ordinary alpha blending. */
static bool sprite_blend(u64 alpha)
{
    const unsigned A = alpha & 3u, B = (alpha >> 2) & 3u, C = (alpha >> 4) & 3u, D = (alpha >> 6) & 3u;
    const unsigned fix = (unsigned)((alpha >> 32) & 0xFFu);
    if (C == 2u) {
        const unsigned f = fix >= 128u ? 255u : fix * 2u;
        C3D_BlendingColor(f << 24);
    }
    const GPU_BLENDFACTOR cf = C == 0u ? GPU_SRC_ALPHA : C == 1u ? GPU_DST_ALPHA : GPU_CONSTANT_ALPHA;
    const GPU_BLENDFACTOR cfi = C == 0u ? GPU_ONE_MINUS_SRC_ALPHA : C == 1u ? GPU_ONE_MINUS_DST_ALPHA
                                                                     : GPU_ONE_MINUS_CONSTANT_ALPHA;
    /* colour = src * sf + dst * df (or dst * df - src * sf) */
    if (A == 0u && B == 1u && D == 1u)       /* (Cs - Cd) * C + Cd */
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, cf, cfi, GPU_ZERO, GPU_ONE);
    else if (A == 0u && B == 2u && D == 1u)  /* Cs * C + Cd */
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, cf, GPU_ONE, GPU_ZERO, GPU_ONE);
    else if (A == 0u && B == 2u && D == 2u)  /* Cs * C */
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, cf, GPU_ZERO, GPU_ZERO, GPU_ONE);
    else if (A == 2u && B == 0u && D == 1u)  /* Cd - Cs * C */
        C3D_AlphaBlend(GPU_BLEND_REVERSE_SUBTRACT, GPU_BLEND_ADD, cf, GPU_ONE, GPU_ZERO, GPU_ONE);
    else if (A == 1u && B == 2u && D == 0u)  /* Cd * C + Cs */
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE,
                       C == 0u ? GPU_SRC_ALPHA : C == 1u ? GPU_DST_ALPHA : GPU_CONSTANT_ALPHA, GPU_ZERO, GPU_ONE);
    else {
        C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_SRC_ALPHA, GPU_ONE_MINUS_SRC_ALPHA, GPU_ZERO, GPU_ONE);
        return false;
    }
    return true;
}

static void sprite_texenv(bool tcc)
{
    C3D_TexEnv *e = C3D_GetTexEnv(0);
    C3D_TexEnvInit(e);
    /* vertex colour is rgba / 255; the GS takes 128 as 1.0, so * 2 */
    C3D_TexEnvSrc(e, C3D_RGB, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
    C3D_TexEnvFunc(e, C3D_RGB, GPU_MODULATE);
    C3D_TexEnvScale(e, C3D_RGB, GPU_TEVSCALE_2);
    if (tcc) {
        /* texel alpha was decoded as min(1, a / 128) */
        C3D_TexEnvSrc(e, C3D_Alpha, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
        C3D_TexEnvFunc(e, C3D_Alpha, GPU_MODULATE);
    } else {
        C3D_TexEnvSrc(e, C3D_Alpha, GPU_PRIMARY_COLOR, 0, 0);
        C3D_TexEnvFunc(e, C3D_Alpha, GPU_REPLACE);
    }
    C3D_TexEnvScale(e, C3D_Alpha, GPU_TEVSCALE_2);
    C3D_TexEnvInit(C3D_GetTexEnv(1));
}

static u8 sprite_byte(float f)
{
    /* the VU's ftoi, then the low byte the GS takes */
    if (!(f > -2147483648.f && f < 2147483648.f)) return 0;
    return (u8)((int32_t)f & 0xFF);
}

/* Build this frame's vertices and runs from the captured chunks. */
static void sprite_build(SpriteVtx *vb, float hud_ox, float hud_oy, float hud_sx, float hud_sy)
{
    sprite_run_count = 0;
    sprite_gs.tex0 = 0;
    sprite_gs.alpha = 0x44; /* (Cs - Cd) * As + Cd */
    sprite_gs.linear = 1;
    sprite_gs.wms = sprite_gs.wmt = 1; /* sprite-draw's CLAMP_1: clamp, clamp */
    sprite_gs.zwrite = 0;
    static SpriteCtx ctx;
    u32 ctx_id = 0xffffffffu, out = 0;
    u64 last_tex0 = ~0ull;
    const C3D_Tex *last_tex = NULL;
    sprite_read_pool();
    for (u32 ci = 0; ci < gs_sprite_chunk_count; ++ci) {
        const gs_sprite_chunk *ch = &gs_sprite_chunks[ci];
        sprite_stats.chunks++;
        if (ch->ctx != ctx_id) {
            ctx_id = ch->ctx;
            sprite_ctx_from_vu(&ctx, (const uint32_t (*)[4])gs_sprite_ctxs[ctx_id].qw);
        }
        const bool hud = ch->program == SPRITE_PROG_HUD;
        for (u32 i = 0; i < ch->count; ++i) {
            const gs_sprite_rec *r = &gs_sprites[ch->first + i];
            sprite_stats.sprites++;
            sprite_apply_adgif((const uint32_t (*)[4])r->adgif);
            SpriteCorner cr[4];
            float fade;
            const int why = sprite_corners(&ctx, ch->program, (const uint32_t (*)[4])r->vec, cr, &fade);
            if (why != SPRITE_OK) {
                if (why == SPRITE_BEHIND) sprite_stats.behind++;
                else if (why == SPRITE_BAD_FLAG) sprite_stats.bad_flag++;
                else if (why == SPRITE_BAD_MATRIX) sprite_stats.bad_matrix++;
                else sprite_stats.bad_number++;
                continue;
            }
            float col[4];
            memcpy(col, r->vec[2], 16);
            u8 c[4] = {sprite_byte(col[0]), sprite_byte(col[1]), sprite_byte(col[2]), sprite_byte(col[3])};
            c[3] = (u8)(c[3] * fade + 0.5f);
            const bool tcc = (sprite_gs.tex0 >> 34) & 1u;
            if (sprite_gs.tex0 != last_tex0) {
                last_tex0 = sprite_gs.tex0;
                const u32 tbp = (u32)(sprite_gs.tex0 & 0x3FFF), cbp = (u32)((sprite_gs.tex0 >> 37) & 0x3FFF);
                const u32 psm = (u32)((sprite_gs.tex0 >> 20) & 0x3F);
                if (!JAK_TEX_UPLOAD &&
                    (sprite_in_shared(tbp) || ((psm == 0x13 || psm == 0x14) && sprite_in_shared(cbp)))) {
                    sprite_stats.shared_vram++;
                    last_tex = NULL;
                } else
                    last_tex = sprite_texture(sprite_gs.tex0);
            }
            const C3D_Tex *tex = last_tex;
            if (!tex) { sprite_stats.untextured++; continue; }
            /* CLAMP_1: 0 repeats; clamp and the region modes clamp here */
            const u8 cs = sprite_gs.wms != 0u, ct = sprite_gs.wmt != 0u;
            const u64 key = sprite_gs.tex0 & ~((7ull << 61));
            SpriteRun *run = sprite_run_count ? &sprite_runs[sprite_run_count - 1] : NULL;
            if (!run || run->first + run->count != out || run->tex_key != key || run->tex != tex ||
                run->alpha != sprite_gs.alpha || run->zwrite != sprite_gs.zwrite || run->hud != hud ||
                run->tcc != tcc || run->linear != sprite_gs.linear || run->clamp_s != cs || run->clamp_t != ct) {
                if (sprite_run_count >= SPRITE_MAX_RUNS) { sprite_stats.run_overflow++; continue; }
                run = &sprite_runs[sprite_run_count++];
                run->first = out; run->count = 0; run->tex_key = key; run->tex = tex;
                run->alpha = sprite_gs.alpha; run->zwrite = sprite_gs.zwrite; run->hud = hud; run->tcc = tcc;
                run->linear = sprite_gs.linear; run->clamp_s = cs; run->clamp_t = ct;
            }
            SpriteVtx *v = vb + 4u * out;
            for (int k = 0; k < 4; ++k) {
                if (hud) {
                    v[k].p[0] = 40.f + (cr[k].p[0] - hud_ox) * hud_sx;
                    v[k].p[1] = (cr[k].p[1] - hud_oy) * hud_sy;
                    v[k].p[2] = 0.f;
                } else {
                    v[k].p[0] = cr[k].p[0]; v[k].p[1] = cr[k].p[1]; v[k].p[2] = cr[k].p[2];
                }
                v[k].t[0] = cr[k].st[0];
                v[k].t[1] = cr[k].st[1];
                memcpy(v[k].c, c, 4);
            }
            run->count++;
            out++;
            if (hud) { sprite_stats.hud++; sprite_hud_drawn_seq = gs_frames_submitted(); }
        }
    }
    sprite_stats.drawn += out;
    GSPGPU_FlushDataCache(vb, sizeof(SpriteVtx) * 4u * (out ? out : 1u));
}

/* Did the game's own HUD sprites draw for the frame on screen? The port's
 * own Eco dial steps aside when they did. */
static bool sprite_hud_owned(void)
{
    return sprite_ready && sprite_hud_drawn_seq == gs_frames_submitted();
}

static void sprite_draw_runs(bool hud, const C3D_Mtx *clip)
{
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, sprite_u_clip, clip);
    if (hud) C3D_DepthTest(false, GPU_ALWAYS, GPU_WRITE_COLOR);
    int last_tcc = -1;
    for (u32 i = 0; i < sprite_run_count; ++i) {
        const SpriteRun *r = &sprite_runs[i];
        if ((bool)r->hud != hud || !r->count) continue;
        sprite_stats.runs++;
        if ((int)r->tcc != last_tcc) { sprite_texenv(r->tcc); last_tcc = r->tcc; }
        if (!sprite_blend(r->alpha)) sprite_stats.blend_other++;
        C3D_Tex *t = (C3D_Tex *)r->tex;
        /* filter and wrap go to the GPU when the texture is bound */
        C3D_TexSetFilter(t, r->linear ? GPU_LINEAR : GPU_NEAREST, r->linear ? GPU_LINEAR : GPU_NEAREST);
#if JAK_SPRITE_MIPS
        {
            /* filtered: linear-mipmap-linear over the levels, as OpenGOAL
             * samples them; unfiltered: level 0, as its GL_NEAREST */
            const SpriteTex *st = (const SpriteTex *)((const u8 *)t - offsetof(SpriteTex, tex));
            t->maxLevel = r->linear ? st->levels : 0;
            C3D_TexSetFilterMipmap(t, GPU_LINEAR);
        }
#endif
        C3D_TexSetWrap(t, r->clamp_s ? GPU_CLAMP_TO_EDGE : GPU_REPEAT, r->clamp_t ? GPU_CLAMP_TO_EDGE : GPU_REPEAT);
        C3D_TexBind(0, t);
        const u16 *idx = sprite_ib + 6u * r->first;
        if (hud || !r->zwrite) {
            if (!hud) C3D_DepthTest(true, GPU_GEQUAL, GPU_WRITE_COLOR);
            C3D_AlphaTest(false, GPU_ALWAYS, 0);
            C3D_DrawElements(GPU_TRIANGLES, (int)(6u * r->count), C3D_UNSIGNED_SHORT, idx);
        } else {
            /* TEST: alpha >= 38 (of 128) passes; failing pixels keep their
               colour (FB_ONLY) but write no depth. 38/128 of full scale. */
            const int ref = (38 * 255 + 64) / 128;
            C3D_DepthTest(true, GPU_GEQUAL, GPU_WRITE_ALL);
            C3D_AlphaTest(true, GPU_GEQUAL, ref);
            C3D_DrawElements(GPU_TRIANGLES, (int)(6u * r->count), C3D_UNSIGNED_SHORT, idx);
            C3D_DepthTest(true, GPU_GEQUAL, GPU_WRITE_COLOR);
            C3D_AlphaTest(true, GPU_LESS, ref);
            C3D_DrawElements(GPU_TRIANGLES, (int)(6u * r->count), C3D_UNSIGNED_SHORT, idx);
        }
    }
}

#if JAK_SPRITE_DISTORT
#include "ocean_math.h"
/* The distortion (heat haze) sprites: each is a fan of slices around a
 * window point, drawn as one strip of outer, outer, inner, inner, centre
 * per slice (the sprite-distort VU1 program's order); the outer ring
 * samples the picture where it is drawn and the inner ring samples it at
 * another radius, which bends what is behind. The PS2 samples its own
 * framebuffer; the port copies the picture drawn so far (GX texture copy
 * after a command-list split) and samples that. Window points and sample
 * points go back to world points with the game's camera (as the ocean's
 * do, ocean_math.h), then through the port's camera, so the haze stands
 * where the world under it is drawn. */
#define DISTORT_MAX_VERTS (GS_MAX_DISTORT * 45u)
#define DISTORT_MAX_IDX (GS_MAX_DISTORT * 159u)
static SpriteVtx *distort_vb[2];
static u16 *distort_ib[2];
static C3D_Tex distort_fb;
static bool distort_fb_ok, distort_init_done;
static struct { u32 frames, sprites, tris, no_camera, bad_shape, no_tex, copies, dropped, bad; } distort_stats;

static bool distort_camera(OceanCamera *c)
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

static void distort_xform(const C3D_Mtx *m, const double p[3], float out[4])
{
    for (int i = 0; i < 4; ++i)
        out[i] = m->r[i].x * (float)p[0] + m->r[i].y * (float)p[1] + m->r[i].z * (float)p[2] + m->r[i].w;
}

static void sprite_distort_draw(const C3D_Mtx *clip, float ox, float oy, u32 frame)
{
    distort_stats.dropped += gs_distort_dropped;
    distort_stats.bad += gs_distort_bad;
    if (!gs_distort_count) return;
    distort_stats.frames++;
    if (!distort_init_done) {
        distort_init_done = true;
        distort_vb[0] = linearAlloc(sizeof(SpriteVtx) * DISTORT_MAX_VERTS);
        distort_vb[1] = linearAlloc(sizeof(SpriteVtx) * DISTORT_MAX_VERTS);
        distort_ib[0] = linearAlloc(sizeof(u16) * DISTORT_MAX_IDX);
        distort_ib[1] = linearAlloc(sizeof(u16) * DISTORT_MAX_IDX);
        distort_fb_ok = distort_vb[0] && distort_vb[1] && distort_ib[0] && distort_ib[1] &&
                        C3D_TexInitVRAM(&distort_fb, 256, 512, GPU_RGBA8);
    }
    C3D_FrameBuf *fb = C3D_GetFrameBuf();
    if (!distort_fb_ok || !fb || !fb->colorBuf || fb->colorFmt != GPU_RB_RGBA8 || fb->width > 256u ||
        fb->height > 512u) {
        distort_stats.no_tex += gs_distort_count;
        return;
    }
    OceanCamera cam;
    if (!distort_camera(&cam)) { distort_stats.no_camera += gs_distort_count; return; }
    SpriteVtx *vb = distort_vb[frame & 1u];
    u16 *ib = distort_ib[frame & 1u];
    u32 nv = 0, ni = 0;
    const float fbw = (float)fb->width, fbh = (float)fb->height;
    u8 col[4];
    for (int c = 0; c < 4; ++c) col[c] = (u8)(gs_distort_color[c] > 255u ? 255u : gs_distort_color[c]);
    for (u32 i = 0; i < gs_distort_count; ++i) {
        const gs_distort_rec *d = &gs_distorts[i];
        const u32 flag = d->flag;
        if (flag < 3u || flag > 11u) { distort_stats.bad_shape++; continue; }
        const int ei0 = (int)gs_distort_ientry[flag - 3u] - 352;
        if (ei0 < 0 || ei0 + 2 * (int)flag + 2 > 128) { distort_stats.bad_shape++; continue; }
        /* the strip's points: window position and sample point */
        float pos[45][3], st[45][2];
        u32 strip[55], np = 0, ns = 0;
        pos[0][0] = d->xyz[0]; pos[0][1] = d->xyz[1]; pos[0][2] = d->xyz[2];
        st[0][0] = d->st[0]; st[0][1] = d->st[1];
        np = 1;
        int ei = ei0;
        for (u32 k = 0; k < flag; ++k) {
            const float *e6 = gs_distort_entry[ei], *e7 = gs_distort_entry[ei + 1];
            const float *e8 = gs_distort_entry[ei + 2], *e9 = gs_distort_entry[ei + 3];
            ei += 2;
            const float rad[4] = {d->r[0], d->r[0], d->r[1], d->r[1]};
            const float srad[4] = {d->r[0], d->r[0], d->r[2], d->r[2]};
            const float *pe[4] = {e6, e8, e6, e8}, *se[4] = {e7, e9, e7, e9};
            for (u32 j = 0; j < 4u; ++j) {
                for (u32 a = 0; a < 3u; ++a) pos[np][a] = pe[j][a] * rad[j] + d->xyz[a];
                for (u32 a = 0; a < 2u; ++a) st[np][a] = se[j][a] * srad[j] + d->st[a];
                strip[ns++] = np++;
            }
            strip[ns++] = 0;
        }
        if (nv + np > DISTORT_MAX_VERTS || ni + 3u * (ns - 2u) > DISTORT_MAX_IDX) { distort_stats.dropped++; break; }
        /* At one window depth the window-to-world map is affine (that depth
         * is a plane parallel to the image plane), so points at the
         * centre's depth use the map three solves give; others solve. */
        double c0[3], cx[3], cy[3];
        bool ok = ocean_unproject_window(&cam, d->xyz[0], d->xyz[1], d->xyz[2], c0) &&
                  ocean_unproject_window(&cam, d->xyz[0] + 64.0, d->xyz[1], d->xyz[2], cx) &&
                  ocean_unproject_window(&cam, d->xyz[0], d->xyz[1] + 64.0, d->xyz[2], cy);
        for (u32 a = 0; a < 3u && ok; ++a) { cx[a] = (cx[a] - c0[a]) / 64.0; cy[a] = (cy[a] - c0[a]) / 64.0; }
        for (u32 j = 0; j < np && ok; ++j) {
            double w[3], sw[3];
            /* the sample point: texel (s * 512, t * 256) of the 512-wide
               framebuffer is window (that + XYOFFSET), at the point's depth */
            const double sx = st[j][0] * 512.0 + ox, sy = st[j][1] * 256.0 + oy;
            if (pos[j][2] == d->xyz[2]) {
                for (u32 a = 0; a < 3u; ++a) {
                    w[a] = c0[a] + cx[a] * (pos[j][0] - d->xyz[0]) + cy[a] * (pos[j][1] - d->xyz[1]);
                    sw[a] = c0[a] + cx[a] * (sx - d->xyz[0]) + cy[a] * (sy - d->xyz[1]);
                }
            } else {
                ok = ocean_unproject_window(&cam, pos[j][0], pos[j][1], pos[j][2], w) &&
                     ocean_unproject_window(&cam, sx, sy, pos[j][2], sw);
            }
            if (!ok) break;
            SpriteVtx *v = &vb[nv + j];
            v->p[0] = (float)w[0]; v->p[1] = (float)w[1]; v->p[2] = (float)w[2];
            float c4[4];
            distort_xform(clip, sw, c4);
            if (!(c4[3] > 0.f)) { ok = false; break; }
            /* framebuffer pixel of that point, as a coordinate in the copy */
            v->t[0] = (c4[0] / c4[3] * 0.5f + 0.5f) * fbw / 256.f;
            /* the buffer's first row is the window's y = +1, and a texture's
               first row is at t = 1 */
            v->t[1] = 1.f - (0.5f - c4[1] / c4[3] * 0.5f) * fbh / 512.f;
#if defined(JAK_PS2_MENU) && JAK_PS2_MENU
            v->t[0] += (float)screen_vx / 256.f; /* the picture was moved */
            v->t[1] += (float)screen_vy / 512.f;
#endif
            memcpy(v->c, col, 4);
        }
        if (!ok) { distort_stats.no_camera++; continue; }
        for (u32 j = 2; j < ns; ++j) {
            ib[ni++] = (u16)(nv + strip[j - 2]);
            ib[ni++] = (u16)(nv + strip[j - 1]);
            ib[ni++] = (u16)(nv + strip[j]);
            distort_stats.tris++;
        }
        nv += np;
        distort_stats.sprites++;
    }
    if (!ni) return;
    /* the picture so far into the copy: finish the queued drawing, then a
       texture copy of the colour buffer (rows of 8-pixel tiles, padded
       from the buffer's width to the copy's 256) */
    const u32 row = fb->width * 8u * 4u;
    /* in a frame this is citro3d's split, then the copy queued after it */
    C3D_SyncTextureCopy((u32 *)fb->colorBuf, GX_BUFFER_DIM(row >> 4, 0), (u32 *)distort_fb.data,
                        GX_BUFFER_DIM(row >> 4, (256u * 8u * 4u - row) >> 4), row * (fb->height / 8u),
                        GX_TRANSFER_RAW_COPY(1));
    distort_stats.copies++;
    GSPGPU_FlushDataCache(vb, nv * sizeof(SpriteVtx));
    GSPGPU_FlushDataCache(ib, ni * sizeof(u16));
    C3D_BufInfo *bi = C3D_GetBufInfo();
    BufInfo_Init(bi);
    BufInfo_Add(bi, vb, sizeof(SpriteVtx), 3, 0x210);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, sprite_u_clip, clip);
    sprite_texenv(false);
    if (!sprite_blend(gs_distort_alpha)) sprite_stats.blend_other++;
    C3D_TexSetFilter(&distort_fb, GPU_LINEAR, GPU_LINEAR);
    C3D_TexSetWrap(&distort_fb, GPU_CLAMP_TO_EDGE, GPU_CLAMP_TO_EDGE);
    C3D_TexBind(0, &distort_fb);
    C3D_DepthTest(true, GPU_GEQUAL, GPU_WRITE_COLOR); /* ZBUF zmsk: no depth write */
    C3D_AlphaTest(false, GPU_ALWAYS, 0);
    C3D_DrawElements(GPU_TRIANGLES, (int)ni, C3D_UNSIGNED_SHORT, ib);
    if (distort_stats.frames % 120u == 0u) {
        gk_logf("DISTORT frames=%lu sprites=%lu tris=%lu copies=%lu no_camera=%lu bad_shape=%lu no_tex=%lu "
                "dropped=%lu bad=%lu",
                (unsigned long)distort_stats.frames, (unsigned long)distort_stats.sprites,
                (unsigned long)distort_stats.tris, (unsigned long)distort_stats.copies,
                (unsigned long)distort_stats.no_camera, (unsigned long)distort_stats.bad_shape,
                (unsigned long)distort_stats.no_tex, (unsigned long)distort_stats.dropped,
                (unsigned long)distort_stats.bad);
        const u32 frames = distort_stats.frames;
        memset(&distort_stats, 0, sizeof distort_stats);
        distort_stats.frames = frames;
    }
}
#endif

/* Draw this frame's sprites: world sprites against the depth buffer, then
 * the HUD. proj and view are the port's; world sprites are in game units. */
static void sprite_draw_frame(const C3D_Mtx *proj, const C3D_Mtx *view)
{
#if JAK_SPRITE_DISTORT
    if (!sprite_ready || (!gs_sprite_chunk_count && !gs_distort_count)) return;
#else
    if (!sprite_ready || !gs_sprite_chunk_count) return;
#endif
    sprite_stats.frames++;
    sprite_stats.dropped += gs_sprite_dropped;
    sprite_stats.bad_header += gs_sprite_bad_header;
    sprite_stats.masked += gs_sprite_masked_unpacks;
    float ox, oy;
    gs_screen_offset(&ox, &oy);
    const gs_frame *f = gs_last_frame();
    const float fw = f && f->frame_w ? (float)f->frame_w : 512.f, fh = f && f->frame_h ? (float)f->frame_h : 224.f;
    SpriteVtx *vb = sprite_vb[sprite_stats.frames & 1u];
    float hud_left, hud_width; /* the PS2 window's place on the screen */
    gk_hud_window(&hud_left, &hud_width);
    const float hud_sx = hud_width / fw;
    sprite_build(vb, ox - (hud_left - 40.f) / hud_sx, oy, hud_sx, 240.f / fh);
#if JAK_SPRITE_DISTORT
    if (!sprite_run_count && !gs_distort_count) return;
#else
    if (!sprite_run_count) return;
#endif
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

    C3D_Mtx s, pv, clip;
    Mtx_Identity(&s);
    Mtx_Scale(&s, 1.f / 4096.f, 1.f / 4096.f, 1.f / 4096.f);
    Mtx_Multiply(&pv, proj, view);
    Mtx_Multiply(&clip, &pv, &s);
#if JAK_SPRITE_DISTORT
    /* the sprite bucket draws its distortion sprites first */
    sprite_distort_draw(&clip, ox, oy, sprite_stats.frames);
    bi = C3D_GetBufInfo(); /* again: citro3d sends it only after a fresh get */
    BufInfo_Init(bi);
    BufInfo_Add(bi, vb, sizeof(SpriteVtx), 3, 0x210);
#endif
    sprite_draw_runs(false, &clip);
    C3D_Mtx pixel;
    Mtx_OrthoTilt(&pixel, 0.f, 400.f, 240.f, 0.f, 0.f, 1.f, true);
    sprite_draw_runs(true, &pixel);

    /* back to the port's stock program and state for whatever draws next */
    *C3D_GetAttrInfo() = saved_attrs;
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
    if (sprite_stats.frames % 120u == 1u)
        gk_logf("SPRITE frames=%lu chunks=%lu sprites=%lu drawn=%lu hud=%lu runs=%lu behind=%lu "
                "bad_flag=%lu bad_matrix=%lu bad_number=%lu no_tex=%lu bad_tex=%lu tex_full=%lu untextured=%lu shared_vram=%lu decoded=%lu "
                "blend_other=%lu run_overflow=%lu dropped=%lu bad_header=%lu masked=%lu",
                (unsigned long)sprite_stats.frames, (unsigned long)sprite_stats.chunks,
                (unsigned long)sprite_stats.sprites, (unsigned long)sprite_stats.drawn,
                (unsigned long)sprite_stats.hud, (unsigned long)sprite_stats.runs,
                (unsigned long)sprite_stats.behind, (unsigned long)sprite_stats.bad_flag,
                (unsigned long)sprite_stats.bad_matrix, (unsigned long)sprite_stats.bad_number,
                (unsigned long)sprite_stats.no_tex, (unsigned long)sprite_stats.bad_tex,
                (unsigned long)sprite_stats.tex_full, (unsigned long)sprite_stats.untextured,
                (unsigned long)sprite_stats.shared_vram,
                (unsigned long)sprite_stats.decoded, (unsigned long)sprite_stats.blend_other,
                (unsigned long)sprite_stats.run_overflow, (unsigned long)sprite_stats.dropped,
                (unsigned long)sprite_stats.bad_header, (unsigned long)sprite_stats.masked);
}
#endif
