/* Host test for the port's own music glue, gk-native-music.c, as it is
 * compiled for the 3DS: the overlord's commands go in as the game sends
 * them (80-byte RPC packets), and what the speakers would get comes out,
 * through either sound service.
 *
 *   glue_test                        the checks, on made-up music
 *   glue_test SDFOLDER OUT.wav SECONDS [csnd] name [name ...]
 *       plays the disc's own music by the game's names (village1,
 *       training, ...) from SDFOLDER/jak3ds/ into a WAV file (from the
 *       disc: not for Git) */
#include "host3ds/3ds.h"
#undef fopen
#include <math.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdarg.h>

#include "../../source-64966/source/gk-cinema-voice.h"
#include "../../source-64966/source/gk-native-music.h"
#ifndef JAK_SFX
#define JAK_SFX 0
#endif
#if JAK_SFX
#include "../../source-64966/source/gk-native-gameplay-audio.h"
#include "../../source-64966/source/gk-native-sfx.h"
#include "sbk_make.h"
#endif

static int fails;
#define CHECK(c, ...) do { if (!(c)) { fails++; printf("FAIL %s:%d ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)
static char sd[512] = ".";
static bool quiet = true;
static char last_log[16][512];
static unsigned logs;
void gk_logf(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(last_log[logs % 16u], sizeof last_log[0], fmt, ap);
    va_end(ap);
    if (!quiet) printf("  log: %s\n", last_log[logs % 16u]);
    logs++;
}
static bool logged(const char *what)
{
    for (unsigned i = 0; i < 16u && i < logs; ++i) if (strstr(last_log[i], what)) return true;
    return false;
}
FILE *host_fopen(const char *path, const char *mode)
{
    char p[1024];
    if (strncmp(path, "sdmc:/", 6)) return NULL;
    snprintf(p, sizeof p, "%s/%s", sd, path + 6);
    return fopen(p, mode);
}

/* ---- clock and the workers: each runs until it sleeps ------------------ */
static u64 now_ticks = 1000000;
u64 svcGetSystemTick(void) { return now_ticks; }
struct Thread_ { sem_t go, slept; pthread_t id; bool alive; void (*fn)(void *); void *arg; };
static struct Thread_ workers[4];
static unsigned worker_count;
static __thread struct Thread_ *self;
static void *worker_main(void *w)
{
    self = w;
    sem_wait(&self->go);
    self->fn(self->arg);
    self->alive = false;
    sem_post(&self->slept);
    return NULL;
}
Thread threadCreate(void (*fn)(void *), void *arg, size_t stack, int prio, int core, bool det)
{
    (void)stack; (void)prio; (void)core; (void)det;
    struct Thread_ *w = &workers[worker_count++];
    sem_init(&w->go, 0, 0); sem_init(&w->slept, 0, 0);
    w->fn = fn; w->arg = arg; w->alive = true;
    pthread_create(&w->id, NULL, worker_main, w);
    return w;
}
static bool stall_files; /* a slow card: the file thread gets no turn */
static void run_one(struct Thread_ *w) { if (w->alive) { sem_post(&w->go); sem_wait(&w->slept); } }
static bool worker_alive(void) { return worker_count && workers[0].alive; }
static void run_worker(void) { for (unsigned i = 0; i < worker_count; ++i) if (!i || !stall_files) run_one(&workers[i]); }
void svcSleepThread(s64 ns) { (void)ns; if (self) { sem_post(&self->slept); sem_wait(&self->go); } }
Result threadJoin(Thread t, u64 n) { (void)n; while (t->alive) run_one(t); pthread_join(t->id, NULL); return 0; }
void threadFree(Thread t) { if (t == &workers[worker_count - 1]) worker_count = 0; }
Result svcGetThreadPriority(s32 *p, int h) { (void)h; *p = 0x30; return 0; }
void LightLock_Init(LightLock *l) { l->held = 0; }
void LightLock_Lock(LightLock *l) { CHECK(!l->held, "lock taken twice"); l->held = 1; }
void LightLock_Unlock(LightLock *l) { CHECK(l->held, "unlock without lock"); l->held = 0; }
void *linearAlloc(size_t n) { return aligned_alloc(128, (n + 127) & ~(size_t)127); }
void linearFree(void *p) { free(p); }

