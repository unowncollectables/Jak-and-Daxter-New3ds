#include <assert.h>
#include <math.h>
#include <stddef.h>
float jak_sweep_sphere_triangle(const float[4],const float[4],float,const float[3][4],float[4],float[4]);

/* The stock method 9 filters one-sided solid contacts by the authored
 * mesh normal, not the sphere-to-feature radial normal. */
static float dot(const float a[4],const float b[4]){
    return a[0]*b[0]+a[1]*b[1]+a[2]*b[2];
}
static int accepted(const float s[4],const float d[4],const float tri[3][4],float point[4],float normal[4]){
    float u=jak_sweep_sphere_triangle(s,d,1.f,tri,point,normal);
    if(u<0.f)return 0;
    const float toward[4]={s[0]-point[0],s[1]-point[1],s[2]-point[2],0.f};
    return dot(d,normal)<0.f&&dot(toward,normal)>=0.f;
}
int main(void){
    const float front[3][4]={{0,0,0,1},{0,0,4,1},{4,0,0,1}};
    const float back[3][4]={{0,0,0,1},{4,0,0,1},{0,0,4,1}};
    const float above[4]={1,3,1,1}, below[4]={1,-3,1,1};
    const float down[4]={0,-5,0,1}, up[4]={0,5,0,1};
    const float beside[4]={-.5f,3,1,1}, corner[4]={-.5f,3,-.5f,1};
    const float miss[4]={-5,3,-5,1};
    float point[4],normal[4];
    assert(accepted(above,down,front,point,normal)&&normal[1]==1.f&&point[1]==0.f);
    assert(!accepted(below,up,front,point,normal)&&normal[1]==1.f&&point[1]==0.f);
    assert(!accepted(above,down,back,point,normal)&&normal[1]==-1.f);
    assert(accepted(below,up,back,point,normal)&&normal[1]==-1.f);
    assert(accepted(beside,down,front,point,normal)&&normal[0]==0.f&&normal[1]==1.f);
    assert(point[0]==0.f&&fabsf(point[2]-1.f)<1e-6f);
    assert(accepted(corner,down,front,point,normal)&&normal[0]==0.f&&normal[1]==1.f);
    assert(point[0]==0.f&&point[2]==0.f);
    assert(!accepted(miss,down,front,point,normal));
    assert(jak_sweep_sphere_triangle(above,down,1.f,front,point,normal)>.39f);
}
