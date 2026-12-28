/* JAK_MUSIC: the game's music on the 3DS; see gk-native-music.h. */
#ifndef JAK_MUSIC
#define JAK_MUSIC 0
#endif
#if JAK_MUSIC
#include "gk-native-music.h"

#include <3ds.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gk-cinema-voice.h"
#include "gk-native-music-core.h"
#ifndef JAK_SFX
#define JAK_SFX 0
#endif
#if JAK_SFX
#include "gk-native-sfx.h"
#endif

extern void gk_logf(const char *fmt, ...);

enum {
    MUS_CHANNEL = 15,           /* cinema voice uses 0, effects 1..14 */
#if JAK_SFX
    /* Short buffers: an effect must sound with the picture (33 to 42 ms
     * here against 100 for the music alone). Files are read on a thread of
     * their own, so nothing keeps the mixer from its turn. */
    MUS_BUFS = 5,
    RING_BUFS = 24,
    MUS_FRAMES = 400,
#else
    MUS_BUFS = 4,
    RING_BUFS = 8,              /* CSND: a looping ring of this many buffers a side */
    MUS_FRAMES = 1200,          /* 25 ms a buffer at 48 kHz */
#endif
    RING_LEAD = 5,              /* kept this many buffers ahead of the hardware */
    CSND_OTHERS = 15,           /* the cinema voice and the 14 effect voices keep theirs */
    VBLANK_SAMPLES = GK_MUS_RATE / 60,
    MAX_MUS = 6 * 1024 * 1024,
    TWEAKS = 32,
};
enum { CMD_LOAD_MUSIC = 1, CMD_SET_MASTER_VOLUME = 8, CMD_PAUSE_GROUP = 9,
       CMD_CONTINUE_GROUP = 11, CMD_SET_FLAVA = 17, CMD_UNLOAD_MUSIC = 22 };

static struct {
    bool ready;                 /* the state below exists */
    bool setup, failed, quit;
    int output;                 /* GK_CINE_AUDIO_NDSP or _CSND */
    Thread thread, files;
    LightLock lock;
    ndspWaveBuf wave[MUS_BUFS];
    int16_t *pcm;               /* NDSP: MUS_BUFS stereo buffers; CSND: the left ring, then the right */
    unsigned cs_channel[2];
    uint64_t cs_start;          /* system tick the two channels started at */
    uint64_t cs_written;        /* frames put in the rings since then */
    GkMusPlayer player;
    GkMusBank bank;
    uint8_t *data;              /* the loaded .MUS */
    char name[17];              /* as the game spells it */
    bool loaded;
    char pending[17];           /* next music, loaded once the fade-out ends */
    bool pending_load, pending_unload;
    /* the overlord's state */
    int32_t fade;               /* 0..0x10000 */
    int fade_dir;
    int32_t music_vol;          /* 0..0x400 */
    int32_t tweak;              /* 0x80 = as is */
    bool music_pause;
    uint8_t flava;
    unsigned vblank_phase;
    struct { char name[13]; int32_t adjust; } tweaks[TWEAKS];
    unsigned tweak_count;
    uint32_t underruns, starts, rpc_calls;
    uint64_t out_frames, out_energy, log_at;
    int out_peak;
    char notes[6][200];         /* lines for the log from the mixer thread */
    unsigned note_put, note_get;
} mus;

static int mixer_core = -1;
void gk_native_music_set_core(int core) { mixer_core = core; }

/* The state the game's commands act on exists from its first call, before
 * any sound device is asked for: the game sends its music volume (65% by
 * default) once, long before it loads the first music. */
static void ready(void)
{
    if (mus.ready) return;
    LightLock_Init(&mus.lock);
    gk_mus_init(&mus.player);
    mus.music_vol = 0x400;
    mus.tweak = 0x80;
    mus.ready = true;
}

/* A line for the log from the mixer thread (gk_logf belongs to the game's
 * thread); gk_native_music_pump writes it. Called with the lock held. */
static void note(const char *fmt, ...)
{
    if (mus.note_put - mus.note_get >= 6u) return;
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(mus.notes[mus.note_put % 6u], sizeof mus.notes[0], fmt, ap);
    va_end(ap);
    mus.note_put++;
}

