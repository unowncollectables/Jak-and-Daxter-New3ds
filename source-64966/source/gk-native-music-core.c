/* The port's own player for the game's .MUS music files; see
 * gk-native-music-core.h. */
#ifndef JAK_MUSIC
#define JAK_MUSIC 0
#endif
#if JAK_MUSIC || defined(GK_MUS_HOST)
#include "gk-native-music-core.h"

#include <math.h>
#include <string.h>

static uint16_t rd16(const uint8_t *p) { return (uint16_t)(p[0] | p[1] << 8); }
static uint32_t rd32(const uint8_t *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }
static bool fourcc(const uint8_t *p, const char *s) { return !memcmp(p, s, 4); }
static bool span(size_t total, uint32_t off, uint32_t len) { return off <= total && len <= total - off; }

/* ---- the file ------------------------------------------------------ */

/* A file starts with its type, a chunk count and each chunk's offset and
 * size. A music file has three: the SBv2 bank, its samples, and the
 * sequence data, which is itself a chunk list whose first chunk is the
 * MID or MMID block. */
bool gk_mus_open(GkMusBank *b, const void *bytes, size_t size)
{
    memset(b, 0, sizeof *b);
    const uint8_t *f = bytes;
    if (!f || size < 32u) return false;
    const uint32_t type = rd32(f), n = rd32(f + 4);
    if ((type != 1u && type != 3u) || n != 3u || size < 8u + 8u * n) return false;
    uint32_t off[3], len[3];
    for (unsigned i = 0; i < 3u; ++i) {
        off[i] = rd32(f + 8 + 8 * i);
        len[i] = rd32(f + 12 + 8 * i);
        if (!span(size, off[i], len[i])) return false;
    }
    b->file = f;
    b->size = size;
    b->bank = f + off[0];
    b->bank_size = len[0];
    b->samples = f + off[1];
    b->samples_size = len[1];
    if (b->bank_size < 40u || !fourcc(b->bank, "SBv2")) return false;
    b->sounds = (unsigned)(int16_t)rd16(b->bank + 20);
    b->progs = (unsigned)(int16_t)rd16(b->bank + 22);
    b->first_sound = rd32(b->bank + 28);
    b->first_prog = rd32(b->bank + 32);
    if ((int)b->sounds <= 0 || (int)b->progs < 0 || b->sounds > 4096u || b->progs > 4096u) return false;
    if (!span(b->bank_size, b->first_sound, 28u * b->sounds) || !span(b->bank_size, b->first_prog, 8u * b->progs))
        return false;
    const uint8_t *seq = f + off[2];
    const size_t seq_size = len[2];
    if (seq_size < 16u || rd32(seq + 4) < 1u) return false;
    const uint32_t moff = rd32(seq + 8), mlen = rd32(seq + 12);
    if (!span(seq_size, moff, 16u)) return false;
    b->midi = seq + moff;
    b->midi_size = span(seq_size, moff, mlen) && mlen >= 16u ? mlen : seq_size - moff;
    if (fourcc(b->midi, "MID ")) {
        if (b->midi_size < 40u) return false;
        b->multi = false;
        b->segments = 1;
        b->midi_id = rd32(b->midi + 8);
    } else if (fourcc(b->midi, "MMID")) {
        b->multi = true;
        b->segments = b->midi[7];
        b->midi_id = rd32(b->midi + 8);
        if (!b->segments || !span(b->midi_size, 16u, 4u * b->segments)) return false;
        for (unsigned i = 0; i < b->segments; ++i)
            if (!span(b->midi_size, rd32(b->midi + 16 + 4 * i), 44u)) return false;
    } else
        return false;
    return true;
}

/* A MID block (a sequence of its own, or one MMID segment). */
static const uint8_t *seg_block(const GkMusBank *b, unsigned seg)
{
    if (!b->multi) return seg == 0 ? b->midi : NULL;
    if (seg >= b->segments) return NULL;
    return b->midi + rd32(b->midi + 16 + 4 * seg);
}

/* ---- pitch and volume ---------------------------------------------- */

/* The SPU2's pitch for `note` + `fine`/128 on a sample recorded at
 * `center_note` + `center_fine`/128 (the library adds the centre's fine
 * tune): 4096 is the sample's own rate at 48 kHz. A non-negative centre
 * marks a PS1-rate (44.1 kHz) sample. In whole numbers, with the PS2 sound
 * library's own rounding: a twelfth of an octave times a 1536th of one. */
uint16_t gk_mus_note_pitch(int center_note, int center_fine, int note, int fine)
{
    static uint16_t semi[12], cent[128];
    if (!cent[0]) {
        for (int i = 0; i < 12; ++i) semi[i] = (uint16_t)(32768.0 * exp2(i / 12.0));
        for (int i = 127; i >= 0; --i) cent[i] = (uint16_t)(32768.0 * exp2(i / 1536.0));
    }
    const bool ps1 = center_note >= 0;
    if (!ps1) center_note = -center_note;
    note = (uint16_t)note; /* as the library takes it: a note below 0 wraps */
    const int at = (note - center_note) * 128 + fine + (uint8_t)center_fine;
    const int oct = at >= 0 ? at / 1536 : -((1535 - at) / 1536), in = at - oct * 1536;
    uint32_t v = (uint32_t)semi[in / 128] * cent[in % 128] >> 16;
    const int down = 2 - oct;
    if (down > 16) v = 0;
    else if (down > 0) v = (v + (1u << (down - 1))) >> down;
    if (ps1) v = 44100u * v / 48000u;
    return (uint16_t)v;
}