/* ---- the speakers ----------------------------------------------------- */
static int16_t *heard; /* 48 kHz stereo */
static size_t heard_n, heard_cap;
static unsigned gaps;  /* 4 ms steps in which the service had nothing queued */
static void hear(int l, int r)
{
    if (heard_n + 2 > heard_cap) { heard_cap = heard_cap * 2 + 96000; heard = realloc(heard, heard_cap * 2); }
    heard[heard_n++] = (int16_t)l; heard[heard_n++] = (int16_t)r;
}
static int backend = GK_CINE_AUDIO_NDSP;
int gk_cinema_voice_share_device(unsigned *x) { *x = 8; return backend; }
static ndspWaveBuf *queue[64];
static unsigned q_put, q_get, q_pos;
void ndspChnReset(int c) { CHECK(c == 15, "channel %d", c); }
void ndspChnSetInterp(int c, int v) { (void)c; (void)v; }
void ndspChnSetRate(int c, float r) { (void)c; CHECK(r == 48000.f, "rate %f", r); }
void ndspChnSetFormat(int c, int f) { (void)c; CHECK(f == NDSP_FORMAT_STEREO_PCM16, "format"); }
void ndspChnSetMix(int c, float *m) { (void)c; CHECK(m[0] == 1.f && m[1] == 1.f, "mix"); }
void ndspChnWaveBufAdd(int c, ndspWaveBuf *w) { (void)c; w->status = NDSP_WBUF_QUEUED; queue[q_put++ % 64u] = w; }
void ndspChnWaveBufClear(int c) { (void)c; q_get = q_put; }
bool ndspChnIsPlaying(int c) { (void)c; return q_get != q_put; }
Result DSP_FlushDataCache(const void *p, u32 n) { (void)p; (void)n; return 0; }
u32 csndChannels = 0xFFFFFF00u;
static struct { const int16_t *data; u32 frames; bool on, right; u64 start; } cs[32];
static const void *phys[64];
static unsigned phys_n;
u32 CSND_VOL(float v, float pan) { CHECK(v == 0.5f, "vol"); return pan > 0 ? 0x80000000u : 0x8000u; }
u32 osConvertVirtToPhys(const void *p) { phys[phys_n % 64u] = p; return phys_n++ % 64u; }
void CSND_SetChnRegs(u32 f, u32 a, u32 b, u32 size, u32 v, u32 cap)
{
    (void)cap;
    const unsigned c = f & 31u;
    CHECK(a == b && (csndChannels >> c & 1u), "csnd %u", c);
    CHECK((f >> 16) == CSND_TIMER(48000) && (f & SOUND_REPEAT) && (f & SOUND_ENABLE), "flags %x", f);
    cs[c].data = phys[a]; cs[c].frames = size / 2u; cs[c].right = v != 0x8000u; cs[c].on = true; cs[c].start = now_ticks;
}
void CSND_SetPlayStateR(u32 c, u32 v) { cs[c].on = v != 0; }
Result csndExecCmds(bool w) { (void)w; return 0; }
Result CSND_FlushDataCache(const void *p, u32 n) { (void)p; (void)n; return 0; }

