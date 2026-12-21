#include "gk-port-visible-eye.h"

static GkEyeResult source_visible_camera(uint32_t actor,uint32_t cam,float eye[3],float player[3])
{
    if(!source_vs_span(actor,476)||!source_vs_span(cam,924))return GK_EYE_BAD;
    const uint32_t root=source_vs_word(actor+108);
    float e[3],f[3];
    if(!source_vs_vector(cam+844,e)||!source_vs_vector(cam+0x20c,f)||
       !source_vs_vector(root+12,player))return GK_EYE_BAD;
    for(unsigned j=0;j<3;++j){e[j]/=4096.f;player[j]/=4096.f;}
    return gk_port_visible_eye(e,f,player,eye);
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
