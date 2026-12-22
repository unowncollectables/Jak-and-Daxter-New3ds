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
#endif