/* The pan table the game's own overlord hands the library at start
 * (InitSound_Overlord, snd_SetPanTable), not the library's equal-power
 * default: from hard left (0) to the centre (90) the left side stays at
 * full and the right rises from 0xc00 to full, and the other way round up
 * to 180. A centred sound is at full volume on both sides. The table's
 * second half (behind the listener) is never read: past 180 the library
 * reads the first half with the sides swapped. */
static int16_t pan_l[181], pan_r[181];
static void pan_init(void)
{
    if (pan_l[0]) return;
    for (int i = 0; i <= 90; ++i) {
        const int16_t rise = (int16_t)(i * 0x33ff / 0x5a + 0xc00);
        pan_l[90 - i] = 0x3fff;
        pan_l[180 - i] = rise;
        pan_r[i] = rise;
        pan_r[90 + i] = 0x3fff;
    }
}

void gk_mus_make_volume(int sound_vol, int vel_vol, int pan, int prog_vol, int prog_pan, int tone_vol,
                        int tone_pan, int32_t *l, int32_t *r)
{
    pan_init();
    int32_t v = sound_vol * 258;
    v = v * vel_vol / 0x7f;
    v = v * prog_vol / 0x7f;
    v = v * tone_vol / 0x7f;
    *l = *r = 0;
    if (!v) return;
    int p = pan + tone_pan + prog_pan;
    while (p >= 360) p -= 360;
    while (p < 0) p += 360;
    p = p >= 270 ? p - 270 : p + 90;
    if (p < 180) {
        *l = pan_l[p] * v / 0x3fff;
        *r = pan_r[p] * v / 0x3fff;
    } else {
        *r = pan_l[p - 180] * v / 0x3fff;
        *l = pan_r[p - 180] * v / 0x3fff;
    }
}

/* The group's master volume, applied on a square law. */
int32_t gk_mus_group_volume(int32_t v, int32_t master)
{
    if (v >= 0x7fff) v = 0x7ffe;
    v = v * master / 0x400;
    const int sign = v < 0 ? -1 : 1;
    return v * v / 0x7ffe * sign;
}

static void voice_apply_volume(GkMusPlayer *p, GkMusVoice *v)
{
    int32_t l = v->base_l, r = v->base_r;
    if (v->group < 15u) {
        l = gk_mus_group_volume(l, p->master[v->group]);
        r = gk_mus_group_volume(r, p->master[v->group]);
    }
    /* SetVolume(l >> 1, r >> 1): a fixed volume register holds half */
    v->vol_l = (int32_t)((int16_t)l >> 1) << 1;
    v->vol_r = (int32_t)((int16_t)r >> 1) << 1;
}

uint16_t gk_mus_voice_pitch(const GkMusVoice *v)
{
    const int base = (v->note << 7) + v->pmod;
    int n;
    if (v->bend >= 0) n = v->tone.pb_high * (v->bend << 7) / 0x7fff + base;
    else n = v->tone.pb_low * (v->bend << 7) / 0x8000 + base;
    return gk_mus_note_pitch(v->tone.center_note, v->tone.center_fine, n / 128, n % 128);
}

/* ---- the envelope (the SPU2's ADSR) --------------------------------- */

static void env_phase(GkMusEnv *e, uint16_t a1, uint16_t a2)
{
    switch (e->phase) {
    case 1:
        e->exp = (a1 >> 15) & 1u;
        e->decrease = false;
        e->shift = (a1 >> 10) & 31;
        e->step = 7 - ((a1 >> 8) & 3);
        e->target = 0x7fff;
        break;
    case 2:
        e->exp = true;
        e->decrease = true;
        e->shift = (a1 >> 4) & 15;
        e->step = -8;
        e->target = ((a1 & 15) + 1) << 11;
        break;
    case 3:
        e->exp = (a2 >> 15) & 1u;
        e->decrease = (a2 >> 14) & 1u;
        e->shift = (a2 >> 8) & 31;
        e->step = e->decrease ? -8 + ((a2 >> 6) & 3) : 7 - ((a2 >> 6) & 3);
        e->target = 0;
        break;
    case 4:
        e->exp = (a2 >> 5) & 1u;
        e->decrease = true;
        e->shift = a2 & 31;
        e->step = -8;
        e->target = 0;
        break;
    default: break;
    }
}

/* One 48 kHz step: the level moves by step << (11 - shift) every
 * 1 << (shift - 11) samples; exponential attack slows to a quarter above
 * 0x6000, exponential decrease scales the step by the level. */
