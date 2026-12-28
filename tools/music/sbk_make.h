/* Makes small sound-effect banks (.SBK images) for the host tests: no game
 * data, only generated square waves and random or chosen grain programs. */
#ifndef SBK_MAKE_H
#define SBK_MAKE_H
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
enum { MK_CUES = 24, MK_GRAINS = 256, MK_SAMPLES = 3 };
typedef struct {
    uint8_t cue[MK_CUES][12];
    char name[MK_CUES][16];
    uint32_t falloff[MK_CUES];
    uint8_t grain[MK_GRAINS][40];
    unsigned cues, grains;
} SbkMake;

static inline void mk16(uint8_t *p, int v) { p[0] = (uint8_t)v; p[1] = (uint8_t)((unsigned)v >> 8); }
static inline void mk32(uint8_t *p, uint32_t v) { mk16(p, (int)(v & 0xffff)); mk16(p + 2, (int)(v >> 16)); }
static inline uint32_t mk_falloff(int curve, int lo, int hi) { return (uint32_t)curve << 28 | (uint32_t)hi << 14 | (uint32_t)lo; }

static inline int mk_cue(SbkMake *m, const char *name, int vol, int group, int pan, int limit, int flags, uint32_t falloff)
{
    uint8_t *c = m->cue[m->cues];
    memset(m->name[m->cues], 0, 16);
    memcpy(m->name[m->cues], name, strlen(name) < 16 ? strlen(name) : 16);
    m->falloff[m->cues] = falloff;
    c[0] = (uint8_t)vol; c[1] = (uint8_t)group; mk16(c + 2, pan); c[4] = 0; c[5] = (uint8_t)limit; mk16(c + 6, flags);
    mk32(c + 8, 40u * m->grains);
    return (int)m->cues++;
}
/* adds a grain to the last cue; returns its data, 32 bytes, zeroed */
static inline uint8_t *mk_grain(SbkMake *m, int type, int delay)
{
    uint8_t *g = m->grain[m->grains++];
    memset(g, 0, 40);
    mk32(g, (uint32_t)type);
    mk32(g + 4, (uint32_t)delay);
    m->cue[m->cues - 1][4]++;
    return g + 8;
}
static inline uint8_t *mk_ctl(SbkMake *m, int type, int delay, int a, int b, int c)
{
    uint8_t *g = mk_grain(m, type, delay);
    mk16(g, a); mk16(g + 2, b); mk16(g + 4, c);
    return g;
}
/* sample 0 loops, 1 is long and ends, 2 is short and ends */
enum { MK_LOOP_BLOCKS = 4, MK_LONG_BLOCKS = 400, MK_SHORT_BLOCKS = 40 };
static inline uint8_t *mk_tone(SbkMake *m, int delay, int priority, int vol, int note, int fine, int pan, int sample)
{
    static const unsigned at[MK_SAMPLES] = {0, MK_LOOP_BLOCKS, MK_LOOP_BLOCKS + MK_LONG_BLOCKS};
    uint8_t *g = mk_grain(m, 1, delay);
    g[0] = (uint8_t)priority; g[1] = (uint8_t)vol; g[2] = (uint8_t)note; g[3] = (uint8_t)fine; mk16(g + 4, pan);
    g[6] = 0; g[7] = 127; g[8] = 12; g[9] = 12;
    mk16(g + 10, 0x000f | 3 << 8);       /* at once to full, held */
    mk16(g + 12, 31 << 8 | 10);          /* a short linear release */
    mk32(g + 16, 16u * at[sample]);
    return g;
}
static inline uint8_t *mk_child(SbkMake *m, int type, int delay, int vol, int pan, int index)
{
    uint8_t *g = mk_grain(m, type, delay);
    mk32(g, (uint32_t)vol); mk32(g + 4, (uint32_t)pan); mk32(g + 12, (uint32_t)index);
    return g;
}
static inline uint8_t *mk_lfo(SbkMake *m, int delay, int which, int target, int shape, int duty, int depth, int flags,
                              int offset, uint32_t step)
{
    uint8_t *g = mk_grain(m, 4, delay);
    g[0] = (uint8_t)which; g[1] = (uint8_t)target; g[3] = (uint8_t)shape;
    mk16(g + 4, duty); mk16(g + 6, depth); mk16(g + 8, flags); mk16(g + 10, offset); mk32(g + 12, step);
    return g;
}
static inline void mk_blocks(uint8_t *s, unsigned blocks, int loop, unsigned half)
{
    for (unsigned k = 0, n = 0; k < blocks; ++k, s += 16) {
        s[0] = 1; /* half scale */
        s[1] = (uint8_t)((loop && !k ? 4 : 0) | (k == blocks - 1 ? (loop ? 3 : 1) : 0));
        for (unsigned i = 0; i < 28; ++i, ++n) {
            const unsigned v = (n / half & 1u) ? 9u : 7u;
            if (i & 1u) s[2 + i / 2] = (uint8_t)(s[2 + i / 2] | v << 4);
            else s[2 + i / 2] = (uint8_t)v;
        }
    }
}
enum { MK_CHUNK = 2048 };
static inline uint8_t *mk_bank(const SbkMake *m, const char *name, size_t *size)
{
    const uint32_t head = 64u + 12u * m->cues + 40u * m->grains;
    const uint32_t data_off = (24u + head + 15u) & ~15u;
    const uint32_t data = 16u * (MK_LOOP_BLOCKS + MK_LONG_BLOCKS + MK_SHORT_BLOCKS);
    *size = MK_CHUNK + data_off + data;
    uint8_t *b = (uint8_t *)calloc(1, *size), *a = b + MK_CHUNK, *h = a + 24;
    strncpy((char *)b, name, 16);
    mk32(b + 20, m->cues);
    for (unsigned i = 0; i < m->cues; ++i) {
        memcpy(b + 24 + 20 * i, m->name[i], 16);
        mk32(b + 40 + 20 * i, m->falloff[i]);
    }
    mk32(a, 3); mk32(a + 4, 2); mk32(a + 8, 24); mk32(a + 12, head); mk32(a + 16, data_off); mk32(a + 20, data);
    memcpy(h, "SBlk", 4); mk32(h + 4, 1); mk32(h + 12, 7); mk16(h + 22, (int)m->cues); mk16(h + 24, (int)m->grains);
    mk32(h + 28, 64); mk32(h + 32, 64u + 12u * m->cues);
    memcpy(h + 64, m->cue, 12u * m->cues);
    memcpy(h + 64 + 12u * m->cues, m->grain, 40u * m->grains);
    uint8_t *s = a + data_off;
    mk_blocks(s, MK_LOOP_BLOCKS, 1, 28);
    mk_blocks(s + 16 * MK_LOOP_BLOCKS, MK_LONG_BLOCKS, 0, 40);
    mk_blocks(s + 16 * (MK_LOOP_BLOCKS + MK_LONG_BLOCKS), MK_SHORT_BLOCKS, 0, 20);
    return b;
}

