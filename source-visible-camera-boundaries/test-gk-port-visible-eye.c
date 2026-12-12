#include "gk-port-visible-eye.h"
#include <assert.h>

int main(void)
{
    const float player[3]={-123,2.4f,-80}, native[3]={.537f,3.929f,7.883f};
    const float south[3]={0,0,-1}, valid[3]={-123,6,-75};
    float out[3]={0};
    assert(gk_port_visible_eye(native,south,player,out)==GK_EYE_FOLLOW);
    assert(out[0]==-123&&fabsf(out[1]-6.4f)<.0001f&&out[2]==-72.5f);
    assert(gk_port_visible_eye(valid,south,player,out)==GK_EYE_NATIVE&&out[2]==-75);
    const float bad[3]={NAN,0,1},zero[3]={0,0,0},vertical[3]={0,1,0};
    assert(gk_port_visible_eye(valid,bad,player,out)==GK_EYE_BAD);
    assert(gk_port_visible_eye(valid,zero,player,out)==GK_EYE_BAD);
    assert(gk_port_visible_eye(native,vertical,player,out)==GK_EYE_BAD);
    assert(gk_port_visible_eye(valid,vertical,player,out)==GK_EYE_NATIVE);
    return 0;
}
