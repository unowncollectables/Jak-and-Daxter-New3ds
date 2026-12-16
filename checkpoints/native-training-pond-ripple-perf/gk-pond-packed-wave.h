#ifndef GK_POND_PACKED_WAVE_H
#define GK_POND_PACKED_WAVE_H
#include <stdint.h>

/* Visual lookup, not collision. Each component is the signed value the
   original packet writes as byte(value + 128). */
enum { GK_POND_GRID = 16, GK_POND_CELLS = 256, GK_POND_WAVES = 3 };
typedef struct { int8_t height, slope_x, slope_z; } GkPondCell;
typedef struct {
    float cos_lut[GK_POND_CELLS];
    float step_lut[GK_POND_CELLS];
} GkPondVisual;

void gk_pond_visual_init(GkPondVisual *visual);
void gk_pond_visual_build(const GkPondVisual *visual,
                          const uint16_t phase[GK_POND_WAVES],
                          float slope_scale, GkPondCell output[GK_POND_CELLS]);

static inline unsigned gk_pond_visual_selector(uint8_t x, uint8_t z)
{
    return ((unsigned)(z & 15u) << 4) | (unsigned)(x & 15u);
}
#endif
