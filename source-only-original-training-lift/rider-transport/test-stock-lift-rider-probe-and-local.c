/* Synthetic geometry; values are native 1/4096 metre units. */
#include <assert.h>
#include "gk-training-rider-probe.h"
int main(void){
    const gk_lift_v3 face[3]={{-4096,0,-4096},{-4096,0,4096},{4096,0,-4096}};
    const gk_lift_v3 back[3]={face[0],face[2],face[1]};
    const gk_lift_v3 zero[3]={{0,0,0},{0,0,0},{1,1,1}};
    gk_lift_v3 point,normal; float d;
    assert(gk_original_rider_support((gk_lift_v3){-140,308, -252},320,face,0,122.88f,&d,&point,&normal));
    assert(fabsf(d+12.f)<.002f && fabsf(normal.y-1.f)<.0001f && fabsf(point.y)<.0001f);
    assert(gk_original_rider_support((gk_lift_v3){-140,308,-252},320,face,16,122.88f,&d,&point,&normal));
    assert(!gk_original_rider_support((gk_lift_v3){-140,308,-252},320,face,32,122.88f,&d,&point,&normal));
    assert(!gk_original_rider_support((gk_lift_v3){-140,308,-252},320,back,0,122.88f,&d,&point,&normal));
    assert(!gk_original_rider_support((gk_lift_v3){-140,500,-252},320,face,0,122.88f,&d,&point,&normal));
    assert(!gk_original_rider_support((gk_lift_v3){4000,200,4000},320,face,0,122.88f,&d,&point,&normal));
    assert(!gk_original_rider_support((gk_lift_v3){-140,450,-252},320,face,0,110.f,&d,&point,&normal));
    assert(!gk_original_rider_support((gk_lift_v3){0,1,0},320,zero,0,122.88f,&d,&point,&normal));
    assert(!gk_original_rider_support((gk_lift_v3){NAN,1,0},320,face,0,122.88f,&d,&point,&normal));
    const float m[4][4]={{0.f,0.f,2.f,0.f},{0.f,3.f,0.f,0.f},{-4.f,0.f,0.f,0.f},
                         {-5318000.f,214000.f,4133000.f,1.f}};
    const gk_lift_v3 desired={-240.f,360.f,512.f};
    const gk_lift_v3 world={m[3][0]-4.f*desired.z,m[3][1]+3.f*desired.y,m[3][2]+2.f*desired.x};
    gk_lift_v3 placed;
    assert(gk_stock_rider_local(m,world,&placed));
    assert(placed.x==desired.x && placed.y==desired.y && placed.z==desired.z);
    assert(!gk_stock_rider_local(m,(gk_lift_v3){NAN,1.f,0.f},&placed));
    const float zero_scale[4][4]={{0,0,0,0},{0,0,0,0},{0,0,0,0},{0,0,0,1}};
    assert(!gk_stock_rider_local(zero_scale,world,&placed));
}
