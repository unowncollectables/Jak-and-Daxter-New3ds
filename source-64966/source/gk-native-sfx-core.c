/* The game's sound effects; see gk-native-sfx-core.h. */
#ifndef JAK_SFX
#define JAK_SFX 0
#endif
#if JAK_SFX || defined(GK_MUS_HOST)
#include "gk-native-sfx-core.h"

#include <math.h>
#include <string.h>

enum { CATALOG = 24, CATALOG_ITEM = 20, CUE_ITEM = 12, GRAIN_ITEM = 40 };
/* a sound's flags in its bank */
enum { CUE_LIMIT = 8, CUE_LIMIT_VOLUME = 0x10, CUE_LIMIT_AGE = 0x20 };
enum { LFO_OFF, LFO_SINE, LFO_SQUARE, LFO_TRIANGLE, LFO_SAW, LFO_RANDOM };
enum { TARGET_NONE, TARGET_VOLUME, TARGET_PAN, TARGET_PMOD, TARGET_PBEND };
enum { STEPS_MAX = 512 }; /* grains one sound may run in one tick */

static uint16_t rd16(const uint8_t *p) { return (uint16_t)(p[0] | p[1] << 8); }
static int16_t rds16(const uint8_t *p) { return (int16_t)rd16(p); }
static uint32_t rd32(const uint8_t *p) { return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24; }
static int32_t rds32(const uint8_t *p) { return (int32_t)rd32(p); }
static void wr16(uint8_t *p, int v) { p[0] = (uint8_t)v; p[1] = (uint8_t)((unsigned)v >> 8); }
static int32_t clamp(int32_t v, int32_t lo, int32_t hi) { return v < lo ? lo : v > hi ? hi : v; }
static int32_t wrap360(int32_t v) { v %= 360; return v < 0 ? v + 360 : v; }

#ifndef GK_SFX_RAND_EXTERNAL
int32_t gk_sfx_rand(GkSfx *s)
{
    uint32_t x = s->rand_state ? s->rand_state : 0x2545f491u;
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    s->rand_state = x;
    return (int32_t)(x >> 1);
}
#endif

/* ---- banks ----------------------------------------------------------- */

bool gk_sfx_bank_open(GkSfxBank *b, const char *name, uint8_t *bytes, size_t size)
{
    memset(b, 0, sizeof *b);
    if (!gk_sbk_open(&b->sbk, bytes, size)) return false;
    b->file = bytes;
    b->size = size;
    strncpy(b->name, name, sizeof b->name - 1);
    return true;
}

static int bank_slot(const GkSfx *s, const char *name)
{
    for (int i = GK_SFX_BANKS - 1; i >= 0; --i)
        if (s->banks[i].live && !strncmp(s->banks[i].name, name, 16)) return i;
    return -1;
}

bool gk_sfx_bank_known(const GkSfx *s, const char *name) { return bank_slot(s, name) >= 0; }

bool gk_sfx_bank_add(GkSfx *s, const GkSfxBank *b)
{
    for (unsigned i = 0; i < GK_SFX_BANKS; ++i)
        if (!s->banks[i].live) {
            s->banks[i] = *b;
            s->banks[i].live = true;
            return true;
        }
    return false;
}

static const uint8_t *cue_at(const GkSfxBank *b, unsigned i) { return b->file + b->sbk.cue_table + CUE_ITEM * i; }

/* The game's 16-byte sound name in the banks' catalogues, bank by bank. */
static int find_sound(const GkSfx *s, const uint8_t name[16], unsigned *bank)
{
    for (unsigned k = 0; k < GK_SFX_BANKS; ++k) {
        const GkSfxBank *b = &s->banks[k];
        if (!b->live) continue;
        for (unsigned i = 0; i < b->sbk.cue_count; ++i)
            if (!memcmp(b->file + CATALOG + CATALOG_ITEM * i, name, 16)) { *bank = k; return (int)i; }
    }
    return -1;
}

static uint8_t *falloff_of(const GkSfx *s, unsigned bank, unsigned index)
{
    return s->banks[bank].file + CATALOG + CATALOG_ITEM * index + 16;
}

/* ---- voices ----------------------------------------------------------- */

static void voice_apply(GkSfx *s, GkSfxVoice *x)
{
    int32_t l = x->v.base_l, r = x->v.base_r;
    if (x->v.group < 15u) {
        l = gk_mus_group_volume(l, s->master[x->v.group]);
        r = gk_mus_group_volume(r, s->master[x->v.group]);
    }
    x->v.vol_l = (int32_t)((int16_t)l >> 1) << 1;
    x->v.vol_r = (int32_t)((int16_t)r >> 1) << 1;
}

static void voice_volume(GkSfx *s, const GkSfxHandler *h, GkSfxVoice *x)
{
    gk_mus_make_volume(127, h->cur_volume, h->cur_pan, 127, 0, x->g_vol, x->g_pan, &x->v.base_l, &x->v.base_r);
    voice_apply(s, x);
}

/* A free voice of the effects' range; else the lowest-priority one no
 * higher than this tone, the quietest of those already released first, then
 * the oldest. (That the library takes a voice by the tones' priorities is
 * what its interface shows; OpenGOAL's player has no voice limit to check
 * the order against.) */
static GkSfxVoice *voice_alloc(GkSfx *s, int priority)
{
    GkSfxVoice *best = NULL;
    for (unsigned i = 0; i < GK_SFX_VOICES; ++i)
        if (!s->voices[i].v.on) {
            if (!s->voices[i].just_ended) return &s->voices[i];
            best = &s->voices[i];
        }
    if (best) return best;
    for (unsigned i = 0; i < GK_SFX_VOICES; ++i) {
        GkSfxVoice *x = &s->voices[i];
        if (x->v.env.phase == 4 && (!best || x->v.env.level < best->v.env.level)) best = x;
    }
    if (!best)
        for (unsigned i = 0; i < GK_SFX_VOICES; ++i) {
            GkSfxVoice *x = &s->voices[i];
            if (x->v.tone.priority > priority) continue;
            if (!best || x->v.tone.priority < best->v.tone.priority ||
                (x->v.tone.priority == best->v.tone.priority && x->v.serial < best->v.serial))
                best = x;
        }
    if (best) s->stats.steals++;
    return best;
}

/* ---- block sounds ----------------------------------------------------- */

#define SLOT(s, h) ((int16_t)((h) - (s)->handlers))
#define EACH_VOICE(s, h, x)                                          \
    for (GkSfxVoice *x = (s)->voices; x < (s)->voices + GK_SFX_VOICES; ++x) \
        if (x->v.on && x->owner == SLOT(s, h))

static bool has_voices(const GkSfx *s, const GkSfxHandler *h)
{
    for (unsigned i = 0; i < GK_SFX_VOICES; ++i)
        if ((s->voices[i].v.on || s->voices[i].just_ended) && s->voices[i].owner == SLOT(s, h)) return true;
    return false;
}

