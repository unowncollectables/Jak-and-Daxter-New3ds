/* The GS takes a pixel's value at its corner, the PICA at its middle, so the
 * ocean's texture is drawn half a pixel along. Exactly half would put the
 * first row and column of pixels on the triangles' edges, where the
 * rasterizer may leave them out, so the triangles move OTEX_SHIFT, one step
 * of the rasterizer (1/16) less; otex_corner() then moves the texture
 * coordinates in the triangle by that step, so each pixel gets the value
 * the GS gives it. S, T and Q are linear over the window. x and y are the
 * window's, in pixels. (Also used by tools/speed/otex_gpu.h, the test.) */
#ifndef OTEX_CORNER_H
#define OTEX_CORNER_H
#define OTEX_SHIFT 0.4375f
#define OTEX_STEP 0.0625f
static inline void otex_corner(const float x[3], const float y[3], float s[3], float t[3], float q[3])
{
    const float x1 = x[1] - x[0], y1 = y[1] - y[0], x2 = x[2] - x[0], y2 = y[2] - y[0];
    const float det = x1 * y2 - y1 * x2;
    if (det == 0.f) return;
    const float k = OTEX_STEP / det, b1 = (x2 - y2) * k, b2 = (y1 - x1) * k;
    const float ds = b1 * (s[1] - s[0]) + b2 * (s[2] - s[0]);
    const float dt = b1 * (t[1] - t[0]) + b2 * (t[2] - t[0]);
    const float dq = b1 * (q[1] - q[0]) + b2 * (q[2] - q[0]);
    for (int i = 0; i < 3; ++i) { s[i] += ds; t[i] += dt; q[i] += dq; }
}
#endif
