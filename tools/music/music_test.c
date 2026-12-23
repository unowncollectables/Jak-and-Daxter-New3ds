/* Host test for the port's .MUS player (source-64966/source/gk-native-music-core.c).
 * Builds small made-up music files in memory (no game data): a bank with
 * one program whose tone is a generated square wave in PS2 ADPCM, and
 * either a plain MIDI sequence or an adaptive-music set of segments. */
#include "../../source-64966/source/gk-native-music-core.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int fails;
#define CHECK(c, ...) do { if (!(c)) { fails++; printf("FAIL %s:%d ", __FILE__, __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

typedef struct { uint8_t *b; size_t n, cap; } Buf;
static void put(Buf *o, const void *p, size_t n) { if (o->n + n > o->cap) { o->cap = (o->n + n) * 2 + 64; o->b = realloc(o->b, o->cap); } memcpy(o->b + o->n, p, n); o->n += n; }
static void u8(Buf *o, unsigned v) { uint8_t c = (uint8_t)v; put(o, &c, 1); }
static void u16(Buf *o, unsigned v) { u8(o, v & 255); u8(o, v >> 8); }
static void u32(Buf *o, uint32_t v) { u16(o, v & 0xffff); u16(o, v >> 16); }
static void at32(Buf *o, size_t off, uint32_t v) { for (int i = 0; i < 4; ++i) o->b[off + i] = (uint8_t)(v >> (8 * i)); }
static void pad(Buf *o, size_t a) { while (o->n % a) u8(o, 0); }

/* A looping square wave: filter 0, shift 0, nibbles +7 / -8; first block
 * marks loop start, last marks loop end + repeat. */
static void make_samples(Buf *o, unsigned blocks, int loop)
{
    for (unsigned k = 0; k < blocks; ++k) {
        u8(o, 0x00);
        unsigned fl = 0;
        if (loop && k == 0) fl |= 4;
        if (k == blocks - 1) fl |= loop ? 3 : 1;
        u8(o, fl);
        for (unsigned i = 0; i < 14; ++i) u8(o, (i & 4) ? 0x88 : 0x77);
    }
}

/* ADSR: fastest attack (shift 0 step 3 linear), decay shift 0, sustain
 * level 15 (max), sustain flat (shift 31), release linear shift 0. */
static const unsigned ADSR1 = 0x000f | (0 << 4) | (3 << 8), ADSR2 = (31u << 8) | 0;

/* bank + samples + seq -> .MUS image. sounds: type, midi_id, vol, repeats, group */
static Buf make_mus(int type, int repeats, const Buf *seqblock, int loop_sample, int center_note)
{
    Buf bank = {0}, smp = {0}, seq = {0}, file = {0};
    make_samples(&smp, 4, loop_sample);
    /* header 40 bytes */
    put(&bank, "SBv2", 4); u32(&bank, 2); u32(&bank, 0); u32(&bank, 77); u8(&bank, 0); u8(&bank, 0); u16(&bank, 0);
    u16(&bank, 1); u16(&bank, 1); u16(&bank, 1); u16(&bank, 1);
    size_t fs = bank.n; u32(&bank, 0); size_t fp = bank.n; u32(&bank, 0); size_t ft = bank.n; u32(&bank, 0); u32(&bank, 0); u32(&bank, 0);
    pad(&bank, 16);
    at32(&bank, fs, (uint32_t)bank.n);
    u32(&bank, (uint32_t)type); u32(&bank, 0); u32(&bank, 0); u32(&bank, 0x1234);
    u16(&bank, 0x7f); u8(&bank, (unsigned)repeats); u8(&bank, 1); u16(&bank, 0); u8(&bank, 0); u8(&bank, 0); u32(&bank, 0);
    at32(&bank, fp, (uint32_t)bank.n);
    u8(&bank, 1); u8(&bank, 0x7f); u16(&bank, 0); size_t pt = bank.n; u32(&bank, 0);
    at32(&bank, ft, (uint32_t)bank.n); at32(&bank, pt, (uint32_t)bank.n);
    /* tone: priority, vol, center note, center fine, pan, map lo/hi, pb lo/hi, adsr1, adsr2, flags, sample off, rsvd */
    u8(&bank, 5); u8(&bank, 0x7f); u8(&bank, (unsigned)(int8_t)center_note); u8(&bank, 0); u16(&bank, 0); u8(&bank, 0); u8(&bank, 127);
    u8(&bank, 2); u8(&bank, 2); u16(&bank, ADSR1); u16(&bank, ADSR2); u16(&bank, 0); u32(&bank, 0); u32(&bank, 0);
    /* seq chunk: attrs then block */
    u32(&seq, 2); u32(&seq, 1); u32(&seq, 16); u32(&seq, (uint32_t)seqblock->n);
    put(&seq, seqblock->b, seqblock->n);
    u32(&file, 1); u32(&file, 3);
    size_t hdr = file.n; for (int i = 0; i < 6; ++i) u32(&file, 0); pad(&file, 16);
    at32(&file, hdr, (uint32_t)file.n); at32(&file, hdr + 4, (uint32_t)bank.n); put(&file, bank.b, bank.n); pad(&file, 16);
    at32(&file, hdr + 8, (uint32_t)file.n); at32(&file, hdr + 12, (uint32_t)smp.n); put(&file, smp.b, smp.n); pad(&file, 16);
    at32(&file, hdr + 16, (uint32_t)file.n); at32(&file, hdr + 20, (uint32_t)seq.n); put(&file, seq.b, seq.n);
    free(bank.b); free(smp.b); free(seq.b);
    return file;
}