static void handler_free(GkSfx *s, GkSfxHandler *h)
{
    while (h->child >= 0) {
        GkSfxHandler *c = &s->handlers[h->child];
        h->child = c->sibling;
        handler_free(s, c);
    }
    EACH_VOICE(s, h, x) gk_mus_voice_off(&x->v);
    for (unsigned i = 0; i < GK_SFX_VOICES; ++i)
        if (s->voices[i].owner == SLOT(s, h)) s->voices[i].just_ended = false;
    h->used = false;
}

static void set_volpan(GkSfx *s, GkSfxHandler *h, int32_t vol, int32_t pan)
{
    if (vol < 0) h->app_volume = -1024 * vol / 127;
    else if (vol != GK_SFX_VOL_KEEP) h->app_volume = vol;
    if (pan == GK_SFX_PAN_RESET) h->app_pan = rds16(h->cue + 2);
    else if (pan != GK_SFX_PAN_KEEP) h->app_pan = pan;
    const int32_t nv = clamp(((h->app_volume * h->orig_volume) >> 10) + h->lfo_volume, 0, 127);
    const int32_t np = wrap360(h->app_pan + h->lfo_pan);
    if (nv == h->cur_volume && np == h->cur_pan) return;
    h->cur_volume = nv;
    h->cur_pan = np;
    for (int c = h->child; c >= 0; c = s->handlers[c].sibling)
        set_volpan(s, &s->handlers[c], h->app_volume * h->orig_volume / 127, pan);
    EACH_VOICE(s, h, x) voice_volume(s, h, x);
}

static void update_pitch(GkSfx *s, GkSfxHandler *h)
{
    h->cur_pm = h->app_pm + h->lfo_pm;
    h->cur_pb = clamp(h->app_pb + h->lfo_pb, INT16_MIN, INT16_MAX);
    EACH_VOICE(s, h, x) {
        x->v.bend = h->cur_pb;
        x->v.pmod = h->cur_pm;
        x->v.pitch = gk_mus_voice_pitch(&x->v);
    }
}

static void set_pmod(GkSfx *s, GkSfxHandler *h, int32_t mod)
{
    for (int c = h->child; c >= 0; c = s->handlers[c].sibling) set_pmod(s, &s->handlers[c], mod);
    h->app_pm = mod;
    update_pitch(s, h);
}

static void set_pbend(GkSfx *s, GkSfxHandler *h, int32_t bend)
{
    for (int c = h->child; c >= 0; c = s->handlers[c].sibling) set_pbend(s, &s->handlers[c], bend);
    h->app_pb = bend;
    update_pitch(s, h);
}

static void pause_handler(GkSfx *s, GkSfxHandler *h, bool pause)
{
    h->paused = pause;
    for (int c = h->child; c >= 0; c = s->handlers[c].sibling) pause_handler(s, &s->handlers[c], pause);
    EACH_VOICE(s, h, x) {
        x->v.paused = pause;
        if (!pause) voice_apply(s, x);
    }
}

static void stop_handler(GkSfx *s, GkSfxHandler *h)
{
    h->done = true;
    for (int c = h->child; c >= 0; c = s->handlers[c].sibling) stop_handler(s, &s->handlers[c]);
    EACH_VOICE(s, h, x) gk_mus_voice_key_off(&x->v);
}

/* ---- the LFOs --------------------------------------------------------- */

static int32_t lfo_value(GkSfx *s, GkSfxLfo *f)
{
    const int32_t step = f->next_step >> 16; /* 0..2047, one turn */
    int64_t next = (int64_t)f->next_step + (int32_t)(2u * f->step_size);
    if (next > 0x7ffffff) next -= 0x8000000;
    f->next_step = (int32_t)(next < 0 ? 0 : next > 0x7ffffff ? next % 0x8000000 : next);
    int32_t v = 0;
    switch (f->type) {
    case LFO_SINE: v = (int32_t)(32767.0 * cos(step * (2.0 * 3.14159265358979323846 / 2048.0))); break;
    case LFO_SQUARE: v = step >= f->hold1 ? -32767 : 32767; break;
    case LFO_TRIANGLE:
        if (step < 512) v = 0x7fff * step / 512;
        else if (step >= 1536) v = 0x7fff * (step - 1536) / 512 - 0x7fff;
        else v = 0x7fff - 65534 * (step - 512) / 1024;
        break;
    case LFO_SAW: v = step >= 1024 ? 0x7fff * (step - 1024) / 1024 - 0x7fff : 0x7fff * step / 1023; break;
    case LFO_RANDOM:
        if (step >= 1024 && f->hold2 == 1) {
            f->hold2 = 0;
            f->hold1 = 2 * ((GK_SFX_RAND(s) & 0x7fff) - 0x3fff);
        } else if (step < 1024 && f->hold2 == 0) {
            f->hold2 = 1;
            f->hold1 = -(GK_SFX_RAND(s) & 0x7fff);
            f->hold1 *= GK_SFX_RAND(s) & 1;
        }
        v = f->hold1;
        break;
    default: break;
    }
    return (f->setup_flags & 1u) ? -v : v;
}

static void lfo_tick(GkSfx *s, GkSfxHandler *h, GkSfxLfo *f)
{
    f->tick++;
    if (f->target == TARGET_NONE || !(f->tick & 1u)) return;
    switch (f->target) {
    case TARGET_VOLUME: {
        const int32_t v = (f->range * (lfo_value(s, f) - 0x7fff)) >> 16;
        if (h->lfo_volume != v) { h->lfo_volume = v; set_volpan(s, h, GK_SFX_VOL_KEEP, GK_SFX_PAN_KEEP); }
    } break;
    case TARGET_PAN: {
        const int32_t v = (f->range * lfo_value(s, f)) >> 15;
        if (h->lfo_pan != v) { h->lfo_pan = v; set_volpan(s, h, GK_SFX_VOL_KEEP, GK_SFX_PAN_KEEP); }
    } break;
    case TARGET_PMOD: {
        const int32_t v = (int32_t)(((int64_t)lfo_value(s, f) * f->range) >> 15);
        if (h->lfo_pm != v) { h->lfo_pm = v; update_pitch(s, h); }
    } break;
    case TARGET_PBEND: {
        const int32_t v = (int32_t)(((int64_t)lfo_value(s, f) * f->range) >> 15);
        if (h->lfo_pb != v) { h->lfo_pb = v; update_pitch(s, h); }
    } break;
    default: break;
    }
}

