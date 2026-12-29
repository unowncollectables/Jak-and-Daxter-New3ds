/* Where each frame of a level goes (JAK_FRAME_TRACE): the whole time from
 * one frame's end to the next, cut at the points below, so the parts add up
 * to the frame. TRAINPERF has only Geyser Rock; this line comes for every
 * level, every 120 frames. Included from main.c before the renderers. */
static u32 source_pace_waits __attribute__((unused)); /* frames JAK_FRAME_PACE still waited for the screen */
#if defined(JAK_FRAME_TRACE) && JAK_FRAME_TRACE
#define WORLD_PARTS(X) X(game) X(setup) X(gpu_wait) X(moving_scenery) X(sky) X(far_sea) X(ground_test) \
    X(ground_light) X(ground_draw) X(ground_wind) X(ground_shine) X(characters) X(generic) X(scene) \
    X(port_actors) X(shadows) X(near_sea) X(sprites) X(hud) X(pace) X(frame_end) X(finish)
enum {
#define X(n) WT_##n,
    WORLD_PARTS(X)
#undef X
    WT_PARTS
};
static u64 world_part_ticks[WT_PARTS], world_part_ticks_seen[WT_PARTS], world_lap_from;
static u32 world_time_frames, world_time_words, world_time_gpu_us;
static void world_lap(unsigned part)
{
    const u64 now = svcGetSystemTick();
    world_part_ticks[part] += now - world_lap_from;
    world_lap_from = now;
}
#define WORLD_LAP(n) world_lap(WT_##n)
/* Parts of those parts, for the costly ones: a span from WORLD_SPAN_FROM to
 * WORLD_SPAN_TO in the same block. */
#define WORLD_SPANS(X) X(sea_texture) X(sea_corners) X(ground_colours) X(char_eyes) X(char_bones) X(char_shapes)
enum {
#define X(n) WS_##n,
    WORLD_SPANS(X)
#undef X
    WS_SPANS
};
static u64 world_span_ticks[WS_SPANS];
#define WORLD_SPAN_FROM() const u64 world_span_from = svcGetSystemTick()
#define WORLD_SPAN_TO(n) ((void)(world_span_ticks[WS_##n] += svcGetSystemTick() - world_span_from))
/* At a frame's end; stage and place name the level. The first frame after a
 * change of level (its loading) is left out. */
