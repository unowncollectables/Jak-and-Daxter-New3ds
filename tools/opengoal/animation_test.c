/* see animation_test.sh */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "manifest.h"
static unsigned char ee[1 << 18] __attribute__((aligned(64)));
void callit(void *fn, const unsigned args[5], void *base);
void gkfn_top_level(void), gkfn_decomp_fixed(void), gkfn_decomp_frame(void), gkfn_pc_merc_blend_shape(void);
void gkfn__x28method_x20build_requests_bang_x20new_joint_decompressor_work_x29(void);
enum { SYMTAB = 0x8000, OUT = 0x10000, WORK = 0x14000, SKEL = 0x16000, DRAW = 0x16400, PROC = 0x16800,
       GROUP = 0x17000, JACC = 0x17100, JOINT = 0x17204, MGEO = 0x17300, FACE = 0x18000, FIXED = 0x20000, FRAME = 0x24000,
       NJ = 71, SHAPES = 21 };
static float ref[32 + 12 * NJ];
static void w32(unsigned at, unsigned v) { memcpy(ee + at, &v, 4); }
static void wf(unsigned at, float v) { memcpy(ee + at, &v, 4); }
static unsigned r32(unsigned at) { unsigned v; memcpy(&v, ee + at, 4); return v; }
static float rf(unsigned at) { float v; memcpy(&v, ee + at, 4); return v; }
static unsigned bits(float f) { unsigned u; memcpy(&u, &f, 4); return u; }
static void call(void *fn, unsigned a, unsigned b, unsigned c, unsigned d, unsigned e)
{
    const unsigned args[5] = {a, b, c, d, e};
    callit(fn, args, ee);
}
static void nothing(void) {}
static float half(unsigned *p) { short v; memcpy(&v, ee + *p, 2); *p += 2; return (float)v; }
static float word(unsigned *p) { const float v = rf(*p); *p += 4; return v; }
/* one part of an animation (what stays the same, or one picture) added to ref */
static void unpack(int moving, unsigned hdr, unsigned data, const unsigned off[3], float w)
{
    unsigned a = data + off[0], b = data + off[1], c = data + off[2];
    for (int m = 0; m < 2; ++m)
        if ((int)(r32(hdr + 60) >> m & 1u) == moving)
            for (int i = 0; i < 16; ++i) ref[16 * m + i] += w * word(&a);
    for (int j = 0; j < NJ; ++j) {
        const unsigned k = r32(hdr + 4u * (unsigned)(j / 8)) >> (4 * (j % 8)) & 15u;
        float *t = ref + 32 + 12 * j;
        if ((int)(k & 1u) == moving) {
            if (k & 8u) { t[0] += w * word(&a); t[1] += w * word(&a); t[2] += w * word(&b); }
            else { t[0] += w * half(&b) * 4.f; t[1] += w * half(&b) * 4.f; t[2] += w * half(&c) * 4.f; }
        }
        if ((int)(k >> 1 & 1u) == moving) {
            float q[4], dot = 0.f;
            for (int i = 0; i < 4; ++i) { q[i] = half(&a); dot += q[i] * t[4 + i]; }
            for (int i = 0; i < 4; ++i) t[4 + i] += w * (dot < 0.f ? -q[i] : q[i]) / 32768.f;
        }
        if ((int)(k >> 2 & 1u) == moving) {
            t[8] += w * half(&b) / 4096.f; t[9] += w * half(&b) / 4096.f; t[10] += w * half(&c) / 4096.f;
        }
    }
}
static int unpacking(void)
{
    int bad = 0;
    const unsigned off[3] = {0, 2048, 4096};
    for (int k = 0; k < 300; ++k) {
        for (int j = 0; j < 14; ++j) w32(FIXED + 4u * (unsigned)j, (unsigned)rand() << 16 ^ (unsigned)rand());
        w32(FIXED + 56, NJ);
        w32(FIXED + 60, (unsigned)rand() & 3u);
        memcpy(ee + FIXED + 64, off, 12);
        memcpy(ee + FRAME, off, 12);
        for (unsigned i = 0; i < 6144; i += 4) {
            wf(FIXED + 80 + i, (float)(rand() % 2000 - 1000) / 16.f);
            wf(FRAME + 16 + i, (float)(rand() % 2000 - 1000) / 16.f);
        }
        memset(ee + OUT, 0, sizeof ref);
        memset(ref, 0, sizeof ref);
        call(gkfn_decomp_fixed, OUT, NJ, FIXED, bits(.75f), 0);
        unpack(0, FIXED, FIXED + 80, off, .75f);
        call(gkfn_decomp_frame, OUT, NJ, FRAME, bits(.3f), FIXED);
        unpack(1, FIXED, FRAME + 16, off, .3f);
        for (unsigned i = 0; i < 32 + 12 * NJ; ++i)
            bad += !(fabsf(rf(OUT + 4 * i) - ref[i]) <= 1e-3f * (1.f + fabsf(ref[i])));
    }
    printf("  71 joints unpacked 300 times: %d numbers wrong\n", bad);
    return bad;
}
int main(void)
{
    for (unsigned i = 0; i < GK_SYM_COUNT; ++i) /* the test gives no methods away */
        if (!strcmp(gk_sym_names[i], "method-set!")) w32(SYMTAB + 16 + 8 * i, (unsigned)nothing - (unsigned)ee);
    call(gkfn_top_level, 0, 0, 0, 0, 0);
    srand(1);
    int bad = unpacking(), wrong = 0, tried = 0;
    /* an actor with one animation of 200 pictures and 21 face shapes */
    const unsigned channel = SKEL + 44;
    float worst = 0.f, worst_face = 0.f;
    w32(PROC + 116, DRAW);
    w32(PROC + 120, SKEL);
    w32(DRAW + 12, MGEO);
    w32(MGEO + 56, SHAPES);
    w32(SKEL, 8); /* janim-status blerc */
    w32(SKEL + 12, channel);
    w32(SKEL + 20, 1);
    w32(channel + 12, GROUP);
    w32(GROUP + 36, FACE);
    w32(GROUP + 40, JACC);
    w32(GROUP + 44, JOINT);
    ee[JOINT + 6] = 200;
    w32(JACC, 200);
    for (int i = 0; i < 200 * SHAPES; ++i) /* slow changes, 0 to 1 */
        ee[FACE + i] = (unsigned char)(96.5 + 32. * sin(i / SHAPES * .1 + i % SHAPES));
    int faces = 0;
    for (float at = 0.f; at < 203.f; at += .37f) {
        wf(channel + 16, at);
        const int last = at >= 199.f, n = last ? 199 : (int)at;
        const float part = last ? 0.f : at - (float)n;
        wf(WORK + 784, 1.f);
        call(gkfn__x28method_x20build_requests_bang_x20new_joint_decompressor_work_x29, WORK, SKEL, 0, 0, 0);
        const float got = rf(WORK + 16);
        ++tried;
        wrong += r32(WORK + 768) != 1u || r32(WORK) != JACC || r32(WORK + 8) != (unsigned)n || !(fabsf(got - part) < 1e-4f);
        worst = fmaxf(worst, fabsf(got - part));
        if (at >= 200.f) continue;
        call(gkfn_pc_merc_blend_shape, PROC, OUT, 0, 0, 0);
        int off = 0;
        for (int s = 0; s < SHAPES; ++s) {
            const float a = (float)(ee[FACE + (int)at * SHAPES + s] - 64) * 64.f;
            const float b = (float)(ee[FACE + ((int)at < 199 ? (int)at + 1 : 199) * SHAPES + s] - 64) * 64.f;
            const float w = a + (b - a) * (at - (float)(int)at), e = fabsf(rf(OUT + 4u * (unsigned)s) - w);
            worst_face = fmaxf(worst_face, e);
            off |= !(e < .1f);
        }
        faces += off;
    }
    printf("  the part of a picture: wrong at %d of %d moments, by up to %.2f pictures\n", wrong, tried, worst);
    printf("  the face shapes: wrong at %d moments, by up to %.2f of a whole shape\n", faces, worst_face / 8192.f);
    return bad || wrong || faces;
}
