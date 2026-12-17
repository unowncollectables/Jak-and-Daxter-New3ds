#ifndef GK_POND_SPRITE_STEP_H
#define GK_POND_SPRITE_STEP_H
#include <stdint.h>
#include <stdbool.h>
#include <math.h>

/* Shared scalar/VU operation ordering of the original 2D/3D particle
 * block's motion subsection. All values remain in original GOAL units.
 * Lifetime, relaunch, water-plane callbacks, 3D quaternion and depth
 * belong outside this helper; do not use it as a replacement renderer. */
typedef struct {
    float xyz_sx[4], rot_sy[4], rgba[4];
    float xyzvel_sxvel[4], rotvel_syvel[4], fade[4], acc[3];
    float friction;
} GkPondSprite;

typedef struct {float move_f, acc_f, drag_f;} GkPondSpriteTime;

static inline bool gk_pond_sprite_step(GkPondSprite *s,GkPondSpriteTime t,bool world_plane)
{
    if(!s||!isfinite(t.move_f)||!isfinite(t.acc_f)||!isfinite(t.drag_f)||
       t.move_f<0.f||t.acc_f<0.f||t.drag_f<0.f||!isfinite(s->friction))return false;
    for(unsigned i=0;i<3;++i)s->xyzvel_sxvel[i]+=s->acc[i]*t.acc_f;
    if(s->friction!=0.f){
        const float drag=1.f-(1.f-s->friction)*t.drag_f;
        for(unsigned i=0;i<3;++i)s->xyzvel_sxvel[i]*=drag;
    }
    for(unsigned i=0;i<4;++i){
        s->xyz_sx[i]+=s->xyzvel_sxvel[i]*t.move_f;
        const float c=s->rgba[i]+s->fade[i]*t.move_f;
        s->rgba[i]=c<0.f?0.f:c;
    }
    /* 3D XYZ are quaternion elements, not Euler deltas. 2D Z is the
     * sprite's original integral turn angle (signed 16-bit) after add. */
    if(!world_plane){
        const float z=s->rot_sy[2]+s->rotvel_syvel[2]*t.move_f;
        if(!(z>=-2147483648.f&&z<2147483648.f))return false;
        const uint32_t u=(uint32_t)(int32_t)z&65535u;
        s->rot_sy[2]=u<32768u?(float)u:(float)((int32_t)u-65536);
    }
    s->rot_sy[3]+=s->rotvel_syvel[3]*t.move_f;
    return true;
}

#endif
