/* The ocean's window coordinates back to world points (JAK_OCEAN), kept
 * apart from native-ocean.inc so the host test (tools/sprite/
 * ocean_math_test.c) runs the same code.
 *
 * The ocean's vertices reach the GS as window = c * hmge * inv-hmge /
 * (cw * hmge.w) + hvdf for x, y and z, where c = (cx, cy, cz, cw) is
 * math-camera camera-temp applied to the point (init-ocean-far-regs and
 * draw-large-polygon-ocean: the clip vector is camera-temp * p * hmge,
 * Q = 1 / its w, the window is the clip vector * inv-hmge * Q + hvdf). So
 * each window axis i gives one linear equation in p:
 *   (camera row i - d_i * camera row w) . p = d_i * t_w - t_i,
 * with d_i = (window_i - hvdf_i) / f_i and f_i = hmge_i * inv-hmge_i /
 * hmge.w, and three of them give the point. Written for the port. */
#ifndef OCEAN_MATH_H
#define OCEAN_MATH_H
#include <math.h>
#include <stdbool.h>

typedef struct { double m[4][4]; double f[3], h[3]; } OceanCamera;

/* v: camera-temp as the game stores it (four vectors: what multiplies the
 * point's x, y, z and 1); hmge, inv-hmge, hvdf-off. */
static inline bool ocean_camera_from(OceanCamera *c, const float v[4][4], const float hmge[4], const float ihmge[4],
                                     const float hvdf[4])
{
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) {
            if (!isfinite(v[i][j])) return false;
            c->m[i][j] = v[i][j]; /* column i (applied to point component i), row j */
        }
    if (!(hmge[3] != 0.f) || !isfinite(hmge[3])) return false;
    for (int i = 0; i < 3; ++i) {
        c->f[i] = (double)hmge[i] * (double)ihmge[i] / (double)hmge[3];
        c->h[i] = hvdf[i];
        if (!(c->f[i] != 0.0) || !isfinite(c->f[i]) || !isfinite(c->h[i])) return false;
    }
    return true;
}

/* win: window x, y (pixels, before XYOFFSET) and z (the GS's integer Z
 * plus a half, the middle of the step it stands for). */
static inline bool ocean_unproject_window(const OceanCamera *c, double wx, double wy, double wz, double out[3])
{
    const double win[3] = {wx, wy, wz};
    double a[3][3], b[3];
    for (int i = 0; i < 3; ++i) {
        const double d = (win[i] - c->h[i]) / c->f[i];
        for (int j = 0; j < 3; ++j) a[i][j] = c->m[j][i] - d * c->m[j][3];
        b[i] = d * c->m[3][3] - c->m[3][i];
    }
    const double det = a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) -
                       a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0]) +
                       a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]);
    if (!isfinite(det) || fabs(det) < 1e-30) return false;
    const double id = 1.0 / det;
    out[0] = (b[0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) - a[0][1] * (b[1] * a[2][2] - a[1][2] * b[2]) +
              a[0][2] * (b[1] * a[2][1] - a[1][1] * b[2])) * id;
    out[1] = (a[0][0] * (b[1] * a[2][2] - a[1][2] * b[2]) - b[0] * (a[1][0] * a[2][2] - a[1][2] * a[2][0]) +
              a[0][2] * (a[1][0] * b[2] - b[1] * a[2][0])) * id;
    out[2] = (a[0][0] * (a[1][1] * b[2] - b[1] * a[2][1]) - a[0][1] * (a[1][0] * b[2] - b[1] * a[2][0]) +
              b[0] * (a[1][0] * a[2][1] - a[1][1] * a[2][0])) * id;
    return isfinite(out[0]) && isfinite(out[1]) && isfinite(out[2]);
}

/* The same for many vertices of one frame, straight to the clip space of
 * the port's own view (JAK_FAST_CHAIN): with c = R * (p, 1), R's rows being
 * camera-temp's x, y, z and w of a point, and c = cw * (d_x, d_y, d_z, 1),
 * the point is (p, 1) = cw * R^-1 * (d, 1), and cw is what makes its last
 * element 1. d is linear in the window, so one 4x4 matrix (m) and one row
 * (h) worked out once a frame take a window position to clip space:
 * clip = m * window / (h . window). The GS's own integers go in: x and y in
 * 1/16 pixel and Z's upper 24 bits, half a step added here. */
typedef struct { double m[4][4], h[4]; } OceanProject;
static inline bool ocean_project_from(OceanProject *o, const OceanCamera *c, const float clip[4][4])
{
    double a[4][8];
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j) { a[i][j] = c->m[j][i]; a[i][4 + j] = i == j ? 1.0 : 0.0; }
    for (int k = 0; k < 4; ++k) {
        int p = k;
        for (int i = k + 1; i < 4; ++i) if (fabs(a[i][k]) > fabs(a[p][k])) p = i;
        if (!(fabs(a[p][k]) > 1e-30)) return false;
        for (int j = 0; j < 8; ++j) { const double t = a[k][j]; a[k][j] = a[p][j]; a[p][j] = t; }
        const double ip = 1.0 / a[k][k];
        for (int j = 0; j < 8; ++j) a[k][j] *= ip;
        for (int i = 0; i < 4; ++i) {
            const double f = a[i][k];
            if (i == k || f == 0.0) continue;
            for (int j = 0; j < 8; ++j) a[i][j] -= f * a[k][j];
        }
    }
    /* R^-1 times the window's d: columns x, y, z (scaled) and 1 */
    static const double step[3] = {1.0 / 16.0, 1.0 / 16.0, 1.0}, first[3] = {0.0, 0.0, 0.5};
    double p[4][4];
    for (int i = 0; i < 4; ++i) {
        p[i][3] = a[i][7];
        for (int j = 0; j < 3; ++j) {
            p[i][j] = a[i][4 + j] * step[j] / c->f[j];
            p[i][3] += a[i][4 + j] * (first[j] - c->h[j]) / c->f[j];
        }
    }
    for (int j = 0; j < 4; ++j) {
        o->h[j] = p[3][j];
        for (int i = 0; i < 4; ++i)
            o->m[i][j] = clip[i][0] * p[0][j] + clip[i][1] * p[1][j] + clip[i][2] * p[2][j] + clip[i][3] * p[3][j];
    }
    for (int i = 0; i < 4; ++i) {
        if (!isfinite(o->h[i])) return false;
        for (int j = 0; j < 4; ++j) if (!isfinite(o->m[i][j])) return false;
    }
    return true;
}
static inline bool ocean_project(const OceanProject *o, unsigned x16, unsigned y16, unsigned z24, float out[4])
{
    const double x = (double)(int)x16, y = (double)(int)y16, z = (double)(int)z24;
    const double d = o->h[0] * x + o->h[1] * y + o->h[2] * z + o->h[3];
    if (!(fabs(d) > 1e-30)) return false;
    const double cw = 1.0 / d;
    for (int i = 0; i < 4; ++i)
        out[i] = (float)((o->m[i][0] * x + o->m[i][1] * y + o->m[i][2] * z + o->m[i][3]) * cw);
    return true;
}
#endif
