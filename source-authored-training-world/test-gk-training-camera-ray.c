#include "gk-training-camera-ray.h"
#include <assert.h>
int main(void){
    float o[]={0,0,0},d[]={6,0,0},a[]={3,0,2},b[]={3,2,-2},c[]={3,-2,-2};
    assert(fabsf(gkt_hit(o,d,a,b,c)-.5f)<.0001f);
    assert(fabsf(gkt_hit(o,d,a,c,b)-.5f)<.0001f);
    float north[]={0,7,0},behind[]={-6,0,0},shorter[]={1,0,0};
    assert(gkt_hit(o,north,a,b,c)==1.f);
    assert(gkt_hit(o,behind,a,b,c)==1.f);
    assert(gkt_hit(o,shorter,a,b,c)==1.f);
    return 0;
}