static void lfo_start(GkSfx *s, GkSfxHandler *h, const uint8_t *g)
{
    GkSfxLfo *f = &h->lfo[g[0] & 3u];
    f->target = g[1];
    if (f->target == TARGET_NONE) { f->type = LFO_OFF; return; }
    f->type = g[3];
    f->setup_flags = (uint8_t)rd16(g + 8);
    f->depth = rds16(g + 6);
    f->step_size = rd32(g + 12);
    f->hold1 = f->type == LFO_SQUARE ? rd16(g + 4) : 0;
    f->hold2 = 0;
    f->next_step = (int32_t)((f->setup_flags & 2u) ? (uint32_t)(GK_SFX_RAND(s) & 0x7ff) : rd16(g + 10) & 0x7ffu) << 16;
    if (f->type == LFO_RANDOM) {
        f->hold1 = -(GK_SFX_RAND(s) & 0x7fff);
        f->hold1 *= GK_SFX_RAND(s) & 1;
        f->hold2 = 1;
    }
    switch (f->target) {
    case TARGET_VOLUME: f->range = ((int8_t)h->cue[0] * f->depth) >> 10; break;
    case TARGET_PAN: f->range = (180 * f->depth) >> 10; break;
    case TARGET_PMOD: f->range = (6096 * f->depth) >> 10; break;
    case TARGET_PBEND: f->range = (0x7fff * f->depth) >> 10; break;
    default: break;
    }
    lfo_tick(s, h, f);
}

/* ---- the grains ------------------------------------------------------- */

static GkSfxHandler *make_handler(GkSfx *s, unsigned bank, unsigned index, int32_t sfx_vol, int32_t sfx_pan,
                                  int32_t vol, int32_t pan, int32_t pm, int32_t pb, const int8_t *regs,
                                  uint32_t start_tick, uint32_t handle);

/* A register: the sound's own four from 0 up, the shared ones from -1 down. */
static int8_t *reg_at(GkSfx *s, GkSfxHandler *h, int r)
{
    static int8_t spare;
    if (r >= 0 && r < 4) return &h->reg[r];
    if (r < 0 && r >= -32) return &s->block_reg[-r - 1];
    s->stats.bad_grains++;
    spare = 0;
    return &spare;
}
static void reg_add(GkSfx *s, GkSfxHandler *h, int r, int d)
{
    int8_t *x = reg_at(s, h, r);
    *x = (int8_t)clamp(*x + d, INT8_MIN, INT8_MAX);
}
/* A tone's or child's volume or pan below 0 stands for a register (-1..-4
 * the sound's own, -6 down the shared ones) or a random value (-5). */
static int32_t special(GkSfx *s, GkSfxHandler *h, int32_t v, int32_t random_range)
{
    if (v == -5) return GK_SFX_RAND(s) % random_range;
    return *reg_at(s, h, v >= -4 ? -v - 1 : v + 5);
}

static int grain_type(const GkSfxHandler *h, int i) { return (int)rd32(h->grains + GRAIN_ITEM * i); }
static uint8_t *grain_data(const GkSfxHandler *h, int i) { return h->grains + GRAIN_ITEM * i + 8; }

static void play_tone(GkSfx *s, GkSfxHandler *h, const uint8_t *tn)
{
    h->cur_volume = clamp(((h->app_volume * h->orig_volume) >> 10) + h->lfo_volume, 0, 127);
    h->cur_pan = wrap360(h->app_pan + h->lfo_pan);
    const uint16_t flags = rd16(tn + 14);
    if (flags & 8u) { s->stats.noise++; return; }         /* the SPU's noise source */
    int32_t vol = (int8_t)tn[1], pan = rds16(tn + 4);
    if (vol < 0) vol = special(s, h, vol, 0x7f);
    if (vol < 0) vol = 0;
    if (pan < 0) pan = pan == -5 ? special(s, h, pan, 360) : 360 * special(s, h, pan, 360) / 127;
    /* a reverb-only tone feeds only the effect path, which the game keeps off */
    if (flags & 0x10u) { s->stats.reverb_only++; return; }
    const GkSbk *k = &s->banks[h->bank].sbk;
    GkMusTone t = {0};
    if (!gk_mus_tone_read(tn, k->data + k->sample_base, k->sample_size, &t)) { s->stats.bad_grains++; return; }
    GkSfxVoice *x = voice_alloc(s, t.priority);
    if (!x) { s->stats.dropped++; return; }
    memset(x, 0, sizeof *x);
    x->owner = SLOT(s, h);
    x->g_vol = vol;
    x->g_pan = wrap360(pan);
    x->v.tone = t;
    x->v.serial = ++s->serial;
    x->v.note = 60; /* a block sound's key */
    x->v.group = h->group;
    x->v.bend = h->cur_pb;
    x->v.pmod = h->cur_pm;
    x->v.pitch = gk_mus_voice_pitch(&x->v);
    voice_volume(s, h, x);
    gk_mus_voice_key_on(&x->v);
    s->stats.tones++;
    if (h->group == 1u || h->group == 2u) s->stats.group_music++;
    unsigned live = 0;
    for (unsigned i = 0; i < GK_SFX_VOICES; ++i) live += s->voices[i].v.on;
    if (live > s->stats.voices_peak) s->stats.voices_peak = live;
}

static void start_child(GkSfx *s, GkSfxHandler *h, const uint8_t *g)
{
    int32_t vol = rds32(g), pan = rds32(g + 4);
    const int32_t index = rds32(g + 12);
    if (vol < 0) vol = special(s, h, vol, 0x7f);
    vol = clamp(vol < 0 ? -vol : vol, 0, 127);
    if (pan < 0) {
        const bool random = pan == -5;
        pan = special(s, h, pan, 360);
        if (!random) pan = 360 * clamp(pan < 0 ? -pan : pan, 0, 127) / 127;
    }
    if (index < 0) { s->stats.indirect++; return; } /* a sound of another bank, by name */
    GkSfxHandler *c = make_handler(s, h->bank, (unsigned)index, vol, pan, h->app_volume * h->orig_volume / 127, h->app_pan,
                                   h->app_pm, h->app_pb, h->reg, h->start_tick, h->handle);
    if (!c) return;
    c->sibling = h->child;
    h->child = SLOT(s, c);
}

static void stop_child(GkSfx *s, GkSfxHandler *h, const uint8_t *g)
{
    const int32_t index = rds32(g + 12);
    if (index < 0) { s->stats.indirect++; return; }
    for (int16_t *link = &h->child; *link >= 0;) {
        GkSfxHandler *c = &s->handlers[*link];
        if (c->sfx == index) {
            *link = c->sibling;
            handler_free(s, c);
        } else
            link = &c->sibling;
    }
}

static bool set_sfx(GkSfx *s, GkSfxHandler *h, unsigned index)
{
    const GkSfxBank *b = &s->banks[h->bank];
    if (index >= b->sbk.cue_count) return false;
    const uint8_t *cue = cue_at(b, index);
    const int n = (int8_t)cue[4];
    const uint32_t first = rd32(cue + 8);
    const size_t all = (size_t)GRAIN_ITEM * b->sbk.tone_count;
    if (n < 0 || first > all || (size_t)n * GRAIN_ITEM > all - first) { s->stats.bad_grains++; return false; }
    h->sfx = (uint16_t)index;
    h->cue = cue;
    h->grains = b->file + b->sbk.tone_table + first;
    h->grain_count = n;
    h->group = cue[1];
    return true;
}

static void goto_marker(GkSfx *s, GkSfxHandler *h, int mark)
{
    for (int i = 0; i < h->grain_count; ++i)
        if (grain_type(h, i) == 35 && rds16(grain_data(h, i)) == mark) { h->next = i - 1; return; }
    s->stats.bad_grains++;
}