static void set_music_volume(void)
{
    const int32_t v = ((mus.music_vol * mus.fade) >> 16) * mus.tweak >> 7;
    gk_mus_set_master(&mus.player, 1, v);
    gk_mus_set_master(&mus.player, 2, v);
#if JAK_SFX
    static int32_t told = -1;
    if (v != told) gk_native_sfx_music_volume(told = v);
#endif
}

/* The vblank handler's fades, at 60 Hz of output time. */
static void vblank_step(void)
{
    if (mus.fade_dir > 0) {
        mus.fade += 0x10000 / 64;
        if (mus.fade >= 0x10000) { mus.fade = 0x10000; mus.fade_dir = 0; }
    } else if (mus.fade_dir < 0) {
        mus.fade -= 0x10000 / 128;
        if (mus.fade <= 0) { mus.fade = 0; mus.fade_dir = 0; }
    }
    set_music_volume();
}

static void render(int32_t *out, unsigned frames)
{
    while (frames) {
        unsigned n = VBLANK_SAMPLES - mus.vblank_phase;
        if (n > frames) n = frames;
        gk_mus_mix(&mus.player, out, n);
        out += 2 * n;
        frames -= n;
        mus.vblank_phase += n;
        if (mus.vblank_phase == VBLANK_SAMPLES) { mus.vblank_phase = 0; vblank_step(); }
    }
}

/* One buffer of output, a few milliseconds of sound at a time, so the
 * game's own calls never wait long for the lock. */
static void render_buffer(int16_t *out)
{
    int peak = mus.out_peak;
    uint64_t energy = 0;
    for (unsigned f = 0; f < MUS_FRAMES; f += GK_MUS_TICK_SAMPLES) {
        static int32_t acc[2 * GK_MUS_TICK_SAMPLES];
        memset(acc, 0, sizeof acc);
        LightLock_Lock(&mus.lock);
        render(acc, GK_MUS_TICK_SAMPLES);
        LightLock_Unlock(&mus.lock);
        for (unsigned i = 0; i < 2u * GK_MUS_TICK_SAMPLES; ++i) {
            const int v = acc[i] < 0 ? -acc[i] : acc[i];
            if (v > peak) peak = v;
            energy += (uint64_t)((int64_t)v * v);
        }
#if JAK_SFX
        gk_native_sfx_mix(acc, GK_MUS_TICK_SAMPLES);
#endif
        gk_mus_clip(out + 2u * f, acc, GK_MUS_TICK_SAMPLES);
    }
    LightLock_Lock(&mus.lock);
    mus.out_peak = peak;
    mus.out_energy += energy;
    mus.out_frames += MUS_FRAMES;
    LightLock_Unlock(&mus.lock);
}

static void feed_ndsp(void)
{
    for (unsigned i = 0; i < MUS_BUFS; ++i) {
        ndspWaveBuf *w = &mus.wave[i];
        if (w->status != NDSP_WBUF_DONE && w->status != NDSP_WBUF_FREE) continue;
        if (w->status == NDSP_WBUF_DONE && !ndspChnIsPlaying(MUS_CHANNEL)) mus.underruns++;
        render_buffer((int16_t *)w->data_pcm16);
        DSP_FlushDataCache(w->data_pcm16, MUS_FRAMES * 4u);
        ndspChnWaveBufAdd(MUS_CHANNEL, w);
    }
}

/* CSND has no queue: two channels loop over a ring each, started by one
 * command, and the writer stays ahead of them. Their place follows from
 * the system tick, as the cinema voice's does: both run off the same
 * clock, CSND's timer at a quarter of it. */
static uint64_t csnd_cursor(void)
{
    return (svcGetSystemTick() - mus.cs_start) / (4u * CSND_TIMER(GK_MUS_RATE));
}

