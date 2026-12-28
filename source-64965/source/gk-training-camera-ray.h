#ifndef GK_TRAINING_CAMERA_RAY_H
#define GK_TRAINING_CAMERA_RAY_H
#include <math.h>
#include <stdbool.h>
static inline float gkt_dot(const float a[3],const float b[3]){
    return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];
}
static inline void gkt_cross(float out[3],const float a[3],const float b[3]){
    out[0]=a[1]*b[2]-a[2]*b[1];out[1]=a[2]*b[0]-a[0]*b[2];out[2]=a[0]*b[1]-a[1]*b[0];
}
/* Two-sided segment versus the same authored triangle drawn by the port. */
static inline float gkt_hit(const float origin[3],const float dir[3],
                            const float a[3],const float b[3],const float c[3])
{
    float e1[3],e2[3],s[3],p[3],q[3];
    for(unsigned k=0;k<3;++k){e1[k]=b[k]-a[k];e2[k]=c[k]-a[k];s[k]=origin[k]-a[k];}
    gkt_cross(p,dir,e2);
    float det=gkt_dot(e1,p);
    if(fabsf(det)<1e-6f)return 1.f;
    const float inv=1.f/det,u=gkt_dot(s,p)*inv;
    if(u<0.f||u>1.f)return 1.f;
    gkt_cross(q,s,e1);
    const float v=gkt_dot(dir,q)*inv;
    if(v<0.f||u+v>1.f)return 1.f;
    const float t=gkt_dot(e2,q)*inv;
    return t>.002f&&t<1.f?t:1.f;
}
#endif
