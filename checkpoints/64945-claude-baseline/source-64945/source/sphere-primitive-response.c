#include "sphere-primitive-response.h"
#include <math.h>
#include <stdbool.h>

/* Reference: OpenGOAL Jak 1 collide-func.gc and method 10 collide-cache-prim
   in game/mips2c/jak1_functions/collide_cache.cpp. Translate the PS2 operation
   and keep the engine's real PAT unmodified. This is not a level workaround. */
static const float miss=-100000000.f;
static bool vector3_ok(const float a[4])
{
    for (unsigned i=0;i<3;++i) if (!isfinite(a[i])) return false;
    return true;
}
static float radii_ray_fraction(const float from[4],const float d[4],const float fixed[4])
{
    float delta[3]={from[0]-fixed[0],from[1]-fixed[1],from[2]-fixed[2]};
    const double r=(double)from[3]+fixed[3];
    const double c=(double)delta[0]*delta[0]+(double)delta[1]*delta[1]+(double)delta[2]*delta[2]-r*r;
    if (c<0) return 0;
    const double a=(double)d[0]*d[0]+(double)d[1]*d[1]+(double)d[2]*d[2];
    const double b=(double)d[0]*delta[0]+(double)d[1]*delta[1]+(double)d[2]*delta[2];
    const double det=b*b-a*c;
    if (!(a>0&&b<0&&det>=0)) return miss;
    /* Rationalized form of the entering root. */
    const double u=c/(-b+sqrt(det));
    return u<=1 ? (float)u : miss;
}
float jak_solve_sphere_primitive(const float moving[4],const float d[4],const float fixed[4],
                                 float best,uint32_t action,uint32_t pat,JakSphereHit *out)
{
    if (!out||!vector3_ok(moving)||!vector3_ok(d)||!vector3_ok(fixed)||
        !isfinite(moving[3])||!isfinite(fixed[3])||moving[3]<0||fixed[3]<0||
        !isfinite(best)) return miss;
    const float u=radii_ray_fraction(moving,d,fixed);
    if (!(u>=0&&(best<0||u<best))) return miss;
    /* The original moving-sphere helper places the point on the moving sphere
       along its original center-to-center vector. */
    float delta[3]={fixed[0]-moving[0],fixed[1]-moving[1],fixed[2]-moving[2]};
    const float len=sqrtf(delta[0]*delta[0]+delta[1]*delta[1]+delta[2]*delta[2]);
    const float scale=len>0?moving[3]/len:0;
    JakSphereHit out_hit={.point={0,0,0,1},.normal={0,0,0,1},.pat=pat};
    float facing=0, norm2=0;
    for (unsigned i=0;i<3;++i) {
        out_hit.point[i]=(moving[i]+d[i]*u)+delta[i]*scale;
        out_hit.normal[i]=out_hit.point[i]-fixed[i];
        facing+=out_hit.normal[i]*d[i];
        norm2+=out_hit.normal[i]*out_hit.normal[i];
    }
    if ((action&1u)&&!(facing<0)) return miss;
    if (norm2>0&&isfinite(norm2)) {
        const float inv=1/sqrtf(norm2);
        for (unsigned i=0;i<3;++i) out_hit.normal[i]*=inv;
    } else {
        /* Coincident input has no unique normal. Avoid manufacturing contact
           when the stock vector normalization has no nonzero finite axis. */
        return miss;
    }
    const float *n=out_hit.normal;
    float tangent[3];
    if (n[0]==0&&n[1]==0) {
        tangent[0]=n[2]; tangent[1]=0; tangent[2]=0;
    } else {
        const float inv=1/sqrtf(n[0]*n[0]+n[1]*n[1]);
        tangent[0]=-n[1]*inv; tangent[1]=n[0]*inv; tangent[2]=0;
    }
    const float bitangent[3]={n[1]*tangent[2]-n[2]*tangent[1],
                              n[2]*tangent[0]-n[0]*tangent[2],
                              n[0]*tangent[1]-n[1]*tangent[0]};
    for (unsigned i=0;i<3;++i) {
        out_hit.vertex[0][i]=out_hit.point[i]+4096.f*tangent[i];
        out_hit.vertex[1][i]=out_hit.point[i]-4096.f*tangent[i]+4096.f*bitangent[i];
        out_hit.vertex[2][i]=out_hit.point[i]-4096.f*tangent[i]-4096.f*bitangent[i];
    }
    for (unsigned i=0;i<3;++i) out_hit.vertex[i][3]=1;
    *out=out_hit;
    return u;
}
