#include <assert.h>
#include <math.h>
#include <stdio.h>
float jak_sweep_sphere_triangle(const float s[4],const float v[4],float r,const float p[3][4],float q[4],float n[4]);
int main(void){
 const float tri[3][4]={{0,0,0,1},{0,0,8,1},{8,0,0,1}};
 float a[4]={2,8,2,1},v[4]={0,-8,0,0},q[4]={0},n[4];
 assert(jak_sweep_sphere_triangle(a,v,2,tri,q,n)==.75f&&q[1]==0&&n[1]==1);
 a[0]=-1.2f;assert(fabsf(jak_sweep_sphere_triangle(a,v,2,tri,q,n)-.8f)<.0001f&&q[0]==0);
 a[0]=a[2]=-1;assert(jak_sweep_sphere_triangle(a,v,2,tri,q,n)>0&&q[0]==0&&q[2]==0);
 a[0]=a[2]=100;assert(jak_sweep_sphere_triangle(a,v,2,tri,q,n)==-1);
 a[0]=a[2]=2;a[1]=2;v[1]=0;v[0]=1;assert(jak_sweep_sphere_triangle(a,v,2,tri,q,n)==-1);
 v[1]=-1;assert(jak_sweep_sphere_triangle(a,v,2,tri,q,n)==0);
 puts("PASS: swept radius against authored face, edge and corner, plus tangent/no-hit controls");
}
