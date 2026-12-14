/* Original signed key sampler used by the private 3DS water-mesh preflight.
 * Asset bytes and vertex bindings are caller-owned, not built into source.
 * This is a CPU vertex update only: caller must publish via a safe, flushed
 * buffer that is not being read by PICA200. See README.md. */
#include <stddef.h>
#include <stdint.h>

enum { CURVE_SIZE = 65536u, SIDE_SQUARED = 1024u, STRIDE = 8u, CYCLE = 2048u };

int coast_update_height(float *vertices, unsigned vertex_count, unsigned first,
                        const int8_t *wave, unsigned wave_count, uint32_t tick,
                        const uint16_t *indices, const float *weights,
                        unsigned wave_vertices)
{
    if (!vertices || !wave || !indices || !weights ||
        wave_count != CURVE_SIZE || first > vertex_count ||
        wave_vertices > vertex_count - first || vertex_count > 60000u)
        return 0;
    for (unsigned i = 0; i < wave_vertices; ++i)
        if (indices[i] >= SIDE_SQUARED || !(weights[i] >= 0.0f && weights[i] <= 1.0f))
            return 0;
    uint32_t cycle = tick & (CYCLE - 1u);
    unsigned key0 = cycle >> 5;
    unsigned key1 = (key0 + 1u) & 63u;
    const int8_t *a = wave + key0 * SIDE_SQUARED;
    const int8_t *b = wave + key1 * SIDE_SQUARED;
    const float f = (float)(cycle & 31u) * (1.0f / 32.0f);
    const float s0 = (1.0f - f) * .333f;
    const float s1 = f * .333f;
    float *y = vertices + STRIDE * first + 1u;
    for (unsigned i = 0; i < wave_vertices; ++i, y += STRIDE) {
        unsigned j = indices[i];
        /* 512 in local game units; 1 m = 4096. Do not fuse/reassociate. */
        const float h = (s0 * ((float)a[j] * 512.0f) +
                         s1 * ((float)b[j] * 512.0f)) * (1.0f / 4096.0f);
        *y = h * weights[i];
    }
    return 1;
}
