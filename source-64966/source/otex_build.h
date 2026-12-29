/* The ocean texture's triangles as the PICA draws them (native-ocean.inc),
 * kept apart so that tools/speed/otex_build_test.c runs the same code. */
#ifndef OTEX_BUILD_H
#define OTEX_BUILD_H
#include <stdint.h>
#include "otex_corner.h"
typedef struct { float p[4]; float t[2]; uint8_t c[4]; } OtexVtx;

/* One at a time, as the formulas read. */
static inline uint32_t otex_build_plain(OtexVtx *vb, const gs_otex_gpu *g)
{
    const float ox = (float)(g->xyoffset & 0xFFFFu), oy = (float)((g->xyoffset >> 32) & 0xFFFFu);
    const int fst = (int)((g->prim >> 8) & 1u);
    uint32_t out = 0;
    for (uint32_t i = 0; i < g->count; ++i) {
        const gs_otex_tri *t = &g->tris[i];
        OtexVtx *o = vb + 3u * out;
        int ok = 1;
        float vx[3], vy[3], vs[3], vt[3], vq[3];
        for (int k = 0; k < 3; ++k) {
            const gs_otex_vert *v = &t->v[k];
            vx[k] = ((float)v->x - ox) / 16.f; vy[k] = ((float)v->y - oy) / 16.f;
            if (fst) { vs[k] = (float)v->u / 16.f / (float)g->tw; vt[k] = (float)v->v / 16.f / (float)g->th; vq[k] = 1.f; }
            else { vs[k] = v->s; vt[k] = v->t; vq[k] = v->q; }
        }
        otex_corner(vx, vy, vs, vt, vq); /* the GS's pixel corner, the PICA's pixel middle */
        for (int k = 0; k < 3; ++k) {
            const gs_otex_vert *v = &t->v[k];
            const float px = vx[k] + OTEX_SHIFT, py = vy[k] + OTEX_SHIFT;
            if (!(vq[k] > 0.f)) { ok = 0; break; }
            const float w = 1.f / vq[k], s = vs[k] * w, tt = vt[k] * w;
            o[k].p[0] = (2.f * px / (float)g->w - 1.f) * w;
            o[k].p[1] = (2.f * py / (float)g->h - 1.f) * w;
            o[k].p[2] = -0.5f * w; /* the PICA keeps -w <= z <= 0 */
            o[k].p[3] = w;
            o[k].t[0] = s; o[k].t[1] = tt;
            /* flat shading takes the last vertex's colour (otex_record
               stored it so already) */
            o[k].c[0] = v->r; o[k].c[1] = v->g; o[k].c[2] = v->b; o[k].c[3] = v->a;
        }
        if (ok) ++out;
    }
    return out;
}
/* The same numbers: the sizes are powers of two, so a multiplication by
 * their inverse is as exact as the division, the window's part of a corner
 * is worked out once for each of the texture's few columns and rows, and
 * the triangles' area is nearly always the last one's. UV and other sizes
 * go the plain way. */
static inline uint32_t otex_build(OtexVtx *vb, const gs_otex_gpu *g)
{
    if (((g->prim >> 8) & 1u) || !g->w || !g->h || (g->w & (g->w - 1u)) || (g->h & (g->h - 1u)))
        return otex_build_plain(vb, g);
    const float ox = (float)(g->xyoffset & 0xFFFFu), oy = (float)((g->xyoffset >> 32) & 0xFFFFu);
    const float iw = 2.f / (float)g->w, ih = 2.f / (float)g->h;
    float last_det = 0.f, k = 0.f;
    const gs_otex_tri *t = g->tris, *const end = t + g->count;
    OtexVtx *o = vb;
    for (; t != end; ++t) {
        const float x0 = ((float)(int)t->v[0].x - ox) * 0.0625f, y0 = ((float)(int)t->v[0].y - oy) * 0.0625f;
        const float xa = ((float)(int)t->v[1].x - ox) * 0.0625f, ya = ((float)(int)t->v[1].y - oy) * 0.0625f;
        const float xb = ((float)(int)t->v[2].x - ox) * 0.0625f, yb = ((float)(int)t->v[2].y - oy) * 0.0625f;
        const float x1 = xa - x0, y1 = ya - y0, x2 = xb - x0, y2 = yb - y0;
        const float det = x1 * y2 - y1 * x2;
        float ds = 0.f, dt = 0.f, dq = 0.f;
        if (det != 0.f) {
            if (det != last_det) { k = OTEX_STEP / det; last_det = det; }
            const float b1 = (x2 - y2) * k, b2 = (y1 - x1) * k;
            ds = b1 * (t->v[1].s - t->v[0].s) + b2 * (t->v[2].s - t->v[0].s);
            dt = b1 * (t->v[1].t - t->v[0].t) + b2 * (t->v[2].t - t->v[0].t);
            dq = b1 * (t->v[1].q - t->v[0].q) + b2 * (t->v[2].q - t->v[0].q);
        }
        const float q0 = t->v[0].q + dq, q1 = t->v[1].q + dq, q2 = t->v[2].q + dq;
        if (!(q0 > 0.f) || !(q1 > 0.f) || !(q2 > 0.f)) continue;
#define OTEX_PUT(n, X, Y, Q) do { \
            const float w = 1.f / (Q); \
            o[n].p[0] = (((X) + OTEX_SHIFT) * iw - 1.f) * w; \
            o[n].p[1] = (((Y) + OTEX_SHIFT) * ih - 1.f) * w; \
            o[n].p[2] = -0.5f * w; \
            o[n].p[3] = w; \
            o[n].t[0] = (t->v[n].s + ds) * w; \
            o[n].t[1] = (t->v[n].t + dt) * w; \
            __builtin_memcpy(o[n].c, &t->v[n].r, 4); } while (0)
        OTEX_PUT(0, x0, y0, q0);
        OTEX_PUT(1, xa, ya, q1);
        OTEX_PUT(2, xb, yb, q2);
#undef OTEX_PUT
        o += 3;
    }
    return (uint32_t)(o - vb) / 3u;
}
#endif
