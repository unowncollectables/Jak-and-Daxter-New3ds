#include "native-joint-matrix.h"
#include <math.h>
#include <string.h>

bool jak_compose_original_joint(float out[4][4],const float p[4][4],
                                const float parent_scale[4],const float tq[3][4])
{
    const float x=tq[1][0],y=tq[1][1],z=tq[1][2],w=tq[1][3];
    const float q=x*x+y*y+z*z+w*w;
    if(!(q>.6f&&q<1.4f)||!isfinite(p[3][3])||p[3][3]==0.f)return false;
    const float r[3][3]={
        {1.f-2.f*(y*y+z*z),2.f*(x*y+w*z),2.f*(x*z-w*y)},
        {2.f*(x*y-w*z),1.f-2.f*(x*x+z*z),2.f*(y*z+w*x)},
        {2.f*(x*z+w*y),2.f*(y*z-w*x),1.f-2.f*(x*x+y*y)}
    };  /* X/Y/Z basis columns */
    float inv[3]={1.f,1.f,1.f};
    if(parent_scale[3]!=0.f){
        for(unsigned k=0;k<3;++k){
            inv[k]=1.f/parent_scale[k];
            if(!isfinite(inv[k]))return false;
        }
    }
    float a[4][4];
    for(unsigned c=0;c<4;++c)for(unsigned k=0;k<4;++k){
        float v;
        if(c==3){
            v=((p[0][k]*tq[0][0]+p[1][k]*tq[0][1])+p[2][k]*tq[0][2])+p[3][k];
        }else{
            const float s=tq[2][c];
            v=(p[0][k]*(r[c][0]*s*inv[0])+p[1][k]*(r[c][1]*s*inv[1]))+
                p[2][k]*(r[c][2]*s*inv[2]);
        }
        if(!isfinite(v))return false;
        a[c][k]=v;
    }
    memcpy(out,a,sizeof a);
    return true;
}
