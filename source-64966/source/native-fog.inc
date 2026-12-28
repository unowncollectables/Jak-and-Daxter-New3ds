/* The game's fog for the port's renderers (JAK_FOG). Included from main.c
 * before the renderers that use it. */
#if JAK_FOG
#if !JAK_BG3
#error JAK_FOG needs JAK_BG3
#endif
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
    fog_now.valid = true;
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