/* 4 ms: the mixer's turn, then the hardware's */
static void step4ms(void)
{
    static double part;
    run_worker();
    if (backend == GK_CINE_AUDIO_NDSP) {
        for (unsigned i = 0; i < 192u; ++i) {
            if (q_get == q_put) { if (i == 0 && worker_alive()) gaps++; hear(0, 0); continue; }
            ndspWaveBuf *w = queue[q_get % 64u];
            w->status = NDSP_WBUF_PLAYING;
            hear(w->data_pcm16[2 * q_pos], w->data_pcm16[2 * q_pos + 1]);
            if (++q_pos == w->nsamples) { q_pos = 0; w->status = NDSP_WBUF_DONE; q_get++; }
        }
        now_ticks += SYSCLOCK_ARM11 / 250u;
    } else {
        const u64 per = 4u * CSND_TIMER(48000);
        part += SYSCLOCK_ARM11 / 250.0 / (double)per;
        for (; part >= 1.0; part -= 1.0) {
            int l = 0, r = 0;
            for (unsigned c = 0; c < 32u; ++c) if (cs[c].on) {
                const int v = cs[c].data[(now_ticks - cs[c].start) / per % cs[c].frames];
                if (cs[c].right) r += v; else l += v;
            }
            hear(l, r);
            now_ticks += per;
        }
    }
}

/* ---- the game --------------------------------------------------------- */
static uint8_t packet[4 * 80];
static unsigned packets;
static uint8_t *cmd(unsigned code)
{
    uint8_t *p = packet + 80 * packets++;
    memset(p, 0, 80);
    p[2] = (uint8_t)code;
    return p;
}
static uint8_t flava;
static void frame(void) /* one 60 Hz frame: swap-sound-buffers, the pump */
{
    static unsigned phase;
    uint8_t *p = cmd(17);
    p[4] = flava;
#if JAK_SFX
    gk_native_sfx_player(packet, 80u * packets);
#endif
    gk_native_music_rpc(0, packet, 80u * packets);
    packets = 0;
#if JAK_SFX
    gk_native_sfx_pump();
#endif
    gk_native_music_pump();
    for (phase += 250; phase >= 60; phase -= 60) step4ms();
}
static void frames(unsigned n) { while (n--) frame(); }
static void load(const char *name) { uint8_t b[80] = {0}; b[2] = 1; memcpy(b + 16, name, strlen(name)); gk_native_music_rpc(1, b, 80); }
static void unload(void) { uint8_t b[80] = {0}; b[2] = 22; gk_native_music_rpc(1, b, 80); }
static void volume(unsigned group_bits, unsigned v) { uint8_t *p = cmd(8); p[4] = (uint8_t)group_bits; p[8] = (uint8_t)v; p[9] = (uint8_t)(v >> 8); }
static void group(unsigned code, unsigned bits) { cmd(code)[4] = (uint8_t)bits; }
/* rms of the last `sec` seconds heard */
static double loud(double sec)
{
    size_t n = (size_t)(sec * 48000) * 2;
    if (n > heard_n) n = heard_n;
    double e = 0;
    for (size_t i = heard_n - n; i < heard_n; ++i) e += (double)heard[i] * heard[i];
    return n ? sqrt(e / (double)n) : 0;
}

