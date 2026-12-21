#ifndef GK_PORT_VISIBLE_EYE_H
#define GK_PORT_VISIBLE_EYE_H
#include <stdbool.h>
#include <math.h>

typedef enum { GK_EYE_BAD, GK_EYE_NATIVE, GK_EYE_FOLLOW } GkEyeResult;
/* Meter-space positions, exact gameplay view selection. Do not change the
 * native pad basis or the original camera's state. */
static inline GkEyeResult gk_port_visible_eye(const float native_pos[3],
    const float heading[3],const float player[3],float out[3])
{
    float length2=0.f,distance2=0.f;
    for(unsigned i=0;i<3;++i){
        if(!isfinite(native_pos[i])||!isfinite(heading[i])||!isfinite(player[i]))
            return GK_EYE_BAD;
        length2+=heading[i]*heading[i];
        const float delta=player[i]-native_pos[i];
        distance2+=delta*delta;
    }
    if(length2<.25f||length2>2.f)return GK_EYE_BAD;
    if(distance2>=4.f&&distance2<=250.f&&native_pos[1]>=player[1]+.75f){
        for(unsigned i=0;i<3;++i)out[i]=native_pos[i];
        return GK_EYE_NATIVE;
    }
    const float horizontal=sqrtf(heading[0]*heading[0]+heading[2]*heading[2]);
    if(!(horizontal>.05f))return GK_EYE_BAD;
    out[0]=player[0]-7.5f*heading[0]/horizontal;
    out[1]=player[1]+4.f;
    out[2]=player[2]-7.5f*heading[2]/horizontal;
    return GK_EYE_FOLLOW;
}
#endif
