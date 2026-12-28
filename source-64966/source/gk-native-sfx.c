/* JAK_SFX: the game's sound effects and spoken hints; see gk-native-sfx.h. */
#ifndef JAK_SFX
#define JAK_SFX 0
#endif
#if JAK_SFX
#if !defined(JAK_MUSIC) || !JAK_MUSIC
#error "JAK_SFX needs JAK_MUSIC: the effects go out through the music's mixer"
#endif
#include "gk-native-sfx.h"

#include <3ds.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gk-cinema-voice.h"
#include "gk-native-gameplay-audio.h"
#include "gk-native-music.h"
#include "gk-native-sfx-core.h"
#include "gk-native-sound-packet.h"
#include "gklite.h"

enum {
    MAX_BANK = 4 * 1024 * 1024,
    JOBS = 16,
    RING = 4096,                /* 64 KiB of ADPCM: 2.4 s at 48 kHz */
    READ = 512,                 /* 8 KiB a turn */
    NOTES = 8,
};
enum { CMD_LOAD_BANK = 0, CMD_UNLOAD_BANK = 2, CMD_SET_LANGUAGE = 16 };

static struct {
    bool ready, output, movie, publishing;
    LightLock lock;             /* the state below, against the mixer and the loader */
    GkSfx core;
    struct { bool unload; char name[17]; } jobs[JOBS];
    unsigned job_put, job_get;
    bool common_asked;
    int language;
    uint8_t *ring;
    /* the hint the game asked for last */
    char voice[9];              /* its file, 8 characters padded with spaces */
    uint32_t voice_serial;      /* goes up with every request */
    int32_t peak;
    uint64_t frames, log_at;
    char notes[NOTES][160];
    unsigned note_put, note_get;
    uint32_t dropped_notes;
} sfx;

/* The loader thread's own. */
static struct {
    FILE *file;
    uint32_t serial, blocks_left;
    uint8_t *dir;               /* VAGDIR.AYB */
    uint32_t dir_count;
    int dir_path;
    bool dir_tried;
} loader;

static void ready(void)
{
    if (sfx.ready) return;
    LightLock_Init(&sfx.lock);
    gk_sfx_init(&sfx.core);
    sfx.ready = true;
}

/* A line for the log from the other threads; with the lock held. */
static void note(const char *fmt, ...)
{
    if (sfx.note_put - sfx.note_get >= NOTES) { sfx.dropped_notes++; return; }
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(sfx.notes[sfx.note_put % NOTES], sizeof sfx.notes[0], fmt, ap);
    va_end(ap);
    sfx.note_put++;
}

static bool open_output(void)
{
    if (!sfx.output) sfx.output = gk_native_music_output();
    return sfx.output;
}

/* ---- the mixer thread -------------------------------------------------- */

void gk_native_sfx_mix(int32_t *acc, unsigned frames)
{
    if (!sfx.ready) return;
    static int32_t own[2 * GK_MUS_TICK_SAMPLES];
    while (frames) {
        const unsigned n = frames < GK_MUS_TICK_SAMPLES ? frames : GK_MUS_TICK_SAMPLES;
        memset(own, 0, 2u * n * sizeof *own);
        LightLock_Lock(&sfx.lock);
        gk_sfx_mix(&sfx.core, own, n);
        int32_t peak = sfx.peak;
        for (unsigned i = 0; i < 2u * n; ++i) {
            const int32_t v = own[i] < 0 ? -own[i] : own[i];
            if (v > peak) peak = v;
            acc[i] += own[i];
        }
        sfx.peak = peak;
        sfx.frames += n;
        LightLock_Unlock(&sfx.lock);
        acc += 2 * n;
        frames -= n;
    }
}

void gk_native_sfx_music_volume(int32_t volume)
{
    ready();
    LightLock_Lock(&sfx.lock);
    gk_sfx_set_master(&sfx.core, 1, volume);
    gk_sfx_set_master(&sfx.core, 2, volume);
    LightLock_Unlock(&sfx.lock);
}

