#include <assert.h>
#include <math.h>
#include <stdio.h>
float jak_sweep_sphere_triangle(const float start[4],const float dir[4],float radius,
                               const float vertices[3][4],float hit[4],float normal[4]);
int main(void)
{
    const float t[3][4]={{0,0,0,1},{5,0,0,1},{0,0,-5,1}},
                still[4]={0,0,0,0},up[4]={0,4,0,0},down[4]={0,-4,0,0},
                touching[4]={2,.4f,-2,1},above[4]={2,2,-2,1},below[4]={2,-2,-2,1};
    float hit[4],normal[4];
    assert(jak_sweep_sphere_triangle(touching,still,1,t,hit,normal)==0.f);
    assert(normal[1]>.99f&&hit[1]==0.f);
    assert(jak_sweep_sphere_triangle(above,still,1,t,hit,normal)<0.f);
    assert(fabsf(jak_sweep_sphere_triangle(above,down,1,t,hit,normal)-.25f)<.00001f);
    assert(fabsf(jak_sweep_sphere_triangle(below,up,1,t,hit,normal)-.25f)<.00001f);
    assert(normal[1]>.99f); /* original winding survives either face */
    puts("PASS stationary real face overlap, time of impact, and authored normal on both sides");
}