/* Runs one grain; what it returns is added to the next one's delay. The
 * numbers are the library's own grain types. */
static int32_t run_grain(GkSfx *s, GkSfxHandler *h)
{
    uint8_t *g = grain_data(h, h->next);
    const int a = rds16(g), b = rds16(g + 2), c = rds16(g + 4);
    switch (grain_type(h, h->next)) {
    case 0: case 20: case 21: case 35: break;              /* nothing, loop start, marker */
    case 1: case 9: play_tone(s, h, g); break;
    case 2: case 3: s->stats.indirect++; break;            /* a reference to another bank */
    case 4: lfo_start(s, h, g); break;
    case 5: start_child(s, h, g); break;
    case 6: stop_child(s, h, g); break;
    case 7: s->stats.plugins++; break;
    case 8: {                                               /* go on as another sound */
        const int32_t index = rds32(g + 12);
        if (index < 0) { s->stats.indirect++; break; }
        EACH_VOICE(s, h, x) {
            gk_mus_voice_key_off(&x->v);
            x->v.base_l = x->v.base_r = x->v.vol_l = x->v.vol_r = 0;
            x->g_vol = 0;
        }
        if (!set_sfx(s, h, (unsigned)index)) { h->done = true; break; }
        h->orig_volume = (int8_t)h->cue[0];
        h->orig_pan = rds16(h->cue + 2);
        h->cur_volume = (h->app_volume * h->orig_volume) >> 10;
        h->next = -1;
        h->skip = false;
        h->to_play = h->to_skip = 0;
    } break;
    case 22:                                                /* back to the loop's start */
        for (int i = h->next - 1;; --i) {
            if (i < 0) { s->stats.bad_grains++; break; }
            if (grain_type(h, i) == 21) { h->next = i - 1; break; }
        }
        break;
    case 23:                                                /* on to the loop's end */
        for (int i = h->next + 1;; ++i) {
            if (i >= h->grain_count) { s->stats.bad_grains++; break; }
            if (grain_type(h, i) == 22) { h->next = i; break; }
        }
        break;
    case 24: h->done = true; break;
    case 25: {                                              /* one of `a` runs of `b` grains, not the last one again */
        if (a <= 0) { s->stats.bad_grains++; break; }
        int r = GK_SFX_RAND(s) % a;
        if (r == c && ++r >= a) r = 0;
        wr16(g + 4, r);
        h->next += r * b;
        h->to_play = b + 1;
        h->to_skip = (a - 1 - r) * b;
        h->skip = true;
    } break;
    case 26: {
        const int32_t most = rds32(g);
        if (most > 0) return GK_SFX_RAND(s) % most;
    } break;
    case 27: set_pbend(s, h, a * ((0xffff * (GK_SFX_RAND(s) % 0x7fff)) / 0x7fff - 0x8000) / 100); break;
    case 28: set_pbend(s, h, a >= 0 ? 0x7fff * a / 127 : -0x8000 * a / -128); break;
    case 29: set_pbend(s, h, clamp(h->cur_pb + 0x7fff * a / 127, INT16_MIN, INT16_MAX)); break;
    case 30: *reg_at(s, h, a) = (int8_t)b; break;
    case 31: {
        const int range = c - b + 1;
        if (range > 0) *reg_at(s, h, a) = (int8_t)(GK_SFX_RAND(s) % range + b);
        else s->stats.bad_grains++;
    } break;
    case 32: reg_add(s, h, a, 1); break;
    case 33: reg_add(s, h, a, -1); break;
    case 34: {                                              /* skip the next grain unless the test holds */
        const int v = *reg_at(s, h, a);
        if (b == 0 ? v >= c : b == 1 ? v != c : b >= 2 ? c >= v : false) h->next++;
    } break;
    case 36: goto_marker(s, h, a); break;
    case 37: {
        const int range = b - a + 1;
        if (range > 0) goto_marker(s, h, GK_SFX_RAND(s) % range + a);
        else s->stats.bad_grains++;
    } break;
    case 38:                                                /* wait for every voice to end */
        if (has_voices(s, h)) { h->next--; return 1; }
        break;
    case 39: {                                              /* the runs of grains in turn */
        const int at = c, next = c + 1 == a ? 0 : c + 1;
        wr16(g + 4, next);
        h->next += b * at;
        h->to_play = b + 1;
        h->to_skip = (a - 1 - at) * b;
        h->skip = true;
    } break;
    case 40: reg_add(s, h, b, a); break;
    case 41: EACH_VOICE(s, h, x) gk_mus_voice_key_off(&x->v); break;
    case 42:
        EACH_VOICE(s, h, x) {
            gk_mus_voice_key_off(&x->v);
            x->v.base_l = x->v.base_r = x->v.vol_l = x->v.vol_r = 0;
            x->g_vol = 0;
        }
        break;
    case 43: h->next = h->grain_count - 1; break;           /* what follows runs only on a stop */
    case 44: { const int8_t v = *reg_at(s, h, a); *reg_at(s, h, b) = v; } break;
    default: s->stats.unknown_grains++; break;
    }
    return 0;
}

static void run_due(GkSfx *s, GkSfxHandler *h)
{
    for (unsigned n = 0; h->countdown <= 0 && !h->done; ++n) {
        /* a loop with no wait in it would never end */
        if (n >= STEPS_MAX || h->next < 0 || h->next >= h->grain_count) { s->stats.runaway++; h->done = true; return; }
        const int32_t extra = run_grain(s, h);
        if (h->skip && --h->to_play == 0) {
            h->next += h->to_skip;
            h->skip = false;
        }
        if (++h->next >= h->grain_count) { h->done = true; return; }
        if (h->next < 0) { s->stats.bad_grains++; h->done = true; return; }
        h->countdown = rds32(h->grains + GRAIN_ITEM * h->next + 4) + extra;
    }
}

static GkSfxHandler *make_handler(GkSfx *s, unsigned bank, unsigned index, int32_t sfx_vol, int32_t sfx_pan,
                                  int32_t vol, int32_t pan, int32_t pm, int32_t pb, const int8_t *regs,
                                  uint32_t start_tick, uint32_t handle)
{
    GkSfxHandler *h = NULL;
    unsigned used = 1;
    for (unsigned i = 0; i < GK_SFX_HANDLERS; ++i) {
        if (s->handlers[i].used) used++;
        else if (!h) h = &s->handlers[i];
    }
    if (!h) { s->stats.refused_full++; return NULL; }
    if (used > s->stats.handlers_peak) s->stats.handlers_peak = used;
    memset(h, 0, sizeof *h);
    h->child = h->sibling = -1;
    h->bank = (uint8_t)bank;
    if (!set_sfx(s, h, index) || !h->grain_count) return NULL;
    h->used = true;
    h->handle = handle;
    h->orig_sfx = h->sfx;
    h->start_tick = start_tick;
    h->orig_volume = sfx_vol == -1 ? (int8_t)h->cue[0] : sfx_vol;
    h->orig_pan = sfx_pan == -1 ? rds16(h->cue + 2) : sfx_pan;
    if (vol == GK_SFX_VOL_KEEP) vol = 1024;
    if (pan == GK_SFX_PAN_RESET || pan == GK_SFX_PAN_KEEP) pan = h->orig_pan;
    h->app_volume = vol;
    h->app_pan = h->cur_pan = pan;
    h->app_pm = h->cur_pm = pm;
    h->app_pb = h->cur_pb = pb;
    h->cur_volume = (h->orig_volume * vol) >> 10;
    if (h->cur_volume > 127) h->cur_volume = 127;
    if (regs) memcpy(h->reg, regs, sizeof h->reg);
    h->countdown = rds32(h->grains + 4);
    run_due(s, h);
    return h;
}