static void env_run(GkMusEnv *e, uint16_t a1, uint16_t a2)
{
    if (!e->phase) return;
    uint32_t cycle = 0x800000u;
    if (e->shift > 11) cycle >>= (e->shift - 11);
    int32_t step = e->step * (1 << (e->shift < 11 ? 11 - e->shift : 0));
    if (e->exp) {
        if (!e->decrease && e->level > 0x6000) cycle >>= 2;
        if (e->decrease) step = step * e->level >> 15;
    }
    e->counter += cycle;
    if (e->counter >= 0x800000u) {
        e->counter = 0;
        int32_t lv = e->level + step;
        e->level = lv < 0 ? 0 : lv > 0x7fff ? 0x7fff : lv;
    }
    if (e->phase == 3) return;
    if ((!e->decrease && e->level >= e->target) || (e->decrease && e->level <= e->target)) {
        e->phase = e->phase == 1 ? 2 : e->phase == 2 ? 3 : 0;
        if (!e->phase) e->level = 0;
        env_phase(e, a1, a2);
    }
}

/* ---- the voice (PS2 ADPCM) ----------------------------------------- */

static const int8_t adpcm_f[5][2] = {{0, 0}, {60, 0}, {115, -52}, {98, -55}, {122, -60}};

static void voice_block(GkMusVoice *v)
{
    v->header = v->block[0];
    v->flags = v->block[1];
    if (v->flags & 4u) v->loop = v->block;
    v->nib = 0;
}

void gk_mus_voice_off(GkMusVoice *v)
{
    v->on = false;
    v->env.phase = 0;
    v->env.level = 0;
}

static int16_t voice_decode(GkMusVoice *v, uint32_t *errors)
{
    const uint8_t d = v->block[2 + (v->nib >> 1)];
    const int nib = (v->nib & 1u) ? d >> 4 : d & 15;
    int shift = v->header & 15;
    if (shift > 12) shift = 9;
    unsigned filt = v->header >> 4;
    if (filt > 4u) { filt = 0; ++*errors; }
    int32_t s = (int32_t)(int16_t)(uint16_t)(nib << 12) >> shift;
    s += (v->h1 * adpcm_f[filt][0] + v->h2 * adpcm_f[filt][1] + 32) >> 6;
    if (s > 32767) s = 32767;
    if (s < -32768) s = -32768;
    v->h2 = v->h1;
    v->h1 = s;
    if (++v->nib == 28u) {
        if (v->flags & 1u) {
            v->block = v->loop;
            if (!(v->flags & 2u)) gk_mus_voice_off(v);
        } else
            v->block += 16;
        if (v->on) {
            if (v->block + 16 > v->tone.sample_end) { gk_mus_voice_off(v); ++*errors; }
            else voice_block(v);
        }
    }
    return (int16_t)s;
}

/* From the start of its sample, with a fresh envelope. */
void gk_mus_voice_key_on(GkMusVoice *v)
{
    v->on = true;
    v->block = v->loop = v->tone.sample;
    voice_block(v);
    v->env.phase = 1;
    env_phase(&v->env, v->tone.adsr1, v->tone.adsr2);
}

/* Adds n stereo frames of one voice to acc. Returns the frame it ended on,
 * or n. */
unsigned gk_mus_voice_mix(GkMusVoice *v, int32_t *acc, unsigned n, uint32_t *errors)
{
    const uint32_t step = v->pitch > 0x3fffu ? 0x3fffu : v->pitch;
    const bool heard = !v->paused && (v->vol_l || v->vol_r);
    for (unsigned f = 0; f < n; ++f) {
        /* The SPU reads 16 to 19 samples ahead of what it plays, four at a
         * time, and a sample that ends (rather than repeats) goes quiet when
         * the reading gets there. */
        if (v->ahead < 16) {
            v->ahead += 4;
            if ((v->flags & 3u) == 1u && v->nib + (unsigned)v->ahead >= 28u) { gk_mus_voice_off(v); return f; }
        }
        if (heard) {
            /* 4-point cubic (Catmull-Rom) between ring[1] and ring[2] */
            const float a = v->ring[0], b = v->ring[1], c = v->ring[2], d = v->ring[3];
            const float t = (float)v->frac * (1.f / 4096.f);
            const float fs = b + 0.5f * t * (c - a + t * (2.f * a - 5.f * b + 4.f * c - d + t * (3.f * (b - c) + d - a)));
            int32_t s = (int32_t)(fs >= 0.f ? fs + 0.5f : fs - 0.5f);
            if (s > 32767) s = 32767;
            if (s < -32768) s = -32768;
            s = s * v->env.level >> 15;
            acc[2 * f] += s * v->vol_l >> 15;
            acc[2 * f + 1] += s * v->vol_r >> 15;
        }
        if (!v->paused) {
            v->frac += step;
            while (v->frac >= 4096u && v->on) {
                v->frac -= 4096u;
                v->ahead--;
                const int16_t s = voice_decode(v, errors);
                v->ring[0] = v->ring[1]; v->ring[1] = v->ring[2]; v->ring[2] = v->ring[3]; v->ring[3] = s;
            }
        }
        env_run(&v->env, v->tone.adsr1, v->tone.adsr2);
        if (!v->env.phase) { v->on = false; return f; }
    }
    return n;
}