/* ---- the loader thread -------------------------------------------------- */

static void load_bank(const char *name)
{
    char base[9], path[64];
    snprintf(base, sizeof base, "%s", name);
    for (char *c = base; *c; ++c)
        if (*c >= 'a' && *c <= 'z') *c = (char)(*c - 32);
    static const char *const fmts[] = {"sdmc:/jak3ds/%s.SBK", "sdmc:/jak3ds/SBK/%s.SBK", "romfs:/jak3ds/%s.SBK"};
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
        if (n > 48 && n <= MAX_BANK && fseek(f, 0, SEEK_SET) == 0) {
            d = malloc((size_t)n);
            if (d && fread(d, 1, (size_t)n, f) != (size_t)n) { free(d); d = NULL; }
        }
        fclose(f);
    }
    GkSfxBank b;
    const bool good = d && gk_sfx_bank_open(&b, name, d, (size_t)n);
    const unsigned ms = (unsigned)((svcGetSystemTick() - t0) / (SYSCLOCK_ARM11 / 1000u));
    LightLock_Lock(&sfx.lock);
    /* the overlord looks for a bank already there, then for a free place */
    const bool known = gk_sfx_bank_known(&sfx.core, name);
    const bool put = good && !known && gk_sfx_bank_add(&sfx.core, &b);
    if (put) note("SFX bank %s loaded: %u sounds, %ld bytes in %u ms", path, b.sbk.cue_count, n, ms);
    else if (known) note("SFX bank %s is already loaded", base);
    else if (!f) note("SFX bank %s.SBK missing on the SD card", base);
    else if (!good) note("SFX %s is not a bank this player reads (%ld bytes)", path, n);
    else note("SFX bank %s not loaded: all %d places are taken", base, GK_SFX_BANKS);
    LightLock_Unlock(&sfx.lock);
    if (!put) free(d);
}

static bool bank_job(void)
{
    char name[17];
    bool unload;
    LightLock_Lock(&sfx.lock);
    const bool any = sfx.job_get != sfx.job_put;
    if (any) {
        memcpy(name, sfx.jobs[sfx.job_get % JOBS].name, sizeof name);
        unload = sfx.jobs[sfx.job_get % JOBS].unload;
        sfx.job_get++;
        if (unload) {
            uint8_t *file = gk_sfx_bank_remove(&sfx.core, name);
            note("SFX bank %s %s", name, file ? "unloaded" : "to unload was not loaded");
            LightLock_Unlock(&sfx.lock);
            free(file);
            return true;
        }
    }
    LightLock_Unlock(&sfx.lock);
    if (any) load_bank(name);
    return any;
}

static const char *const languages[] = {"ENG", "FRE", "GER", "SPA", "ITA", "JAP", "UKE"};
static const char *const wad_paths[] = {"sdmc:/jak3ds/VAG/", "sdmc:/jak3ds/"};

static uint32_t rd32(const uint8_t *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }

/* The disc's directory of voices: a count, then 8-character names, each
 * with the 2048-byte sector its file starts at in VAGWAD. */
static void load_directory(void)
{
    if (loader.dir_tried) return;
    loader.dir_tried = true;
    for (int k = 0; k < 2 && !loader.dir; ++k) {
        char path[48];
        snprintf(path, sizeof path, "%sVAGDIR.AYB", wad_paths[k]);
        FILE *f = fopen(path, "rb");
        if (!f) continue;
        uint8_t *d = malloc(65536);
        const size_t n = d ? fread(d, 1, 65536, f) : 0;
        fclose(f);
        const uint32_t count = n >= 4u ? rd32(d) : 0;
        if (count && count <= (n - 4u) / 12u) {
            loader.dir = d;
            loader.dir_count = count;
            loader.dir_path = k;
        } else
            free(d);
    }
}

