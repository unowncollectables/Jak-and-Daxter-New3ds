#include "finite-sphere-bounds.h"
#include <math.h>
bool jak_add_finite_sphere(JakSphereBounds *box,const float sphere[4],float margin)
{
    const float extent=sphere[3]+margin;
    if(!isfinite(margin)||margin<0.f||!isfinite(extent)||!isfinite(sphere[3])||sphere[3]<0){
        ++box->invalid;
        return false;
    }
    float lo[3],hi[3];
    for(unsigned k=0;k<3;++k){
        lo[k]=sphere[k]-extent;
        hi[k]=sphere[k]+extent;
        if(!isfinite(lo[k])||!isfinite(hi[k])){
            ++box->invalid;
            return false;
        }
    }
    for(unsigned k=0;k<3;++k){
        if(!box->valid||lo[k]<box->lo[k])box->lo[k]=lo[k];
        if(!box->valid||hi[k]>box->hi[k])box->hi[k]=hi[k];
    }
    box->lo[3]=box->hi[3]=1.f;
    ++box->valid;
    return true;
}
