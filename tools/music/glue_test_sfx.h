/* The effects and spoken hints through the game's own commands, part of
 * glue_test.c with JAK_SFX: made-up banks and voices, both sound services. */
static unsigned hint_events, hints_spoken;
static float movie_volume = -1;
void gk_training_hint_event(const char *n, uint32_t id, unsigned action, unsigned g) { (void)n; (void)id; (void)action; (void)g; hint_events++; }
void gk_training_hint_spoken(const char *n) { CHECK(!strcmp(n, "HINT"), "hint name '%s'", n); hints_spoken++; }
void gk_cinema_voice_volume(float g) { movie_volume = g; }
static uint8_t ee[0x20000];
unsigned char *gk_ee_base = ee;

static void put32(uint8_t *p, uint32_t v) { for (int i = 0; i < 4; ++i) p[i] = (uint8_t)(v >> (8 * i)); }
static void write_file(const char *path, const void *d, size_t n)
{
    char p[1024];
    snprintf(p, sizeof p, "%s/jak3ds/%s", sd, path);
    FILE *f = fopen(p, "wb");
    if (!f) { perror(p); exit(2); }
    fwrite(d, 1, n, f);
    fclose(f);
}
static void bank(unsigned code, const char *name)
{
    uint8_t b[80] = {0};
    b[2] = (uint8_t)code;
    memcpy(b + 16, name, strlen(name));
    gk_native_sfx_loader(b, 80);
}
static uint8_t *play(uint32_t id, const char *name, int volume, int x, int z)
{
    uint8_t *p = cmd(3);
    put32(p + 4, id);
    memcpy(p + 16, name, strlen(name));
    put32(p + 44, (uint32_t)volume);
    put32(p + 48, (uint32_t)x);
    put32(p + 56, (uint32_t)z);
    p[60] = 1;
    return p;
}
static void with_id(unsigned code, uint32_t id) { put32(cmd(code) + 4, id); }
static void ear(void) { cmd(19); }
static double side(double sec, int ch)
{
    const size_t n = (size_t)(sec * 48000) * 2;
    double e = 0;
    for (size_t i = heard_n - n + (size_t)ch; i < heard_n; i += 2) e += (double)heard[i] * heard[i];
    return sqrt(e / (sec * 48000));
}
static int32_t word(unsigned at) { int32_t v; memcpy(&v, ee + 0x10000 + at, 4); return v; }
static unsigned voice_frames; /* 60 Hz frames for which the clock says one ran */
static void run(unsigned n)
{
    while (n--) {
        ear();
        frame();
        if (gk_native_sfx_publish(0x10000) && word(16) >= 0) voice_frames++;
    }
}

static void make_files(void)
{
    static SbkMake m;
    memset(&m, 0, sizeof m);
    /* a steady loop near the listener, falling off to nothing at 100 units */
    mk_cue(&m, "steady", 100, 0, 0, 0, 0, mk_falloff(1, 10, 100));
    mk_tone(&m, 0, 5, 127, -60, 0, 0, 0);
    /* a one-shot of 1120 samples: 23 ms */
    mk_cue(&m, "click", 127, 0, 0, 0, 0, mk_falloff(0, 0, 0));
    mk_tone(&m, 0, 5, 127, -60, 0, 0, 2);
    /* at most one at a time, the newer wins; ambient group */
    mk_cue(&m, "single", 127, 4, 0, 1, 8 | 0x20, mk_falloff(0, 0, 0));
    mk_tone(&m, 0, 5, 127, -60, 0, 0, 0);
    size_t n;
    uint8_t *b = mk_bank(&m, "common", &n);
    write_file("COMMON.SBK", b, n);
    free(b);
    memset(&m, 0, sizeof m);
    mk_cue(&m, "beachy", 127, 0, 0, 0, 0, mk_falloff(0, 0, 0));
    mk_tone(&m, 0, 5, 127, -60, 0, 0, 0);
    b = mk_bank(&m, "beach", &n);
    write_file("BEACH.SBK", b, n);
    free(b);
    /* a voice of 3 seconds in a VAGWAD, the second of its directory */
    enum { BLOCKS = 48000 * 3 / 28 };
    static uint8_t wad[2048 * 2 + 48 + 16 * BLOCKS], dir[4 + 24];
    put32(dir, 2);
    memcpy(dir + 4, "OTHER   ", 8); put32(dir + 12, 0);
    memcpy(dir + 16, "HINT    ", 8); put32(dir + 24, 1);
    uint8_t *v = wad + 2048;
    const uint32_t size = 16 * BLOCKS, rate = 48000;
    memcpy(v, "VAGp", 4);
    for (int i = 0; i < 4; ++i) { v[12 + i] = (uint8_t)(size >> (24 - 8 * i)); v[16 + i] = (uint8_t)(rate >> (24 - 8 * i)); }
    mk_blocks(v + 48, BLOCKS, 0, 60);
    write_file("VAGDIR.AYB", dir, sizeof dir);
    write_file("VAGWAD.ENG", wad, sizeof wad);
    memcpy(v, "VAGf", 4); /* told apart from the English one */
    write_file("VAGWAD.FRE", wad, sizeof wad);
}

