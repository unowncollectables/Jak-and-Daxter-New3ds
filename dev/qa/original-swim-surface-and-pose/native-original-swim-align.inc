/* The stock swim locomotion computes thrust from the original align-joint
 * translation delta. The no-push VU matrix path goes flat in the port.
 * For original swim clips, supply that exact align matrix from the same
 * native compressed-frame reader used by the world-joint bridge. */
uint32_t gk_source_authored_swim_align(uint32_t node,uint32_t skel)
{
    const uint32_t who=gk_sym_value("*target*");
    if(active||!type(who,124,kind[0])||!type(skel,64,skel_kind)||rd(who+120u)!=skel)return 0;
    const uint32_t arr=rd(who+112u),ch=rd(skel+12u);
    if(!type(arr,76,nodes_kind)||node!=arr+44u||!span(ch,48u))return 0;
    const uint32_t dst=rd(node+16u),frame=rd(ch+12u),count=rd(arr);
    if(count<4||count>JOINT_MAX||!span(dst,80u)||!type(frame,24u,anim_kind))return 0;
    const uint32_t n=rd(frame+4u);
    if(!span(n,17u)||rd(n)<15u||rd(n)>64u||memcmp(gk_ee_base+n+4u,"eichar-swim-",12u))return 0;
    const uint32_t decode=rd(skel+24u);
    const void *fn=code(decode);
    if(!fn||decode!=generate)return 0;
    static uint32_t align_sample;
    if(!align_sample)align_sample=gk_kmalloc_common(128u+48u*JOINT_MAX);
    if(!span(align_sample,128u+48u*JOINT_MAX)||(align_sample&15u))return 0;
    active=true;
    (void)gk_call3(fn,gk_ee_base,who,GK_SYMTAB_OFF,align_sample,count-1u,who);
    active=false;
    if(!mat(align_sample))return 0;
    memcpy(gk_ee_base+dst,gk_ee_base+align_sample,64u);
    static bool seen;
    if(!seen){seen=true;gk_logf("SOURCE authored native swim align matrix sampled for stroke");}
    return dst;
}
