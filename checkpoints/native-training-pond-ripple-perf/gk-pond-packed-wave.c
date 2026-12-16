#include "gk-pond-packed-wave.h"
#include <float.h>
#include <string.h>

static float bits_as_float(uint32_t bits)
{
    float x;
    memcpy(&x, &bits, sizeof x);
    return x;
}

void gk_pond_visual_init(GkPondVisual *v)
{
    /* Stock ripple-execute-init's cosine polynomial and incremental angle.
       Keep multiply/add rounding separate, as in the reference model. */
    const float k2 = bits_as_float(0xbefffd62u);
    const float k4 = bits_as_float(0x3d2a7a28u);
    const float k6 = bits_as_float(0xbab2bc31u);
    const float k8 = bits_as_float(0x37a933ebu);
    const float step = 0.024543691f;
    float angle = step, prior = 1.0f;
    for (unsigned i = 0; i < 128; ++i) {
        const float a2 = angle * angle;
        const float a4 = a2 * a2;
        const float a6 = a4 * a2;
        const float a8 = a4 * a4;
        const float after = (((1.0f + a2 * k2) + a4 * k4) + a6 * k6) + a8 * k8;
        v->cos_lut[i] = prior;
        v->step_lut[i] = after - prior;
        v->cos_lut[i + 128] = -prior;
        v->step_lut[i + 128] = prior - after;
        prior = after;
        angle += step;
    }
}

/* Encode after applying the original +128 and truncating. In particular,
   truncating the signed displacement first is wrong for negatives. */
static inline int8_t encode(float value)
{
    const float shifted = value + 128.0f;
    if (shifted <= 0.0f) return -128;
    if (shifted >= 255.0f) return 127;
    return (int8_t)((int)shifted - 128);
}

void gk_pond_visual_build(const GkPondVisual *v,
                          const uint16_t phase[GK_POND_WAVES],
                          float slope_scale, GkPondCell out[GK_POND_CELLS])
{
    /* Authored Training vectors in visual table units. The source converts
       xdiv/zdiv via atan/sin/cos, so these are the ideal (16*xdiv,16*zdiv)
       steps. Verify live GOAL coefficients/platform rounding separately. */
    static const float amplitudes[GK_POND_WAVES] = {40.0f, 40.0f, 20.0f};
    static const int dx[GK_POND_WAVES] = {16, -16, 80};
    static const int dz[GK_POND_WAVES] = {0, 16, 48};
    float height[GK_POND_CELLS] = {0};
    for (unsigned w = 0; w < GK_POND_WAVES; ++w) {
        /* All authored increments are integral in this grid, so the
           sub-table fraction is constant across a wave and frame. */
        const unsigned base = 64u + (phase[w] >> 8);
        const float frac = (float)(phase[w] & 255u) * (1.0f / 256.0f);
        for (unsigned z = 0; z < GK_POND_GRID; ++z)
            for (unsigned x = 0; x < GK_POND_GRID; ++x) {
                const int integer_phase = (int)base + (int)x * dx[w] + (int)z * dz[w];
                /* VFTOI0 truncates toward zero even when a negative grid
                   step crosses phase zero; the fraction becomes negative. */
                const int fix = integer_phase < 0 && frac != 0.0f;
                const unsigned i = (unsigned)(integer_phase + fix) & 255u;
                const float interp = v->cos_lut[i] + (frac - (float)fix) * v->step_lut[i];
                height[(z << 4) | x] += amplitudes[w] * interp;
            }
    }
    if (!(slope_scale > 0.0f && slope_scale <= FLT_MAX)) slope_scale = 0.0f;
    for (unsigned z = 0; z < GK_POND_GRID; ++z)
        for (unsigned x = 0; x < GK_POND_GRID; ++x) {
            const unsigned i = (z << 4) | x;
            const float h = height[i];
            out[i].height = encode(h);
            out[i].slope_x = encode((h - height[(z << 4) | ((x + 1) & 15u)]) * slope_scale);
            out[i].slope_z = encode((h - height[(((z + 1) & 15u) << 4) | x]) * slope_scale);
        }
}
