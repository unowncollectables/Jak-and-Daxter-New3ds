#include "gklite.h"
#include <stdbool.h>
#include <math.h>
#include <string.h>

bool gk_sphere_in_four_planes(const float p[4],const float columns[4][4]) {
    if(!p||!columns||!isfinite(p[3])||p[3]<0)return false;
    for(unsigned i=0;i<4;++i) {
        float d=p[0]*columns[0][i]+p[1]*columns[1][i];
        d+=p[2]*columns[2][i];
        d-=columns[3][i];
        d+=p[3];
        if(!(d>=0))return false;
    }
    return true;
}
static bool span(uint32_t p,size_t n) {
    return (p&3u)==0&&p>=0x10000u&&n<=GK_EE_SIZE&&p<=GK_EE_SIZE-n;
}
static uint32_t camera_type;
static uint32_t frustum(uint32_t p) {
    uint32_t cam=gk_sym_value("*math-camera*");
    uint32_t tag;
    if(!gk_ee_base||!span(cam,924))return GK_SYMTAB_OFF;
    memcpy(&tag,gk_ee_base+cam-4,4);
    if(tag!=camera_type)return GK_SYMTAB_OFF;
    float sphere[4],plane[4][4];
    const uintptr_t here=(uintptr_t)&tag, addr=(uint32_t)((uintptr_t)gk_ee_base+p);
    if(!span(p,sizeof(sphere)) &&
       ((p&3u)||addr<here||addr-here>32768u-sizeof(sphere)))return GK_SYMTAB_OFF;
    memcpy(sphere,(const void *)addr,sizeof(sphere));
    memcpy(plane,gk_ee_base+cam+860,sizeof(plane));
    return GK_SYMTAB_OFF+(gk_sphere_in_four_planes(sphere,plane)?8u:0u);
}
bool gk_install_native_particle_frustum(void) {
    const char *name="sphere-in-view-frustum?";
    const uint32_t original=gk_func_value(name), current=gk_sym_value(name);
    const uint32_t replacement=(uint32_t)((uintptr_t)frustum-(uintptr_t)gk_ee_base);
    camera_type=gk_type_offset("math-camera");
    if(!gk_ee_base||gk_sym_index(name)<0||!camera_type||!original)return false;
    if(current==replacement)return true;
    if(current!=original&&current!=0&&current!=GK_SYMTAB_OFF)return false;
    gk_set_sym_value(name,replacement);
    return gk_sym_value(name)==replacement;
}
