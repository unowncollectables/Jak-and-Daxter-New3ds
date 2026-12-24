#include "gklite.h"
#include <stdbool.h>
#include <string.h>
/* surface-h.gc ends with two names for the Stone surface:
 *   (define *standard-ground-surface* *stone-surface*)
 *   (define *swim-surface* *stone-surface*)
 * The generated top-level assigns them before the stock Stone object, so
 * both stay 0. Restore exactly those two after all the definitions ran.
 * With *swim-surface* at 0 every rate Jak has in the water came out as 0
 * (surface-mult! multiplies his state's surface by it): he could not swim
 * off, turn, or lean back upright, and stayed that way while the game took
 * him for swimming. */
bool gk_install_standard_ground_material(void)
{
    static const char *const alias[2]={"*standard-ground-surface*","*swim-surface*"};
    if(!gk_ee_base)return false;
    const uint32_t t=gk_type_offset("surface"),p=gk_sym_value("*stone-surface*");
    if(!t||p<0x10000u||p>GK_EE_SIZE-152u||(p&3u))return false;
    uint32_t type,unit;
    memcpy(&type,gk_ee_base+p-4,4);
    memcpy(&unit,gk_ee_base+p+24,4);
    if(type!=t||unit!=0x3f800000u)return false;
    bool done=false;
    for(unsigned i=0;i<2u;++i){
        if(gk_sym_index(alias[i])<0||gk_sym_value(alias[i])!=0)continue;
        gk_set_sym_value(alias[i],p);
        if(gk_sym_value(alias[i])!=p)continue;
        done=true;
        gk_logf("SOURCE %s linked to original Stone surface %08lx",alias[i],(unsigned long)p);
    }
    return done;
}
