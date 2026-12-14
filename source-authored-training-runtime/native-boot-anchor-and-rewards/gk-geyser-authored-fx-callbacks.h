#ifndef GK_GEYSER_AUTHORED_FX_CALLBACKS_H
#define GK_GEYSER_AUTHORED_FX_CALLBACKS_H
#include <stdbool.h>
#include <stdint.h>

/* The original Training callbacks. Device bindings supply the stock allocator,
 * random generator, positional SFX, and authored launcher instances. */
typedef struct {
    void *context;
    void (*kill)(void *context);
    float (*stock_random)(void *context);
    void (*play_drop_at_target)(void *context);
    void (*launch)(void *context,bool use_3d,uint16_t retail_id,const float *ps2_origin,float rate);
} GkGeyserDropBindings;
bool gk_geyser_training_mist(const float *particle_xyz,float surface_y,
                             const GkGeyserDropBindings *binding);
bool gk_geyser_training_spout_rain(const float *particle_xyz,float surface_y,
                                   const GkGeyserDropBindings *binding);
bool gk_geyser_training_bird_bob(float owner_y,int32_t display_ticks,float *particle_xyz);
bool gk_geyser_training_seagull_moon(float omega,float *matrix4x4);
#endif
