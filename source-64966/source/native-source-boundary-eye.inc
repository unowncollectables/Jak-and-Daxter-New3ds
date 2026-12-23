#ifndef JAK_GAME_CAMERA
#define JAK_GAME_CAMERA 0
#endif
#include "gk-port-visible-eye.h"
#include "gk-native-cpad.h"

static GkEyeResult source_visible_camera_base(uint32_t actor,uint32_t cam,float eye[3],float player[3])
{
    if(!source_vs_span(actor,476)||!source_vs_span(cam,924))return GK_EYE_BAD;
    const uint32_t root=source_vs_word(actor+108);
    float e[3],f[3];
    if(!source_vs_vector(cam+844,e)||!source_vs_vector(cam+0x20c,f)||
       !source_vs_vector(root+12,player))return GK_EYE_BAD;
    for(unsigned j=0;j<3;++j){e[j]/=4096.f;player[j]/=4096.f;}
#if JAK_GAME_CAMERA
    /* The game's own camera wherever it is: no port follow camera when the
     * game's sits closer than 2 m, farther than 15.8 m or lower than Jak's
     * head (gk_port_visible_eye's test). Only a camera that is not a
     * camera (no finite position or a heading of no length) is refused. */
    {
        float h=0.f;
        for(unsigned j=0;j<3;++j){
            if(!isfinite(e[j])||!isfinite(f[j])||!isfinite(player[j]))return GK_EYE_BAD;
            h+=f[j]*f[j];
        }
        if(h<.25f||h>2.f)return GK_EYE_BAD;
        for(unsigned j=0;j<3;++j)eye[j]=e[j];
        return GK_EYE_NATIVE;
    }
#else
    return gk_port_visible_eye(e,f,player,eye);
#endif
}

/* Reuse the legacy nub rates only where this renderer already owns
 * the fallback orbit. The native cpad gets the raw pad input separately;
 * never change a valid authored camera, native axis basis or saves. */
static struct {
    uint32_t actor,level;
    float yaw,pitch;
    uint64_t tick;
} source_follow_orbit;

static void source_follow_orbit_tick(bool allow)
{
    const uint32_t actor=allow?gk_sym_value("*target*"):0;
    const uint32_t level=source_vs_word(actor+472u);
    const uint32_t info=allow?gk_sym_value("*game-info*"):0;
    const uint32_t cam=allow?gk_sym_value("*math-camera*"):0;
    const uint32_t name=source_vs_word(level);
    float eye[3],player[3];
    if(!allow||!source_vs_span(actor,476u)||!source_vs_span(level,48u)||
       !name||source_vs_word(info)!=source_lv_symbol("play")||
       source_vs_word(level+16u)!=source_lv_symbol("active")||
       (name!=source_lv_symbol("training")&&name!=source_lv_symbol("village1")&&
        name!=source_lv_symbol("beach"))||
       source_visible_camera_base(actor,cam,eye,player)!=GK_EYE_FOLLOW){
        source_follow_orbit.actor=source_follow_orbit.level=0;
        source_follow_orbit.yaw=source_follow_orbit.pitch=0.f;
        source_follow_orbit.tick=0;
        return;
    }
    const uint64_t now=svcGetSystemTick();
    if(source_follow_orbit.actor!=actor || source_follow_orbit.level!=level){
        source_follow_orbit.actor=actor;
        source_follow_orbit.level=level;
        source_follow_orbit.yaw=source_follow_orbit.pitch=0.f;
        source_follow_orbit.tick=now;
        return;
    }
    const float dt=fminf((float)(now-source_follow_orbit.tick)/268123480.f,1.f/20.f);
    source_follow_orbit.tick=now;
    float dx,dy;
    gk_native_camera_input(&dx,&dy);
    if(dx)source_follow_orbit.yaw=remainderf(source_follow_orbit.yaw-2.2f*dx*dt,6.283185307f);
    if(dy)source_follow_orbit.pitch=fminf(fmaxf(source_follow_orbit.pitch+1.4f*dy*dt,-.40f),.65f);
}

static GkEyeResult source_visible_camera(uint32_t actor,uint32_t cam,float eye[3],float player[3])
{
    const GkEyeResult path=source_visible_camera_base(actor,cam,eye,player);
    if(path==GK_EYE_FOLLOW && source_follow_orbit.actor==actor &&
       source_vs_word(actor+472u)==source_follow_orbit.level &&
       (source_follow_orbit.yaw || source_follow_orbit.pitch)){
        const float dx=eye[0]-player[0],dz=eye[2]-player[2];
        const float cp=cosf(source_follow_orbit.pitch),sp=sinf(source_follow_orbit.pitch);
        const float cy=cosf(source_follow_orbit.yaw),sy=sinf(source_follow_orbit.yaw);
        const float y=eye[1]-(player[1]+1.25f);
        const float len=sqrtf(dx*dx+dz*dz);
        const float scale=cp-y*sp/len;
        eye[0]=player[0]+(dx*cy+dz*sy)*scale;
        eye[1]=player[1]+1.25f+y*cp+len*sp;
        eye[2]=player[2]+(dz*cy-dx*sy)*scale;
    }
    return path;
}

static void source_boundary_rendered_eye_tick(void)
{
    static bool using_follow;
    const uint32_t actor=gk_sym_value("*target*"), gi=gk_sym_value("*game-info*");
    const uint32_t cam=gk_sym_value("*math-camera*"),level=source_vs_word(actor+472);
    const uint32_t name=source_vs_word(level);
    float eye[3],player[3];
    const bool eligible=source_vs_span(actor,476)&&source_vs_word(gi)==source_lv_symbol("play")&&
      source_vs_span(level,48)&&source_vs_word(level+16)==source_lv_symbol("active")&&
      (name==source_lv_symbol("village1")||name==source_lv_symbol("beach"));
    const bool follow=eligible&&source_visible_camera(actor,cam,eye,player)==GK_EYE_FOLLOW;
    if(!follow){using_follow=false;(void)gk_native_boundaries_tick(actor);return;}
    const uint32_t get_pos=gk_sym_value("camera-pos");
    const uint32_t base=(uint32_t)(uintptr_t)gk_ee_base;
    if(!get_pos){(void)gk_native_boundaries_tick(actor);return;}
    const uint32_t native_pos=gk_call1((const void *)(uintptr_t)(base+get_pos),
                                       gk_ee_base,actor,GK_SYMTAB_OFF,GK_SYMTAB_OFF);
    /* The stock camera-pos prefers its active combiner, not math-camera.
       Limit the replacement to the original selector's known camera fields. */
    const uint32_t combiner=gk_sym_value("*camera-combiner*");
    if(!source_vs_span(native_pos,16)||
       (native_pos!=cam+844&&(!source_vs_span(combiner,124)||native_pos!=combiner+108))){
        (void)gk_native_boundaries_tick(actor);return;
    }
    float original[3];
    uint8_t *xyz=gk_ee_base+native_pos;
    memcpy(original,xyz,sizeof original);
    for(unsigned j=0;j<3;++j)eye[j]*=4096.f;
    /* Stock camera-sensitive boundary checks must sample the actual gameplay
       viewport, not the uninitialized native view. This is scoped to the
       existing check: restore all XYZ words before any later native work. */
    memcpy(xyz,eye,sizeof eye);
    (void)gk_native_boundaries_tick(actor);
    memcpy(xyz,original,sizeof original);
    if(!using_follow){gk_logf("SOURCE boundary tick samples the displayed follow camera via original camera-pos");using_follow=true;}
}
