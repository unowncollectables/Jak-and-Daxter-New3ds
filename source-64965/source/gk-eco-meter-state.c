#include "gk-eco-meter-state.h"
#include <math.h>

bool gk_eco_meter_state(uint32_t kind,float level,uint32_t now,uint32_t start,
                        uint32_t timeout,uint32_t max_timeout,uint32_t original_visual_frame,
                        GkEcoMeterState *out)
{
    if(!out||kind==0||kind>4||!isfinite(level)||level<=0.f||
       max_timeout==0u||max_timeout>18000u)return false;
    const uint32_t age=now-start;  /* native counter wraps as unsigned ticks */
    if(age>=timeout)return false;
    uint32_t remain=timeout-age;
    /* Original max limiter; the rest of these functions never alter fact-info. */
    if(remain>max_timeout)remain=max_timeout;
    const float f=(float)remain/(float)max_timeout;
    const float scale=182.04445f;
    *out=(GkEcoMeterState){.remaining=remain,.fraction=f,
        .native_slice_angle={
             f>=1.f?910.2222f:scale*(5.f+263.f*(1.f-f)),
             f>=0.6666667f?17294.223f:scale*(95.f+173.f*(1.f-1.5f*f)),
             f>=0.33333334f?33678.223f:scale*(185.f+83.f*(1.f-3.f*f)),
        },
        .rgb={0,64,128},
    };
    switch(kind){
    case 1:out->rgb[0]=128;out->rgb[1]=96;out->rgb[2]=0;break;
    case 2:out->rgb[0]=128;out->rgb[1]=32;out->rgb[2]=0;break;
    case 4:out->rgb[1]=128;out->rgb[2]=32;break;
    default:break;
    }
    if(f<.2f&&!(original_visual_frame&4u)){
        // The GS works in an 8-bit color domain. Saturate 256 as it would.
        unsigned g=(unsigned)out->rgb[1]*2u;
        out->rgb[1]=(uint8_t)(g>=255u?255u:g);
    }
    return true;
}
