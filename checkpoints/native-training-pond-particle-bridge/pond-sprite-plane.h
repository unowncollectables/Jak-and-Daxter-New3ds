#ifndef GK_POND_SPRITE_PLANE_H
#define GK_POND_SPRITE_PLANE_H
#include <stdbool.h>
#include <math.h>

/* World vertex transform for original Jak 1 3D sprite planes.
 * Source: the pinned original sprite renderer's sprite_quat_to_rot /
 * sprite_transform2. xyz_template must be the authored sprite vertex
 * template for the original renderer; no assumed quad extent here.
 * The caller projects these GOAL coordinates through the current camera
 * and preserves the original texture/ST ordering and depth state. */
static inline bool gk_pond_sprite_plane(const float root[3],const float q[3],
    float sx,float sy,const float xyz_template[3],float out[3])
{
    if(!root||!q||!xyz_template||!out||!isfinite(sx)||!isfinite(sy))return false;
    for(unsigned i=0;i<3u;++i)
        if(!isfinite(root[i])||!isfinite(q[i])||!isfinite(xyz_template[i]))return false;
    const float x=q[0],y=q[1],z=q[2];
    const float w=sqrtf(fabsf(1.f-(x*x+y*y+z*z)));
    const float a=xyz_template[0],b=xyz_template[1],c=xyz_template[2];
    float p[3]={
      (1.f-2.f*(y*y+z*z))*a*sx + (2.f*(x*y-z*w))*b + (2.f*(x*z+y*w))*c*sy,
      (2.f*(x*y+z*w))*a*sx + (1.f-2.f*(x*x+z*z))*b + (2.f*(y*z-x*w))*c*sy,
      (2.f*(x*z-y*w))*a*sx + (2.f*(y*z+x*w))*b + (1.f-2.f*(x*x+y*y))*c*sy
    };
    for(unsigned i=0;i<3u;++i){
        p[i]+=root[i];
        if(!isfinite(p[i]))return false;
    }
    for(unsigned i=0;i<3u;++i)out[i]=p[i];
    return true;
}
#endif
