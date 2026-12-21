#ifndef JAK_ORIGINAL_TRAINING_RIDER_PROBE
#define JAK_ORIGINAL_TRAINING_RIDER_PROBE
#include <stdbool.h>
#include <math.h>

typedef struct {float x,y,z;} gk_lift_v3;
static inline gk_lift_v3 gk_lift_sub(gk_lift_v3 a,gk_lift_v3 b){return (gk_lift_v3){a.x-b.x,a.y-b.y,a.z-b.z};}
static inline gk_lift_v3 gk_lift_add(gk_lift_v3 a,gk_lift_v3 b){return (gk_lift_v3){a.x+b.x,a.y+b.y,a.z+b.z};}
static inline gk_lift_v3 gk_lift_mul(gk_lift_v3 a,float s){return (gk_lift_v3){a.x*s,a.y*s,a.z*s};}
static inline float gk_lift_dot(gk_lift_v3 a,gk_lift_v3 b){return (a.x*b.x+a.y*b.y)+a.z*b.z;}
static inline gk_lift_v3 gk_lift_cross(gk_lift_v3 a,gk_lift_v3 b){return (gk_lift_v3){a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};}
static inline gk_lift_v3 gk_lift_closest(gk_lift_v3 p,gk_lift_v3 a,gk_lift_v3 b,gk_lift_v3 c)
{
    const gk_lift_v3 ab=gk_lift_sub(b,a),ac=gk_lift_sub(c,a),ap=gk_lift_sub(p,a);
    const float d1=gk_lift_dot(ab,ap),d2=gk_lift_dot(ac,ap);
    if(d1<=0.f&&d2<=0.f)return a;
    const gk_lift_v3 bp=gk_lift_sub(p,b);
    const float d3=gk_lift_dot(ab,bp),d4=gk_lift_dot(ac,bp);
    if(d3>=0.f&&d4<=d3)return b;
    const float vc=d1*d4-d3*d2;
    if(vc<=0.f&&d1>=0.f&&d3<=0.f)return gk_lift_add(a,gk_lift_mul(ab,d1/(d1-d3)));
    const gk_lift_v3 cp=gk_lift_sub(p,c);
    const float d5=gk_lift_dot(ab,cp),d6=gk_lift_dot(ac,cp);
    if(d6>=0.f&&d5<=d6)return c;
    const float vb=d5*d2-d1*d6;
    if(vb<=0.f&&d2>=0.f&&d6<=0.f)return gk_lift_add(a,gk_lift_mul(ac,d2/(d2-d6)));
    const float va=d3*d6-d5*d4;
    if(va<=0.f&&d4>=d3&&d5>=d6)
        return gk_lift_add(b,gk_lift_mul(gk_lift_sub(c,b),(d4-d3)/((d4-d3)+(d5-d6))));
    const float w=1.f/(va+vb+vc);
    return gk_lift_add(a,gk_lift_add(gk_lift_mul(ab,vb*w),gk_lift_mul(ac,vc*w)));
}
/* Scalar counterpart to original collide-mesh method 12. It keeps the
   original PAT modes, sphere tolerance, edge-angle and best-hit ordering. */
static inline bool gk_original_rider_support(gk_lift_v3 p,float radius,
                  const gk_lift_v3 v[3],unsigned pat,float maxdist,
                  float *hitdist,gk_lift_v3 *near,gk_lift_v3 *norm)
{
    const unsigned mode=pat&56u;
    if((mode!=0u&&mode!=16u)||!isfinite(radius)||radius<0.f||!isfinite(maxdist))return false;
    const float q[3]={p.x,p.y,p.z},ex=radius+122.88f;
    const float tri[3][3]={{v[0].x,v[0].y,v[0].z},{v[1].x,v[1].y,v[1].z},{v[2].x,v[2].y,v[2].z}};
    for(unsigned k=0;k<3;++k){
        if(!isfinite(q[k])||!isfinite(tri[0][k])||!isfinite(tri[1][k])||!isfinite(tri[2][k])||
           (tri[0][k]<q[k]-ex&&tri[1][k]<q[k]-ex&&tri[2][k]<q[k]-ex)||
           (tri[0][k]>q[k]+ex&&tri[1][k]>q[k]+ex&&tri[2][k]>q[k]+ex))return false;
    }
    gk_lift_v3 n=gk_lift_cross(gk_lift_sub(v[1],v[0]),gk_lift_sub(v[2],v[0]));
    const float n2=gk_lift_dot(n,n);
    if(!(n2>0.f)||!isfinite(n2))return false;
    n=gk_lift_mul(n,1.f/sqrtf(n2));
    const gk_lift_v3 c=gk_lift_closest(p,v[0],v[1],v[2]),delta=gk_lift_sub(p,c);
    const float l2=gk_lift_dot(delta,delta);
    if(!(l2>0.f)||!isfinite(l2))return false;
    const float d=sqrtf(l2),along=gk_lift_dot(delta,n),sep=(along<0.f?-d:d)-radius;
    if(sep>maxdist||sep>=122.88f||sep<=-1024.f||along<.707f*d)return false;
    *hitdist=sep;*near=c;*norm=n;return true;
}
/* Repair the original rider's local coordinate from the already published
 * collision joint. Subtract the world translation before solving the
 * affine inverse; this preserves precision on large authored coordinates. */
static inline bool gk_stock_rider_local(const float m[4][4],gk_lift_v3 p,gk_lift_v3 *result)
{
    if(m[3][3]!=1.f)return false;
    const gk_lift_v3 a={m[0][0],m[0][1],m[0][2]},b={m[1][0],m[1][1],m[1][2]},
                     c={m[2][0],m[2][1],m[2][2]},t={m[3][0],m[3][1],m[3][2]};
    const gk_lift_v3 bc=gk_lift_cross(b,c),ca=gk_lift_cross(c,a),ab=gk_lift_cross(a,b);
    const float det=gk_lift_dot(a,bc);
    if(!isfinite(det)||fabsf(det)<1.e-8f)return false;
    const gk_lift_v3 d=gk_lift_sub(p,t);
    const gk_lift_v3 v={gk_lift_dot(d,bc)/det,gk_lift_dot(d,ca)/det,gk_lift_dot(d,ab)/det};
    if(!isfinite(v.x)||!isfinite(v.y)||!isfinite(v.z))return false;
    *result=v;
    return true;
}

#endif
