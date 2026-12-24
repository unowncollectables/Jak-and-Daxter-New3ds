/* Host test for source-64966/source/ocean_math.h: world points of an ocean
 * put on screen the way init-ocean-far-regs and draw-large-polygon-ocean do
 * (clip = camera-temp * p * hmge, Q = 1 / clip.w, window = clip * inv-hmge
 * * Q + hvdf, ftoi4, the GS taking x, y in 1/16 pixel and the integer part
 * of z) come back as world points: on the same view ray (the window
 * position they give is the one they came from, within the 1/16 pixel the
 * GS keeps), and at a depth within the step of the GS's integer Z. */
#include <math.h>
#include <stdio.h>
#include "ocean_math.h"

int main(void)
{
    int fails = 0;
    /* a camera 5 m up (game units: 4096 a metre), looking along +z, tilted
       down a little; camera-temp = perspective * view, as four vectors */
    const double tilt = 0.12, cy = cos(tilt), sy = sin(tilt), eye[3] = {1000.0, 20480.0, -3000.0};
    const double rot[3][3] = {{1, 0, 0}, {0, cy, -sy}, {0, sy, cy}}; /* rows: view x, y, z */
    const double px = 1.3, py = -1.6, B = 4.0e9;                    /* x, y scale; z = B / depth */
    float v[4][4];
    for (int i = 0; i < 4; ++i) {
        double col[3];
        if (i < 3) for (int r = 0; r < 3; ++r) col[r] = rot[r][i];
        else for (int r = 0; r < 3; ++r) col[r] = -(rot[r][0] * eye[0] + rot[r][1] * eye[1] + rot[r][2] * eye[2]);
        v[i][0] = (float)(px * col[0]);
        v[i][1] = (float)(py * col[1]);
        v[i][2] = (float)(i == 3 ? B : 0.0);
        v[i][3] = (float)col[2];
    }
    const float hmge[4] = {0.0125f, 0.015f, 0.001f, 0.5f};
    const float ihmge[4] = {1.f / 0.0125f, 1.f / 0.015f, 1000.f, 2.f};
    const float hvdf[4] = {2048.f, 2048.f, 8388608.f, 0.f};
    OceanCamera cam;
    if (!ocean_camera_from(&cam, v, hmge, ihmge, hvdf)) { printf("FAIL camera\n"); return 1; }
    /* the port's own view: another camera a little beside it, 90 degrees
       wide, metres in, depth 0 at the far plane */
    float view[4][4] = {{0}};
    {
        const double ty = 0.2, a = cos(ty), b = sin(ty), tx = 0.1, e = cos(tx), f = sin(tx), at[3] = {0.4, 5.3, -1.1};
        const double r[3][3] = {{a, 0, -b}, {f * b, e, f * a}, {e * b, -f, e * a}}; /* right, up, ahead */
        for (int j = 0; j < 4; ++j) {
            double w[3];
            for (int i = 0; i < 3; ++i)
                w[i] = j < 3 ? r[i][j] / 4096.0 : -(r[i][0] * at[0] + r[i][1] * at[1] + r[i][2] * at[2]);
            view[0][j] = (float)w[0]; view[1][j] = (float)(1.6 * w[1]);
            view[2][j] = (float)(-0.0001 * w[2] + (j == 3 ? -0.1 : 0.0)); view[3][j] = (float)w[2];
        }
    }
    OceanProject proj;
    if (!ocean_project_from(&proj, &cam, view)) { printf("FAIL projection\n"); return 1; }
    double worst_old = 0.0, worst_new = 0.0, worst_oldz = 0.0, worst_newz = 0.0;
    double worst_px = 0.0, worst_depth = 0.0;
    int n = 0;
    for (double dz = 2000.0; dz < 3.0e6; dz *= 1.07)
        for (double dx = -1.0; dx <= 1.0; dx += 0.25) {
            const double p[3] = {eye[0] + dx * dz * 0.5, 0.0, eye[2] + dz};
            /* the game's float pipeline */
            float c[4];
            for (int r = 0; r < 4; ++r)
                c[r] = v[0][r] * (float)p[0] + v[1][r] * (float)p[1] + v[2][r] * (float)p[2] + v[3][r];
            float clip[4];
            for (int r = 0; r < 4; ++r) clip[r] = c[r] * hmge[r];
            if (!(clip[3] > 0.f)) continue;
            const float q = 1.f / clip[3];
            float win[3];
            for (int r = 0; r < 3; ++r) win[r] = clip[r] * ihmge[r] * q + hvdf[r];
            if (win[2] < 0.f || win[2] >= 16777216.f || fabsf(win[0] - 2048.f) > 1000.f || fabsf(win[1] - 2048.f) > 1000.f)
                continue;
            const int ix = (int)(win[0] * 16.f), iy = (int)(win[1] * 16.f), iz = (int)win[2];
            double back[3];
            if (!ocean_unproject_window(&cam, ix / 16.0, iy / 16.0, iz + 0.5, back)) { fails++; continue; }
            n++;
            /* straight to clip space, against the point's own way there: in
               double, the truth; in float, as the port did it */
            float now[4], was[4];
            double truth[4];
            if (!ocean_project(&proj, (unsigned)ix, (unsigned)iy, (unsigned)iz, now)) { fails++; continue; }
            for (int r = 0; r < 4; ++r) {
                truth[r] = view[r][0] * back[0] + view[r][1] * back[1] + view[r][2] * back[2] + view[r][3];
                was[r] = view[r][0] * (float)back[0] + view[r][1] * (float)back[1] + view[r][2] * (float)back[2] + view[r][3];
            }
            if (truth[3] > 0.05) {
                for (int r = 0; r < 3; ++r) {
                    const double t = truth[r] / truth[3], half = r == 0 ? 200.0 : r == 1 ? 120.0 : 1.0;
                    const double eo = fabs((double)was[r] / was[3] - t) * half, en = fabs((double)now[r] / now[3] - t) * half;
                    double *wo = r < 2 ? &worst_old : &worst_oldz, *wn = r < 2 ? &worst_new : &worst_newz;
                    if (eo > *wo) *wo = eo;
                    if (en > *wn) *wn = en;
                }
                if (fabs(now[3] / truth[3] - 1.0) > 1e-6) { printf("FAIL w %g for %g\n", (double)now[3], truth[3]); fails++; }
            }
            /* back on screen through the same camera, exactly */
            double cb[4];
            for (int r = 0; r < 4; ++r)
                cb[r] = v[0][r] * back[0] + v[1][r] * back[1] + v[2][r] * back[2] + v[3][r];
            const double bx = cb[0] / (cb[3] * hmge[3]) * hmge[0] * ihmge[0] + hvdf[0];
            const double by = cb[1] / (cb[3] * hmge[3]) * hmge[1] * ihmge[1] + hvdf[1];
            const double epx = fmax(fabs(bx - ix / 16.0), fabs(by - iy / 16.0));
            if (epx > worst_px) worst_px = epx;
            /* depth: within the Z step the GS's integer stands for */
            const double dep = cb[3], dep0 = c[3];
            const double zstep = fabs(B / ((iz + 1.0 - hvdf[2]) * hmge[3] / (hmge[2] * ihmge[2])) -
                                      B / ((iz - hvdf[2]) * hmge[3] / (hmge[2] * ihmge[2])));
            const double ed = fabs(dep - dep0) / (zstep > 1e-9 ? zstep : 1e-9);
            if (ed > worst_depth) worst_depth = ed;
        }
    if (n < 200) { printf("FAIL only %d points on screen\n", n); fails++; }
    if (worst_px > 1.0 / 16.0) { printf("FAIL window error %.5f px\n", worst_px); fails++; }
    if (worst_depth > 1.0) { printf("FAIL depth error %.3f Z steps\n", worst_depth); fails++; }
    printf("ocean maths: %d points, worst window error %.5f px, worst depth error %.3f of one GS Z step\n", n, worst_px,
           worst_depth);
    printf("ocean to the port's view: worst error %.2e px, depth %.2e; the old way %.2e px, depth %.2e\n", worst_new,
           worst_newz, worst_old, worst_oldz);
    if (worst_new > 1e-3 || worst_newz > 1e-6) { printf("FAIL the port's view\n"); fails++; }
    printf("ocean maths: %s\n", fails ? "FAIL" : "ALL PASS");
    return fails ? 1 : 0;
}
