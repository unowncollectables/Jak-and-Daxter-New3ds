#include "gk-terrain-range-bounds.h"
#include <assert.h>
#include <stdio.h>
struct Vertex{float p[3],ignored[5];};
int main(void){
 const struct Vertex v[]={
  {{3,4,5},{0}},{{-7,3,2},{0}},{{9,-11,17},{0}},{{INFINITY,0,0},{0}}};
 const uint16_t idx[]={3,1,2,1,0,1,2,4};
 float a[3]={-99,-99,-99},c[3]={99,99,99};
 assert(!gk_terrain_range_bounds(v,4,sizeof(v[0]),idx,8,0,1,a,c));
 assert(!gk_terrain_range_bounds(v,4,sizeof(v[0]),idx,8,7,1,a,c));
 assert(!gk_terrain_range_bounds(v,4,sizeof(v[0]),idx,8,7,2,a,c));
 assert(a[0]==-99&&c[2]==99);
 assert(gk_terrain_range_bounds(v,4,sizeof(v[0]),idx,8,1,6,a,c));
 assert(a[0]==-7&&a[1]==-11&&a[2]==2);
 assert(c[0]==9&&c[1]==4&&c[2]==17);
 puts("Exact indexed draw boxes, duplicate vertices, nonfinite/invalid inputs and untouched fallbacks verified.");
}