/* True once the sound and all it started has ended. */
static bool tick_handler(GkSfx *s, GkSfxHandler *h)
{
    for (unsigned i = 0; i < 4u; ++i) lfo_tick(s, h, &h->lfo[i]);
    for (int16_t *link = &h->child; *link >= 0;) {
        GkSfxHandler *c = &s->handlers[*link];
        if (tick_handler(s, c)) {
            *link = c->sibling;
            handler_free(s, c);
        } else
            link = &c->sibling;
    }
    if (h->done && h->child < 0) return !has_voices(s, h);
    if (h->paused) return false;
    h->countdown--;
    run_due(s, h);
    return false;
}

static void remove_top(GkSfx *s, unsigned at)
{
    handler_free(s, &s->handlers[s->order[at]]);
    memmove(s->order + at, s->order + at + 1, (--s->order_count - at) * sizeof *s->order);
}

static void sound_tick(GkSfx *s)
{
    s->tick++;
    s->stats.ticks++;
    for (unsigned i = 0; i < s->order_count;)
        if (tick_handler(s, &s->handlers[s->order[i]])) remove_top(s, i);
        else ++i;
    for (unsigned i = 0; i < GK_SFX_VOICES; ++i) s->voices[i].just_ended = false;
}

static GkSfxHandler *by_handle(const GkSfx *s, uint32_t handle)
{
    if (handle)
        for (unsigned i = 0; i < s->order_count; ++i)
            if (s->handlers[s->order[i]].handle == handle) return (GkSfxHandler *)&s->handlers[s->order[i]];
    return NULL;
}

/* The bank's limit on how many of one sound may play: the weakest (the
 * quietest, or the oldest, as the sound says) gives way, which may be the
 * new one. False if the new one is not to start. */
static bool admit(GkSfx *s, unsigned bank, unsigned index, int32_t vol)
{
    const uint8_t *cue = cue_at(&s->banks[bank], index);
    const int limit = (int8_t)cue[5];
    const uint16_t flags = rd16(cue + 6);
    if (!limit || !(flags & CUE_LIMIT)) return true;
    GkSfxHandler *weakest = NULL;
    int have = 0;
    for (unsigned i = 0; i < s->order_count; ++i) {
        GkSfxHandler *h = &s->handlers[s->order[i]];
        if (h->bank != bank || (h->orig_sfx != index && h->sfx != index)) continue;
        have++;
        if (!weakest || ((flags & CUE_LIMIT_VOLUME) && h->app_volume < weakest->app_volume) ||
            ((flags & CUE_LIMIT_AGE) && h->start_tick < weakest->start_tick))
            weakest = h;
    }
    if (limit - 1 >= have) return true;
    if (weakest && (((flags & CUE_LIMIT_VOLUME) && weakest->app_volume < vol) || (flags & CUE_LIMIT_AGE))) {
        stop_handler(s, weakest);
        return true;
    }
    s->stats.refused_limit++;
    return false;
}

uint32_t gk_sfx_play(GkSfx *s, unsigned bank, unsigned index, int32_t vol, int32_t pan, int32_t pitch, int32_t bend)
{
    if (bank >= GK_SFX_BANKS || !s->banks[bank].live || index >= s->banks[bank].sbk.cue_count) return 0;
    if (!admit(s, bank, index, vol)) return 0;
    if (++s->next_handle == 0) s->next_handle = 1;
    GkSfxHandler *h = make_handler(s, bank, index, -1, -1, vol, pan, pitch, bend, NULL, s->tick, s->next_handle);
    if (!h) return 0;
    s->order[s->order_count++] = SLOT(s, h);
    s->stats.plays++;
    return h->handle;
}

bool gk_sfx_playing(const GkSfx *s, uint32_t handle) { return by_handle(s, handle) != NULL; }
void gk_sfx_stop(GkSfx *s, uint32_t handle)
{
    GkSfxHandler *h = by_handle(s, handle);
    if (h) stop_handler(s, h);
}
void gk_sfx_set_volpan(GkSfx *s, uint32_t handle, int32_t vol, int32_t pan)
{
    GkSfxHandler *h = by_handle(s, handle);
    if (h) set_volpan(s, h, vol, pan);
}

void gk_sfx_set_master(GkSfx *s, unsigned group, int32_t volume)
{
    if (group >= 15u) return;
    volume = clamp(volume, 0, 0x400);
    if (s->master[group] == volume) return;
    s->master[group] = volume;
    for (unsigned i = 0; i < GK_SFX_VOICES; ++i) {
        GkSfxVoice *x = &s->voices[i];
        if (x->v.on && !x->v.paused && x->v.group == group) voice_apply(s, x);
    }
}

void gk_sfx_kill_all(GkSfx *s)
{
    while (s->order_count) remove_top(s, s->order_count - 1u);
    for (unsigned i = 0; i < GK_SFX_SOUNDS; ++i) s->sounds[i].id = 0;
}

uint8_t *gk_sfx_bank_remove(GkSfx *s, const char *name)
{
    const int k = bank_slot(s, name);
    if (k < 0) return NULL;
    for (unsigned i = 0; i < s->order_count;)
        if (s->handlers[s->order[i]].bank == k) remove_top(s, i);
        else ++i;
    for (unsigned i = 0; i < GK_SFX_SOUNDS; ++i)
        if (s->sounds[i].id && !gk_sfx_playing(s, s->sounds[i].handle)) s->sounds[i].id = 0;
    uint8_t *file = s->banks[k].file;
    memset(&s->banks[k], 0, sizeof s->banks[k]);
    return file;
}

/* ---- the overlord: where a sound is and how loud ---------------------- */

static void set_curve(GkSfx *s, unsigned curve, int32_t falloff, int32_t ease)
{
    if (curve >= 16u) return;
    s->curve[curve][0] = ease * 2;
    s->curve[curve][1] = falloff - 3 * ease;
    s->curve[curve][2] = ease - falloff - 0x1000;
    s->curve[curve][3] = 0x1000;
}

/* The camera's own integer square root: of a value scaled up to its top two
 * bits, by the table's formula (4096 * sqrt of the top byte). */