static void feed_csnd(void)
{
    static int16_t mixed[2 * MUS_FRAMES];
    int16_t *l = mus.pcm, *r = mus.pcm + RING_BUFS * MUS_FRAMES;
    for (unsigned n = 0; n < RING_BUFS && !mus.quit; ++n) {
        const uint64_t at = csnd_cursor();
        if (at >= mus.cs_written) { /* fell behind: go on just ahead of the hardware */
            mus.underruns++;
            mus.cs_written = (at / MUS_FRAMES + 2u) * MUS_FRAMES;
        }
        if (mus.cs_written + MUS_FRAMES > at + RING_LEAD * MUS_FRAMES) return;
        render_buffer(mixed);
        const unsigned slot = (unsigned)(mus.cs_written % (RING_BUFS * MUS_FRAMES));
        for (unsigned i = 0; i < MUS_FRAMES; ++i) {
            l[slot + i] = mixed[2 * i];
            r[slot + i] = mixed[2 * i + 1];
        }
        CSND_FlushDataCache(l + slot, MUS_FRAMES * 2u);
        CSND_FlushDataCache(r + slot, MUS_FRAMES * 2u);
        mus.cs_written += MUS_FRAMES;
    }
}

static void change_music(void);

static void mixer(void *arg)
{
    (void)arg;
    while (!mus.quit) {
#if !JAK_SFX
        change_music();
#endif
        if (mus.output == GK_CINE_AUDIO_NDSP) feed_ndsp();
        else feed_csnd();
        svcSleepThread(4000000LL);
    }
}

#if JAK_SFX
/* The files: music, sound banks and the voice stream. */
static void read_files(void *arg)
{
    (void)arg;
    while (!mus.quit) {
        change_music();
        if (!gk_native_sfx_files()) svcSleepThread(4000000LL);
    }
}
#endif

static void load_tweaks(void)
{
    static const char *const paths[] = {"sdmc:/jak3ds/TWEAKVAL.MUS", "sdmc:/jak3ds/MUS/TWEAKVAL.MUS",
                                        "romfs:/jak3ds/TWEAKVAL.MUS"};
    mus.tweak_count = 0;
    for (unsigned k = 0; k < 3u; ++k) {
        FILE *f = fopen(paths[k], "rb");
        if (!f) continue;
        uint8_t b[4 + TWEAKS * 16];
        const size_t got = fread(b, 1, sizeof b, f);
        fclose(f);
        if (got < 4u) return;
        uint32_t n = (uint32_t)b[0] | (uint32_t)b[1] << 8 | (uint32_t)b[2] << 16 | (uint32_t)b[3] << 24;
        if (n > TWEAKS) n = TWEAKS;
        for (uint32_t i = 0; i < n && 4u + 16u * (i + 1u) <= got; ++i) {
            const uint8_t *e = b + 4 + 16 * i;
            memcpy(mus.tweaks[i].name, e, 12);
            mus.tweaks[i].name[12] = 0;
            mus.tweaks[i].adjust = (int32_t)((uint32_t)e[12] | (uint32_t)e[13] << 8 | (uint32_t)e[14] << 16 | (uint32_t)e[15] << 24);
            mus.tweak_count = i + 1;
        }
        gk_logf("MUSIC tweaks: %u from %s", mus.tweak_count, paths[k]);
        return;
    }
    gk_logf("MUSIC tweaks: TWEAKVAL.MUS not found (every music at 0x80)");
}

static bool open_ndsp(void)
{
    mus.pcm = linearAlloc(MUS_BUFS * MUS_FRAMES * 4u);
    if (!mus.pcm) return false;
    memset(mus.pcm, 0, MUS_BUFS * MUS_FRAMES * 4u);
    ndspChnReset(MUS_CHANNEL);
    ndspChnSetInterp(MUS_CHANNEL, NDSP_INTERP_POLYPHASE);
    ndspChnSetRate(MUS_CHANNEL, (float)GK_MUS_RATE);
    ndspChnSetFormat(MUS_CHANNEL, NDSP_FORMAT_STEREO_PCM16);
    float mix[12] = {1.f, 1.f};
    ndspChnSetMix(MUS_CHANNEL, mix);
    memset(mus.wave, 0, sizeof mus.wave);
    for (unsigned i = 0; i < MUS_BUFS; ++i) {
        mus.wave[i].data_pcm16 = mus.pcm + 2u * MUS_FRAMES * i;
        mus.wave[i].nsamples = MUS_FRAMES;
        mus.wave[i].status = NDSP_WBUF_FREE;
    }
    return true;
}

