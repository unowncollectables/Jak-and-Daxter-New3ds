#ifndef JAK_BACKGROUND_COLLISION_H
#define JAK_BACKGROUND_COLLISION_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>

typedef struct {
    const uint8_t *bytes;
    size_t size;
    uint16_t vertex_count, vertex_bytes, strip_bytes, face_count;
    int32_t base[3];
    const uint8_t *surface_lut;
    size_t surface_count;
    const int16_t *instance_matrix; /* optional 4x4 column-major */
    float instance_center[3];
} JakBackgroundFragment;

typedef struct { int32_t lo[3], hi[3]; uint32_t ignore; } JakBackgroundQuery;
typedef struct { float v[3][4]; uint32_t surface; } JakBackgroundFace;
typedef void (*JakBackgroundSink)(const JakBackgroundFace *face, void *context);

/* Validate the complete fragment before making any output visible. */
bool jak_background_query(const JakBackgroundFragment *f, const JakBackgroundQuery *q,
                          JakBackgroundSink sink, void *context);
/* Validated prepared reuse for fixed fragments; one cooperative owner. */
bool jak_background_query_fixed(const JakBackgroundFragment *f,const JakBackgroundQuery *q,
                                JakBackgroundSink sink,void *context);
#endif