/* A bank of random programs that keep to what the library allows. */
static inline int mk_pick(int lo, int hi) { return lo + rand() % (hi - lo + 1); }
static inline void mk_random(SbkMake *m)
{
    memset(m, 0, sizeof *m);
    const int cues = mk_pick(6, 14);
    for (int i = 0; i < cues; ++i) {
        char name[17];
        memset(name, 0, sizeof name);
        name[0] = 's'; name[1] = (char)('a' + i);
        const int limit = rand() % 3 ? 0 : mk_pick(1, 3);
        mk_cue(m, name, mk_pick(40, 127), rand() % 4 ? 0 : 4, mk_pick(0, 359), limit,
               limit ? 8 | (rand() & 1 ? 0x10 : 0x20) : 0, mk_falloff(rand() % 5 ? mk_pick(1, 7) : 0, mk_pick(0, 10), mk_pick(20, 200)));
        const int n = mk_pick(1, 12);
        int open = 0;
        for (int k = 0; k < n; ++k) {
            const int d = rand() % 2 ? 0 : mk_pick(1, 30);
            const int reg = rand() % 4 ? mk_pick(0, 3) : -mk_pick(1, 4);
            switch (mk_pick(0, 24)) {
            case 0: case 1: case 2: case 3: case 4: case 5:
                mk_tone(m, d, mk_pick(0, 9), rand() % 8 ? mk_pick(30, 127) : -mk_pick(1, 8), rand() % 2 ? mk_pick(48, 72) : -mk_pick(48, 72),
                        mk_pick(0, 127), rand() % 8 ? mk_pick(0, 359) : -mk_pick(1, 8), rand() % MK_SAMPLES);
                break;
            case 6:
                if (open || k + 3 > n) { mk_ctl(m, 0, d, 0, 0, 0); break; }
                mk_ctl(m, 21, d, 0, 0, 0); open = 1;
                break;
            case 7: mk_lfo(m, d, mk_pick(0, 3), mk_pick(0, 4), mk_pick(1, 5), mk_pick(0, 2047), mk_pick(-1024, 1024), mk_pick(0, 3),
                           mk_pick(0, 2047), (uint32_t)mk_pick(1000, 4000000)); break;
            case 8: {
                /* child sounds only of later cues, so none starts itself */
                if (i + 1 < cues) mk_child(m, 5, d, rand() % 6 ? mk_pick(0, 127) : -mk_pick(1, 8), rand() % 6 ? mk_pick(0, 359) : -mk_pick(1, 8), mk_pick(i + 1, cues - 1));
                else mk_ctl(m, 0, d, 0, 0, 0);
            } break;
            case 9: if (i + 1 < cues) mk_child(m, 6, d, 0, 0, mk_pick(i + 1, cues - 1)); else mk_ctl(m, 20, d, 0, 0, 0); break;
            case 10: mk_ctl(m, 28, d, mk_pick(-128, 127), 0, 0); break;
            case 11: mk_ctl(m, 29, d, mk_pick(-60, 60), 0, 0); break;
            case 12: mk_ctl(m, 27, d, mk_pick(0, 100), 0, 0); break;
            case 13: mk32(mk_grain(m, 26, d), (uint32_t)mk_pick(1, 40)); break;
            case 14: mk_ctl(m, 30, d, reg, mk_pick(-128, 127), 0); break;
            case 15: { const int lo = mk_pick(-40, 40); mk_ctl(m, 31, d, reg, lo, lo + mk_pick(0, 60)); } break;
            case 16: mk_ctl(m, rand() & 1 ? 32 : 33, d, reg, 0, 0); break;
            case 17: mk_ctl(m, 34, d, reg, mk_pick(0, 2), mk_pick(-60, 60)); break;
            case 18: mk_ctl(m, 40, d, mk_pick(-50, 50), reg, 0); break;
            case 19: mk_ctl(m, 44, d, reg, mk_pick(0, 3), 0); break;
            case 20: mk_ctl(m, rand() & 1 ? 41 : 42, d + 5, 0, 0, 0); break;
            case 21: mk_ctl(m, 38, d, 0, 0, 0); break;
            case 22: { /* one of two or three single grains, at random or in turn */
                const int options = mk_pick(2, 3);
                mk_ctl(m, rand() & 1 ? 25 : 39, d, options, 1, 0);
                for (int o = 0; o < options; ++o) mk_tone(m, 0, 5, mk_pick(30, 127), mk_pick(48, 72), 0, 0, 2);
            } break;
            case 23: if (!open) { mk_ctl(m, 35, d, 9, 0, 0); break; } /* fall through */
            default: mk_ctl(m, 0, d, 0, 0, 0); break;
            }
        }
        if (open) mk_ctl(m, 22, mk_pick(8, 40), 0, 0, 0);
        else if (rand() % 6 == 0) mk_child(m, 8, mk_pick(5, 20), 0, 0, i + 1 < cues ? mk_pick(i + 1, cues - 1) : i);
        else if (rand() % 8 == 0) mk_ctl(m, 24, mk_pick(0, 20), 0, 0, 0);
    }
}
#endif