static int32_t root_of(uint32_t v)
{
    if (!v) return 0;
    unsigned steps = 0;
    while (!(v & 0xc0000000u)) { v <<= 2; ++steps; }
    return (int32_t)(4096.0f * sqrtf((float)(v >> 24)) + 0.5f) >> steps;
}

/* Full volume inside fo_min, none past fo_max (both in 256ths of the
 * position's units), the curve's cubic between. Curve 0: no falloff. */
int32_t gk_sfx_falloff(const GkSfx *s, const int32_t pos[3], int32_t volume, int curve, int32_t fo_min, int32_t fo_max)
{
    if (!curve) return volume;
    uint32_t d[3];
    for (int i = 0; i < 3; ++i) {
        const int64_t v = (int64_t)s->ear[i] - pos[i];
        const int64_t m = v < 0 ? -v : v;
        d[i] = m > INT32_MAX ? INT32_MAX : (uint32_t)m;
    }
    int32_t lo = fo_min * 256, hi = fo_max * 256;
    if (hi < 0 || d[0] > (uint32_t)hi || d[1] > (uint32_t)hi || d[2] > (uint32_t)hi) return 0;
    while (hi > 0x7fff) {
        hi >>= 1;
        lo >>= 1;
        for (int i = 0; i < 3; ++i) d[i] >>= 1;
    }
    const int32_t dist = root_of(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    if (lo >= dist) return volume;
    if (dist >= hi) return 0;
    uint32_t over = (uint32_t)(dist - lo);
    int32_t span = hi - lo;
    while (over > 0xffffu) { span >>= 1; over >>= 1; }
    if (span <= 0) return 0;
    const int32_t x = (int32_t)((over << 16) / (uint32_t)span);
    if (x == 0x10000) return volume;
    const int32_t *c = s->curve[curve & 15];
    const int64_t x2 = ((uint64_t)x * (uint64_t)x) >> 16, x3 = (x2 * x) >> 16;
    int32_t v = (int32_t)(((int64_t)c[3] * 0x10000 + (int64_t)c[2] * x + c[1] * x2 + c[0] * x3) >> 12);
    v = clamp(v, 0, 0x10000);
    return (int32_t)(((int64_t)v * volume) >> 16);
}

/* Degrees from the camera's heading round to the sound, by the overlord's
 * whole-degree arctangent. */
int32_t gk_sfx_angle(const GkSfx *s, const int32_t pos[3])
{
    const int64_t dx = (int64_t)s->cam[0] - pos[0], dz = (int64_t)s->cam[2] - pos[2];
    const int64_t ax = dx < 0 ? -dx : dx, az = dz < 0 ? -dz : dz;
    if (!ax && !az) return 0;
    const bool steep = az >= ax;
    const int ratio = (int)((steep ? ax : az) * 256 / (steep ? az : ax));
    /* its table cuts to the whole degree, and reads a hair low just past one */
    const int t = ratio >= 256 ? 45 : (int)fmaxf(atanf((float)ratio / 256.f) * 57.29577951f - 0.0045f, 0.f);
    int a;
    if (steep) a = dz >= 0 ? (dx < 0 ? 360 - t : t) : (dx >= 0 ? 180 - t : 180 + t);
    else a = dx >= 0 ? (dz >= 0 ? 90 - t : 90 + t) : (dz >= 0 ? 270 + t : 270 - t);
    return (a - s->cam_angle + 720) % 360;
}

static int32_t sound_volume(const GkSfx *s, const GkSfxSound *x)
{
    return gk_sfx_falloff(s, x->p.trans, x->p.volume, x->p.curve, x->p.fo_min, x->p.fo_max);
}

static bool still(GkSfx *s, GkSfxSound *x)
{
    if (gk_sfx_playing(s, x->handle)) return true;
    x->handle = 0;
    x->id = 0;
    return false;
}

static GkSfxSound *by_id(GkSfx *s, int32_t id)
{
    if (id)
        for (unsigned i = 0; i < GK_SFX_SOUNDS; ++i)
            if (s->sounds[i].id == id) return still(s, &s->sounds[i]) ? &s->sounds[i] : NULL;
    return NULL;
}

static GkSfxSound *new_sound(GkSfx *s)
{
    for (int pass = 0; pass < 2; ++pass) {
        for (unsigned i = 0; i < GK_SFX_SOUNDS; ++i)
            if (!s->sounds[i].id) return &s->sounds[i];
        for (unsigned i = 0; i < GK_SFX_SOUNDS; ++i) still(s, &s->sounds[i]);
    }
    s->stats.refused_full++;
    return NULL;
}

static void update_volume(GkSfx *s, GkSfxSound *x)
{
    if (still(s, x)) gk_sfx_set_volpan(s, x->handle, sound_volume(s, x), GK_SFX_PAN_KEEP);
}

/* A SET_PARAM with a time: the volume moves to the new one over that many
 * 240 Hz ticks; to -4 it fades out and stops. */
static void auto_volume(GkSfx *s, GkSfxSound *x, int32_t ticks)
{
    if (ticks < x->auto_time) {
        const int32_t to = x->new_volume == -4 ? 0 : x->new_volume;
        int32_t step = (to - x->p.volume) * ticks / x->auto_time;
        if (step >= 0) {
            if (!step) step = 1;
            x->p.volume += step;
            if (x->new_volume < x->p.volume) x->p.volume = x->new_volume;
        } else {
            x->p.volume += step;
            if (x->new_volume > x->p.volume) x->p.volume = x->new_volume;
        }
        x->auto_time -= ticks;
        return;
    }
    if (x->new_volume == -4) {
        gk_sfx_stop(s, x->handle);
        x->id = 0;
    } else
        x->p.volume = x->new_volume;
    x->auto_time = 0;
}

static void set_ear(GkSfx *s, const uint8_t *q)
{
    const int32_t delta = (int32_t)(s->tick - s->last_ear_tick);
    s->last_ear_tick = s->tick;
    for (int i = 0; i < 3; ++i) {
        s->ear[i] = rds32(q + 4 * i);
        s->cam[i] = rds32(q + 12 + 4 * i);
    }
    s->cam_angle = rds32(q + 24);
    for (unsigned i = 0; i < GK_SFX_SOUNDS; ++i) {
        GkSfxSound *x = &s->sounds[i];
        if (!x->id) continue;
        if (x->auto_time) auto_volume(s, x, delta);
        /* a sound the bank gives no falloff keeps its place */
        if (!x->id || !(rd32(falloff_of(s, x->bank, x->index)) >> 28) || !still(s, x)) continue;
        const int32_t vol = sound_volume(s, x);
        if (!vol) gk_sfx_stop(s, x->handle);
        else gk_sfx_set_volpan(s, x->handle, vol, gk_sfx_angle(s, x->p.trans));
    }
}

void gk_sfx_params(GkSfxParams *p, const uint8_t *q)
{
    p->mask = rd16(q);
    p->pitch = rds16(q + 2);
    p->bend = rds16(q + 4);
    p->fo_min = rds16(q + 6);
    p->fo_max = rds16(q + 8);
    p->curve = (int8_t)q[10];
    p->priority = (int8_t)q[11];
    p->volume = rds32(q + 12);
    for (int i = 0; i < 3; ++i) p->trans[i] = rds32(q + 16 + 4 * i);
    p->group = q[28];
}

static void play(GkSfx *s, const uint8_t *c)
{
    const int32_t id = rds32(c + 4);
    unsigned bank = 0;
    if (!id) return;
    const int index = find_sound(s, c + 16, &bank);
    if (index < 0) { s->stats.no_sound++; return; }
    GkSfxSound *x = by_id(s, id);
    const bool again = x != NULL;
    if (!again && !(x = new_sound(s))) return;
    const int16_t old_bend = x->p.bend;
    gk_sfx_params(&x->p, c + 32);
    x->bank = (uint8_t)bank;
    x->index = (uint16_t)index;
    const uint32_t f = rd32(falloff_of(s, bank, (unsigned)index));
    if (!(x->p.mask & 0x40u)) x->p.fo_min = (int16_t)(f & 0x3fffu);
    if (!(x->p.mask & 0x80u)) x->p.fo_max = (int16_t)(f >> 14 & 0x3fffu);
    if (!(x->p.mask & 0x100u)) x->p.curve = (int8_t)(f >> 28);
    if (again) {
        /* the game repeats a running sound's PLAY to move and tune it */
        update_volume(s, x);
        GkSfxHandler *h = by_handle(s, x->handle);
        if (h) {
            set_pmod(s, h, x->p.pitch);
            if (x->p.bend != old_bend) set_pbend(s, h, x->p.bend);
        }
        return;
    }
    x->auto_time = 0;
    x->handle = gk_sfx_play(s, bank, (unsigned)index, sound_volume(s, x), gk_sfx_angle(s, x->p.trans), x->p.pitch, x->p.bend);
    if (!x->handle) return;
    x->id = id;
    unsigned live = 0;
    for (unsigned i = 0; i < GK_SFX_SOUNDS; ++i) live += s->sounds[i].id != 0;
    if (live > s->stats.sounds_peak) s->stats.sounds_peak = live;
}

static void set_param(GkSfx *s, const uint8_t *c)
{
    const int32_t id = rds32(c + 4);
    GkSfxParams q;
    gk_sfx_params(&q, c + 8);
    const int32_t auto_time = rds32(c + 40);
    GkSfxSound *x = by_id(s, id);
    if (!x) {
        if (s->stream.active && s->stream.id == id) {
            s->stream.volume = q.volume;
            gk_sfx_stream_volume(s, &s->stream.vol_l, &s->stream.vol_r);
        }
        return;
    }
    if (q.mask & 1u) {
        if (q.mask & 0x10u) {
            x->auto_time = auto_time;
            x->new_volume = q.volume;
        } else
            x->p.volume = q.volume;
    }
    if (q.mask & 0x20u) memcpy(x->p.trans, q.trans, sizeof x->p.trans);
    if (q.mask & 0x21u) update_volume(s, x);
    /* The game never asks for a pitch over time; if it did, it would get
     * the new pitch at once, and the count says so. */
    if ((q.mask & 0x10u) && (q.mask & 6u)) s->stats.auto_pitch++;
    GkSfxHandler *h = by_handle(s, x->handle);
    if (h && (q.mask & 2u)) set_pmod(s, h, x->p.pitch = q.pitch);
    if (h && (q.mask & 4u)) set_pbend(s, h, x->p.bend = q.bend);
}

static void stream_hold(GkSfx *s, bool hold)
{
    GkSfxStream *t = &s->stream;
    if (hold && !t->held) {
        t->resume = t->active && !t->paused;
        t->paused = true;
        t->held = true;
    } else if (!hold && t->held) {
        if (t->resume) t->paused = false;
        t->held = t->resume = false;
    }
    gk_sfx_stream_volume(s, &t->vol_l, &t->vol_r);
}

void gk_sfx_command(GkSfx *s, const uint8_t *c)
{
    const uint8_t group = c[4];
    const int32_t id = rds32(c + 4);
    GkSfxSound *x;
    GkSfxHandler *h;
    switch (rd16(c + 2)) {
    case 3: play(s, c); break;
    case 4: case 6: {
        const bool pause = rd16(c + 2) == 4;
        if ((x = by_id(s, id))) {
            if ((h = by_handle(s, x->handle))) pause_handler(s, h, pause);
        } else if (s->stream.active && id == s->stream.id) stream_hold(s, pause);
    } break;
    case 5:
        if ((x = by_id(s, id))) gk_sfx_stop(s, x->handle);
        else if (s->stream.active && id == s->stream.id) gk_sfx_stream_stop(s);
        break;
    case 7: set_param(s, c); break;
    case 8:
        /* bit 1 is the music's volume and bit 2 the dialogue's */
        for (unsigned g = 0; g < 8u; ++g)
            if (g != 1u && g != 2u && (group >> g & 1u)) gk_sfx_set_master(s, g, rds32(c + 8));
        if (group & 4u) {
            s->dialog_volume = rds32(c + 8);
            gk_sfx_stream_volume(s, &s->stream.vol_l, &s->stream.vol_r);
        }
        break;
    case 9: case 11:                                        /* by the bank's group for the sound */
        for (unsigned i = 0; i < s->order_count; ++i)
            if ((h = &s->handlers[s->order[i]])->group < 8u && (group >> h->group & 1u))
                pause_handler(s, h, rd16(c + 2) == 9);
        if (group & 4u) stream_hold(s, rd16(c + 2) == 9);
        break;
    case 10:                                                /* by the group the game played it with */
        for (unsigned i = 0; i < GK_SFX_SOUNDS; ++i) {
            x = &s->sounds[i];
            if (!x->id || !still(s, x) || !(x->p.group & group)) continue;
            gk_sfx_stop(s, x->handle);
            x->id = 0;
        }
        if (group & 4u) gk_sfx_stream_stop(s);
        break;
    case 13: set_curve(s, rd32(c + 4), rds32(c + 8), rds32(c + 12)); break;
    case 14: {
        unsigned bank = 0;
        const int i = find_sound(s, c + 16, &bank);
        if (i >= 0) {
            const uint32_t f = rd32(c + 32) << 28 | rd32(c + 40) << 14 | rd32(c + 36);
            uint8_t *at = falloff_of(s, bank, (unsigned)i);
            wr16(at, (int)(f & 0xffffu));
            wr16(at + 2, (int)(f >> 16));
        }
    } break;
    case 19: set_ear(s, c + 4); gk_sfx_stream_volume(s, &s->stream.vol_l, &s->stream.vol_r); break;
    default: break;                                         /* flava is the music's; reverb stays off */
    }
}

/* ---- the dialogue stream ---------------------------------------------- */

void gk_sfx_stream_start(GkSfx *s, int32_t id, const GkSfxParams *p, uint32_t rate, uint32_t total)
{
    GkSfxStream *t = &s->stream;
    uint8_t *ring = t->ring;
    const uint32_t blocks = t->ring_blocks;
    const bool held = t->held;
    memset(t, 0, sizeof *t);
    t->ring = ring;
    t->ring_blocks = blocks;
    t->held = t->resume = t->paused = held;
    t->active = true;
    t->id = id;
    t->volume = p->volume;
    /* the overlord takes a pitch in the request as "this one has a place" */
    t->positioned = p->pitch != 0;
    memcpy(t->trans, p->trans, sizeof t->trans);
    t->rate = rate;
    t->total = total;
    t->at = 28;
    gk_sfx_stream_volume(s, &t->vol_l, &t->vol_r);
}

void gk_sfx_stream_stop(GkSfx *s)
{
    GkSfxStream *t = &s->stream;
    if (t->active) t->id = 1;
    t->active = t->paused = t->held = t->resume = false;
}

int32_t gk_sfx_stream_clock(const GkSfx *s)
{
    const GkSfxStream *t = &s->stream;
    if (!t->active) return -1;
    return t->rate ? (int32_t)(4u * (0x1c00u * (t->read ? t->read - 1u : 0u) / t->rate)) : 0;
}

/* The overlord's pan table all the way round, as the stream reads it. */
static void round_pan(int deg, int32_t *l, int32_t *r)
{
    const int q = deg / 90, i = deg % 90;
    /* each quadrant's ends as the overlord fills them (index 90-i, ...) */
    switch (q) {
    case 0: *l = 0x3fff; *r = i * 0x33ff / 90 + 0xc00; break;
    case 1: *l = (90 - i) * 0x33ff / 90 + 0xc00; *r = 0x3fff; break;
    case 2: *l = -((90 - i) * 0x2800 / 90) + 0x3400; *r = -(i * 0xbff / 90) + 0x3fff; break;
    default: *l = -((90 - i) * 0xbff / 90) + 0x3fff; *r = -(i * 0x2800 / 90) + 0x3400; break;
    }
}

/* The SPU volume registers' 0..0x3fff. */
void gk_sfx_stream_volume(const GkSfx *s, int32_t *l, int32_t *r)
{
    const GkSfxStream *t = &s->stream;
    if (t->positioned) {
        const int32_t v = gk_sfx_falloff(s, t->trans, (t->volume * s->dialog_volume) >> 10, 1, 10, 50);
        round_pan((630 - gk_sfx_angle(s, t->trans)) % 360, l, r);
        *l = (*l * v) >> 10;
        *r = (*r * v) >> 10;
    } else
        *l = *r = (t->volume * s->dialog_volume) >> 6;
    *l = clamp(*l, 0, 0x3fff);
    *r = clamp(*r, 0, 0x3fff);
}

static bool stream_block(GkSfxStream *t)
{
    static const int8_t f[5][2] = {{0, 0}, {60, 0}, {115, -52}, {98, -55}, {122, -60}};
    if (t->read == __atomic_load_n(&t->written, __ATOMIC_ACQUIRE)) return false;
    const uint8_t *b = t->ring + 16u * (t->read % t->ring_blocks);
    unsigned filt = b[0] >> 4, shift = b[0] & 15u;
    if (shift > 12u) shift = 9;
    if (filt > 4u) { filt = 0; t->errors++; }
    for (unsigned i = 0; i < 28u; ++i) {
        const int nib = (i & 1u) ? b[2 + (i >> 1)] >> 4 : b[2 + (i >> 1)] & 15;
        int32_t v = (int32_t)(int16_t)(uint16_t)(nib << 12) >> shift;
        v = clamp(v + ((t->h1 * f[filt][0] + t->h2 * f[filt][1] + 32) >> 6), -32768, 32767);
        t->h2 = t->h1;
        t->h1 = v;
        t->pcm[i] = (int16_t)v;
    }
    __atomic_store_n(&t->read, t->read + 1u, __ATOMIC_RELEASE);
    t->at = 0;
    return true;
}

static void stream_mix(GkSfx *s, int32_t *acc, unsigned n)
{
    GkSfxStream *t = &s->stream;
    if (!t->active || t->paused || !t->rate) return;
    const uint32_t step = (t->rate << 12) / GK_MUS_RATE;
    const int32_t l = t->vol_l << 1, r = t->vol_r << 1;
    for (unsigned f = 0; f < n; ++f) {
        const float a = t->tap[0], b = t->tap[1], c = t->tap[2], d = t->tap[3];
        const float x = (float)t->frac * (1.f / 4096.f);
        int32_t v = (int32_t)(b + 0.5f * x * (c - a + x * (2.f * a - 5.f * b + 4.f * c - d + x * (3.f * (b - c) + d - a))));
        v = clamp(v, -32768, 32767);
        acc[2 * f] += v * l >> 15;
        acc[2 * f + 1] += v * r >> 15;
        t->frac += step;
        while (t->frac >= 4096u) {
            if (t->at >= 28u && !stream_block(t)) {
                if (t->read >= t->total) { gk_sfx_stream_stop(s); return; }
                /* the card is behind: hold still, as the PS2's stream does */
                t->frac = 4095u;
                t->starved += n - f;
                return;
            }
            t->frac -= 4096u;
            t->tap[0] = t->tap[1]; t->tap[1] = t->tap[2]; t->tap[2] = t->tap[3]; t->tap[3] = t->pcm[t->at++];
        }
    }
}

/* ---- the whole -------------------------------------------------------- */

void gk_sfx_init(GkSfx *s)
{
    memset(s, 0, sizeof *s);
    for (unsigned g = 0; g < GK_SFX_GROUPS; ++g) s->master[g] = 0x400;
    for (unsigned i = 0; i < GK_SFX_VOICES; ++i) s->voices[i].owner = -1;
    /* the curves the overlord sets up at start */
    static const int16_t curves[7][2] = {{0, 0}, {4096, 0}, {0, 4096}, {2048, 0}, {2048, 2048}, {-4096, 0}, {-2048, 0}};
    for (unsigned i = 0; i < 7u; ++i) set_curve(s, i + 1u, curves[i][0], curves[i][1]);
    s->dialog_volume = 0x400;
    s->stream.id = 0;
}

void gk_sfx_mix(GkSfx *s, int32_t *acc, unsigned frames)
{
    while (frames) {
        if (s->sample_phase == 0) sound_tick(s);
        unsigned n = GK_MUS_TICK_SAMPLES - s->sample_phase;
        if (n > frames) n = frames;
        for (unsigned i = 0; i < GK_SFX_VOICES; ++i)
            if (s->voices[i].v.on && gk_mus_voice_mix(&s->voices[i].v, acc, n, &s->stats.decode_errors) == n - 1u &&
                s->sample_phase + n == GK_MUS_TICK_SAMPLES)
                s->voices[i].just_ended = true;
        stream_mix(s, acc, n);
        s->sample_phase += n;
        if (s->sample_phase == GK_MUS_TICK_SAMPLES) s->sample_phase = 0;
        acc += 2 * n;
        frames -= n;
    }
}
#endif /* JAK_SFX || GK_MUS_HOST */
