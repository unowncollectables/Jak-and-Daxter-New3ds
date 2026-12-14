#include "sphere-primitive-response.h"
#include <math.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>

static void equal(float a,float b){assert(fabsf(a-b)<=1e-4f);}
static void unchanged(const JakSphereHit *actual,const JakSphereHit *before)
{assert(memcmp(actual,before,sizeof(*before))==0);}
int main(void)
{
    const uint32_t authoredPat=0x0001c0u, hazardPat=6u<<14|0x1c0u;
    const float moving[4]={0,0,0,2}, dir[4]={12,0,0,0}, fixed[4]={10,0,0,3};
    JakSphereHit r;
    memset(&r,42,sizeof(r));
    const JakSphereHit snapshot=r;
    const float far[4]={2000,0,1500,3}, away[4]={-12,0,0,0};
    const float offAxis[4]={3,12,1,3}, shortDir[4]={2,0,0,0};
    const float still[4]={0,0,0,0};
    assert(jak_solve_sphere_primitive(moving,dir,far,2,0,authoredPat,&r)<0);unchanged(&r,&snapshot);
    assert(jak_solve_sphere_primitive(moving,dir,offAxis,2,0,authoredPat,&r)<0);unchanged(&r,&snapshot);
    assert(jak_solve_sphere_primitive(moving,away,fixed,2,0,authoredPat,&r)<0);unchanged(&r,&snapshot);
    assert(jak_solve_sphere_primitive(moving,shortDir,fixed,2,0,authoredPat,&r)<0);unchanged(&r,&snapshot);
    assert(jak_solve_sphere_primitive(moving,still,fixed,2,0,authoredPat,&r)<0);unchanged(&r,&snapshot);
    assert(jak_solve_sphere_primitive(moving,dir,fixed,.4f,0,authoredPat,&r)<0);unchanged(&r,&snapshot);
    assert(jak_solve_sphere_primitive(moving,dir,fixed,5.f/12.f,0,authoredPat,&r)<0);unchanged(&r,&snapshot);
    equal(jak_solve_sphere_primitive(moving,dir,fixed,2,1,hazardPat,&r),5.f/12.f);
    assert(r.pat==hazardPat);
    equal(r.point[0],7);equal(r.point[1],0);equal(r.point[2],0);equal(r.point[3],1);
    equal(r.normal[0],-1);equal(r.normal[1],0);equal(r.normal[2],0);
    equal(r.vertex[0][0],7);equal(r.vertex[0][1],-4096);equal(r.vertex[0][2],0);
    for(unsigned i=0;i<3;++i)equal(r.vertex[i][3],1);
    const float near[4]={4,0,0,3};
    equal(jak_solve_sphere_primitive(moving,away,near,-1,0,authoredPat,&r),0);
    assert(r.pat==authoredPat);
    const JakSphereHit overlap=r;
    assert(jak_solve_sphere_primitive(moving,away,near,-1,1,authoredPat,&r)<0);unchanged(&r,&overlap);
    const float tangentCenter[4]={10,5,0,3};
    equal(jak_solve_sphere_primitive(moving,dir,tangentCenter,2,0,authoredPat,&r),10.f/12.f);
    const float upZ[4]={0,0,12,0}, fixedZ[4]={0,0,10,3};
    equal(jak_solve_sphere_primitive(moving,upZ,fixedZ,-1,1,authoredPat,&r),5.f/12.f);
    equal(r.normal[2],-1);equal(r.vertex[0][0],-4096);
    const float bad[4]={12,NAN,0,0}; const JakSphereHit good=r;
    assert(jak_solve_sphere_primitive(moving,bad,fixed,2,0,authoredPat,&r)<0);unchanged(&r,&good);
    const float same[4]={0,0,0,3};
    assert(jak_solve_sphere_primitive(moving,still,same,2,0,authoredPat,&r)<0);unchanged(&r,&good);
    const float freshJak[]={-1317.055f*4096.f,6.934f*4096.f,1065.053f*4096.f,2048};
    const float farSage[]={-132.659f*4096.f,46.198f*4096.f,213.468f*4096.f,4096};
    const float localStep[]={-100,200,100,0};
    assert(jak_solve_sphere_primitive(freshJak,localStep,farSage,2,1,hazardPat,&r)<0);unchanged(&r,&good);
    puts("OK: far false contact, nearest limit/tie, stationary/separating, overlap, tangent, vertical, PAT preservation, and no-write-on-miss");
}
