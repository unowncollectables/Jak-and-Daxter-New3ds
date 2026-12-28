#include "gklite.h"
#include <stdbool.h>
#include <string.h>
extern float jak_sweep_sphere_triangle(const float s[4],const float v[4],float r,
                                       const float p[3][4],float h[4],float n[4]);
extern void gk_moving_sphere_arm(void);
static bool span(uint32_t p,size_t n) {
    return !(p&3u)&&p>=0x10000u&&n<=GK_EE_SIZE&&p<=GK_EE_SIZE-n;
}
static void *ptr(uint32_t p,size_t n,uintptr_t here) {
    if(!gk_ee_base||(p&3u))return NULL;
    const uintptr_t abs=(uint32_t)((uintptr_t)gk_ee_base+p);
    if(span(p,n)||(abs>=here&&abs-here<=32768u-n)) return (void *)abs;
    return NULL;
}
uint32_t gk_native_moving_sphere(uint32_t a,uint32_t b,uint32_t radius_bits,uint32_t tri,
                                 uint32_t intersection,uint32_t normal) {
    float fallback=-1, radius;
    uint32_t bits;
    const uintptr_t here=(uintptr_t)&fallback;
    const void *s=ptr(a,16,here), *v=ptr(b,16,here), *p=ptr(tri,48,here);
    void *q=ptr(intersection,16,here), *n=ptr(normal,16,here);
    if(s&&v&&p&&q&&n) {
        float av[4], bv[4], pv[3][4], hv[4], nv[4];
        memcpy(av,s,16);memcpy(bv,v,16);memcpy(pv,p,48);memcpy(&radius,&radius_bits,4);
        fallback=jak_sweep_sphere_triangle(av,bv,radius,pv,hv,nv);
        if(fallback>=0){memcpy(q,hv,16);memcpy(n,nv,16);}

    }
    memcpy(&bits,&fallback,4);
    return bits;
}
bool gk_install_native_moving_sphere(void) {
    const char *name="moving-sphere-triangle-intersect";
    if(!gk_ee_base||gk_sym_index(name)<0||gk_func_value(name))return false;
    uint32_t target=(uint32_t)((uintptr_t)gk_moving_sphere_arm-(uintptr_t)gk_ee_base);
    gk_set_sym_value(name,target);
    return gk_sym_value(name)==target;
}
