/* Render-only west Sandover eye clearance. Native vectors are W,Z,Y,X.
 * Keep native focus, camera direction, player state and actual collision. */
#include <math.h>

static inline float edge(float x,float low,float high,float feather) {
    if (!(x>low && x<high)) return 0.0f;
    float d=x-low, e=high-x;
    float t=(d<e?d:e)/feather;
    if (t>=1.0f) return 1.0f;
    return t*t*(3.0f-2.0f*t);
}

static inline float positive_sqrt(float x) {
#ifdef __arm__
    float out;
    __asm__ ("vsqrt.f32 %0,%1" : "=t"(out) : "t"(x));
    return out;
#else
    return sqrtf(x);
#endif
}

/* Output eye XYZ in place, never expands the arm. Returns 1 only if adjusted. */
int village_west_clearance(float eye[4], const float focus[4]) {
    float wx=edge(focus[3],-168.0f,-153.5f,3.0f);
    float wz=edge(focus[1],203.75f,214.75f,1.75f);
    float wy=edge(focus[2],39.0f,50.0f,1.0f);
    float weight=wx*wz*wy;
    float ground=edge(focus[3],-185.0f,-128.0f,3.0f)*edge(focus[1],185.0f,208.0f,3.0f)*edge(focus[2],29.0f,40.0f,1.75f);
    if (ground>weight) weight=ground;
    if (!(weight>0.0f)) return 0;
    float dz=eye[1]-focus[1],dy=eye[2]-focus[2],dx=eye[3]-focus[3];
    float squared=dz*dz+dy*dy+dx*dx;
    if (!(squared>36.0f && squared<4096.0f)) return 0;
    float distance=positive_sqrt(squared);
    float factor=1.0f-weight*(1.0f-6.0f/distance);
    eye[1]=focus[1]+dz*factor;
    eye[2]=focus[2]+dy*factor;
    eye[3]=focus[3]+dx*factor;
    return 1;
}
