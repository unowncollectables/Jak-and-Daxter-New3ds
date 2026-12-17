#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "pond-sprite-packet.h"
int main(void)
{
    GkPondSpritePacket p={0},written;
    const float xy[]={-1249,16,915.7f,2},q[]={0,0,0,6},c[]={128,64,0,32};
    assert(pond_sprite_packet_world(&p,0x00201e00,xy,q,c,.25f));
    assert(p.texture_id==0x2001e&&p.xyz[0][0]==-1250.f&&p.xyz[2][0]==-1248.f);
    for(unsigned n=0;n<4;n++)assert(p.xyz[n][1]==16.f);
    assert(p.xyz[0][2]==xy[2]-3.f&&p.xyz[2][2]==xy[2]+3.f);
    assert(p.uv[0][0]==0.f&&p.uv[0][1]==0.f&&p.uv[2][0]==1.f&&p.uv[2][1]==1.f);
    assert(p.rgba[0]==255&&p.rgba[1]==128&&p.rgba[2]==0&&p.rgba[3]==16);
    assert(pond_sprite_atlas_id(0x00200900)==0x20009);
    assert(pond_sprite_atlas_id(0x00201000)==0x20010);
    assert(pond_sprite_atlas_id(0x00208000)==0);
    written=p;assert(!pond_sprite_packet_world(&p,0x00208000,xy,q,c,.2f));
    assert(!memcmp(&p,&written,sizeof p));
    assert(!pond_sprite_packet_world(&p,0x00201000,xy,q,c,NAN));
    puts("PASS: original 3D sprite template, pinned UV, three texture labels and GS vertex-alpha conversion");
}