static bool vag_header(FILE *f, uint32_t *rate, uint32_t *blocks)
{
    uint8_t h[48];
    if (fread(h, 1, 48, f) != 48u) return false;
    uint32_t size = rd32(h + 12), hz = rd32(h + 16);
    if (!memcmp(h, "VAGp", 4)) {
        size = __builtin_bswap32(size);
        hz = __builtin_bswap32(hz);
    } else if (memcmp(h, "pGAV", 4))
        return false;
    *rate = hz;
    *blocks = size / 16u;
    return hz >= 4000u && hz <= 48000u && *blocks && size <= 64u * 1024u * 1024u;
}

static FILE *open_voice(const char name[9], int language, uint32_t *rate, uint32_t *blocks, char *from, size_t from_size)
{
    char base[9];
    memcpy(base, name, 9);
    for (int i = 7; i >= 0 && base[i] == ' '; --i) base[i] = 0;
    /* single files are the English voices; the card may hold English only */
    for (int pass = language ? 0 : 1; pass < 3; ++pass) {
        const int wad = pass ? 0 : language;
        if (pass == 1) {
            for (int k = 0; k < 2; ++k) {
                snprintf(from, from_size, "%s%s.VAG", wad_paths[k], base);
                FILE *f = fopen(from, "rb");
                if (!f) continue;
                if (vag_header(f, rate, blocks)) return f;
                fclose(f);
            }
            continue;
        }
        load_directory();
        for (uint32_t i = 0; i < loader.dir_count; ++i) {
            const uint8_t *e = loader.dir + 4 + 12 * i;
            if (memcmp(e, name, 8)) continue;
            snprintf(from, from_size, "%sVAGWAD.%s", wad_paths[loader.dir_path], languages[wad]);
            FILE *f = fopen(from, "rb");
            if (!f) break;
            if (!fseek(f, (long)(rd32(e + 8) * 2048u), SEEK_SET) && vag_header(f, rate, blocks)) return f;
            fclose(f);
            break;
        }
    }
    return NULL;
}

/* On the game's thread, so it reads the directory for itself. */
FILE *gk_native_sfx_movie_file(const char *stem, bool english)
{
    const int language = sfx.language;
    char name[9];
    snprintf(name, sizeof name, "%-8.8s", stem);
    if (!language && !english) return NULL;
    for (int k = 0; k < 2; ++k) {
        char path[48];
        uint8_t e[12];
        snprintf(path, sizeof path, "%sVAGDIR.AYB", wad_paths[k]);
        FILE *f = fopen(path, "rb");
        if (!f) continue;
        uint32_t sector = 0, count = fread(e, 1, 4, f) == 4u ? rd32(e) : 0;
        bool found = false;
        for (; count && count < 6000u && !found && fread(e, 1, 12, f) == 12u; --count)
            if (!memcmp(e, name, 8)) { sector = rd32(e + 8); found = true; }
        fclose(f);
        if (!found) continue;
        for (int l = language; ; l = 0) {
            snprintf(path, sizeof path, "%sVAGWAD.%s", wad_paths[k], languages[l]);
            f = fopen(path, "rb");
            if (f && !fseek(f, (long)(sector * 2048u), SEEK_SET)) return f;
            if (f) fclose(f);
            if (!l || !english) break;
        }
    }
    return NULL;
}

static void close_voice(void)
{
    if (loader.file) fclose(loader.file);
    loader.file = NULL;
}