extern uint64_t gk_process_times(char *line, size_t size, uint32_t frames);
static void world_time_frame(int stage, const char *place, u32 words)
{
    static int last = -1;
    WORLD_LAP(finish);
    if (stage != last) {
        last = stage;
        memset(world_part_ticks, 0, sizeof world_part_ticks);
        memset(world_span_ticks, 0, sizeof world_span_ticks);
        world_time_frames = world_time_words = world_time_gpu_us = 0;
        extern uint64_t gs_bucket_times(char *line, size_t size, uint32_t frames);
        char none[4];
        (void)gs_bucket_times(none, sizeof none, 1u);
        (void)gk_process_times(none, sizeof none, 1u);
        return;
    }
    world_time_words += words;
    if (++world_time_frames < 120u) return;
    static const char *const name[WT_PARTS] = {
#define X(n) #n,
        WORLD_PARTS(X)
#undef X
    };
    char line[640];
    int k = 0;
    u64 all = 0;
    for (unsigned i = 0; i < WT_PARTS; ++i) {
        const u64 us = world_part_ticks[i] * 1000000ULL / 268123480ULL / world_time_frames;
        all += world_part_ticks[i];
        if (k < (int)sizeof line - 40) k += snprintf(line + k, sizeof line - (size_t)k, " %s=%llu", name[i], (unsigned long long)us);
        world_part_ticks_seen[i] = world_part_ticks[i];
        world_part_ticks[i] = 0;
    }
    gk_logf("WORLDPERF %s us per frame: all=%llu%s", place,
            (unsigned long long)(all * 1000000ULL / 268123480ULL / world_time_frames), line);
    {
        /* One line for the first look: the frame, the game's own code, the
           port's drawing, the wait for the GPU and for the screen, and the
           GPU's own time for the frame before (ms in tenths). */
        const u64 f = world_time_frames;
#define WT_MS10(t) ((unsigned long)((t) * 10000ULL / 268123480ULL / f))
        const u64 game = world_part_ticks_seen[WT_game], wait = world_part_ticks_seen[WT_gpu_wait],
                  pace = world_part_ticks_seen[WT_pace];
        const u64 draw = all > game + wait + pace ? all - game - wait - pace : 0;
        const unsigned long frame10 = WT_MS10(all);
        gk_logf("FRAMESPLIT %s fps=%lu.%lu frame_ms=%lu.%lu game_ms=%lu.%lu draw_ms=%lu.%lu gpu_wait_ms=%lu.%lu "
                "vblank_wait_ms=%lu.%lu frame_end_ms=%lu.%lu gpu_ms=%lu.%lu frames_paced=%lu early=%s early_frames=%lu flushes=%lu",
                place, frame10 ? 100000UL / frame10 / 10UL : 0UL, frame10 ? (100000UL / frame10) % 10UL : 0UL,
                frame10 / 10UL, frame10 % 10UL, WT_MS10(game) / 10UL, WT_MS10(game) % 10UL,
                WT_MS10(draw) / 10UL, WT_MS10(draw) % 10UL, WT_MS10(wait) / 10UL, WT_MS10(wait) % 10UL,
                WT_MS10(pace) / 10UL, WT_MS10(pace) % 10UL,
                WT_MS10(world_part_ticks_seen[WT_frame_end]) / 10UL, WT_MS10(world_part_ticks_seen[WT_frame_end]) % 10UL,
                (unsigned long)(world_time_gpu_us / f / 1000UL), (unsigned long)(world_time_gpu_us / f / 100UL % 10UL),
                (unsigned long)source_pace_waits,
#if defined(JAK_GPU_EARLY) && JAK_GPU_EARLY
                gk_gpu_early_on ? "on" : "off", (unsigned long)gk_gpu_early_frames, (unsigned long)gk_gpu_early_flushes);
        gk_gpu_early_frames = gk_gpu_early_flushes = 0;
#else
                "not built", 0UL, 0UL);
#endif
#undef WT_MS10
        source_pace_waits = 0;
    }
    gk_logf("WORLDPERF %s gpu_us=%lu command_words=%lu", place, (unsigned long)(world_time_gpu_us / world_time_frames),
            (unsigned long)(world_time_words / world_time_frames));
    {
        static const char *const part[WS_SPANS] = {
#define X(n) #n,
            WORLD_SPANS(X)
#undef X
        };
        k = 0;
        for (unsigned i = 0; i < WS_SPANS; ++i) {
            k += snprintf(line + k, sizeof line - (size_t)k, " %s=%llu", part[i],
                          (unsigned long long)(world_span_ticks[i] * 1000000ULL / 268123480ULL / world_time_frames));
            world_span_ticks[i] = 0;
        }
        gk_logf("WORLDPERF %s inside those, us per frame:%s", place, line);
    }
    /* the part of the game's time that reads its draw lists, by bucket */
    extern uint64_t gs_bucket_times(char *line, size_t size, uint32_t frames);
    char buckets[320];
    const u64 walk = gs_bucket_times(buckets, sizeof buckets, world_time_frames);
    if (walk)
        gk_logf("WORLDPERF %s draw_lists us per frame: all=%llu%s", place,
                (unsigned long long)(walk * 1000000ULL / 268123480ULL / world_time_frames), buckets);
    /* the game's own time, by the type of the process that ran: us a frame /
       runs a frame, the most costly first */
    char types[420];
    const u64 run = gk_process_times(types, sizeof types, world_time_frames);
    if (run)
        gk_logf("WORLDPERF %s processes us/runs per frame: all=%llu%s", place,
                (unsigned long long)(run * 1000000ULL / 268123480ULL / world_time_frames), types);
#if defined(JAK_REAL_CLOCK) && JAK_REAL_CLOCK
    {
        extern uint32_t gk_game_clock_since(uint32_t *real_ms, uint32_t *game_ms, uint32_t *most);
        uint32_t real_ms = 0, game_ms = 0, most = 0;
        const uint32_t n = gk_game_clock_since(&real_ms, &game_ms, &most);
        gk_logf("GAMECLOCK %s frames=%lu real_ms=%lu game_ms=%lu most_refreshes=%lu", place, (unsigned long)n,
                (unsigned long)real_ms, (unsigned long)game_ms, (unsigned long)most);
    }
#endif
#if defined(JAK_VRAM_KEEP) && JAK_VRAM_KEEP
    {
        extern uint32_t gs_kept_sky, gs_kept_eyes, gs_kept_sea, gs_made_sky, gs_made_eyes, gs_made_sea;
        static uint32_t was[6];
        const uint32_t now[6] = {gs_made_sky, gs_kept_sky, gs_made_eyes, gs_kept_eyes, gs_made_sea, gs_kept_sea};
        gk_logf("WORLDPERF %s made/kept in 120 frames: sky=%lu/%lu eyes=%lu/%lu sea_source=%lu/%lu", place,
                (unsigned long)(now[0] - was[0]), (unsigned long)(now[1] - was[1]), (unsigned long)(now[2] - was[2]),
                (unsigned long)(now[3] - was[3]), (unsigned long)(now[4] - was[4]), (unsigned long)(now[5] - was[5]));
        memcpy(was, now, sizeof was);
    }
#endif
    world_time_frames = world_time_words = world_time_gpu_us = 0;
}
#else
#define WORLD_LAP(n) ((void)0)
#define WORLD_SPAN_FROM() ((void)0)
#define WORLD_SPAN_TO(n) ((void)0)
#endif