static GkMusVoice *voice_alloc(GkMusPlayer *p, int priority)
{
    GkMusVoice *best = NULL;
    for (unsigned i = 0; i < GK_MUS_VOICES; ++i)
        if (!p->voices[i].on) return &p->voices[i];
    /* all busy: take the quietest releasing voice, else the oldest of the
     * lowest priority */
    for (unsigned i = 0; i < GK_MUS_VOICES; ++i) {
        GkMusVoice *v = &p->voices[i];
        if (v->env.phase == 4 && (!best || v->env.level < best->env.level)) best = v;
    }
    if (!best)
        for (unsigned i = 0; i < GK_MUS_VOICES; ++i) {
            GkMusVoice *v = &p->voices[i];
            if (v->tone.priority > priority) continue;
            if (!best || v->tone.priority < best->tone.priority ||
                (v->tone.priority == best->tone.priority && v->serial < best->serial))
                best = v;
        }
    if (best) p->stats.steals++;
    return best;
}

/* ---- the sequencer -------------------------------------------------- */

/* A 24-byte tone record, the same in the music's and the effects' banks;
 * the program's volume and pan are the caller's. */
bool gk_mus_tone_read(const uint8_t *tn, const uint8_t *samples, size_t samples_size, GkMusTone *t)
{
    const uint32_t so = rd32(tn + 16);
    if (!span(samples_size, so, 16u)) return false;
    t->tone = tn;
    t->sample = samples + so;
    t->sample_end = samples + samples_size;
    t->priority = (int8_t)tn[0];
    t->tone_vol = (int8_t)tn[1];
    t->center_note = (int8_t)tn[2];
    t->center_fine = (int8_t)tn[3];
    t->tone_pan = (int16_t)rd16(tn + 4);
    t->pb_low = (int8_t)tn[8];
    t->pb_high = (int8_t)tn[9];
    t->adsr1 = rd16(tn + 10);
    t->adsr2 = rd16(tn + 12);
    return true;
}

static bool tone_at(const GkMusBank *b, unsigned prog, unsigned i, GkMusTone *t)
{
    const uint8_t *pr = b->bank + b->first_prog + 8u * prog;
    const unsigned n = (unsigned)(int8_t)pr[0];
    if (i >= n) return false;
    const uint32_t first = rd32(pr + 4) + 24u * i;
    if (!span(b->bank_size, first, 24u) || !gk_mus_tone_read(b->bank + first, b->samples, b->samples_size, t))
        return false;
    t->prog_vol = (int8_t)pr[1];
    t->prog_pan = (int16_t)rd16(pr + 2);
    return true;
}

static int track_pan(const GkMusPlayer *p, const GkMusTrack *t, unsigned ch)
{
    int pan = t->chanpan[ch] + p->pan;
    if (pan >= 360) pan -= 360;
    return pan;
}

static void voice_volume(GkMusPlayer *p, GkMusVoice *v)
{
    if (v->track < 0) return;
    const GkMusTrack *t = &p->tracks[v->track];
    gk_mus_make_volume(p->vol, v->velocity * t->chanvol[v->channel] / 127, track_pan(p, t, v->channel),
                       v->tone.prog_vol, v->tone.prog_pan, v->tone.tone_vol, v->tone.tone_pan, &v->base_l,
                       &v->base_r);
    voice_apply_volume(p, v);
}

static void note_on(GkMusPlayer *p, int ti, uint8_t ch, uint8_t note, uint8_t vel)
{
    GkMusTrack *t = &p->tracks[ti];
    const GkMusBank *b = p->bank;
    const unsigned prog = t->program[ch];
    if (prog >= b->progs) { p->stats.bad_events++; return; }
    for (unsigned i = 0;; ++i) {
        GkMusTone tone;
        if (!tone_at(b, prog, i, &tone)) break;
        if ((int)note < (int8_t)tone.tone[6] || (int)note > (int8_t)tone.tone[7]) continue;
        /* a reverb-only tone feeds only the effect path, which the game
         * keeps off (its overlord sets both cores' reverb off at start and
         * never turns it on), so on the PS2 it is silent too */
        if (rd16(tone.tone + 14) & 0x10u) { p->stats.reverb_only++; continue; }
        GkMusVoice *v = voice_alloc(p, tone.priority);
        if (!v) continue;
        memset(v, 0, sizeof *v);
        v->on = true;
        v->serial = ++p->serial;
        v->track = ti;
        v->channel = ch;
        v->note = note;
        v->velocity = vel;
        v->group = p->group;
        v->tone = tone;
        v->bend = t->bend[ch];
        v->pmod = 0;
        voice_volume(p, v);
        v->pitch = gk_mus_voice_pitch(v);
        gk_mus_voice_key_on(v);
        p->stats.notes++;
    }
    unsigned live = 0;
    for (unsigned i = 0; i < GK_MUS_VOICES; ++i) live += p->voices[i].on;
    if (live > p->stats.voices_peak) p->stats.voices_peak = live;
}

