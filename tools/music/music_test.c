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

int main(void)
{
    /* pitch: the centre note plays at 4096, an octave up at 8192, a
     * PS1-rate centre is scaled by 44100/48000 */
    CHECK(gk_mus_note_pitch(-60, 0, 60, 0) == 4096, "center %u", gk_mus_note_pitch(-60, 0, 60, 0));
    CHECK(gk_mus_note_pitch(-60, 0, 72, 0) == 8192, "octave %u", gk_mus_note_pitch(-60, 0, 72, 0));
    CHECK(gk_mus_note_pitch(-60, 0, 48, 0) == 2048, "octave down %u", gk_mus_note_pitch(-60, 0, 48, 0));
    CHECK(gk_mus_note_pitch(60, 0, 60, 0) == 3763, "ps1 %u", gk_mus_note_pitch(60, 0, 60, 0));
    CHECK(abs((int)gk_mus_note_pitch(-60, 64, 60, 0) - 4216) <= 1, "half semitone %u", gk_mus_note_pitch(-60, 64, 60, 0));
    /* pan: centre is equal on both sides at 0.707; hard right */
    int32_t l, r;
    gk_mus_make_volume(127, 127, 0, 127, 0, 127, 0, &l, &r);
    CHECK(l == r && abs(l - 23167) < 40, "centre %d %d", l, r);
    gk_mus_make_volume(127, 127, 90, 127, 0, 127, 0, &l, &r);
    CHECK(l == 0 && r > 32700, "right %d %d", l, r);
    gk_mus_make_volume(127, 127, 270, 127, 0, 127, 0, &l, &r);
    CHECK(r == 0 && l > 32700, "left %d %d", l, r);
    CHECK(gk_mus_group_volume(0x4000, 0x400) == 0x4000 * 0x4000 / 0x7ffe, "group sq");
    CHECK(gk_mus_group_volume(0x4000, 0) == 0, "group 0");

    /* 1: a plain sequence: tempo 500000, ppq 480: note on at 0, off at
     * 480 (0.5 s = 120 ticks), end of track; repeats 1 */
    {
        Buf m = {0};
        mid_header(&m, 0x1234, 500000, 480, 0);
        const uint8_t ev[] = {0x00, 0xC0, 0x00, 0x00, 0x90, 60, 100, 0x83, 0x60, 0x80, 60, 0, 0x00, 0xFF, 0x2F, 0x00};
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
        /* run to just before tick 120 */
        for (int t = 1; t < 120; ++t) gk_mus_render(&p, buf, 200);
        gk_mus_render(&p, buf, 199);
        CHECK(live_voices(&p) == 1 && !p.voices[0].keyed_off, "still held at tick 119");
        double loud = rms(buf, 199);
        CHECK(loud > 1000, "audible %f", loud);
        gk_mus_render(&p, buf, 1);
        CHECK(p.voices[0].keyed_off, "note off at tick 120");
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
        const uint8_t ev[] = {0x00, 0x90, 60, 100, 0x00, 0xE0, 0x7f, 0x7f, 0x00, 0xFF, 0x51, 0x03, 0x03, 0xd0, 0x90, 0x60, 0x90, 64, 100, 0x00, 66, 100, 0x00, 0xFF, 0x2F, 0x00};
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
        /* tempo 250000: 96 ticks of ppq 96 = 0.25 s = 60 sequencer ticks */
        for (int t = 1; t < 60; ++t) gk_mus_render(&p, buf, 200);
        gk_mus_render(&p, buf, 199);
        CHECK(live_voices(&p) == 1, "second note not yet (%u)", live_voices(&p));
        gk_mus_render(&p, buf, 1);
        CHECK(live_voices(&p) == 3, "second and (running status) third note at tick 60 (%u)", live_voices(&p));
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
        const uint8_t ev[] = {0x00, 0x90, 60, 100, 0x00, 0xFF, 0x2F, 0x00};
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

    /* 5: rejects what is not a music file */
    {
        uint8_t junk[64] = {1, 0, 0, 0, 3, 0, 0, 0};
        GkMusBank b;
        CHECK(!gk_mus_open(&b, junk, sizeof junk), "junk rejected");
    }

    printf(fails ? "music: %d FAILED\n" : "music: ALL PASS\n", fails);
    return fails != 0;
}
