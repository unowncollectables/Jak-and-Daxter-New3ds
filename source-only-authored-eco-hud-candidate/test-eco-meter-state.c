#include "gk-eco-meter-state.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
int main(void)
{
    GkEcoMeterState a,b;
    assert(gk_eco_meter_state(3,1.f,6500,6000,1500,6000,0,&a));
    assert(a.remaining==1000&&fabsf(a.fraction-1.f/6.f)<1e-6f&&a.rgb[1]==128);
    assert(gk_eco_meter_state(3,1.f,6500,6000,1500,6000,4,&b));
    assert(b.remaining==a.remaining&&b.rgb[1]==64);
    assert(gk_eco_meter_state(3,1.f,6900,6000,1500,6000,8,&b));
    assert(b.remaining==600&&b.native_slice_angle[0]>a.native_slice_angle[0]);
    assert(gk_eco_meter_state(3,2.f,8000,6000,8000,6000,8,&b));
    assert(b.remaining==6000&&b.fraction==1.f&&b.rgb[2]==128);
    assert(gk_eco_meter_state(3,2.f,12000,6000,11000,6000,8,&b));
    assert(b.remaining==5000&&b.fraction<1.f);
    assert(!gk_eco_meter_state(3,1.f,7500,6000,1500,6000,8,&b));
    assert(!gk_eco_meter_state(3,0.f,7000,6000,1500,6000,8,&b));
    assert(!gk_eco_meter_state(3,NAN,7000,6000,1500,6000,8,&b));
    assert(gk_eco_meter_state(3,1.f,100,UINT32_MAX-49,151,6000,16,&b));
    assert(b.remaining==1);
    assert(gk_eco_meter_state(2,1.f,6500,6000,1500,6000,4,&b));
    assert(b.rgb[0]==128&&b.rgb[1]==32&&b.rgb[2]==0);
    assert(gk_eco_meter_state(4,1.f,6500,6000,1500,6000,0,&b)&&b.rgb[1]==255);
    puts("PASS authored Eco timer, low-charge blink, full and expiry, wrapped native clock");
}