void gk_mus_voice_key_off(GkMusVoice *v)
{
    if (!v->on || v->keyed_off) return;
    v->keyed_off = true;
    v->env.phase = 4;
    v->env.counter = 0;
    env_phase(&v->env, v->tone.adsr1, v->tone.adsr2);
}

static void notes_off(GkMusPlayer *p, int ti, uint8_t ch, uint8_t note)
{
    for (unsigned i = 0; i < GK_MUS_VOICES; ++i) {
        GkMusVoice *v = &p->voices[i];
        if (v->on && v->track == ti && v->channel == ch && v->note == note) gk_mus_voice_key_off(v);
    }
}

static void track_stop(GkMusPlayer *p, int ti)
{
    p->tracks[ti].complete = true;
    for (unsigned i = 0; i < GK_MUS_VOICES; ++i)
        if (p->voices[i].on && p->voices[i].track == ti) gk_mus_voice_key_off(&p->voices[i]);
}

static bool start_segment(GkMusPlayer *p, unsigned seg);

static void stop_segment(GkMusPlayer *p, unsigned seg)
{
    for (int i = 0; i < GK_MUS_TRACKS; ++i)
        if (p->tracks[i].live && p->tracks[i].segment == seg) track_stop(p, i);
}

/* The adaptive-music commands a segment carries in a 0xF0 0x75 system
 * message, up to its 0xF7: compare GlobalExcite (never set in Jak 1, so
 * 0) or a register, skip the next command or a 0x04..0x05 block, start or
 * stop segments, set and step registers, define and run macros, define
 * channel groups and mute the channels of a group whose excitement is
 * outside their range. Returns false when the calling track is to end. */
static bool gate(int *skip)
{
    if (!*skip) return true;
    if (*skip == 1) *skip = 0;
    return false;
}

static bool run_ame(GkMusPlayer *p, int ti, const uint8_t **sp, const uint8_t *end, unsigned depth)
{
    const uint8_t *s = *sp;
    int skip = 0;
    bool cont = true, done = false;
#define NEED(n) do { if ((size_t)(end - s) < (size_t)(n)) { p->stats.bad_events++; *sp = end; return false; } } while (0)
    while (!done) {
        NEED(1);
        const uint8_t op = *s++;
        p->stats.ame_ops++;
        switch (op) {
        case 0x00: NEED(1); if (gate(&skip)) { if (p->excite <= s[0] + 1) skip = 1; } s += 1; break;
        case 0x01: NEED(1); if (gate(&skip)) { if (p->excite != s[0] + 1) skip = 1; } s += 1; break;
        case 0x02: NEED(1); if (gate(&skip)) { if (p->excite > s[0] + 1) skip = 1; } s += 1; break;
        case 0x03: NEED(1); if (gate(&skip)) { stop_segment(p, s[0]); } s += 1; break;
        case 0x04: if (skip == 1) skip = 2; break;
        case 0x05: if (skip == 2) skip = 0; break;
        case 0x06: NEED(2); if (gate(&skip)) { if (p->reg[s[0] & 15] > s[1] - 1) skip = 1; } s += 2; break;
        case 0x07: NEED(2); if (gate(&skip)) { if (p->reg[s[0] & 15] < s[1] + 1) skip = 1; } s += 2; break;
        case 0x0b: {
            NEED(1);
            p->macro[s[0] & 15] = s + 1;
            while (s < end && *s != 0xf7) s++;
            NEED(1);
            s++;
        } break;
        case 0x0c:
            NEED(1); if (gate(&skip)) { const uint8_t *m = p->macro[s[0] & 15];
                if (m && depth < 8u) {
                    const uint8_t *mp = m;
                    if (!run_ame(p, ti, &mp, end, depth + 1u)) { cont = false; done = true; }
                } } s += 1;
            break;
        case 0x0d: NEED(1); if (gate(&skip)) { cont = false; done = true; start_segment(p, (unsigned)p->reg[s[0] & 15] - 1u); } s += 1; break;
        case 0x0e: NEED(1); if (gate(&skip)) { start_segment(p, (unsigned)p->reg[s[0] & 15] - 1u); } s += 1; break;
        case 0x0f:
            if (skip) {
                while (s < end && *s != 0xf7) s++;
                NEED(1);
                s++;
                if (skip == 1) skip = 0;
            } else {
                NEED(2);
                GkMusGroup *g = &p->groups[s[0] & 15];
                g->basis = s[1];
                s += 2;
                unsigned c = 0;
                while (s < end && *s != 0xf7) {
                    NEED(3);
                    if (c < 16u) { g->channel[c] = s[0] & 15; g->lo[c] = s[1]; g->hi[c] = s[2]; c++; }
                    s += 3;
                }
                NEED(1);
                s++;
                g->count = (uint8_t)c;
            }
            break;
        case 0x10:
            NEED(1); if (gate(&skip)) { const GkMusGroup *g = &p->groups[s[0] & 15];
                const uint8_t comp = g->basis == 0 ? p->excite : p->reg[(g->basis - 1) & 15];
                for (unsigned c = 0; c < g->count; ++c)
                    p->tracks[ti].mute[g->channel[c]] = comp < g->lo[c] || comp > g->hi[c]; } s += 1;
            break;
        case 0x11: NEED(1); if (gate(&skip)) { done = true; cont = false; start_segment(p, s[0]); } s += 1; break;
        case 0x12: NEED(1); if (gate(&skip)) { start_segment(p, s[0]); } s += 1; break;
        case 0x13: NEED(2); if (gate(&skip)) { p->reg[s[0] & 15] = s[1]; } s += 2; break;
        case 0x14: NEED(1); if (gate(&skip)) { if (p->reg[s[0] & 15] < 0x7f) p->reg[s[0] & 15]++; } s += 1; break;
        case 0x15: NEED(1); if (gate(&skip)) { if (p->reg[s[0] & 15] > 0) p->reg[s[0] & 15]--; } s += 1; break;
        case 0x16: NEED(2); if (gate(&skip)) { if (p->reg[s[0] & 15] != s[1]) skip = 1; } s += 2; break;
        default:
            p->stats.bad_events++;
            *sp = s;
            return false;
        }
        if (s < end && *s == 0xf7) { s++; done = true; }
        else if (s >= end) { cont = false; done = true; }
    }
#undef NEED
    *sp = s;
    return cont;
}

