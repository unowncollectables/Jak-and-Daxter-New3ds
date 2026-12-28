/* JAK_DIRECT: the game's own 2D on top of the native picture.
 *
 * OpenGOAL draws jak 1's debug (67), debug-no-zbuf (68) and subtitle (69)
 * buckets with its DirectRenderer: whatever the game sends there goes to the
 * screen as the GS would draw it. In jak 1 those buckets carry the HUD's
 * text and counters (hud-classes.gc, text.gc: the Orb, Power Cell and Scout
 * Fly numbers), the pause and progress menus' text, and the subtitles. The
 * native picture had none of it: only the GS raster path, which the port
 * uses when it does not draw the world itself, showed them.
 *
 * gs_ps2.c already keeps every draw of the chain in its frame (gs_frame:
 * window pixels, texture coordinates, colours, TEX0, ALPHA, CLAMP, TEX1's
 * filter and, with this switch, the bucket). Here the draws of those three
 * buckets are drawn over the picture in the PS2 window's place (the 4:3
 * window centred, as the game's HUD sprites are, native-sprite.inc), with
 * their textures from the GS VRAM model through the sprite renderer's
 * texture cache, their blending (ALPHA_1), TCC and decal or modulate.
 * Depth is not tested: the debug bucket's own depth test compares PS2 z,
 * which the port's depth buffer does not hold; the game's HUD and menu text
 * turn the test off anyway (ZTST always). */
#ifndef JAK_DIRECT
#define JAK_DIRECT 0
#endif
#if JAK_DIRECT
#if !JAK_SPRITE
#error JAK_DIRECT needs JAK_SPRITE (its program and texture cache)
#endif
#define DIRECT_MAX_VERTS 12288u
#define DIRECT_MAX_RUNS 512u
static SpriteVtx *direct_vb[2];
static struct { u32 first, count; const gs_draw *d; } direct_runs[DIRECT_MAX_RUNS];
static struct {
    u32 frames, draws, verts, dropped, no_tex, blend_other, tfx_other;
    u64 last_no_tex;
} direct_stats;

static bool direct_bucket(unsigned b) { return b == 67u || b == 68u || b == 69u; }

