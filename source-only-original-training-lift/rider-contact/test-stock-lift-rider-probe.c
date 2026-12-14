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
}