/* A MID block whose events follow its 44-byte header. */
static void mid_header(Buf *o, uint32_t id, uint32_t tempo, uint32_t ppq, uint32_t handle)
{
    put(o, "MID ", 4); u16(o, 1); u8(o, 0); u8(o, 0); u32(o, id); u32(o, 0); u32(o, 77); u32(o, 0);
    u32(o, 44); u32(o, 0); u32(o, tempo); u32(o, ppq); u32(o, handle);
}

static unsigned live_voices(const GkMusPlayer *p) { unsigned n = 0; for (int i = 0; i < GK_MUS_VOICES; ++i) n += p->voices[i].on; return n; }

static double rms(const int16_t *s, unsigned frames) { double a = 0; for (unsigned i = 0; i < frames * 2; ++i) a += (double)s[i] * s[i]; return sqrt(a / (frames * 2)); }

/* ---- made-up music for compare.sh ------------------------------------- */

static uint32_t rnd_state = 1;
static unsigned rnd(unsigned n) { rnd_state = rnd_state * 1664525u + 1013904223u; return (rnd_state >> 8) % n; }
static void vlq(Buf *o, unsigned v) { if (v > 0x3fff) u8(o, 0x80 | (v >> 14)); if (v > 0x7f) u8(o, 0x80 | ((v >> 7) & 0x7f)); u8(o, v & 0x7f); }

/* A bank of 8 programs of 1 to 3 tones each (split keyboards, pans, tunes,
 * envelopes, looping and one-shot samples) under the given sequence. */