static void direct_draw_frame(void)
{
    const gs_frame *f = gs_last_frame();
    if (!f || !sprite_ready) return;
    if (!direct_vb[0]) {
        /* the buffers (0.6 MB of linear memory) only once the game first
           draws in these buckets */
        u32 i = 0;
        while (i < f->draws && !(direct_bucket(f->draws_buf[i].bucket) && f->draws_buf[i].count)) ++i;
        if (i == f->draws) return;
        static bool failed;
        if (failed) return;
        direct_vb[0] = linearAlloc(sizeof(SpriteVtx) * DIRECT_MAX_VERTS);
        direct_vb[1] = linearAlloc(sizeof(SpriteVtx) * DIRECT_MAX_VERTS);
        if (!direct_vb[0] || !direct_vb[1]) {
            /* never one buffer without the other: the frames alternate */
            if (direct_vb[0]) linearFree(direct_vb[0]);
            if (direct_vb[1]) linearFree(direct_vb[1]);
            direct_vb[0] = direct_vb[1] = NULL;
            failed = true;
            gk_logf("DIRECT no linear memory for its vertex buffers: not drawn");
            return;
        }
    }
    SpriteVtx *vb = direct_vb[direct_stats.frames & 1u];
    const float fw = f->frame_w ? (float)f->frame_w : 512.f, fh = f->frame_h ? (float)f->frame_h : 224.f;
    float hud_left, hud_width; /* the PS2 window's place on the screen */
    gk_hud_window(&hud_left, &hud_width);
    const float sx = hud_width / fw, sy = 240.f / fh;
    u32 nv = 0, nr = 0;
    for (u32 i = 0; i < f->draws; ++i) {
        const gs_draw *d = &f->draws_buf[i];
        if (!direct_bucket(d->bucket) || !d->count) continue;
        if (nr >= DIRECT_MAX_RUNS || nv + d->count > DIRECT_MAX_VERTS ||
            d->first + d->count > f->verts) { direct_stats.dropped++; continue; }
        direct_runs[nr].first = nv;
        direct_runs[nr].count = d->count;
        direct_runs[nr].d = d;
        nr++;
        bool full = false;
        for (u32 k = 0; k < d->count; ++k) {
            const gs_vert *s = &f->verts_buf[d->first + k];
            SpriteVtx *v = &vb[nv++];
            v->p[0] = hud_left + s->x * sx;
            /* A bar or fade across the whole window (letterbox, blackout) is
               meant for the whole picture, which is 400 wide here and not
               320: its edges go to the screen's. */
            if (k % 3u == 0u && !d->tme) {
                float lo = fw, hi = 0.f;
                for (u32 j = 0; j < 3u && k + j < d->count; ++j) {
                    if (s[j].x < lo) lo = s[j].x;
                    if (s[j].x > hi) hi = s[j].x;
                }
                full = lo <= 0.f && hi >= fw;
            }
            if (full && !d->tme) v->p[0] = s->x <= 0.f ? 0.f : s->x >= fw ? 400.f : v->p[0];
            v->p[1] = s->y * sy;
            v->p[2] = 0.f;
            v->t[0] = s->s;
            v->t[1] = s->t;
            v->c[0] = s->r; v->c[1] = s->g; v->c[2] = s->b; v->c[3] = s->a;
        }
    }
    direct_stats.frames++;
    if (!nr) return;
    direct_stats.draws += nr;
    direct_stats.verts += nv;
    GSPGPU_FlushDataCache(vb, sizeof(SpriteVtx) * nv);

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
    C3D_Mtx pixel;
    Mtx_OrthoTilt(&pixel, 0.f, 400.f, 240.f, 0.f, 0.f, 1.f, true);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER, sprite_u_clip, &pixel);
    C3D_DepthTest(false, GPU_ALWAYS, GPU_WRITE_COLOR);
    C3D_AlphaTest(false, GPU_ALWAYS, 0);
    for (u32 r = 0; r < nr; ++r) {
        const gs_draw *d = direct_runs[r].d;
        if (d->abe) { if (!sprite_blend(d->alpha)) direct_stats.blend_other++; }
        else C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ZERO, GPU_ONE, GPU_ZERO);
        if (d->tme) {
            const C3D_Tex *ct = sprite_texture(d->tex0);
            if (!ct) { direct_stats.no_tex++; direct_stats.last_no_tex = d->tex0; continue; }
            C3D_Tex *t = (C3D_Tex *)ct;
            const unsigned tfx = (unsigned)((d->tex0 >> 35) & 3u);
            const bool tcc = (d->tex0 >> 34) & 1u;
            if (tfx == 1u) {
                /* DECAL: the texel alone (its alpha with TCC, else the vertex's) */
                C3D_TexEnv *e = C3D_GetTexEnv(0);
                C3D_TexEnvInit(e);
                C3D_TexEnvSrc(e, C3D_RGB, GPU_TEXTURE0, 0, 0);
                C3D_TexEnvFunc(e, C3D_RGB, GPU_REPLACE);
                if (tcc) { C3D_TexEnvSrc(e, C3D_Alpha, GPU_TEXTURE0, 0, 0); C3D_TexEnvFunc(e, C3D_Alpha, GPU_REPLACE); }
                else {
                    C3D_TexEnvSrc(e, C3D_Alpha, GPU_PRIMARY_COLOR, 0, 0);
                    C3D_TexEnvFunc(e, C3D_Alpha, GPU_REPLACE);
                    C3D_TexEnvScale(e, C3D_Alpha, GPU_TEVSCALE_2);
                }
                C3D_TexEnvInit(C3D_GetTexEnv(1));
            } else {
                if (tfx) direct_stats.tfx_other++; /* HIGHLIGHT forms: as MODULATE */
                sprite_texenv(tcc);
            }
            C3D_TexSetFilter(t, d->linear ? GPU_LINEAR : GPU_NEAREST, d->linear ? GPU_LINEAR : GPU_NEAREST);
#if JAK_SPRITE_MIPS
            t->maxLevel = 0;
#endif
            C3D_TexSetWrap(t, (d->clamp & 3u) ? GPU_CLAMP_TO_EDGE : GPU_REPEAT,
                           ((d->clamp >> 2) & 3u) ? GPU_CLAMP_TO_EDGE : GPU_REPEAT);
            C3D_TexBind(0, t);
        } else {
            /* untextured: the vertex colour, PS2 scale */
            C3D_TexEnv *e = C3D_GetTexEnv(0);
            C3D_TexEnvInit(e);
            C3D_TexEnvSrc(e, C3D_Both, GPU_PRIMARY_COLOR, 0, 0);
            C3D_TexEnvFunc(e, C3D_Both, GPU_REPLACE);
            C3D_TexEnvScale(e, C3D_Both, GPU_TEVSCALE_2);
            C3D_TexEnvInit(C3D_GetTexEnv(1));
        }
        C3D_DrawArrays(GPU_TRIANGLES, (int)direct_runs[r].first, (int)direct_runs[r].count);
    }

    /* back to the port's stock program and state */
    *C3D_GetAttrInfo() = saved_attrs;
    C3D_BindProgram(&program);
    C3D_TexEnv *env = C3D_GetTexEnv(0);
    C3D_TexEnvInit(env);
    C3D_TexEnvSrc(env, C3D_Both, GPU_TEXTURE0, GPU_PRIMARY_COLOR, 0);
    C3D_TexEnvFunc(env, C3D_Both, GPU_MODULATE);
    C3D_TexEnvInit(C3D_GetTexEnv(1));
    applied_state = 0xFFFFFFFFu;
    bound_tex_id = -2;
    C3D_AlphaTest(false, GPU_ALWAYS, 0);
    C3D_DepthTest(true, GPU_GREATER, GPU_WRITE_ALL);
    C3D_AlphaBlend(GPU_BLEND_ADD, GPU_BLEND_ADD, GPU_ONE, GPU_ZERO, GPU_ONE, GPU_ZERO);
    if (direct_stats.frames % 120u == 1u)
        gk_logf("DIRECT frames=%lu draws=%lu verts=%lu dropped=%lu no_tex=%lu (last %08lx%08lx) blend_other=%lu tfx_other=%lu "
                "window=%lux%lu",
                (unsigned long)direct_stats.frames, (unsigned long)direct_stats.draws,
                (unsigned long)direct_stats.verts, (unsigned long)direct_stats.dropped,
                (unsigned long)direct_stats.no_tex, (unsigned long)(direct_stats.last_no_tex >> 32),
                (unsigned long)(u32)direct_stats.last_no_tex, (unsigned long)direct_stats.blend_other,
                (unsigned long)direct_stats.tfx_other, (unsigned long)f->frame_w, (unsigned long)f->frame_h);
}
#endif