/* The two highest channels CSND gave this process, clear of the cinema
 * voice's and the effects' (which take theirs from the lowest up). */
static bool open_csnd(void)
{
    unsigned have = 0, found = 0;
    for (unsigned k = 0; k < CSND_NUM_CHANNELS; ++k) have += (csndChannels >> k) & 1u;
    if (have < CSND_OTHERS + 2u) { gk_logf("MUSIC: only %u CSND channels", have); return false; }
    for (unsigned k = CSND_NUM_CHANNELS; k-- > 0 && found < 2u;)
        if ((csndChannels >> k) & 1u) mus.cs_channel[found++] = k;
    const size_t side = RING_BUFS * MUS_FRAMES * sizeof(int16_t);
    mus.pcm = linearAlloc(2u * side);
    if (!mus.pcm) return false;
    memset(mus.pcm, 0, 2u * side);
    CSND_FlushDataCache(mus.pcm, 2u * side);
    for (unsigned c = 0; c < 2u; ++c) {
        const u32 at = osConvertVirtToPhys((const uint8_t *)mus.pcm + c * side);
        /* half: a centred effect or voice gets half on each side here too */
        const u32 vol = CSND_VOL(0.5f, c ? 1.f : -1.f);
        CSND_SetChnRegs(SOUND_CHANNEL(mus.cs_channel[c]) | SOUND_FORMAT_16BIT | SOUND_REPEAT | SOUND_LINEAR_INTERP |
                            SOUND_ENABLE | (u32)CSND_TIMER(GK_MUS_RATE) << 16,
                        at, at, side, vol, vol);
    }
    if (R_FAILED(csndExecCmds(true))) {
        linearFree(mus.pcm);
        mus.pcm = NULL;
        return false;
    }
    mus.cs_start = svcGetSystemTick();
    mus.cs_written = 2u * MUS_FRAMES; /* the rings start silent; the first sound lands 50 ms in */
    return true;
}

static void close_output(void)
{
    if (mus.output == GK_CINE_AUDIO_NDSP) ndspChnWaveBufClear(MUS_CHANNEL);
    else if (mus.output == GK_CINE_AUDIO_CSND) {
        for (unsigned c = 0; c < 2u; ++c) CSND_SetPlayStateR(mus.cs_channel[c], 0);
        csndExecCmds(true);
    }
    linearFree(mus.pcm);
    mus.pcm = NULL;
}

static bool setup(void)
{
    if (mus.setup) return true;
    if (mus.failed) return false;
    unsigned reserved = 0;
    mus.output = gk_cinema_voice_share_device(&reserved);
    if (mus.output == GK_CINE_AUDIO_NONE ||
        !(mus.output == GK_CINE_AUDIO_NDSP ? open_ndsp() : open_csnd())) {
        mus.failed = true;
        gk_logf("MUSIC not played: %s", mus.output == GK_CINE_AUDIO_NONE ? "no sound device" : "its output did not open");
        return false;
    }
    load_tweaks();
    s32 prio = 0x30;
    svcGetThreadPriority(&prio, CUR_THREAD_HANDLE);
    mus.quit = false;
    const s32 mprio = prio > 0x19 ? prio - 1 : 0x18;
    int core = mixer_core;
    /* 32 KiB: the thread also reads the music files, through stdio */
    mus.thread = core >= 0 ? threadCreate(mixer, NULL, 32 * 1024, mprio, core, false) : NULL;
    if (!mus.thread) { core = -2; mus.thread = threadCreate(mixer, NULL, 32 * 1024, mprio, -2, false); }
    if (!mus.thread) {
        close_output();
        mus.failed = true;
        gk_logf("MUSIC not played: mixer thread could not start");
        return false;
    }
#if JAK_SFX
    /* one step below the mixer, which must never wait for the card */
    mus.files = threadCreate(read_files, NULL, 32 * 1024, mprio + 1, core, false);
    if (!mus.files) mus.files = threadCreate(read_files, NULL, 32 * 1024, mprio + 1, -2, false);
    if (!mus.files) {
        mus.quit = true;
        threadJoin(mus.thread, U64_MAX);
        threadFree(mus.thread);
        close_output();
        mus.failed = true;
        gk_logf("MUSIC not played: file thread could not start");
        return false;
    }
#endif
    mus.setup = true;
    if (mus.output == GK_CINE_AUDIO_NDSP)
        gk_logf("MUSIC player ready: NDSP channel %d, 48 kHz, %d voices, mixer on core %d, volume 0x%lx", MUS_CHANNEL,
                GK_MUS_VOICES, core, (unsigned long)mus.music_vol);
    else
        gk_logf("MUSIC player ready: CSND channels %u and %u, 48 kHz, %d voices, mixer on core %d, volume 0x%lx",
                mus.cs_channel[0], mus.cs_channel[1], GK_MUS_VOICES, core, (unsigned long)mus.music_vol);
    return true;
}

