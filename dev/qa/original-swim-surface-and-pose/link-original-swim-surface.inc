/* surface-h.gc defines *swim-surface* as the original stone surface.
 * The early link may resolve before that static exists; restore only
 * the unbound alias after the full original top level has run. */
static bool source_link_original_swim_surface(void)
{
    const uint32_t s=gk_sym_value("*stone-surface*"), kind=gk_type_offset("surface");
    const uint32_t old=gk_sym_value("*swim-surface*");
    uint32_t t=0;
    if(!gk_ee_base||!kind||s<0x10004u||s>GK_EE_SIZE-152u||s%4u)return false;
    memcpy(&t,gk_ee_base+s-4u,4);
    if(t!=kind)return false;
    if(old==s)return true;
    if(old && old!=GK_SYMTAB_OFF)return false;
    gk_set_sym_value("*swim-surface*",s);
    return gk_sym_value("*swim-surface*")==s;
}