static bool read_vlq(const uint8_t **sp, const uint8_t *end, uint32_t *out)
{
    uint32_t v = 0;
    for (unsigned i = 0; i < 4u; ++i) {
        if (*sp >= end) return false;
        const uint8_t c = *(*sp)++;
        v = v << 7 | (c & 0x7fu);
        if (!(c & 0x80u)) { *out = v; return true; }
    }
    return false;
}

/* The library's own integer clock: a tick is 4166 us (1000000 / 240), the
 * wait to the next event is rounded up to whole ticks and what that
 * overshoots (in hundredths of a MIDI tick) is carried to the next one. */
static void track_delta(GkMusTrack *t)
{
    enum { TICK_US = 1000000 / 240 };
    uint32_t d;
    if (!read_vlq(&t->ptr, t->end, &d)) { t->complete = true; return; }
    uint32_t per = t->tempo / t->ppq; /* us per MIDI tick */
    if (!per) per = 1;
    const int64_t ppt = 100u * TICK_US / per;
    int64_t td = 100ll * d + t->tick_error;
    if (td < ppt / 2) { t->tick_error = (int32_t)td; return; }
    t->countdown = (uint32_t)(((uint64_t)(td / 100) * t->tempo / t->ppq + TICK_US - 1u) / TICK_US);
    t->tick_error = (int32_t)(td - ppt * t->countdown);
}

static int16_t midi_pan(uint8_t v)
{
    return v >= 64 ? (int16_t)(90 * (v - 64) / 63) : (int16_t)(90 * v / 64 + 270);
}

static void track_event(GkMusPlayer *p, int ti)
{
    GkMusTrack *t = &p->tracks[ti];
    const uint8_t *e = t->end;
#define NEED(n) do { if ((size_t)(e - t->ptr) < (size_t)(n)) { t->complete = true; return; } } while (0)
    NEED(1);
    if (*t->ptr & 0x80u) t->status = *t->ptr++;
    const uint8_t ch = t->status & 15u;
    switch (t->status >> 4) {
    case 0x8: NEED(2); notes_off(p, ti, ch, t->ptr[0]); t->ptr += 2; break;
    case 0x9:
        NEED(2);
        if (!t->ptr[1]) notes_off(p, ti, ch, t->ptr[0]);
        else if (!t->mute[ch]) note_on(p, ti, ch, t->ptr[0], t->ptr[1]);
        t->ptr += 2;
        break;
    case 0xa: NEED(2); p->stats.bad_events++; t->ptr += 2; break;
    case 0xb:
        NEED(2);
        if (t->ptr[0] == 7u) t->chanvol[ch] = (int8_t)t->ptr[1];
        else if (t->ptr[0] == 10u) t->chanpan[ch] = midi_pan(t->ptr[1]);
        else p->stats.controllers_other++;
        t->ptr += 2;
        break;
    case 0xc: NEED(1); t->program[ch] = t->ptr[0]; t->ptr += 1; break;
    case 0xd: NEED(1); notes_off(p, ti, ch, t->ptr[0]); t->ptr += 1; break; /* as the library: keys off that note */
    case 0xe: {
        NEED(2);
        const int32_t v = 0xffff * ((t->ptr[0] & 0x7f) | (t->ptr[1] & 0x7f) << 7) / 0x3fff;
        t->bend[ch] = (int16_t)(uint16_t)(v + 0x8000);
        for (unsigned i = 0; i < GK_MUS_VOICES; ++i) {
            GkMusVoice *v2 = &p->voices[i];
            if (v2->on && v2->track == ti && v2->channel == ch) { v2->bend = t->bend[ch]; v2->pitch = gk_mus_voice_pitch(v2); }
        }
        t->ptr += 2;
    } break;
    case 0xf:
        if (t->status == 0xff) {
            NEED(2);
            const uint8_t type = t->ptr[0], len = t->ptr[1];
            if (type == 0x2f) {
                t->ptr = t->start;
                p->stats.loops++;
                if (--t->repeats == 0) t->complete = true;
                if (t->repeats < 0) t->repeats = 0;
                break;
            }
            NEED(2u + len);
            if (type == 0x51 && len >= 3u) {
                t->tempo = (uint32_t)t->ptr[2] << 16 | (uint32_t)t->ptr[3] << 8 | t->ptr[4];
                if (!t->tempo) t->tempo = 500000;
            }
            t->ptr += 2u + len;
            break;
        }
        if (t->status == 0xf0) {
            NEED(1);
            if (t->ptr[0] == 0x75 && p->ame) {
                t->ptr++;
                if (!run_ame(p, ti, &t->ptr, t->end, 0)) t->complete = true;
                break;
            }
        }
        /* fall through */
    default:
        p->stats.bad_events++;
        t->complete = true;
        break;
    }
#undef NEED
}

