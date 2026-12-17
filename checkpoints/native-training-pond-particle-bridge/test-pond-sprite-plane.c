#include <assert.h>
#include <stdio.h>
#include "pond-sprite-plane.h"
static int close_to(float a,float b){return fabsf(a-b)<1e-5f;}
int main(void)
{
    const float base[]={-3,16,7},corner[]={1.f,0.f,-1.f};
    const float identity[]={0,0,0},pitch[]={.70710678f,0,0},yaw[]={0,.70710678f,0};
    float out[3];
    assert(gk_pond_sprite_plane(base,identity,2.f,4.f,corner,out));
    assert(out[0]==-1.f&&out[1]==16.f&&out[2]==3.f); /* flat ring plane */
    assert(gk_pond_sprite_plane(base,pitch,2.f,4.f,corner,out));
    assert(close_to(out[0],-1.f)&&close_to(out[1],20.f)&&close_to(out[2],7.f)); /* erected splash */
    assert(gk_pond_sprite_plane(base,yaw,2.f,4.f,corner,out));
    assert(close_to(out[0],-7.f)&&close_to(out[1],16.f)&&close_to(out[2],5.f));
    assert(gk_pond_sprite_plane(base,identity,-2.f,4.f,corner,out));
    assert(out[0]==-5.f); /* retain the authored winding/mirror behaviour */
    assert(!gk_pond_sprite_plane(base,identity,NAN,4.f,corner,out));
    printf("PASS: original planar transform axis order, independent axes, pitched splash, horizontal ring and yaw\n");
}
