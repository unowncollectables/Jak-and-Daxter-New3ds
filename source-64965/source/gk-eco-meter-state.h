#ifndef GK_ECO_METER_STATE_H
#define GK_ECO_METER_STATE_H
#include <stdbool.h>
#include <stdint.h>
typedef struct {
    uint32_t remaining;
    float fraction;
    float native_slice_angle[3];
    uint8_t rgb[3];
} GkEcoMeterState;

/* Stock active-game clock and timeout, not wall time, drive the HUD. */
bool gk_eco_meter_state(uint32_t kind,float level,uint32_t now,uint32_t start,
                        uint32_t timeout,uint32_t max_timeout,uint32_t original_visual_frame,
                        GkEcoMeterState *out);
#endif