static void sfx_checks(const char *dir, int which)
{
    snprintf(sd, sizeof sd, "%s", dir);
    backend = which;
    const char *be = which == GK_CINE_AUDIO_NDSP ? "NDSP" : "CSND";
    heard_n = 0; logs = 0; gaps = 0; q_put = q_get = q_pos = 0; memset(cs, 0, sizeof cs); phys_n = 0;
    make_files();
    bank(0, "common");
    run(30);
    CHECK(logged("COMMON.SBK loaded: 3 sounds"), "%s: bank loaded", be);
    CHECK(loud(0.2) == 0, "%s: silent before a sound", be);

    /* on time: heard within 60 ms of the call */
    const size_t before = heard_n;
    play(0x10001, "click", 1024, 0, 0);
    run(4);
    size_t first = before;
    while (first < heard_n && abs(heard[first]) < 50) first++;
    CHECK(first < heard_n && first - before < 2 * 48 * 60, "%s: click heard after %.1f ms", be, (double)(first - before) / 96.0);
    const double late = (double)(first - before) / 96.0;
    run(30);
    CHECK(loud(0.2) == 0, "%s: a one-shot ends", be);

    /* the game repeats a loop's PLAY each frame; it keeps one voice */
    for (int i = 0; i < 60; ++i) { play(0x10002, "steady", 1024, 0, 0); run(1); }
    const double near = loud(0.3);
    CHECK(near > 100, "%s: loop heard (%f)", be, near);
    /* 1 unit of falloff is 256 of position: half way out, the curve gives a quarter or so on the square law */
    for (int i = 0; i < 30; ++i) { play(0x10002, "steady", 1024, 0, 55 * 256); run(1); }
    CHECK(loud(0.2) < 0.5 * near && loud(0.2) > 10, "%s: quieter with distance (%f of %f)", be, loud(0.2), near);
    /* to the right of the camera (it looks along +z at angle 0) */
    for (int i = 0; i < 30; ++i) { play(0x10002, "steady", 1024, 5 * 256, 0); run(1); }
    const double l1 = side(0.2, 0), r1 = side(0.2, 1);
    for (int i = 0; i < 30; ++i) { play(0x10002, "steady", 1024, -5 * 256, 0); run(1); }
    const double l2 = side(0.2, 0), r2 = side(0.2, 1);
    CHECK((l1 > 1.5 * r1 && r2 > 1.5 * l2) || (r1 > 1.5 * l1 && l2 > 1.5 * r2), "%s: panned %f/%f then %f/%f", be, l1, r1, l2, r2);
    /* past its reach it ends for good, as the overlord ends it */
    for (int i = 0; i < 30; ++i) run(1);
    play(0x10002, "steady", 1024, 0, 200 * 256);
    run(30);
    CHECK(loud(0.2) == 0, "%s: silent past its reach (%f)", be, loud(0.2));

    /* the effects volume, square law, and a fade to a stop */
    play(0x10003, "steady", 1024, 0, 0);
    run(30);
    volume(1, 0x200);
    run(30);
    CHECK(fabs(loud(0.2) / near - 0.25) < 0.03, "%s: half volume is a quarter (%f)", be, loud(0.2) / near);
    volume(1, 0x400);
    run(20);
    uint8_t *p = cmd(7);
    put32(p + 4, 0x10003); p[8] = 0x11; put32(p + 20, (uint32_t)-4); put32(p + 40, 120);
    run(20);
    CHECK(loud(0.05) > 0 && loud(0.05) < 0.8 * near, "%s: fading (%f)", be, loud(0.05));
    run(60);
    CHECK(loud(0.2) == 0, "%s: faded out and stopped", be);

    /* pause and go on, by the bank's own group for the sound */
    play(0x10004, "single", 1024, 0, 0);
    run(20);
    const double one = loud(0.2);
    play(0x10005, "single", 1024, 0, 0);
    run(20);
    CHECK(fabs(loud(0.2) / one - 1) < 0.05, "%s: still one of them (%f of %f)", be, loud(0.2), one);
    group(9, 0x10);
    run(20);
    CHECK(loud(0.2) == 0, "%s: paused", be);
    group(11, 0x10);
    run(20);
    CHECK(fabs(loud(0.2) / one - 1) < 0.05, "%s: goes on", be);
    with_id(5, 0x10005);
    run(20);
    CHECK(loud(0.2) == 0, "%s: stopped by id", be);

    /* a level's bank, asked for and dropped while its sound plays */
    bank(0, "beach");
    run(10);
    play(0x10006, "beachy", 1024, 0, 0);
    run(20);
    CHECK(loud(0.2) > 100, "%s: level sound heard", be);
    bank(2, "beach");
    run(20);
    CHECK(loud(0.2) == 0 && logged("SFX bank beach unloaded"), "%s: unloaded", be);
    play(0x10007, "beachy", 1024, 0, 0);
    run(10);
    CHECK(loud(0.1) == 0, "%s: gone", be);

    /* a spoken hint, out of the disc's own file, with its clock */
    volume(4, 0x300);
    CHECK(movie_volume < 0 || fabs(movie_volume - 0.75) < 0.001, "movie volume");
    memset(ee + 0x10000, 0, 64);
    voice_frames = 0;
    play(0x10008, "spool-hint", 1024, 0, 0);
    run(60);
    CHECK(fabs(movie_volume - 0.75) < 0.001, "%s: cinematic volume %f", be, movie_volume);
    CHECK(loud(0.3) > 100, "%s: hint heard (%f)", be, loud(0.3));
    CHECK(word(20) == 0x10008 && word(16) > 900 && word(16) < 1100, "%s: clock %d after a second, id %x", be, word(16), word(20));
    group(9, 4);
    run(30);
    const int32_t held = word(16);
    CHECK(loud(0.2) == 0, "%s: hint paused", be);
    run(30);
    CHECK(word(16) == held, "%s: its clock too", be);
    group(11, 4);
    stall_files = true; /* the card stops for 1.5 s: the ring carries it */
    run(90);
    CHECK(loud(0.3) > 100, "%s: hint goes on without the card (%f)", be, loud(0.3));
    stall_files = false;
    run(90);
    CHECK(loud(0.2) == 0 && word(16) == -1 && word(20) == 1, "%s: hint ended, clock %d id %d", be, word(16), word(20));
    CHECK(voice_frames > 230 && voice_frames < 250, "%s: %u frames for 3 s and a 1 s pause", be, voice_frames);
    /* a cinematic keeps hints out and ends one */
    play(0x10009, "spool-hint", 1024, 0, 0);
    run(20);
    gk_native_sfx_movie(true);
    run(20);
    CHECK(!gk_native_sfx_speaking() && loud(0.2) == 0, "%s: a cinematic ends it", be);
    play(0x1000a, "spool-hint", 1024, 0, 0);
    run(10);
    CHECK(!gk_native_sfx_speaking(), "%s: none starts over it", be);
    gk_native_sfx_movie(false);
    CHECK(gaps <= 1, "%s: %u gaps in the output", be, gaps);
    /* a cutscene's own voice follows the language too */
    for (int l = 0; l < 3; ++l) { /* English, French, and German, which this card lacks */
        uint8_t b[80] = {0};
        b[2] = 16;
        put32(b + 4, (uint32_t)l);
        gk_native_sfx_loader(b, 80);
        static const char *const want[3][2] = {{NULL, "VAGp"}, {"VAGf", "VAGf"}, {NULL, "VAGp"}};
        for (int english = 0; english < 2; ++english) {
            FILE *f = gk_native_sfx_movie_file("HINT", english);
            char h[5] = "";
            const bool ok = f && fread(h, 1, 4, f) == 4;
            const char *w = want[l][english];
            CHECK(ok == !!w && (!w || !strcmp(h, w)), "%s: language %d%s: '%s'", be, l, english ? " or English" : "", h);
            if (f) fclose(f);
        }
    }
    CHECK(!gk_native_sfx_movie_file("NONE", true), "%s: a voice that is not there", be);
    gk_native_music_exit();
    gk_native_sfx_exit();
    printf("sfx glue %s: a click is heard %.1f ms after the call\n", be, late);
}
