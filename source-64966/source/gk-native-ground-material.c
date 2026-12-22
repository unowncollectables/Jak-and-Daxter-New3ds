#include "gklite.h"
#include <stdbool.h>
#include <string.h>
/* The generated top-level assigns the alias before the stock Stone object.
 * Restore only that exact original alias after both definitions have run. */
bool gk_install_standard_ground_material(void)
{
    const char *alias="*standard-ground-surface*";
    if(!gk_ee_base||gk_sym_index(alias)<0||gk_sym_value(alias)!=0)return false;
    const uint32_t t=gk_type_offset("surface"),p=gk_sym_value("*stone-surface*");
    if(!t||p<0x10000u||p>GK_EE_SIZE-152u||(p&3u))return false;
    uint32_t type,unit;
    memcpy(&type,gk_ee_base+p-4,4);
    memcpy(&unit,gk_ee_base+p+24,4);
    if(type!=t||unit!=0x3f800000u)return false;
    gk_set_sym_value(alias,p);
    if(gk_sym_value(alias)!=p)return false;
    gk_logf("SOURCE standard ground material linked to original Stone surface %08lx",(unsigned long)p);
    return true;
}
