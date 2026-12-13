#include "joint-world-sphere.h"
#include <math.h>
#include <string.h>

bool jak_joint_world_sphere(const float m[4][4],const float local[4],float world[4])
{
    if(!m||!local||!world)return false;
    if(!isfinite(m[3][3])||m[3][3]==0.f||!isfinite(local[3])||local[3]<0.f)return false;
    const float reciprocal=1.f/m[3][3];
    if(!isfinite(reciprocal))return false;
    float p[4];
    for(unsigned i=0;i<3;++i){
        float v=m[3][i];
        for(unsigned axis=0;axis<3;++axis)v+=m[axis][i]*local[axis];
        p[i]=v*reciprocal;
        if(!isfinite(p[i]))return false;
    }
    p[3]=local[3];
    memcpy(world,p,sizeof p);
    return true;
}
