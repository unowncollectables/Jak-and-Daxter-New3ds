/* JAK_MUSIC: the game's music on the 3DS; see gk-native-music.h. */
#ifndef JAK_MUSIC
#define JAK_MUSIC 0
#endif
#if JAK_MUSIC
#include "gk-native-music.h"

#include <3ds.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gk-cinema-voice.h"
#include "gk-native-music-core.h"

extern void gk_logf(const char *fmt, ...);

enum {
    MUS_CHANNEL = 15,           /* cinema voice uses 0, effects 1..14 */
    MUS_BUFS = 4,
    MUS_FRAMES = 1200,          /* 25 ms a buffer at 48 kHz */
    VBLANK_SAMPLES = GK_MUS_RATE / 60,
    MAX_MUS = 6 * 1024 * 1024,
    TWEAKS = 32,
};
enum { CMD_LOAD_MUSIC = 1, CMD_SET_MASTER_VOLUME = 8, CMD_PAUSE_GROUP = 9, CMD_STOP_GROUP = 10,
       CMD_CONTINUE_GROUP = 11, CMD_SET_FLAVA = 17, CMD_UNLOAD_MUSIC = 22 };

static struct {
    bool setup, failed, quit;
    Thread thread;
    LightLock lock;
    ndspWaveBuf wave[MUS_BUFS];
    int16_t *pcm;
    GkMusPlayer player;
    GkMusBank bank;
    uint8_t *data;              /* the loaded .MUS */
    char name[17];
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
    bool started_once;
    unsigned vblank_phase;
    struct { char name[13]; int32_t adjust; } tweaks[TWEAKS];
    unsigned tweak_count;
    uint32_t log_frames, underruns;
} mus;

static int mixer_core = -1;
void gk_native_music_set_core(int core) { mixer_core = core; }

