#include "finite-sphere-bounds.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
int main(void)
{
    JakSphereBounds a={0};
    float first[4]={10,4,-2,1}, second[4]={-5,12,-2,2}, bad[4]={NAN,0,0,1};
    assert(jak_add_finite_sphere(&a,first,1));
    assert(!jak_add_finite_sphere(&a,bad,1));
    assert(jak_add_finite_sphere(&a,second,1));
    assert(a.valid==2&&a.invalid==1);
    assert(a.lo[0]==-8&&a.hi[0]==12&&a.lo[1]==2&&a.hi[1]==15);
    assert(a.lo[2]==-5&&a.hi[2]==1&&a.lo[3]==1&&a.hi[3]==1);
    puts("PASS invalid primitive does not discard finite real collision bounds");
}