static bool voice_job(void)
{
    LightLock_Lock(&sfx.lock);
    const uint32_t serial = sfx.voice_serial;
    const bool active = sfx.core.stream.active;
    const int language = sfx.language;
    char name[9];
    memcpy(name, sfx.voice, sizeof name);
    LightLock_Unlock(&sfx.lock);
    if (loader.file && (!active || loader.serial != serial)) close_voice();
    if (!active) { loader.serial = serial; return false; }
    GkSfxStream *t = &sfx.core.stream;
    if (loader.serial != serial) {
        /* a new one: find it, then let the mixer know its length and rate */
        uint32_t rate = 0, blocks = 0;
        char from[48];
        loader.serial = serial;
        loader.file = open_voice(name, language, &rate, &blocks, from, sizeof from);
        loader.blocks_left = blocks;
        LightLock_Lock(&sfx.lock);
        if (sfx.voice_serial == serial && t->active) {
            if (loader.file) {
                t->rate = rate;
                t->total = blocks;
                note("VOICE %s from %s: %lu Hz, %lu blocks", name, from, (unsigned long)rate, (unsigned long)blocks);
            } else {
                note("VOICE %s missing: no VAG/%.8s.VAG and not in VAGWAD.%s", name, name, languages[language]);
                gk_sfx_stream_stop(&sfx.core);
            }
        }
        LightLock_Unlock(&sfx.lock);
        return true;
    }
    if (!loader.file || !loader.blocks_left) return false;
    /* only this thread writes `written`, and the mixer never passes it */
    const uint32_t at = t->written, used = at - __atomic_load_n(&t->read, __ATOMIC_ACQUIRE);
    uint32_t room = RING - used, n = READ;
    if (room < n) return false;
    if (n > RING - at % RING) n = RING - at % RING;
    if (n > loader.blocks_left) n = loader.blocks_left;
    const uint32_t got = (uint32_t)fread(sfx.ring + 16u * (at % RING), 16, n, loader.file);
    LightLock_Lock(&sfx.lock);
    if (sfx.voice_serial == serial && t->active) {
        __atomic_store_n(&t->written, at + got, __ATOMIC_RELEASE);
        if (got != n) {
            note("VOICE %s ends early: the file is short", name);
            t->total = at + got;
            loader.blocks_left = got;
        }
        loader.blocks_left -= got;
    }
    LightLock_Unlock(&sfx.lock);
    return true;
}

bool gk_native_sfx_files(void)
{
    if (!sfx.ready) return false;
    /* the voice first: a bank can wait, a hint must not stop */
    if (voice_job()) return true;
    return bank_job();
}

/* ---- the game's thread --------------------------------------------------- */

static bool game_name(char dst[17], const uint8_t *src)
{
    size_t n = 0;
    for (; n < 16u && src[n] && src[n] != ' '; ++n) {
        const int c = src[n];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-'))
            return false;
        dst[n] = (char)c;
    }
    dst[n] = 0;
    return n > 0;
}

/* with the lock held */
static void add_job(const char *name, bool unload)
{
    if (sfx.job_put - sfx.job_get >= JOBS) { note("SFX bank request for %s dropped", name); return; }
    memcpy(sfx.jobs[sfx.job_put % JOBS].name, name, 17);
    sfx.jobs[sfx.job_put % JOBS].unload = unload;
    sfx.job_put++;
}

void gk_native_sfx_loader(const void *bytes, size_t len)
{
    if (!bytes || len != GK_SFX_COMMAND) return;
    const uint8_t *p = bytes;
    const unsigned cmd = (unsigned)p[2] | (unsigned)p[3] << 8;
    if (cmd != CMD_LOAD_BANK && cmd != CMD_UNLOAD_BANK && cmd != CMD_SET_LANGUAGE) return;
    ready();
    if (cmd == CMD_SET_LANGUAGE) {
        const uint32_t l = rd32(p + 4);
        if (l < sizeof languages / sizeof *languages) sfx.language = (int)l;
        return;
    }
    char name[17];
    if (!game_name(name, p + 16)) { gk_logf("SFX bank request without a usable name"); return; }
    if (!open_output()) return;
    LightLock_Lock(&sfx.lock);
    if (cmd == CMD_LOAD_BANK && !strcmp(name, "common")) sfx.common_asked = true;
    add_job(name, cmd == CMD_UNLOAD_BANK);
    LightLock_Unlock(&sfx.lock);
}

/* PLAY of "spool-<file>": the overlord's PlayVAGStream at priority 0. With
 * the lock held. */
