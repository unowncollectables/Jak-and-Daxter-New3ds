#include "background-y-probe.h"
#include <math.h>
#include <string.h>
static float dot3(const float a[3],const float b[3]) {
    return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];
}
static void cross3(float n[3],const float a[3],const float b[3]) {
    n[0]=a[1]*b[2]-a[2]*b[1];n[1]=a[2]*b[0]-a[0]*b[2];n[2]=a[0]*b[1]-a[1]*b[0];
}
bool jak_background_y_probe(const JakBackgroundFace *face,const float start[4],
                            const float movement[4],uint32_t ignore,JakBackgroundHit *hit) {
    if(!face||!start||!movement||!hit||(face->surface&ignore))return false;
    float e0[3],e1[3],delta[3],n[3];
    for(unsigned i=0;i<3;++i) {
        e0[i]=face->v[1][i]-face->v[0][i];
        e1[i]=face->v[2][i]-face->v[0][i];
        delta[i]=face->v[0][i]-start[i];
    }
    cross3(n,e0,e1);
    const float d=dot3(n,movement);
    if(!(d<0))return false;
    const float u=dot3(n,delta)/d;
    if(!(u>=0 && u<hit->u))return false;
    float p[4]={0.f,0.f,0.f,1.f};
    for(unsigned i=0;i<3;++i)p[i]=start[i]+movement[i]*u;
    for(unsigned i=0;i<3;++i) {
        float e[3],b[3],q[3];
        for(unsigned j=0;j<3;++j) {
            e[j]=face->v[(i+1)%3][j]-face->v[i][j];
            b[j]=p[j]-face->v[i][j];
        }
        cross3(q,e,b);
        if(!(dot3(n,q)>=0))return false;
    }
    const float len=sqrtf(dot3(n,n));
    if(!(len>0)||!isfinite(len))return false;
    hit->u=u;
    memcpy(hit->intersect,p,sizeof(p));
    for(unsigned i=0;i<3;++i)hit->normal[i]=n[i]/len;
    hit->normal[3]=1.0f;
    return true;
}