static Buf make_bank_mus(int type, int repeats, const Buf *seqblock)
{
    Buf bank = {0}, smp = {0}, seq = {0}, file = {0};
    uint32_t soff[6];
    for (unsigned i = 0; i < 6; ++i) {
        const unsigned blocks = 40 + 30 * i;
        soff[i] = (uint32_t)smp.n;
        for (unsigned k = 0; k < blocks; ++k) {
            const int loop = i != 2;
            u8(&smp, (rnd(5) << 4) | (3 + rnd(4)));
            u8(&smp, (loop && k == blocks / 2 ? 4u : 0u) | (k == blocks - 1 ? (loop ? 3u : 1u) : 0u));
            for (unsigned j = 0; j < 14; ++j) u8(&smp, rnd(256));
        }
    }
    put(&bank, "SBv2", 4); u32(&bank, 2); u32(&bank, 0); u32(&bank, 77); u8(&bank, 0); u8(&bank, 0); u16(&bank, 0);
    u16(&bank, 1); u16(&bank, 8); u16(&bank, 0); u16(&bank, 6);
    size_t fs = bank.n; u32(&bank, 0); size_t fp = bank.n; u32(&bank, 0); for (int i = 0; i < 3; ++i) u32(&bank, 0);
    pad(&bank, 16);
    at32(&bank, fs, (uint32_t)bank.n);
    u32(&bank, (uint32_t)type); u32(&bank, 0); u32(&bank, 0); u32(&bank, 0x1234);
    u16(&bank, 0x70); u8(&bank, (unsigned)repeats); u8(&bank, 1); u16(&bank, 0); u8(&bank, 0); u8(&bank, 0); u32(&bank, 0);
    at32(&bank, fp, (uint32_t)bank.n);
    const size_t progs = bank.n;
    for (unsigned i = 0; i < 8; ++i) { u8(&bank, 1 + i % 3); u8(&bank, 70 + rnd(38)); u16(&bank, rnd(360)); u32(&bank, 0); }
    for (unsigned i = 0; i < 8; ++i) {
        at32(&bank, progs + 8 * i + 4, (uint32_t)bank.n);
        for (unsigned t = 0; t < 1 + i % 3; ++t) {
            const int cn = 48 + (int)rnd(24);
            u8(&bank, rnd(127)); u8(&bank, 80 + rnd(48)); u8(&bank, (unsigned)(int8_t)(rnd(2) ? cn : -cn)); u8(&bank, rnd(128));
            u16(&bank, rnd(360)); u8(&bank, t == 1 ? 60 : 0); u8(&bank, t == 2 ? 64 : 127); u8(&bank, 1 + rnd(12)); u8(&bank, 1 + rnd(12));
            u16(&bank, rnd(16) | rnd(16) << 4 | rnd(4) << 8 | rnd(14) << 10 | rnd(2) << 15);
            u16(&bank, (4 + rnd(12)) | rnd(2) << 5 | rnd(4) << 6 | (8 + rnd(10)) << 8 | 1u << 14 | rnd(2) << 15);
            u16(&bank, 0); u32(&bank, soff[rnd(6)]); u32(&bank, 0);
        }
    }
    u32(&seq, 2); u32(&seq, 1); u32(&seq, 16); u32(&seq, (uint32_t)seqblock->n);
    put(&seq, seqblock->b, seqblock->n);
    u32(&file, 1); u32(&file, 3);
    size_t hdr = file.n; for (int i = 0; i < 6; ++i) u32(&file, 0); pad(&file, 16);
    at32(&file, hdr, (uint32_t)file.n); at32(&file, hdr + 4, (uint32_t)bank.n); put(&file, bank.b, bank.n); pad(&file, 16);
    at32(&file, hdr + 8, (uint32_t)file.n); at32(&file, hdr + 12, (uint32_t)smp.n); put(&file, smp.b, smp.n); pad(&file, 16);
    at32(&file, hdr + 16, (uint32_t)file.n); at32(&file, hdr + 20, (uint32_t)seq.n); put(&file, seq.b, seq.n);
    free(bank.b); free(smp.b); free(seq.b);
    return file;
}

/* Random playing on 6 channels: programs, volumes, pans, notes that end
 * and (at the end of the piece) some that do not, bends (only on held
 * notes: a bend standing at key-on is read differently by OpenGOAL, see
 * STAND-INS), tempo changes. */
static void play_events(Buf *o, unsigned notes, int bends)
{
    for (unsigned c = 0; c < 6; ++c) {
        u8(o, 0); u8(o, 0xC0 | c); u8(o, rnd(8));
        u8(o, 0); u8(o, 0xB0 | c); u8(o, 7); u8(o, 70 + rnd(58));
        u8(o, 0); u8(o, 0xB0 | c); u8(o, 10); u8(o, rnd(128));
    }
    unsigned held[6] = {0};
    for (unsigned n = 0; n < notes; ++n) {
        const unsigned c = rnd(6);
        vlq(o, rnd(4) ? rnd(90) : rnd(400));
        if (held[c]) { u8(o, 0x80 | c); u8(o, held[c]); u8(o, 0); u8(o, 0); held[c] = 0; }
        held[c] = 40 + rnd(40);
        u8(o, 0x90 | c); u8(o, held[c]); u8(o, 40 + rnd(88));
        if (bends && !rnd(3)) {
            u8(o, 10); u8(o, 0xE0 | c); u8(o, rnd(128)); u8(o, rnd(128));
            u8(o, 40); u8(o, 0xE0 | c); u8(o, 0); u8(o, 0x40);
        }
        if (!rnd(12)) { u8(o, 0); u8(o, 0xB0 | c); u8(o, 7); u8(o, 60 + rnd(68)); }
        if (!rnd(25)) { const unsigned t = 380000 + rnd(300000); u8(o, 0); u8(o, 0xFF); u8(o, 0x51); u8(o, 3); u8(o, t >> 16); u8(o, (t >> 8) & 255); u8(o, t & 255); }
    }
    vlq(o, 200);
}

