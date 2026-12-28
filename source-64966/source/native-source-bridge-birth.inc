/* Confirm the exact original type and initializer once in C so the stock
 * birth dispatcher does not fall through to its viewer for those two values.
 * The scoped ASM bridge forwards every other native validation untouched. */
uint32_t gk_bridge_valid_object,gk_bridge_valid_type,gk_bridge_valid_initializer;
uint32_t gk_bridge_valid_function,gk_bridge_valid_original;
extern void gk_authored_bridge_valid(void);
uint32_t gk_bridge_skeleton_original,gk_bridge_skeleton_group,gk_bridge_skeleton_init;
extern void gk_bridge_initialize_skeleton(void);
static bool source_bridge_refresh_pose(uint32_t object,uint32_t kind)
{
    const uint32_t shape_type=gk_type_offset("collide-shape");
    const uint32_t root=source_vs_word(object+108);
    const uint32_t nodes=source_vs_word(object+112),skel=source_vs_word(object+116);
    const uint32_t joint=gk_func_value("ropebridge-joint-callback");
    const uint32_t coll=gk_func_value("(method update-transforms! collide-shape)");
    if(!source_vs_span(object,120)||source_vs_word(object-4)!=kind||!shape_type||
       !source_vs_span(root,160)||source_vs_word(root-4)!=shape_type||
       !source_vs_span(nodes,64)||!source_vs_span(skel,64)||!joint||!coll)return false;
    const uint32_t base=(uint32_t)(uintptr_t)gk_ee_base;
    /* Use the running bridge as native process context, as the stock
       postbind does, before asking the stock collider to propagate it. */
    (void)gk_call1((const void *)(uintptr_t)(base+joint),gk_ee_base,object,GK_SYMTAB_OFF,object);
    (void)gk_call1((const void *)(uintptr_t)(base+coll),gk_ee_base,object,GK_SYMTAB_OFF,root);
    return true;
}
/* Use stock entity lookup and birth for the two original Village bridge
 * actor definitions. No static floor, target relocation, or save edits. */
static void source_bridge_birth_tick(void)
{
    static uint32_t observed_level, tried[2], refreshed[2];
    static unsigned clock;
    if((++clock&15u)!=0)return;
    const uint32_t actor=gk_sym_value("*target*"), gi=gk_sym_value("*game-info*");
    if(!source_vs_span(actor,476)||source_vs_word(gi)!=source_lv_symbol("play"))return;
    const uint32_t lv=source_vs_word(actor+472),kind=gk_type_offset("ropebridge");
    if(!source_vs_span(lv,48)||source_vs_word(lv)!=source_lv_symbol("village1")||
       source_vs_word(lv+16)!=source_lv_symbol("active")||!kind)return;
    if(observed_level!=lv){observed_level=lv;tried[0]=tried[1]=0;refreshed[0]=refreshed[1]=0;}
    const uint32_t lookup=gk_func_value("entity-by-aid");
    const uint32_t birth=gk_func_value("(method birth! entity-actor)");
    const uint32_t init=gk_func_value("(method init-from-entity! ropebridge)");
    const uint32_t ent_kind=gk_type_offset("entity-actor");
    if(!lookup||!birth||!init||!ent_kind)return;
    float p[3];
    if(!source_vs_vector(source_vs_word(actor+108)+12,p))return;
    const uint32_t base=(uint32_t)(uintptr_t)gk_ee_base;
    for(unsigned i=0;i<2;++i)
    {
        const uint32_t aid=764u+i;
        const uint32_t object=gk_call1((const void *)(uintptr_t)(base+lookup),gk_ee_base,0,GK_SYMTAB_OFF,aid);
        if(!source_vs_span(object,56)||source_vs_word(object-4)!=ent_kind||
           source_vs_word(object+44)!=aid||source_vs_word(object+52)!=kind)continue;
        const uint32_t links=source_vs_word(object+20), proc=source_vs_word(links+12);
        if(!source_vs_span(links,64)||source_vs_word(links+8)!=object||
           source_vs_word(links+16)!=lv||source_vs_word(links+60)!=aid)continue;
        if(proc&&proc!=GK_SYMTAB_OFF)
        {
            if(refreshed[i]!=proc&&source_bridge_refresh_pose(proc,kind)){
                refreshed[i]=proc;
                gk_logf("SOURCE Village bridge authored pose refreshed AID %lu",(unsigned long)aid);
            }
            continue;
        }
        if(tried[i]==object)continue;
        float q[3];
        if(!source_vs_vector(object+28,q))continue;
        const float x=(q[0]-p[0])/4096.f,z=(q[2]-p[2])/4096.f,y=(q[1]-p[1])/4096.f;
        if(x*x+z*z>39.f*39.f||fabsf(y)>25.f)continue;
        const uint32_t type_type=gk_type_offset("type"), fn_type=gk_type_offset("function");
        const uint32_t sg_type=gk_type_offset("skeleton-group"), sg=gk_sym_value("*ropebridge-32-sg*");
        const uint32_t original=gk_sym_value("valid?");
        const uint32_t skeleton=gk_func_value("(method initialize-skeleton process-drawable)");
        const uint32_t by_name=gk_func_value("(method initialize-skeleton-by-name process-drawable)");
        if(!type_type||!fn_type||!sg_type||!original||!skeleton||!by_name||
           !source_vs_span(kind,0x50)||source_vs_word(kind-4)!=type_type||
           source_vs_word(kind+0x3c)!=init||source_vs_word(kind+0x48)!=skeleton||
           source_vs_word(kind+0x4c)!=by_name||!source_vs_span(sg,20)||source_vs_word(sg-4)!=sg_type)continue;
        tried[i]=object;
        gk_logf("SOURCE Village bridge native birth AID %lu",
                (unsigned long)aid);
        gk_bridge_valid_object=kind;gk_bridge_valid_type=type_type;
        gk_bridge_valid_initializer=init;gk_bridge_valid_function=fn_type;gk_bridge_valid_original=original;
        gk_bridge_skeleton_group=sg;gk_bridge_skeleton_init=skeleton;gk_bridge_skeleton_original=by_name;
        const uint32_t skeletal_hook=(uint32_t)(uintptr_t)gk_bridge_initialize_skeleton-base;
        memcpy(gk_ee_base+kind+0x4c,&skeletal_hook,4);
        gk_set_sym_value("valid?",(uint32_t)(uintptr_t)gk_authored_bridge_valid-base);
        (void)gk_call1((const void *)(uintptr_t)(base+birth),gk_ee_base,0,GK_SYMTAB_OFF,object);
        gk_set_sym_value("valid?",original);
        memcpy(gk_ee_base+kind+0x4c,&by_name,4);
        gk_bridge_valid_object=gk_bridge_valid_initializer=0;
        const uint32_t active=source_vs_word(links+12);
        gk_logf("SOURCE Village bridge AID %lu process=%lx class=%lx collide=%lx",
                (unsigned long)aid,(unsigned long)active,
                (unsigned long)source_vs_word(active-4),(unsigned long)source_vs_word(active+108));
    }
}
