#include "gk-geyser-authored-fx-math.h"
#include <math.h>

/* This isolates the exact original numerical parts of training-part.gc.
 * Particle ownership, kills, RNG, audio and spawns still belong to the
 * original native launcher and must not be approximated here. */
bool gk_geyser_fx_birds_bob(float actor_y,int32_t native_ticks,float *world_y)
{
    if(!world_y||!isfinite(actor_y)||native_ticks<0)return false;
    const float angle=218.45334f*(float)(native_ticks%300);
    const float radians=angle*(6.2831853071795864769f/65536.f);
    const float y=actor_y+(-2048.f*sinf(radians));
    if(!isfinite(y))return false;
    *world_y=y;
    return true;
}

bool gk_geyser_fx_seagull_moon(float omega,float *matrix_component)
{
    if(!matrix_component||!isfinite(omega))return false;
    const float shift=-16384.f+omega;
    if(!(shift>=-2147483648.f&&shift<2147483648.f))return false;
    /* GOAL sar(shl(signed_i, 48),48): sign-extend low 16 bits without
     * implementation-defined signed shifts or int16 casts. */
    const uint32_t u=(uint32_t)(int32_t)shift&65535u;
    *matrix_component=(float)(u<32768u?(int32_t)u:(int32_t)u-65536);
    return true;
}

bool gk_geyser_fx_drop_crossed(float position_y,float authored_surface_y)
{
    return isfinite(position_y)&&isfinite(authored_surface_y)&&position_y<authored_surface_y;
}
