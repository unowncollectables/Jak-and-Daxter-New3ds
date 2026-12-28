#ifndef GK_TRAINING_STOCK_LIFT_SPLINE_H
#define GK_TRAINING_STOCK_LIFT_SPLINE_H
#include <math.h>
#include <stdbool.h>
#include <string.h>

/* Original cubic curve-evaluate uses four consecutive control points in
 * the interval half-open on its right. This is its scalar de Boor
 * equivalent, evaluated from the original six points and ten knots. */
static inline bool gk_training_eval_authored_spline(const float points[6][4],
                                        const float knot[10],float phase,float out[4])
{
    if(!isfinite(phase)||knot[0]!=0.f||knot[3]!=0.f||
       knot[6]!=1.f||knot[9]!=1.f||!(knot[4]>0.f&&knot[4]<knot[5]&&knot[5]<1.f))return false;
    for(unsigned i=0;i<10u;++i)
        if(!isfinite(knot[i])||(i&&knot[i]<knot[i-1]))return false;
    for(unsigned i=0;i<6u;++i){
        if(points[i][3]!=1.f)return false;
        for(unsigned k=0;k<3u;++k)if(!isfinite(points[i][k]))return false;
    }
    if(phase<=0.f){memcpy(out,points[0],16u);return true;}
    if(phase>=1.f){memcpy(out,points[5],16u);return true;}
    const unsigned span=phase<knot[4]?3u:phase<knot[5]?4u:5u;
    float d[4][3];
    for(unsigned j=0;j<4u;++j)memcpy(d[j],points[span-3u+j],12u);
    for(unsigned row=1u;row<=3u;++row)
        for(unsigned j=3u;j>=row;--j){
            const unsigned i=span-3u+j;const float step=knot[i+4u-row]-knot[i];
            if(!(step>0.f))return false;
            const float t=(phase-knot[i])/step;
            if(!(t>=0.f&&t<=1.f))return false;
            for(unsigned k=0;k<3u;++k)d[j][k]=d[j-1u][k]+t*(d[j][k]-d[j-1u][k]);
        }
    for(unsigned k=0;k<3u;++k)if(!isfinite(d[3][k]))return false;
    memcpy(out,d[3],12u);out[3]=1.f;
    return true;
}
#endif
