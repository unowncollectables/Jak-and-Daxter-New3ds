#ifndef GK_TRAINING_WATER_LOGIC_VISIBLE_H
#define GK_TRAINING_WATER_LOGIC_VISIBLE_H
#include <stdint.h>

/* This is an activation envelope, not a water surface or collision proxy.
 * The original two positive plane volumes remain authoritative. The
 * farthest authored XZ vertex is about 72.05 m from the link origin. */
static int gk_training_water_logic_near(const float player[3], const float origin[3])
{
    const float x=player[0]-origin[0], y=player[1]-origin[1], z=player[2]-origin[2];
    const float range=80.f*4096.f;
    return y > -24.f*4096.f && y < 24.f*4096.f &&
           x*x+z*z < range*range;
}
#endif