bool gk_native_music_output(void)
{
    ready();
    return setup();
}

static bool music_name(char dst[17], const uint8_t *src)
{
    size_t n = 0;
    for (; n < 16u && src[n]; ++n) {
        const int c = src[n];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-'))
            return false;
        dst[n] = (char)c;
    }
    dst[n] = 0;
    return n > 0;
}

/* Called with the lock held: drop the bank (the fade is at 0). */
static void unload_locked(void)
{
    gk_mus_kill(&mus.player);
    mus.player.bank = NULL;
    mus.loaded = false;
    free(mus.data);
    mus.data = NULL;
    mus.name[0] = 0;
}

/* On the mixer thread, the lock not held: read the file, then hand it to
 * the player. The game goes on meanwhile, as it did while the PS2's I/O
 * processor loaded its music. */
static void load_now(const char *name)
{
    char base[9], path[64];
    snprintf(base, sizeof base, "%s", name); /* the disc's names keep 8 characters */
    for (char *c = base; *c; ++c)
        if (*c >= 'a' && *c <= 'z') *c = (char)(*c - 32);
    static const char *const fmts[] = {"sdmc:/jak3ds/%s.MUS", "sdmc:/jak3ds/MUS/%s.MUS", "romfs:/jak3ds/%s.MUS"};
    const uint64_t t0 = svcGetSystemTick();
    FILE *f = NULL;
    for (unsigned k = 0; k < 3u && !f; ++k) {
        snprintf(path, sizeof path, fmts[k], base);
        f = fopen(path, "rb");
    }
    uint8_t *d = NULL;
    long n = 0;
    if (f) {
        if (fseek(f, 0, SEEK_END) == 0) n = ftell(f);
        if (n > 0 && n <= MAX_MUS && fseek(f, 0, SEEK_SET) == 0) {
            d = malloc((size_t)n);
            if (d && fread(d, 1, (size_t)n, f) != (size_t)n) { free(d); d = NULL; }
        }
        fclose(f);
    }
    GkMusBank b;
    const bool good = d && gk_mus_open(&b, d, (size_t)n);
    /* the tweak file's names are compared as the game spells them, as the
       overlord does: with this music's name before it became a file name */
    int32_t tweak = 0x80;
    bool tweaked = false;
    for (unsigned i = 0; i < mus.tweak_count && !tweaked; ++i)
        if (!strcmp(mus.tweaks[i].name, name)) { tweak = mus.tweaks[i].adjust; tweaked = true; }
    const unsigned ms = (unsigned)((svcGetSystemTick() - t0) / (SYSCLOCK_ARM11 / 1000u));
    LightLock_Lock(&mus.lock);
    if (good) {
        mus.data = d;
        mus.bank = b;
        mus.loaded = true;
        memcpy(mus.name, name, strlen(name) + 1);
        mus.tweak = tweak;
        set_music_volume();
        note("MUSIC %s loaded: %ld bytes in %u ms, %s, %u segments, volume 0x%lx, tweak 0x%lx%s", path, n, ms,
             b.multi ? "adaptive" : "midi", b.segments, (unsigned long)mus.music_vol, (unsigned long)tweak,
             tweaked ? "" : " (not in TWEAKVAL)");
    } else if (!f) note("MUSIC %s.MUS missing on the SD card", base);
    else note("MUSIC %s not a music file this player reads (%ld bytes)", path, n);
    LightLock_Unlock(&mus.lock);
    if (!good) free(d);
}

