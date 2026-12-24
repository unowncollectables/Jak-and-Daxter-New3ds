/* see jak_upright_test.sh */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "manifest.h"
static unsigned char ee[1 << 18] __attribute__((aligned(64)));
void callit(void *fn, unsigned a, unsigned b, unsigned c, unsigned d, void *base);
void gkfn_top_level(void), gkfn_upright_test_step(void);
extern unsigned char gk_static_image[], gk_static_image_end[];
enum { STATICS = 0xc000, SYMTAB = 0x8000, QUAT = 0x20000, TARGET = 0x20010, CUR = 0x20104 };
static unsigned *cell(const char *n)
{
    for (int i = 0; i < GK_SYM_COUNT; ++i)
        if (!strcmp(gk_sym_names[i], n)) return (unsigned *)(void *)(ee + SYMTAB + 16 + 8 * i);
    printf("no symbol %s\n", n);
    exit(1);
}
static void nothing(void) {}
static float up(void)
{
    float q[4];
    memcpy(q, ee + QUAT, 16);
    return 1.f - 2.f * (q[0] * q[0] + q[2] * q[2]);
}
/* frames until his up is within 8 degrees, or -1 after 600 */
static int frames(const float *start, unsigned ground)
{
    const float level[4] = {0.f, 0.f, 0.f, 1.f};
    memcpy(ee + QUAT, start, 16);
    memcpy(ee + TARGET, level, 16);
    for (int i = 0; i < 600; ++i) {
        if (up() > .99f) return i;
        callit(gkfn_upright_test_step, QUAT, TARGET, CUR, ground, ee);
    }
    return -1;
}
int main(void)
{
    memcpy(ee + STATICS, gk_static_image, (size_t)(gk_static_image_end - gk_static_image));
    *cell("nothing") = (unsigned)nothing - (unsigned)ee;
    callit(gkfn_top_level, 0, 0, 0, 0, ee);
    const unsigned stone = *cell("*stone-surface*");
    if (stone < STATICS) { printf("no Stone surface (%x)\n", stone); return 1; }
    int bad = 0, longest = 0, stuck = 0, tried = 0;
    srand(1);
    for (int k = 0; k < 2000; ++k) {
        float q[4], n = 0.f;
        for (int i = 0; i < 4; ++i) { q[i] = (float)rand() / (float)RAND_MAX - .5f; n += q[i] * q[i]; }
        if (k == 0) { q[0] = 0.f; q[1] = 0.f; q[2] = 1.f; q[3] = 1.f; n = 2.f; } /* flat on his side */
        n = sqrtf(n);
        for (int i = 0; i < 4; ++i) q[i] /= n;
        memcpy(ee + QUAT, q, 16);
        if (up() > .9f) continue;
        ++tried;
        const int f = frames(q, stone);
        if (k == 0) printf("on his side, Stone surface: upright after %d frames\n", f);
        if (f < 0 || f > 40) ++bad;
        if (f > longest) longest = f;
        const int z = frames(q, 0);
        if (k == 0) printf("on his side, surface 0 (swim-surface as the port had it): %s\n", z < 0 ? "never" : "upright");
        if (z < 0) ++stuck;
    }
    printf("%d tilts: Stone surface, %d not upright within 40 frames (longest %d); surface 0, %d stay tilted\n", tried, bad, longest, stuck);
    if (bad || stuck != tried) { printf("FAIL\n"); return 1; }
    printf("ALL PASS\n");
    return 0;
}
