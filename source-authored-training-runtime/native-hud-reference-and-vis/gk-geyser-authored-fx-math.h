#ifndef GK_GEYSER_AUTHORED_FX_MATH_H
#define GK_GEYSER_AUTHORED_FX_MATH_H
#include <stdbool.h>
#include <stdint.h>
bool gk_geyser_fx_birds_bob(float actor_y,int32_t native_ticks,float *world_y);
bool gk_geyser_fx_seagull_moon(float omega,float *matrix_component);
bool gk_geyser_fx_drop_crossed(float position_y,float authored_surface_y);
#endif
