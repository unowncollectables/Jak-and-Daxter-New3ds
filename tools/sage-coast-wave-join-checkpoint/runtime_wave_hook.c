/*
 * The data-side runtime join for the measured combined scene, no game assets.
 * This function does not hook the game or infer frame safety. Call only from
 * the original cutaway render branch, after a successful SYNCDRAW FrameBegin
 * and before any draw referencing this GPU buffer. Fail closed otherwise.
 */
#include <stdint.h>
#include <stddef.h>

extern int coast_update_height(float*, unsigned, unsigned, const int8_t*,
                               unsigned, uint32_t, const uint16_t*, const float*, unsigned);
typedef struct {
    float *vertices;
    unsigned vertex_count, index_count;
} BeachVertices;

typedef struct {
    const int8_t *heights;
    unsigned height_count;
    const uint16_t *indices;
    const float *weights;
    unsigned first, count;
} CoastWaveInput;

typedef int (*CoastGpuFlush)(const void *addr, size_t size);

typedef struct {
    float *vertices;
    unsigned tick;
    unsigned stage_serial;
    unsigned valid;
} CoastWaveState;

enum {
    OUTER_WAVE_NV = 56051, OUTER_WAVE_NI = 152940,
    OUTER_WAVE_FIRST = 52850, OUTER_WAVE_COUNT = 3201,
    ART_START = 1160, ART_STOP = 1312
};

/* Returns true if the GPU may draw the updated or unchanged prepared phase.
 * Return false means draw the known safe static fallback, not an unflushed
 * buffer. On genuine nonzero flush errors, abandon this mutable stage. */
int apply_cutaway_wave(CoastWaveState *state, BeachVertices target, const CoastWaveInput *wave,
                       uint32_t author_frame, unsigned stage_serial, int queue_drained,
                       CoastGpuFlush flush)
{
    if (!queue_drained || !state || !flush || !wave || !target.vertices ||
        (author_frame - ART_START) > (ART_STOP - ART_START) ||
        target.vertex_count != OUTER_WAVE_NV || target.index_count != OUTER_WAVE_NI ||
        wave->first != OUTER_WAVE_FIRST || wave->count != OUTER_WAVE_COUNT)
        return 0;
    /* Original wave advance is in 60-Hz display ticks. Align relative speed
     * to the verified 30-Hz authored track; absolute world phase is pending. */
    const unsigned tick = author_frame * 2;
    if (state->valid && state->vertices==target.vertices && state->tick==tick
        && state->stage_serial==stage_serial)
        return 1;
    state->valid=0;
    if (!coast_update_height(target.vertices,target.vertex_count,wave->first,
                             wave->heights,wave->height_count,tick,wave->indices,
                             wave->weights,wave->count))
        return 0;
    if (flush(target.vertices+8*wave->first,32*wave->count)!=0)
        return 0;
    state->vertices=target.vertices;
    state->tick=tick;
    state->stage_serial=stage_serial;
    state->valid=1;
    return 1;
}