static void save(const char *dir, const char *name, Buf *f)
{
    char path[512];
    snprintf(path, sizeof path, "%s/%s", dir, name);
    FILE *o = fopen(path, "wb");
    if (!o || fwrite(f->b, 1, f->n, o) != f->n) { perror(path); exit(2); }
    fclose(o);
    free(f->b);
}

static int write_fixtures(const char *dir)
{
    for (unsigned k = 0; k < 4; ++k) {
        rnd_state = 100 + k;
        Buf m = {0};
        mid_header(&m, 0x1234, 500000, k & 1 ? 480 : 96, 0);
        play_events(&m, 150, k >= 2);
        const uint8_t end[] = {0xFF, 0x2F, 0x00};
        put(&m, end, sizeof end);
        Buf f = make_bank_mus(4, 0, &m);
        char name[32];
        snprintf(name, sizeof name, "MIDI%u.MUS", k);
        save(dir, name, &f);
        free(m.b);
    }
    for (unsigned k = 0; k < 4; ++k) {
        rnd_state = 200 + k;
        Buf mm = {0};
        enum { SEGS = 5 };
        put(&mm, "MMID", 4); u16(&mm, 1); u8(&mm, 0); u8(&mm, SEGS); u32(&mm, 0x1234); u32(&mm, 0);
        const size_t offs = mm.n;
        for (unsigned i = 0; i < SEGS; ++i) u32(&mm, 0);
        for (unsigned i = 0; i < SEGS; ++i) {
            pad(&mm, 16);
            at32(&mm, offs + 4 * i, (uint32_t)mm.n);
            mid_header(&mm, 0, 500000, 480, i == 4 ? 7u << 24 : 1u << 24); /* segment 4: a kind that must not play */
            if (i == 0) {
                /* registers, a macro, channel groups, a layer beside it */
                const uint8_t e[] = {0, 0xF0, 0x75, 0x13, 2, 3, 0x0b, 1, 0x14, 2, 0x15, 3, 0xf7,
                    0x0f, 0, 1, 0, 0, 0, 1, 0, 9, 2, 1, 9, 0xf7, 0x10, 0, 0x12, 3, 0x12, 4, 0x0c, 1, 0xf7};
                put(&mm, e, sizeof e);
            } else if (i < 3) {
                const uint8_t e[] = {0, 0xF0, 0x75, 0x10, 0, 0x07, 2, 200, 0x04, 0x13, 2, 0, 0x14, 3, 0x05, 0x14, 2, 0xf7};
                put(&mm, e, sizeof e);
            }
            play_events(&mm, i == 3 ? 40 : 25, 0);
            if (i < 3) { /* go on to the next part (1, 2, 1, ...), with whatever is held */
                const uint8_t e[] = {0xF0, 0x75, 0x11, (uint8_t)(i == 1 ? 2 : 1), 0xf7, 0, 0xFF, 0x2F, 0};
                put(&mm, e, sizeof e);
            } else {
                const uint8_t e[] = {0xFF, 0x2F, 0x00};
                put(&mm, e, sizeof e);
            }
        }
        Buf f = make_bank_mus(5, 0, &mm);
        char name[32];
        snprintf(name, sizeof name, "AME%u.MUS", k);
        save(dir, name, &f);
        free(mm.b);
    }
    return 0;
}