static void checks(const char *dir, int which)
{
    snprintf(sd, sizeof sd, "%s", dir);
    backend = which;
    const char *be = which == GK_CINE_AUDIO_NDSP ? "NDSP" : "CSND";
    heard_n = 0; logs = 0; gaps = 0; q_put = q_get = q_pos = 0; memset(cs, 0, sizeof cs); phys_n = 0;
    /* 65%: sent once at boot, long before any music (settings.gc) */
    volume(2, 0x299);
    flava = 0;
    frames(60);
    CHECK(loud(1) == 0, "%s: silent before any music", be);
    load("midi1");
    frames(60 * 6);
    const double at65 = loud(3);
    CHECK(at65 > 30, "%s: music heard (%f)", be, at65);
    CHECK(logged("MUSIC midi1 started"), "%s: started", be);
    /* louder at 100%: the library squares the group volume */
    volume(2, 0x400);
    frames(5);
    unload();
    frames(60 * 4);
    CHECK(loud(1) == 0, "%s: silent after unload (%f)", be, loud(1));
    load("midi1");
    frames(60 * 6);
    const double at100 = loud(3);
    CHECK(fabs(at65 / at100 - 0.4221) < 0.03, "%s: 65%% is 0.42 of 100%% (%f)", be, at65 / at100);
    /* the pause menu: music stops, and goes on where it was */
    group(9, 0xff);
    frames(60);
    CHECK(loud(0.5) == 0, "%s: paused (%f)", be, loud(0.5));
    group(11, 0xff);
    frames(120);
    CHECK(loud(1) > 30, "%s: goes on (%f)", be, loud(1));
    /* a new level's music fades the old one out over 128 ticks, then in */
    load("ame0");
    frames(30);
    CHECK(!logged("AME0.MUS loaded"), "%s: not swapped before the fade ends", be);
    frames(60 * 6);
    CHECK(logged("AME0.MUS loaded") && logged("tweak 0x40"), "%s: swapped, with its TWEAKVAL volume", be);
    CHECK(loud(2) > 10, "%s: second music heard (%f)", be, loud(2));
    /* paused, changed and continued while no music is in memory: the new
       one must run (it once stayed paused for good) */
    group(9, 0xff);
    frames(2);
    unload();
    frames(60 * 3);
    group(11, 0xff);
    frames(2);
    load("midi1");
    frames(60 * 5);
    CHECK(loud(2) > 30, "%s: runs after a pause across a change (%f)", be, loud(2));
    /* effects volume and stop-group leave the music alone */
    volume(1, 0);
    group(10, 0xff);
    frames(120);
    CHECK(loud(1) > 30, "%s: stop-group does not stop music (%f)", be, loud(1));
    load("nothere");
    frames(60 * 4);
    CHECK(logged("NOTHERE.MUS missing") && loud(1) == 0, "%s: a missing file is logged and silent", be);
    CHECK(gaps <= 1, "%s: %u gaps in the output", be, gaps);
    gk_native_music_exit();
#if JAK_SFX
    gk_native_sfx_exit();
#endif
    printf("glue %s: 65%% rms %.0f, 100%% rms %.0f\n", be, at65, at100);
}

#if JAK_SFX
#include "glue_test_sfx.h"
#endif

int main(int argc, char **argv)
{
    if (argc == 2) {
#if JAK_SFX
        sfx_checks(argv[1], GK_CINE_AUDIO_NDSP);
        sfx_checks(argv[1], GK_CINE_AUDIO_CSND);
#endif
        checks(argv[1], GK_CINE_AUDIO_NDSP);
        checks(argv[1], GK_CINE_AUDIO_CSND);
        printf(fails ? "music glue: %d FAILED\n" : "music glue: ALL PASS\n", fails);
        return fails != 0;
    }
    if (argc < 5) { fprintf(stderr, "usage: glue_test CHECKFOLDER | glue_test SDFOLDER OUT.wav SECONDS [csnd] name ...\n"); return 2; }
    snprintf(sd, sizeof sd, "%s", argv[1]);
    quiet = false;
    const unsigned sec = (unsigned)atoi(argv[3]);
    int a = 4;
    if (!strcmp(argv[a], "csnd")) { backend = GK_CINE_AUDIO_CSND; a++; }
    volume(2, 0x299);
    flava = 49; /* the settings' default flava */
    frames(10);
    for (; a < argc; ++a) {
        const size_t from = heard_n;
        load(argv[a]);
        frames(60 * sec);
        double e = 0;
        for (size_t i = from; i < heard_n; ++i) e += (double)heard[i] * heard[i];
        printf("%s: rms %.0f over %u s\n", argv[a], sqrt(e / (double)(heard_n - from)), sec);
        if (e == 0) fails++;
    }
    gk_native_music_exit();
    FILE *f = fopen(argv[2], "wb");
    if (!f) { perror(argv[2]); return 2; }
    const u32 n = (u32)(heard_n * 2);
    const u32 h[11] = {0x46464952, 36 + n, 0x45564157, 0x20746d66, 16, 0x00020001, 48000, 192000, 0x00100004, 0x61746164, n};
    fwrite(h, 1, 44, f);
    fwrite(heard, 2, heard_n, f);
    fclose(f);
    printf("%s: %.1f s\n", argv[2], (double)heard_n / 96000.0);
    return fails != 0;
}
