#include "background-y-probe.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    JakBackgroundFace f={{{0,4,0,1},{0,4,16,1},{16,4,0,1}},8};
    float p[4]={4,12,4,1},v[4]={0,-16,0,0};
    JakBackgroundHit hit={.u=2};
    assert(jak_background_y_probe(&f,p,v,0,&hit)&&hit.u==0.5f&&hit.intersect[1]==4&&hit.normal[1]==1.0f);
    assert(!jak_background_y_probe(&f,p,v,0,&hit)&&hit.u==0.5f);
    hit.u=2;assert(!jak_background_y_probe(&f,p,v,8,&hit)&&hit.u==2);
    p[2]=24;assert(!jak_background_y_probe(&f,p,v,0,&hit));p[2]=4;
    JakBackgroundFace flipped={{{0,4,0,1},{16,4,0,1},{0,4,16,1}},8};
    assert(!jak_background_y_probe(&flipped,p,v,0,&hit));
    f.v[0][1]=8;f.v[1][1]=8;f.v[2][1]=8;
    assert(jak_background_y_probe(&f,p,v,0,&hit)&&hit.u==0.25f);
    puts("PASS: native triangle height, hit priority, bounds, winding, and original surface mask");
}
