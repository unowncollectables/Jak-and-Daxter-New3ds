#include "native-joint-matrix.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
int main(void)
{
    float p[4][4]={{2,0,0,0},{0,3,0,0},{0,0,4,0},{10,20,30,1}};
    const float scale[4]={2,3,4,1};
    float s[3][4]={{1,3,-5,1},{0,0,0,1},{1,1,1,1}},r[4][4];
    assert(jak_compose_original_joint(r,p,scale,s));
    assert(r[0][0]==1&&r[1][1]==1&&r[2][2]==1&&r[3][0]==12&&r[3][1]==29&&r[3][2]==10);
    s[1][1]=sqrtf(.5f);s[1][3]=sqrtf(.5f);
    assert(jak_compose_original_joint(r,p,scale,s));
    assert(fabsf(r[0][2]+1.f)<1e-6f&&fabsf(r[2][0]-1.f)<1e-6f);
    p[3][3]=0;
    assert(!jak_compose_original_joint(r,p,scale,s));
    puts("PASS original parented animation transform and inverse parent scaling");
}