/* On the mixer thread: the loader's LOAD_MUSIC and UNLOAD_MUSIC, once the
 * fade-out they started has ended. */
static void change_music(void)
{
    char name[17] = {0};
    bool load = false;
    LightLock_Lock(&mus.lock);
    const bool faded = !mus.loaded || (mus.fade == 0 && mus.fade_dir == 0) || !gk_mus_active(&mus.player);
    if ((mus.pending_load || mus.pending_unload) && faded) {
        if (mus.loaded) { note("MUSIC %s unloaded", mus.name); unload_locked(); }
        load = mus.pending_load;
        memcpy(name, mus.pending, sizeof name);
        mus.pending_load = mus.pending_unload = false;
    }
    LightLock_Unlock(&mus.lock);
    if (!load) return;
#if !JAK_SFX
    if (mus.output == GK_CINE_AUDIO_CSND) {
        /* the rings go round unattended during the read: leave them silent */
        const size_t both = 2u * RING_BUFS * MUS_FRAMES * sizeof(int16_t);
        memset(mus.pcm, 0, both);
        CSND_FlushDataCache(mus.pcm, both);
    }
#endif
    load_now(name);
#if !JAK_SFX
    if (mus.output == GK_CINE_AUDIO_CSND) mus.cs_written = (csnd_cursor() / MUS_FRAMES + 2u) * MUS_FRAMES;
#endif
}

static void player_call(const uint8_t *p, size_t len)
{
    /* what RPC_Player does on every call, before its commands */
    mus.rpc_calls++;
    if (mus.loaded && !mus.music_pause && !mus.player.playing && !mus.pending_load && !mus.pending_unload) {
        mus.fade = 0;
        mus.fade_dir = 1;
        set_music_volume();
        if (gk_mus_play(&mus.player, &mus.bank, 0, 0x400, GK_MUS_PAN_RESET) && mus.starts++ < 40u)
            gk_logf("MUSIC %s started, flava %u", mus.name, mus.flava);
    }
    set_music_volume();
    if (mus.player.playing || gk_mus_active(&mus.player)) {
        gk_mus_set_volpan(&mus.player, GK_MUS_VOL_KEEP, 0);
        gk_mus_set_register(&mus.player, 0, mus.flava);
    }
    for (size_t off = 0; off + 80u <= len; off += 80u) {
        const uint8_t *c = p + off;
        const unsigned cmd = (unsigned)c[2] | (unsigned)c[3] << 8;
        const uint8_t group = c[4];
        const bool music_group = mus.player.bank && ((group >> mus.player.group) & 1u);
        switch (cmd) {
        case CMD_SET_FLAVA: mus.flava = c[4]; break;
        case CMD_SET_MASTER_VOLUME: {
            /* bit 1 is the music volume (applied with the fade), bit 2 the
               dialogue's; every other bit is that group of the library */
            const int32_t v = (int32_t)((uint32_t)c[8] | (uint32_t)c[9] << 8 | (uint32_t)c[10] << 16 | (uint32_t)c[11] << 24);
            if (group & 2u) { mus.music_vol = v; set_music_volume(); }
            for (unsigned g = 0; g < 8u; ++g)
                if (g != 1u && g != 2u && ((group >> g) & 1u)) gk_mus_set_master(&mus.player, g, v);
        } break;
        case CMD_PAUSE_GROUP:
            if (music_group) gk_mus_pause(&mus.player, true);
            if (group & 2u) mus.music_pause = true;
            break;
        case CMD_CONTINUE_GROUP:
            if (music_group) gk_mus_pause(&mus.player, false);
            if (group & 2u) mus.music_pause = false;
            break;
        /* STOP_GROUP goes by the group each effect was played with; the
           overlord never gives the music one, so it does not stop */
        default: break;
        }
    }
}

