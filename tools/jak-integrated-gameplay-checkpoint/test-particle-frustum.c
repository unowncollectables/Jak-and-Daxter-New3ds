#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdio.h>
extern bool gk_sphere_in_four_planes(const float p[4],const float columns[4][4]);
int main(void) {
    const float planes[4][4]={{1,-1,0,0},{0,0,1,-1},{0,0,0,0},{-3,-3,-2,-2}};
    float p[4]={0,0,0,1};
    assert(gk_sphere_in_four_planes(p,planes));
    p[0]=4;assert(gk_sphere_in_four_planes(p,planes));
    p[0]=4.01f;assert(!gk_sphere_in_four_planes(p,planes));
    p[0]=0;p[1]=-2.25f;p[3]=.1f;assert(!gk_sphere_in_four_planes(p,planes));
    p[3]=.25f;assert(gk_sphere_in_four_planes(p,planes));
    p[0]=NAN;assert(!gk_sphere_in_four_planes(p,planes));
    p[0]=0;p[3]=-1.f;assert(!gk_sphere_in_four_planes(p,planes));
    puts("PASS: stock sphere/frustum plane classification with tangent radius and rejection controls");
}