static void track_tick(GkMusPlayer *p, int ti)
{
    GkMusTrack *t = &p->tracks[ti];
    if (t->paused || t->complete) return;
    if (t->ptr == NULL) { t->ptr = t->start; track_delta(t); }
    else if (t->countdown) t->countdown--;
    while (!t->complete && !t->countdown) {
        track_event(p, ti);
        if (!t->complete) track_delta(t);
    }
}

/* A track that has ended takes its voices with it, as the library's
 * handler does when it goes away: a note the segment left on must not
 * sound on (a looping sample would hold for good). */
static void track_end(GkMusPlayer *p, int ti)
{
    p->tracks[ti].live = false;
    for (unsigned i = 0; i < GK_MUS_VOICES; ++i)
        if (p->voices[i].on && p->voices[i].track == ti) { gk_mus_voice_off(&p->voices[i]); p->stats.cut++; }
}

static bool start_segment(GkMusPlayer *p, unsigned seg)
{
    const GkMusBank *b = p->bank;
    const uint8_t *m = seg_block(b, seg);
    if (!m) return false;
    for (int i = 0; i < GK_MUS_TRACKS; ++i)
        if (p->tracks[i].live && p->tracks[i].segment == seg) return true;
    if (b->multi) {
        const uint32_t type = rd32(m + 40) >> 24 & 15u;
        if (type != 1u && type != 3u) return false;
    }
    int slot = -1;
    for (int i = 0; i < GK_MUS_TRACKS; ++i)
        if (!p->tracks[i].live) { slot = i; break; }
    if (slot < 0) { p->stats.bad_events++; return false; }
    const size_t base = (size_t)(m - b->midi);
    const uint32_t ds = rd32(m + 24);
    GkMusTrack *t = &p->tracks[slot];
    memset(t, 0, sizeof *t);
    if (!span(b->midi_size, (uint32_t)base, 0) || !span(b->midi_size - base, ds, 1)) return false;
    t->live = true;
    t->segment = seg;
    t->start = m + ds;
    t->end = b->midi + b->midi_size;
    t->tempo = rd32(m + 32);
    t->ppq = rd32(m + 36);
    if (!t->tempo) t->tempo = 500000;
    if (!t->ppq || t->ppq > 100000u) t->ppq = 480;
    t->repeats = p->sound_repeats;
    t->paused = p->paused;
    for (unsigned c = 0; c < 16u; ++c) t->chanvol[c] = 0x7f;
    p->stats.segments_started++;
    return true;
}

/* ---- the player ------------------------------------------------------ */

void gk_mus_init(GkMusPlayer *p)
{
    memset(p, 0, sizeof *p);
    for (unsigned g = 0; g < 16u; ++g) p->master[g] = 0x400;
    pan_init();
}

bool gk_mus_play(GkMusPlayer *p, const GkMusBank *b, unsigned sound, int vol, int pan)
{
    gk_mus_kill(p);
    p->paused = false; /* a pause ends with the sound it paused */
    if (!b || sound >= b->sounds) return false;
    const uint8_t *s = b->bank + b->first_sound + 28u * sound;
    const int32_t type = (int32_t)rd32(s);
    const uint32_t midi_id = rd32(s + 12);
    if (midi_id != b->midi_id || (type == 4 && b->multi) || (type == 5 && !b->multi) || (type != 4 && type != 5))
        return false;
    p->bank = b;
    p->ame = type == 5;
    p->sound_vol = (int16_t)rd16(s + 16);
    p->sound_repeats = (int8_t)s[18];
    p->group = (uint8_t)s[19];
    p->sound_pan = (int16_t)rd16(s + 20);
    if (vol == GK_MUS_VOL_KEEP) vol = 1024;
    p->vol = (vol * p->sound_vol) >> 10;
    if (p->vol >= 128) p->vol = 127;
    p->pan = (pan == GK_MUS_PAN_KEEP || pan == GK_MUS_PAN_RESET) ? p->sound_pan : pan;
    memset(p->reg, 0, sizeof p->reg);
    memset(p->groups, 0, sizeof p->groups);
    memset(p->macro, 0, sizeof p->macro);
    p->playing = start_segment(p, 0);
    p->sample_phase = 0;
    return p->playing;
}

