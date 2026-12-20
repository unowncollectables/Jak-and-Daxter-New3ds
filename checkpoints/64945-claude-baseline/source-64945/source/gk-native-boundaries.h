#ifndef JAK_GK_NATIVE_BOUNDARIES_H
#define JAK_GK_NATIVE_BOUNDARIES_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Authored records generated privately from the typed original. Arguments
 * are runtime GOAL string/cell offsets, not retail executable addresses. */
typedef struct { float x,z; } JAKBoundaryPoint;
typedef struct {
    uint32_t opcode;
    uint32_t argument[2];
} JAKBoundaryCommand;
typedef struct {
    uint8_t flags;
    uint16_t point_count;
    float top,bottom;
    JAKBoundaryCommand forward,backward;
    const JAKBoundaryPoint *points;
} JAKBoundaryRecord;
/* Install after the canonical GAME initialization. Leave an existing list
 * untouched. Original constructor initializes each object off-list; only
 * verified complete chains are committed. */
bool gk_install_native_boundaries(const JAKBoundaryRecord *rows,size_t count);
/* Call only once after real player movement each simulation frame (not at
 * each render submission). Game liveness is the caller's responsibility. */
bool gk_native_boundaries_tick(uint32_t target_pp);
#endif