static void play_voice(const uint8_t *c)
{
    char name[9];
    unsigned n = 0;
    for (; n < 8u && c[22 + n] && 22u + n < 32u; ++n)
        name[n] = (char)(c[22 + n] >= 'a' && c[22 + n] <= 'z' ? c[22 + n] - 32 : c[22 + n]);
    for (; n < 8u; ++n) name[n] = ' ';
    name[8] = 0;
    GkSfxParams q;
    gk_sfx_params(&q, c + 32);
    const int32_t id = (int32_t)rd32(c + 4);
    GkSfxStream *t = &sfx.core.stream;
    if (!id) return;
    if (sfx.movie) { note("VOICE %s not started: a cinematic is speaking", name); return; }
    if (t->active && !memcmp(name, sfx.voice, 8)) {
        t->volume = q.volume;
        t->id = id;
        if (t->paused) { if (t->held) t->resume = true; else t->paused = false; }
        return;
    }
    memcpy(sfx.voice, name, sizeof name);
    sfx.voice_serial++;
    t->ring = sfx.ring;
    t->ring_blocks = RING;
    gk_sfx_stream_start(&sfx.core, id, &q, 0, 0);
}

void gk_native_sfx_player(const void *bytes, size_t len)
{
    if (!bytes || len < GK_SFX_COMMAND || len % GK_SFX_COMMAND) return;
    ready();
    static unsigned shown;
    const uint8_t *p = bytes;
    const bool out = open_output();
    if (!sfx.ring) sfx.ring = malloc(16u * RING);
    int32_t dialog = -1;
    char spoken[9] = {0};
    LightLock_Lock(&sfx.lock);
    for (size_t off = 0; off < len; off += GK_SFX_COMMAND) {
        const uint8_t *c = p + off;
        const unsigned cmd = (unsigned)c[2] | (unsigned)c[3] << 8;
        const uint32_t id = rd32(c + 4);
        if (cmd == GK_SFX_PLAY && !memcmp(c + 16, "spool-", 6)) {
            if (out && sfx.ring) {
                play_voice(c);
                memcpy(spoken, sfx.voice, sizeof spoken);
            }
            continue;
        }
        if (cmd == GK_SFX_PLAY) {
            if (out && !sfx.common_asked) {
                /* the game asks for it as it starts; ask for it if that call did not come */
                sfx.common_asked = true;
                if (!gk_sfx_bank_known(&sfx.core, "common")) add_job("common", false);
            }
            if (shown < 24u) { shown++; note("SFX play %.16s id=%lu", (const char *)c + 16, (unsigned long)id); }
        }
        if (cmd == 8u && (c[4] & 4u)) dialog = (int32_t)rd32(c + 8);
        if (out) gk_sfx_command(&sfx.core, c);
    }
    LightLock_Unlock(&sfx.lock);
    /* the Training guide's own cues, as gk-native-gameplay-audio.c passes them */
    for (size_t off = 0; off < len; off += GK_SFX_COMMAND) {
        const uint8_t *c = p + off;
        const unsigned cmd = (unsigned)c[2] | (unsigned)c[3] << 8;
        char name[17];
        memcpy(name, c + 16, 16);
        name[16] = 0;
        if (cmd == GK_SFX_STOP || cmd == GK_SFX_PAUSE)
            gk_training_hint_event("", rd32(c + 4), cmd, 0);
        else if (cmd == GK_SFX_GROUP_PAUSE || cmd == GK_SFX_GROUP_STOP)
            gk_training_hint_event("", 0, cmd, c[4]);
        else if (cmd == GK_SFX_PLAY && (!strcmp(name, "b-eco-pickup") || !strcmp(name, "buzzer-pickup") || !strcmp(name, "icrate-nobreak")))
            gk_training_hint_event(name, rd32(c + 4), cmd, c[60]);
    }
    if (spoken[0]) {
        for (int i = 7; i >= 0 && spoken[i] == ' '; --i) spoken[i] = 0;
        gk_training_hint_spoken(spoken);
    }
    /* a cinematic's voice plays at full request under the dialogue volume */
    if (dialog >= 0) {
        int32_t v = dialog << 4;
        gk_cinema_voice_volume((float)(v > 0x3fff ? 0x3fff : v) / 16384.f);
    }
}

