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
 * The far, mid and near ocean: the triangles drawn on screen in the two
 * buckets are kept by gs_ps2.c; drawing them is the next part of this
 * file. Not done yet, and counted in the log: the mid and near VU1
 * programs (their MSCALs are counted), drawing the ocean on screen, the
 * texture's mipmaps.
 * Included from main.c after native-shadow.inc. */
#if JAK_OCEAN
#if !(JAK_SPRITE && JAK_TIME_OF_DAY && JAK_MIPS2C && JAK_MIPS2C_OCEAN)
#error "JAK_OCEAN needs JAK_SPRITE, JAK_TIME_OF_DAY and JAK_MIPS2C_OCEAN (the ocean's mips2c helpers)"
#endif

int gk_ocean_tex_mscal(void *vu_mem, uint32_t prog, uint32_t top);
uint32_t gk_ocean_tex_strip_gif(uint32_t strip, uint32_t (*out)[4]);
int gk_ocean_tex_grid_ok(void);

static struct {
    u32 frames, tex_runs, tex_bad, tex_grid, mid_mscals, near_mscals, other_mscals;
} ocean_stats;

/* One MSCAL in an ocean bucket (called by gs_ps2.c in the chain walk). */
static int ocean_vu1_hook(int bucket, uint32_t ofst, void *vu_mem, uint32_t prog, uint32_t top)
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
    if (ofst == 0x76u && bucket == 4) ocean_stats.mid_mscals++;
    else if (ofst == 0x10u && bucket == 63) ocean_stats.near_mscals++;
    else ocean_stats.other_mscals++;
    return 0;
}

static void ocean_gfx_init(void)
{
    gs_set_ocean_hook(ocean_vu1_hook);
    gk_logf("OCEAN hook ready=1");
}

/* Once a frame, after the chain walk: the log line every 120 frames. */
static void ocean_frame_log(void)
{
    ocean_stats.frames++;
    if (ocean_stats.frames % 120u != 1u) return;
    gk_logf("OCEAN frames=%lu tex_runs=%lu tex_bad=%lu tex_grid=%lu batches=%lu tex_tris=%lu tex_px=%lu "
            "tex_unsupported=%lu tex_dropped=%lu screen_tris=%lu screen_dropped=%lu mscals=%lu mid=%lu near=%lu "
            "other=%lu (not drawn yet: mid and near programs, the ocean on screen, mipmaps)",
            (unsigned long)ocean_stats.frames, (unsigned long)ocean_stats.tex_runs, (unsigned long)ocean_stats.tex_bad,
            (unsigned long)ocean_stats.tex_grid, (unsigned long)gs_ocean_tex_batches,
            (unsigned long)gs_ocean_tex_tris, (unsigned long)gs_ocean_tex_pixels,
            (unsigned long)gs_ocean_tex_unsupported, (unsigned long)gs_ocean_tex_dropped,
            (unsigned long)gs_ocean_tri_count, (unsigned long)gs_ocean_dropped, (unsigned long)gs_ocean_mscals,
            (unsigned long)ocean_stats.mid_mscals, (unsigned long)ocean_stats.near_mscals,
            (unsigned long)ocean_stats.other_mscals);
}
#endif
