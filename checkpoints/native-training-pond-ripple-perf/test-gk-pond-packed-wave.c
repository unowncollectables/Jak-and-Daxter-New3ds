#include "gk-pond-packed-wave.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

static float direct(const uint16_t phase[3], unsigned x, unsigned z)
{
    static const float scale[3] = {40.f,40.f,20.f};
    static const int dx[3] = {1,-1,5}, dz[3] = {0,1,3};
    float h=0;
    for(unsigned wave=0;wave<3;wave++) {
        const uint16_t p=(uint16_t)(phase[wave]+16384+4096*((int)x*dx[wave]+(int)z*dz[wave]));
        h += scale[wave]*(float)cos((double)p*(6.2831853071795864769/65536.0));
    }
    return h;
}

static int expected(float val)
{
    const float p = floorf(val + 128.0f);
    return p < 0 ? -128 : p > 255 ? 127 : (int)p-128;
}

static float trace_height(const GkPondVisual *v, const uint16_t phase[3],
                          unsigned x, unsigned z)
{
    static const float scale[3] = {40.f,40.f,20.f};
    static const float dx[3] = {16.f,-16.f,80.f}, dz[3] = {0.f,16.f,48.f};
    float h = 0.0f;
    for (unsigned i=0;i<3;i++) {
        const float arg = ((64.f + (float)phase[i] / 256.f) + (float)x * dx[i]) + (float)z * dz[i];
        const int integer=(int)arg;
        const unsigned index=(unsigned)integer & 255u;
        const float sample=v->cos_lut[index]+(arg-(float)integer)*v->step_lut[index];
        h += scale[i]*sample;
    }
    return h;
}

int main(void)
{
    GkPondVisual v;
    gk_pond_visual_init(&v);
    for(unsigned x=0; x<256; x++) for(unsigned z=0; z<256; z++)
        assert(gk_pond_visual_selector((uint8_t)x,(uint8_t)z)==16*(z%16)+x%16);
    GkPondCell table[256];
    unsigned compared=0, clipped=0, quantization_differences=0;
    int max_error=0;
    uint32_t rng=0xffaa5621u;
    for(unsigned it=0;it<1536;it++) {
        uint16_t phase[3];
        for (unsigned i=0;i<3;i++) {
            rng=rng*1664525u+1013904223u;
            phase[i]=(uint16_t)(rng>>16);
        }
        const float slopes=(float)(it%5)*.5f;
        gk_pond_visual_build(&v,phase,slopes,table);
        for(unsigned z=0;z<16;z++) for(unsigned x=0;x<16;x++) {
            const GkPondCell c=table[z*16+x];
            const float h=direct(phase,x,z);
            const float hx=direct(phase,(x+1)%16,z);
            const float hz=direct(phase,x,(z+1)%16);
            const int wanted[]={expected(h),expected((h-hx)*slopes),expected((h-hz)*slopes)};
            const int got[]={c.height,c.slope_x,c.slope_z};
            const float ref=trace_height(&v,phase,x,z);
            assert(got[0]==expected(ref));
            assert(got[1]==expected((ref-trace_height(&v,phase,(x+1)%16,z))*slopes));
            assert(got[2]==expected((ref-trace_height(&v,phase,x,(z+1)%16))*slopes));
            for (unsigned i=0;i<3;i++) {
                int diff=got[i]-wanted[i];
                if(diff < 0) diff=-diff;
                quantization_differences += diff!=0;
                if (diff>max_error) max_error=diff;
                assert(diff<=1);
                clipped += (got[i]==127 || got[i]==-128);
                compared++;
            }
            if(slopes==0) assert(!c.slope_x&&!c.slope_z);
        }
    }
    assert(clipped>0);
    /* At phase 1200, wave 1 is negative for x=15,z=0. The wrapped
       lookup's truncation behavior differs from floor in that cell. */
    const uint16_t boundary[3]={0,1200,500};
    gk_pond_visual_build(&v,boundary,1.f,table);
    assert(table[15].height==expected(trace_height(&v,boundary,15,0)));

    printf("%u component comparisons match scalar instruction model; against analytic cosine, %u within 1 byte (but not exact), worst %d byte; %u saturated; 65536 coordinate pairs masked\n",
           compared,quantization_differences,max_error,clipped);
}