static void set_music_volume(void)
{
    const int32_t v = ((mus.music_vol * mus.fade) >> 16) * mus.tweak >> 7;
    gk_mus_set_master(&mus.player, 1, v);
    gk_mus_set_master(&mus.player, 2, v);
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

static void render(int16_t *out, unsigned frames)
{
    while (frames) {
        unsigned n = VBLANK_SAMPLES - mus.vblank_phase;
        if (n > frames) n = frames;
        gk_mus_render(&mus.player, out, n);
        out += 2 * n;
        frames -= n;
        mus.vblank_phase += n;
        if (mus.vblank_phase == VBLANK_SAMPLES) { mus.vblank_phase = 0; vblank_step(); }
    }
}

static void mixer(void *arg)
{
    (void)arg;
    while (!mus.quit) {
        for (unsigned i = 0; i < MUS_BUFS; ++i) {
            ndspWaveBuf *w = &mus.wave[i];
            if (w->status != NDSP_WBUF_DONE && w->status != NDSP_WBUF_FREE) continue;
            if (w->status == NDSP_WBUF_DONE && !ndspChnIsPlaying(MUS_CHANNEL)) mus.underruns++;
            /* a few milliseconds of sound at a time, so the game's own
               calls never wait long for the lock */
            for (unsigned f = 0; f < MUS_FRAMES; f += GK_MUS_TICK_SAMPLES) {
                LightLock_Lock(&mus.lock);
                render((int16_t *)w->data_pcm16 + 2u * f, GK_MUS_TICK_SAMPLES);
                LightLock_Unlock(&mus.lock);
            }
            DSP_FlushDataCache(w->data_pcm16, MUS_FRAMES * 4u);
            ndspChnWaveBufAdd(MUS_CHANNEL, w);
        }
        svcSleepThread(4000000LL);
    }
}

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

static bool setup(void)
{
    if (mus.setup) return true;
    if (mus.failed) return false;
    unsigned reserved = 0;
    if (gk_cinema_voice_share_device(&reserved) != GK_CINE_AUDIO_NDSP) {
        mus.failed = true;
        gk_logf("MUSIC not played: it needs the DSP (NDSP, dspfirm.cdc); this console's sound runs on CSND");
        return false;
    }
    mus.pcm = linearAlloc(MUS_BUFS * MUS_FRAMES * 4u);
    if (!mus.pcm) { mus.failed = true; gk_logf("MUSIC not played: no linear memory"); return false; }
    memset(mus.pcm, 0, MUS_BUFS * MUS_FRAMES * 4u);
    LightLock_Init(&mus.lock);
    gk_mus_init(&mus.player);
    mus.music_vol = 0x400;
    mus.tweak = 0x80;
    load_tweaks();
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
    s32 prio = 0x30;
    svcGetThreadPriority(&prio, CUR_THREAD_HANDLE);
    mus.quit = false;
    const s32 mprio = prio > 0x19 ? prio - 1 : 0x18;
    int core = mixer_core;
    mus.thread = core >= 0 ? threadCreate(mixer, NULL, 16 * 1024, mprio, core, false) : NULL;
    if (!mus.thread) { core = -2; mus.thread = threadCreate(mixer, NULL, 16 * 1024, mprio, -2, false); }
    if (!mus.thread) {
        linearFree(mus.pcm);
        mus.pcm = NULL;
        mus.failed = true;
        gk_logf("MUSIC not played: mixer thread could not start");
        return false;
    }
    mus.setup = true;
    gk_logf("MUSIC player ready: NDSP channel %d, 48 kHz, %d voices, mixer on core %d", MUS_CHANNEL, GK_MUS_VOICES,
            core);
    return true;
}

static bool music_name(char dst[17], const uint8_t *src)
{
    size_t n = 0;
    for (; n < 16u && src[n]; ++n) {
        int c = src[n];
        if (c >= 'a' && c <= 'z') c -= 32;
        if (!((c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-')) return false;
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

static void load_now(const char *name)
{
    char base[9], path[64];
    snprintf(base, sizeof base, "%s", name); /* the overlord keeps 8 characters */
    static const char *const fmts[] = {"sdmc:/jak3ds/%s.MUS", "sdmc:/jak3ds/MUS/%s.MUS", "romfs:/jak3ds/%s.MUS"};
    FILE *f = NULL;
    for (unsigned k = 0; k < 3u && !f; ++k) {
        snprintf(path, sizeof path, fmts[k], base);
        f = fopen(path, "rb");
    }
    if (!f) { gk_logf("MUSIC %s.MUS missing on the SD card", base); return; }
    uint8_t *d = NULL;
    long n = 0;
    if (fseek(f, 0, SEEK_END) == 0) n = ftell(f);
    if (n > 0 && n <= MAX_MUS && fseek(f, 0, SEEK_SET) == 0) {
        d = malloc((size_t)n);
        if (d && fread(d, 1, (size_t)n, f) != (size_t)n) { free(d); d = NULL; }
    }
    fclose(f);
    GkMusBank b;
    if (!d || !gk_mus_open(&b, d, (size_t)n)) {
        free(d);
        gk_logf("MUSIC %s not a music file this player reads (%ld bytes)", path, n);
        return;
    }
    int32_t tweak = 0x80;
    for (unsigned i = 0; i < mus.tweak_count; ++i)
        if (!strcmp(mus.tweaks[i].name, name)) { tweak = mus.tweaks[i].adjust; break; }
    LightLock_Lock(&mus.lock);
    mus.data = d;
    mus.bank = b;
    mus.loaded = true;
    memcpy(mus.name, name, strlen(name) + 1);
    mus.tweak = tweak;
    set_music_volume();
    LightLock_Unlock(&mus.lock);
    gk_logf("MUSIC %s loaded: %ld bytes, %s, %u segments, tweak 0x%lx", path, n, b.multi ? "adaptive" : "midi",
            b.segments, (unsigned long)tweak);
}

static void player_call(const uint8_t *p, size_t len)
{
    /* what RPC_Player does on every call, before its commands */
    if (mus.loaded && !mus.music_pause && !mus.player.playing && !gk_mus_active(&mus.player) &&
        !mus.pending_load && !mus.pending_unload) {
        mus.fade = 0;
        mus.fade_dir = 1;
        set_music_volume();
        gk_mus_play(&mus.player, &mus.bank, 0, 0x400, GK_MUS_PAN_RESET);
        mus.started_once = true;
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
        case CMD_SET_MASTER_VOLUME:
            if (group & 2u) {
                mus.music_vol = (int32_t)((uint32_t)c[8] | (uint32_t)c[9] << 8 | (uint32_t)c[10] << 16 | (uint32_t)c[11] << 24);
                if (mus.music_vol > 0x400) mus.music_vol = 0x400;
                if (mus.music_vol < 0) mus.music_vol = 0;
                set_music_volume();
            }
            break;
        case CMD_PAUSE_GROUP:
            if (music_group) gk_mus_pause(&mus.player, true);
            if (group & 2u) mus.music_pause = true;
            break;
        case CMD_CONTINUE_GROUP:
            if (music_group) gk_mus_pause(&mus.player, false);
            if (group & 2u) mus.music_pause = false;
            break;
        case CMD_STOP_GROUP:
            if (music_group) gk_mus_kill(&mus.player);
            break;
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
        if (!setup()) return;
        LightLock_Lock(&mus.lock);
        if (cmd == CMD_LOAD_MUSIC) {
            char name[17];
            if (music_name(name, p + 16)) {
                memcpy(mus.pending, name, sizeof name);
                mus.pending_load = true;
                mus.pending_unload = false;
            }
        } else {
            mus.pending_unload = true;
            mus.pending_load = false;
        }
        if (mus.loaded) mus.fade_dir = -1; /* the overlord fades out before it unloads */
        LightLock_Unlock(&mus.lock);
        return;
    }
    if (port != 0 || !mus.setup) return;
    LightLock_Lock(&mus.lock);
    player_call(p, len);
    LightLock_Unlock(&mus.lock);
}

void gk_native_music_pump(void)
{
    if (!mus.setup) return;
    LightLock_Lock(&mus.lock);
    const bool faded = !mus.loaded || (mus.fade == 0 && mus.fade_dir == 0) || !gk_mus_active(&mus.player);
    const bool go = (mus.pending_load || mus.pending_unload) && faded;
    char name[17] = {0};
    bool load = false;
    if (go) {
        if (mus.loaded) unload_locked();
        load = mus.pending_load;
        memcpy(name, mus.pending, sizeof name);
        mus.pending_load = mus.pending_unload = false;
    }
    LightLock_Unlock(&mus.lock);
    if (load) load_now(name);
    if (++mus.log_frames % 600u == 0u && mus.loaded) {
        const GkMusStats *s = &mus.player.stats;
        gk_logf("MUSIC %s playing=%d fade=%ld vol=%ld flava=%u notes=%lu peak=%lu steals=%lu loops=%lu segments=%lu "
                "ame_ops=%lu bad=%lu cc_other=%lu decode_err=%lu reverb_only=%lu underruns=%lu",
                mus.name, mus.player.playing, (long)mus.fade, (long)mus.music_vol, mus.flava, (unsigned long)s->notes,
                (unsigned long)s->voices_peak, (unsigned long)s->steals, (unsigned long)s->loops,
                (unsigned long)s->segments_started, (unsigned long)s->ame_ops, (unsigned long)s->bad_events,
                (unsigned long)s->controllers_other, (unsigned long)s->decode_errors, (unsigned long)s->reverb_only,
                (unsigned long)mus.underruns);
    }
}

void gk_native_music_exit(void)
{
    if (!mus.setup) return;
    mus.quit = true;
    threadJoin(mus.thread, U64_MAX);
    threadFree(mus.thread);
    ndspChnWaveBufClear(MUS_CHANNEL);
    linearFree(mus.pcm);
    free(mus.data);
    memset(&mus, 0, sizeof mus);
}
#endif /* JAK_MUSIC */
