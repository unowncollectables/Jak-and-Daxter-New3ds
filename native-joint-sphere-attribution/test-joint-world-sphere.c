#include "joint-world-sphere.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    float m[4][4]={{0,2,0,0},{-2,0,0,0},{0,0,2,0},{34,10,-12,2}};
    const float local[4]={3,-5,2,6},expected[4]={22,8,-4,6};
    float world[4];
    assert(jak_joint_world_sphere(m,local,world));
    assert(!memcmp(world,expected,sizeof world));
    m[3][3]=0;
    assert(!jak_joint_world_sphere(m,local,world));
    assert(!memcmp(world,expected,sizeof world));
    m[3][3]=1;
    m[1][0]=NAN;
    assert(!jak_joint_world_sphere(m,local,world));
    assert(!memcmp(world,expected,sizeof world));
    puts("PASS original homogeneous joint projection, radius preservation and invalid-matrix rejection");
}