void gk_native_music_rpc(unsigned port, const void *bytes, size_t len)
{
    if (!bytes || len < 80u || len % 80u) return;
    const uint8_t *p = bytes;
    if (port == 1) {
        const unsigned cmd = (unsigned)p[2] | (unsigned)p[3] << 8;
        if (cmd != CMD_LOAD_MUSIC && cmd != CMD_UNLOAD_MUSIC) return;
        ready();
        if (!setup()) return;
        LightLock_Lock(&mus.lock);
        if (cmd == CMD_LOAD_MUSIC) {
            char name[17];
            if (music_name(name, p + 16)) {
                gk_logf("MUSIC load %s (now %s)", name, mus.loaded ? mus.name : "none");
                memcpy(mus.pending, name, sizeof name);
                mus.pending_load = true;
                mus.pending_unload = false;
            } else
                gk_logf("MUSIC load without a usable name");
        } else {
            mus.pending_unload = true;
            mus.pending_load = false;
        }
        if (mus.loaded) mus.fade_dir = -1; /* the overlord fades out before it unloads */
        LightLock_Unlock(&mus.lock);
        return;
    }
    if (port != 0) return;
    ready();
    LightLock_Lock(&mus.lock);
    player_call(p, len);
    LightLock_Unlock(&mus.lock);
}

/* Once a frame on the game's thread: writes what the mixer thread has to
 * say, and every 10 seconds of output a line that shows whether music is
 * heard (out_rms, out_peak: the mix since the last line, 32767 = full). */
void gk_native_music_pump(void)
{
    if (!mus.setup) return;
    char line[6][200];
    unsigned lines = 0;
    LightLock_Lock(&mus.lock);
    while (mus.note_get != mus.note_put) memcpy(line[lines++], mus.notes[mus.note_get++ % 6u], sizeof line[0]);
    const bool due = mus.out_frames - mus.log_at >= 10u * GK_MUS_RATE;
    const GkMusStats s = mus.player.stats;
    const uint64_t span = mus.out_frames - mus.log_at, energy = mus.out_energy;
    const int peak = mus.out_peak;
    const bool playing = mus.player.playing, paused = mus.player.paused, loaded = mus.loaded;
    const uint32_t calls = mus.rpc_calls;
    char name[17];
    memcpy(name, mus.name, sizeof name);
    unsigned segs = 0;
    for (unsigned i = 0; i < GK_MUS_TRACKS; ++i)
        if (mus.player.tracks[i].live && mus.player.tracks[i].segment < 32u) segs |= 1u << mus.player.tracks[i].segment;
    if (due) {
        mus.log_at = mus.out_frames;
        mus.out_energy = 0;
        mus.out_peak = 0;
        mus.rpc_calls = 0;
    }
    LightLock_Unlock(&mus.lock);
    for (unsigned i = 0; i < lines; ++i) gk_logf("%s", line[i]);
    if (!due || !loaded) return;
    gk_logf("MUSIC %s playing=%d paused=%d out_rms=%lu out_peak=%d fade=%ld vol=0x%lx tweak=0x%lx flava=%u segments=0x%x "
            "calls=%lu notes=%lu peak=%lu steals=%lu cut=%lu loops=%lu started=%lu ame_ops=%lu bad=%lu cc_other=%lu "
            "decode_err=%lu reverb_only=%lu underruns=%lu",
            name, playing, paused, (unsigned long)sqrt((double)energy / (2.0 * (double)span)), peak, (long)mus.fade,
            (unsigned long)mus.music_vol, (unsigned long)mus.tweak, mus.flava, segs, (unsigned long)calls,
            (unsigned long)s.notes, (unsigned long)s.voices_peak, (unsigned long)s.steals, (unsigned long)s.cut,
            (unsigned long)s.loops, (unsigned long)s.segments_started, (unsigned long)s.ame_ops,
            (unsigned long)s.bad_events, (unsigned long)s.controllers_other, (unsigned long)s.decode_errors,
            (unsigned long)s.reverb_only, (unsigned long)mus.underruns);
}

void gk_native_music_exit(void)
{
    if (mus.setup) {
        mus.quit = true;
        threadJoin(mus.thread, U64_MAX);
        threadFree(mus.thread);
#if JAK_SFX
        threadJoin(mus.files, U64_MAX);
        threadFree(mus.files);
#endif
        close_output();
        free(mus.data);
    }
    memset(&mus, 0, sizeof mus);
}
#endif /* JAK_MUSIC */