void gk_native_sfx_movie(bool running)
{
    if (!sfx.ready || sfx.movie == running) return;
    LightLock_Lock(&sfx.lock);
    sfx.movie = running;
    if (running) gk_sfx_stream_stop(&sfx.core);
    LightLock_Unlock(&sfx.lock);
}

bool gk_native_sfx_speaking(void) { return sfx.ready && sfx.core.stream.active; }

bool gk_native_sfx_publish(uint32_t info)
{
    if (!sfx.ready || info < 0x10000u || info + 24u > GK_EE_SIZE) return false;
    LightLock_Lock(&sfx.lock);
    const bool active = sfx.core.stream.active;
    const int32_t state[2] = {gk_sfx_stream_clock(&sfx.core), sfx.core.stream.id};
    LightLock_Unlock(&sfx.lock);
    if (!active && !sfx.publishing) return false;
    sfx.publishing = active;
    memcpy(gk_ee_base + info + 16, state, 8);
    return true;
}

void gk_native_sfx_pump(void)
{
    if (!sfx.ready) return;
    char line[NOTES][160];
    unsigned lines = 0;
    LightLock_Lock(&sfx.lock);
    while (sfx.note_get != sfx.note_put) memcpy(line[lines++], sfx.notes[sfx.note_get++ % NOTES], sizeof line[0]);
    const bool due = sfx.frames - sfx.log_at >= 10u * GK_MUS_RATE;
    const GkSfxStats s = sfx.core.stats;
    const int32_t peak = sfx.peak;
    const uint32_t starved = sfx.core.stream.starved;
    unsigned banks = 0;
    for (unsigned i = 0; i < GK_SFX_BANKS; ++i) banks += sfx.core.banks[i].live;
    if (due) { sfx.log_at = sfx.frames; sfx.peak = 0; }
    LightLock_Unlock(&sfx.lock);
    for (unsigned i = 0; i < lines; ++i) gk_logf("%s", line[i]);
    if (!due) return;
    gk_logf("SFX banks=%u out_peak=%ld plays=%lu tones=%lu not_found=%lu over_limit=%lu full=%lu sounds=%lu handlers=%lu "
            "voices=%lu steals=%lu dropped=%lu noise=%lu reverb_only=%lu other_bank=%lu plugin=%lu unknown=%lu runaway=%lu "
            "bad=%lu decode_err=%lu auto_pitch=%lu music_group=%lu voice_starved=%lu",
            banks, (long)peak, (unsigned long)s.plays, (unsigned long)s.tones, (unsigned long)s.no_sound,
            (unsigned long)s.refused_limit, (unsigned long)s.refused_full, (unsigned long)s.sounds_peak,
            (unsigned long)s.handlers_peak, (unsigned long)s.voices_peak, (unsigned long)s.steals, (unsigned long)s.dropped,
            (unsigned long)s.noise, (unsigned long)s.reverb_only, (unsigned long)s.indirect, (unsigned long)s.plugins,
            (unsigned long)s.unknown_grains, (unsigned long)s.runaway, (unsigned long)s.bad_grains,
            (unsigned long)s.decode_errors, (unsigned long)s.auto_pitch, (unsigned long)s.group_music, (unsigned long)starved);
}

/* After gk_native_music_exit, which ends both threads. */
void gk_native_sfx_exit(void)
{
    if (!sfx.ready) return;
    gk_sfx_kill_all(&sfx.core);
    for (unsigned i = 0; i < GK_SFX_BANKS; ++i) free(sfx.core.banks[i].file);
    close_voice();
    free(loader.dir);
    free(sfx.ring);
    memset(&loader, 0, sizeof loader);
    memset(&sfx, 0, sizeof sfx);
}
#endif /* JAK_SFX */
