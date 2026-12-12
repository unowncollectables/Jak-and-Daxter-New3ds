#include "gk-training-ripple.h"
#include <assert.h>
static float direct(float x,float z,unsigned tick)
{
    float q=0.f;
    for(unsigned i=0;i<GKT_WAVE_COUNT;++i)
    {
        const GktWave *w=gkt_training_pond+i;
        uint16_t p=0;
        for(unsigned k=0;k<tick;++k)p=gkt_advance_phase(p,w,1.f);
        q+=w->scale*cosf(gkt_turn((float)p+4096.f*(w->xdiv*x+w->zdiv*z)));
    }
    return q;
}
int main(void)
{
    const GktRippleGrid g={0,0,4096,0}; /* arithmetic fixture only, not a level grid */
    for(unsigned tick=0;tick<66;tick+=13)
    {
        float cs[GKT_WAVE_COUNT],sn[GKT_WAVE_COUNT];
        for(unsigned i=0;i<GKT_WAVE_COUNT;++i){
            uint16_t p=0;
            for(unsigned j=0;j<tick;++j)p=gkt_advance_phase(p,gkt_training_pond+i,1.f);
            cs[i]=cosf(gkt_turn(p));sn[i]=sinf(gkt_turn(p));
        }
        for(int j=-5;j<11;++j)
        {
            float x=j+.26f,z=j*.44f-.06f,ix=truncf(x),iz=truncf(z);
            const GktRippleBasis b=gkt_make_basis(g,x*4096.f,z*4096.f);
            const float exact=gkt_lerp(gkt_lerp(direct(ix,iz,tick),direct(ix+1,iz,tick),x-ix),
                    gkt_lerp(direct(ix,iz+1,tick),direct(ix+1,iz+1,tick),x-ix),z-iz);
            assert(fabsf(gkt_pond_height(&b,sn,cs,.75f)-exact*.75f/128.f)<1e-5f);
        }
    }
    return 0;
}
