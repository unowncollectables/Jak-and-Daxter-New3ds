#include <assert.h>
#include <stdio.h>
#include "pond-sprite-step.h"

int main(void)
{
    GkPondSprite s={
        .xyz_sx={4.f,10.f,-8.f,1.f},.rot_sy={.5f,.75f,32765.f,2.f},
        .rgba={128.f,64.f,17.f,1.f},.xyzvel_sxvel={2.f,8.f,1.f,2.f},
        .rotvel_syvel={9.f,9.f,2.f,1.f},.fade={1.f,0.f,0.f,-2.f},
        .acc={2.f,-1.f,-3.f},.friction=.75f
    };
    GkPondSprite in=s;
    assert(gk_pond_sprite_step(&s,(GkPondSpriteTime){5.f,2.f,.5f},false));
    assert(s.xyzvel_sxvel[0]==5.25f&&s.xyzvel_sxvel[1]==5.25f&&s.xyzvel_sxvel[2]==-4.375f);
    assert(s.xyz_sx[0]==30.25f&&s.xyz_sx[1]==36.25f&&s.xyz_sx[2]==-29.875f&&s.xyz_sx[3]==11.f);
    assert(s.rot_sy[0]==.5f&&s.rot_sy[1]==.75f&&s.rot_sy[2]==-32761.f&&s.rot_sy[3]==7.f);
    assert(s.rgba[0]==133.f&&s.rgba[1]==64.f&&s.rgba[2]==17.f&&s.rgba[3]==0.f);
    s=in;
    assert(gk_pond_sprite_step(&s,(GkPondSpriteTime){5.f,2.f,.5f},true));
    assert(s.rot_sy[0]==.5f&&s.rot_sy[1]==.75f&&s.rot_sy[2]==32765.f&&s.rot_sy[3]==7.f);
    s=in;s.friction=0.f;
    assert(gk_pond_sprite_step(&s,(GkPondSpriteTime){5.f,1.f,1.f},true));
    assert(s.xyzvel_sxvel[0]==4.f&&s.xyz_sx[0]==24.f); /* stock zero bypasses drag */
    assert(!gk_pond_sprite_step(&s,(GkPondSpriteTime){NAN,1.f,1.f},true));
    assert(!gk_pond_sprite_step(&s,(GkPondSpriteTime){1.f,-1.f,1.f},true));
    puts("PASS: original motion ordering, drag, separate size rates, lower-only colour clamp, signed 2D angle vs 3D quaternion");
}