void gk_mus_stop(GkMusPlayer *p)
{
    for (int i = 0; i < GK_MUS_TRACKS; ++i)
        if (p->tracks[i].live) track_end(p, i);
    p->playing = false;
}

void gk_mus_kill(GkMusPlayer *p)
{
    for (int i = 0; i < GK_MUS_TRACKS; ++i) p->tracks[i].live = false;
    for (unsigned i = 0; i < GK_MUS_VOICES; ++i) gk_mus_voice_off(&p->voices[i]);
    p->playing = false;
}

void gk_mus_set_volpan(GkMusPlayer *p, int vol, int pan)
{
    if (!p->bank) return;
    if (vol != GK_MUS_VOL_KEEP) p->vol = vol >= 0 ? (p->sound_vol * vol) >> 10 : -vol;
    if (p->vol > 127) p->vol = 127;
    if (pan == GK_MUS_PAN_RESET) p->pan = p->sound_pan;
    else if (pan != GK_MUS_PAN_KEEP) p->pan = pan;
    for (unsigned i = 0; i < GK_MUS_VOICES; ++i)
        if (p->voices[i].on && p->voices[i].track >= 0) voice_volume(p, &p->voices[i]);
}

void gk_mus_set_register(GkMusPlayer *p, unsigned reg, uint8_t value) { p->reg[reg & 15u] = value; }

void gk_mus_set_master(GkMusPlayer *p, unsigned group, int volume)
{
    if (group >= 16u) return;
    if (volume > 0x400) volume = 0x400;
    if (volume < 0) volume = 0;
    p->master[group] = volume;
    for (unsigned i = 0; i < GK_MUS_VOICES; ++i)
        if (p->voices[i].on && p->voices[i].group == group) voice_apply_volume(p, &p->voices[i]);
}

void gk_mus_pause(GkMusPlayer *p, bool paused)
{
    p->paused = paused;
    for (int i = 0; i < GK_MUS_TRACKS; ++i) p->tracks[i].paused = paused;
    for (unsigned i = 0; i < GK_MUS_VOICES; ++i) p->voices[i].paused = paused && p->voices[i].on;
}

bool gk_mus_active(const GkMusPlayer *p)
{
    for (int i = 0; i < GK_MUS_TRACKS; ++i)
        if (p->tracks[i].live) return true;
    for (unsigned i = 0; i < GK_MUS_VOICES; ++i)
        if (p->voices[i].on) return true;
    return false;
}

static void seq_tick(GkMusPlayer *p)
{
    p->stats.ticks++;
    if (!p->playing) return;
    /* segments in id order, as the library keeps them; one started now
     * with a higher id runs in this same pass */
    const unsigned nseg = p->bank->segments;
    for (unsigned seg = 0; seg < nseg; ++seg)
        for (int i = 0; i < GK_MUS_TRACKS; ++i) {
            GkMusTrack *t = &p->tracks[i];
            if (!t->live || t->segment != seg) continue;
            track_tick(p, i);
            if (t->complete) track_end(p, i);
            break;
        }
    bool any = false;
    for (int i = 0; i < GK_MUS_TRACKS; ++i) any |= p->tracks[i].live;
    if (!any) p->playing = false;
}

/* Adds `frames` stereo frames to acc, unclipped. */
void gk_mus_mix(GkMusPlayer *p, int32_t *acc, unsigned frames)
{
    while (frames) {
        if (p->sample_phase == 0) seq_tick(p);
        unsigned n = GK_MUS_TICK_SAMPLES - p->sample_phase;
        if (n > frames) n = frames;
        for (unsigned i = 0; i < GK_MUS_VOICES; ++i)
            if (p->voices[i].on) gk_mus_voice_mix(&p->voices[i], acc, n, &p->stats.decode_errors);
        p->sample_phase += n;
        if (p->sample_phase == GK_MUS_TICK_SAMPLES) p->sample_phase = 0;
        acc += 2 * n;
        frames -= n;
    }
}

void gk_mus_clip(int16_t *out, const int32_t *acc, unsigned frames)
{
    for (unsigned i = 0; i < 2u * frames; ++i)
        out[i] = (int16_t)(acc[i] > 32767 ? 32767 : acc[i] < -32768 ? -32768 : acc[i]);
}

void gk_mus_render(GkMusPlayer *p, int16_t *out, unsigned frames)
{
    int32_t acc[2 * GK_MUS_TICK_SAMPLES];
    while (frames) {
        const unsigned n = frames < GK_MUS_TICK_SAMPLES ? frames : GK_MUS_TICK_SAMPLES;
        memset(acc, 0, sizeof acc);
        gk_mus_mix(p, acc, n);
        gk_mus_clip(out, acc, n);
        out += 2 * n;
        frames -= n;
    }
}
#endif /* JAK_MUSIC || GK_MUS_HOST */