int main(int argc, char **argv)
{
    if (argc == 2) return write_fixtures(argv[1]);
    /* pitch: the centre note plays at 4096, an octave up at 8192, a
     * PS1-rate centre is scaled by 44100/48000 */
    CHECK(gk_mus_note_pitch(-60, 0, 60, 0) == 4096, "center %u", gk_mus_note_pitch(-60, 0, 60, 0));
    CHECK(gk_mus_note_pitch(-60, 0, 72, 0) == 8192, "octave %u", gk_mus_note_pitch(-60, 0, 72, 0));
    CHECK(gk_mus_note_pitch(-60, 0, 48, 0) == 2048, "octave down %u", gk_mus_note_pitch(-60, 0, 48, 0));
    CHECK(gk_mus_note_pitch(60, 0, 60, 0) == 3763, "ps1 %u", gk_mus_note_pitch(60, 0, 60, 0));
    CHECK(abs((int)gk_mus_note_pitch(-60, 64, 60, 0) - 4216) <= 1, "half semitone %u", gk_mus_note_pitch(-60, 64, 60, 0));
    /* pan, from the overlord's own table: the centre is full on both sides;
     * hard over leaves 0xc00 of 0x3fff on the far side */
    int32_t l, r;
    gk_mus_make_volume(127, 127, 0, 127, 0, 127, 0, &l, &r);
    CHECK(l == r && abs(l - 32766) < 2, "centre %d %d", l, r);
    gk_mus_make_volume(127, 127, 90, 127, 0, 127, 0, &l, &r);
    CHECK(abs(l - 32766 * 0xc00 / 0x3fff) < 2 && r > 32700, "right %d %d", l, r);
    gk_mus_make_volume(127, 127, 270, 127, 0, 127, 0, &l, &r);
    CHECK(abs(r - 32766 * 0xc00 / 0x3fff) < 2 && l > 32700, "left %d %d", l, r);
    CHECK(gk_mus_group_volume(0x4000, 0x400) == 0x4000 * 0x4000 / 0x7ffe, "group sq");
    CHECK(gk_mus_group_volume(0x4000, 0) == 0, "group 0");

    /* 1: a plain sequence: tempo 500000, ppq 480: note on at 0, off at
     * 480 (0.5 s = 121 of the library's 4166 us ticks, rounded up), end of
     * track 48 later; repeats 1 */
    {
        Buf m = {0};
        mid_header(&m, 0x1234, 500000, 480, 0);
        const uint8_t ev[] = {0x00, 0xC0, 0x00, 0x00, 0x90, 60, 100, 0x83, 0x60, 0x80, 60, 0, 0x30, 0xFF, 0x2F, 0x00};
        put(&m, ev, sizeof ev);
        Buf f = make_mus(4, 1, &m, 1, -60);
        GkMusBank b;
        CHECK(gk_mus_open(&b, f.b, f.n), "open mid");
        CHECK(!b.multi && b.segments == 1, "mid shape");
        static GkMusPlayer p;
        gk_mus_init(&p);
        CHECK(gk_mus_play(&p, &b, 0, 0x400, GK_MUS_PAN_RESET), "play");
        int16_t buf[2 * 200];
        gk_mus_render(&p, buf, 1);
        CHECK(live_voices(&p) == 1, "note on at tick 0: %u", live_voices(&p));
        CHECK(p.voices[0].pitch == 4096, "pitch %u", p.voices[0].pitch);
        /* run to just before tick 121 */
        for (int t = 1; t < 121; ++t) gk_mus_render(&p, buf, 200);
        gk_mus_render(&p, buf, 199);
        CHECK(live_voices(&p) == 1 && !p.voices[0].keyed_off, "still held at tick 120");
        double loud = rms(buf, 199);
        CHECK(loud > 1000, "audible %f", loud);
        gk_mus_render(&p, buf, 1);
        CHECK(p.voices[0].keyed_off, "note off at tick 121");
        for (int t = 0; t < 14; ++t) gk_mus_render(&p, buf, 200);
        CHECK(!p.playing, "track done after one repeat");
        for (int t = 0; t < 400 && gk_mus_active(&p); ++t) gk_mus_render(&p, buf, 200);
        CHECK(!gk_mus_active(&p), "released");
        CHECK(p.stats.bad_events == 0, "bad %u", p.stats.bad_events);
        free(f.b); free(m.b);
    }

    /* 2: running status, pitch bend (2 semitones up at full), tempo change */
    {
        Buf m = {0};
        mid_header(&m, 0x1234, 500000, 96, 0);
        const uint8_t ev[] = {0x00, 0x90, 60, 100, 0x00, 0xE0, 0x7f, 0x7f, 0x00, 0xFF, 0x51, 0x03, 0x03, 0xd0, 0x90, 0x60, 0x90, 64, 100, 0x00, 66, 100, 0x60, 0xFF, 0x2F, 0x00};
        put(&m, ev, sizeof ev);
        Buf f = make_mus(4, 1, &m, 1, -60);
        GkMusBank b;
        CHECK(gk_mus_open(&b, f.b, f.n), "open 2");
        static GkMusPlayer p;
        gk_mus_init(&p);
        gk_mus_play(&p, &b, 0, 0x400, GK_MUS_PAN_RESET);
        int16_t buf[2 * 200];
        gk_mus_render(&p, buf, 1);
        CHECK(abs((int)p.voices[0].pitch - 4597) <= 2, "bent pitch %u", p.voices[0].pitch);
        /* tempo 250000: 96 ticks of ppq 96 = 0.25 s = 61 sequencer ticks */
        for (int t = 1; t < 61; ++t) gk_mus_render(&p, buf, 200);
        gk_mus_render(&p, buf, 199);
        CHECK(live_voices(&p) == 1, "second note not yet (%u)", live_voices(&p));
        gk_mus_render(&p, buf, 1);
        CHECK(live_voices(&p) == 3, "second and (running status) third note at tick 61 (%u)", live_voices(&p));
        free(f.b); free(m.b);
    }

    /* 3: adaptive music: segment 0 defines group 0 (basis register 1,
     * channel 1 between 5 and 10), applies it, then plays notes on
     * channels 0 and 1; when register 0 says 2 it starts segment 1 and
     * ends itself (op 0x0d), else loops. */
    {
        Buf mm = {0};
        put(&mm, "MMID", 4); u16(&mm, 1); u8(&mm, 0); u8(&mm, 2); u32(&mm, 0x1234); u32(&mm, 0);
        size_t offs = mm.n; u32(&mm, 0); u32(&mm, 0);
        pad(&mm, 16);
        at32(&mm, offs, (uint32_t)mm.n);
        mid_header(&mm, 0, 500000, 480, 1u << 24);
        const uint8_t e0[] = {
            0x00, 0xF0, 0x75, 0x0f, 0x00, 0x02, 0x01, 0x05, 0x0a, 0xf7, 0x10, 0x00, 0xf7,
            0x00, 0x90, 60, 100, 0x00, 0x91, 62, 100,
            0x60, 0x80, 60, 0, 0x00, 0x81, 62, 0,
            0x00, 0xF0, 0x75, 0x16, 0x00, 0x02, 0x11, 0x01, 0xf7,
            0x00, 0xFF, 0x2F, 0x00};
        put(&mm, e0, sizeof e0);
        pad(&mm, 16);
        at32(&mm, offs + 4, (uint32_t)mm.n);
        mid_header(&mm, 0, 500000, 480, 1u << 24);
        const uint8_t e1[] = {0x00, 0x90, 72, 100, 0x60, 0x80, 72, 0, 0x00, 0xFF, 0x2F, 0x00};
        put(&mm, e1, sizeof e1);
        Buf f = make_mus(5, 0, &mm, 1, -60);
        GkMusBank b;
        CHECK(gk_mus_open(&b, f.b, f.n), "open mmid");
        CHECK(b.multi && b.segments == 2, "mmid shape %u", b.segments);
        static GkMusPlayer p;
        gk_mus_init(&p);
        CHECK(gk_mus_play(&p, &b, 0, 0x400, GK_MUS_PAN_RESET), "play ame");
        int16_t buf[2 * 200];
        /* register 1 = 7 (store via op? no: set from outside as basis reg 2 -> index 1) */
        gk_mus_set_register(&p, 1, 7);
        gk_mus_render(&p, buf, 1);
        CHECK(live_voices(&p) == 2, "both channels (excite 7 in 5..10): %u", live_voices(&p));
        gk_mus_render(&p, buf, 199);
        for (int t = 0; t < 30; ++t) gk_mus_render(&p, buf, 200); /* past the loop at 96 ticks? 0x60=96 ticks of 480 -> 24 seq ticks */
        /* now set register 1 out of range: channel 1 muted at the next loop */
        gk_mus_set_register(&p, 1, 20);
        for (int t = 0; t < 30; ++t) gk_mus_render(&p, buf, 200);
        unsigned ch1 = 0, ch0 = 0;
        for (int i = 0; i < GK_MUS_VOICES; ++i) if (p.voices[i].on && !p.voices[i].keyed_off) { ch0 += p.voices[i].channel == 0; ch1 += p.voices[i].channel == 1; }
        CHECK(ch0 == 1 && ch1 == 0, "channel 1 muted: ch0 %u ch1 %u", ch0, ch1);
        CHECK(p.stats.segments_started == 1, "one segment so far %u", p.stats.segments_started);
        /* register 0 = 2 (the game's flava): segment 1 starts, segment 0 ends */
        gk_mus_set_register(&p, 0, 2);
        for (int t = 0; t < 30; ++t) gk_mus_render(&p, buf, 200);
        CHECK(p.stats.segments_started == 2, "segment 1 started %u", p.stats.segments_started);
        int seg1 = 0, seg0 = 0;
        for (int i = 0; i < GK_MUS_TRACKS; ++i) if (p.tracks[i].live) { seg0 += p.tracks[i].segment == 0; seg1 += p.tracks[i].segment == 1; }
        CHECK(seg0 == 0 && seg1 == 1, "segment 0 ended, 1 runs (%d %d)", seg0, seg1);
        CHECK(p.stats.bad_events == 0, "bad %u", p.stats.bad_events);
        free(f.b); free(mm.b);
    }

    /* 4: a one-shot sample (no loop) ends by itself at its last block */
    {
        Buf m = {0};
        mid_header(&m, 0x1234, 500000, 480, 0);
        const uint8_t ev[] = {0x00, 0x90, 60, 100, 0x60, 0xFF, 0x2F, 0x00};
        put(&m, ev, sizeof ev);
        Buf f = make_mus(4, 1, &m, 0, -60);
        GkMusBank b;
        gk_mus_open(&b, f.b, f.n);
        static GkMusPlayer p;
        gk_mus_init(&p);
        gk_mus_play(&p, &b, 0, 0x400, GK_MUS_PAN_RESET);
        int16_t buf[2 * 200];
        gk_mus_render(&p, buf, 1);
        CHECK(live_voices(&p) == 1, "one-shot on");
        gk_mus_render(&p, buf, 200); /* 4 blocks = 112 samples at pitch 4096 */
        CHECK(live_voices(&p) == 0, "one-shot ended at its last block");
        free(f.b); free(m.b);
    }

    /* 4b: a note a track leaves on ends with the track: a looping sample
     * must not sound on. And a pause does not outlive its sound: music that
     * was paused, unloaded and loaded again starts running. */
    {
        Buf m = {0};
        mid_header(&m, 0x1234, 500000, 480, 0);
        const uint8_t ev[] = {0x00, 0x90, 60, 100, 0x60, 0xFF, 0x2F, 0x00};
        put(&m, ev, sizeof ev);
        Buf f = make_mus(4, 1, &m, 1, -60);
        GkMusBank b;
        gk_mus_open(&b, f.b, f.n);
        static GkMusPlayer p;
        gk_mus_init(&p);
        gk_mus_play(&p, &b, 0, 0x400, GK_MUS_PAN_RESET);
        int16_t buf[2 * 200];
        for (int t = 0; t < 20; ++t) gk_mus_render(&p, buf, 200);
        CHECK(live_voices(&p) == 1, "held");
        for (int t = 0; t < 20; ++t) gk_mus_render(&p, buf, 200);
        CHECK(!gk_mus_active(&p) && p.stats.cut == 1, "held note ended with its track (cut %u)", p.stats.cut);
        gk_mus_play(&p, &b, 0, 0x400, GK_MUS_PAN_RESET);
        gk_mus_pause(&p, true);
        gk_mus_play(&p, &b, 0, 0x400, GK_MUS_PAN_RESET);
        for (int t = 0; t < 10; ++t) gk_mus_render(&p, buf, 200);
        CHECK(live_voices(&p) == 1 && rms(buf, 200) > 1000, "a new sound is not paused");
        free(f.b); free(m.b);
    }

    /* 5: rejects what is not a music file */
    {
        uint8_t junk[64] = {1, 0, 0, 0, 3, 0, 0, 0};
        GkMusBank b;
        CHECK(!gk_mus_open(&b, junk, sizeof junk), "junk rejected");
    }

    printf(fails ? "music: %d FAILED\n" : "music: ALL PASS\n", fails);
    return fails != 0;
}
